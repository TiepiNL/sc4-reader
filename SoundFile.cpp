// SoundFile.cpp: implementation of the CSoundFile class.
//
//////////////////////////////////////////////////////////////////////

// "How to play and record sound" The Code Project Thomas Holme 

#include "stdafx.h"
#include "sim015.h"
#include "SoundFile.h"

LONG EATable[]=
{
  0x00000000,
  0x000000F0,
  0x000001CC,
  0x00000188,
  0x00000000,
  0x00000000,
  0xFFFFFF30,
  0xFFFFFF24,
  0x00000000,
  0x00000001,
  0x00000003,
  0x00000004,
  0x00000007,
  0x00000008,
  0x0000000A,
  0x0000000B,
  0x00000000,
  0xFFFFFFFF,
  0xFFFFFFFD,
  0xFFFFFFFC
};


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

//CSoundFile::CSoundFile(CString FileName, WAVEFORMATEX* format)
CSoundFile::CSoundFile(_entry *pData)
{
  m_hFile = NULL;	

  char *pBuffer;
  pData->GetFile(&pBuffer, (DWORD*)&m_iSize);
  m_pBuffer = new char[m_iSize];
  m_iSize   = m_iSize;

	ZeroMemory(&m_MMCKInfoParent,sizeof(MMCKINFO));
	ZeroMemory(&m_MMCKInfoChild,sizeof(MMCKINFO));
	ZeroMemory(&m_MMCKInfoData,sizeof(MMCKINFO));
  ZeroMemory(m_pBuffer,m_iSize);
  
	
	m_Mode = READ;
  if (pData->flag == FLG_WAVE)
	  OpenWaveFile(pData);		
  if (pData->flag == FLG_XA)  
    OpenXAFile(pData);	  
	  
}

CSoundFile::~CSoundFile()
{
  Close();
  if (m_pBuffer) delete []m_pBuffer;
}

void CSoundFile::Close()
{
	if(m_hFile)
	{
		::mmioClose(m_hFile, 0);
		m_hFile = NULL;
	}	

}



CBuffer* CSoundFile::Read()
{
	// create a new buffer
	CBuffer* buf = new CBuffer(m_Format.nBlockAlign*m_BufferSize);
	if(buf == NULL) 
		return NULL;
	
	if(Read(buf))
		return buf;

	// if we reach here there was an error
	delete buf;
	return NULL;
}

bool CSoundFile::Read(CBuffer *buffer)
{
	if(m_Mode == READ)
	{
		buffer->ByteLen = ::mmioRead(m_hFile, buffer->ptr.c, buffer->ByteLen);
		if(buffer->ByteLen > 0)
			return true;
	}
	return false;
}



bool CSoundFile::OpenWaveFile(_entry *pData)
{
	// code taken from Visual C++ Multimedia -- Aitken and Jarol p 122
	
	// check if file is already open
	if(m_hFile) 
	  return FALSE; 
	
  char *pBuffer;
  ULONG iSize;
	MMIOINFO MIoInfo;						// Used already loaded blocks
	ZeroMemory(&MIoInfo,sizeof(MMIOINFO));	  
  pData->GetFile(&pBuffer,&iSize);
	memcpy(m_pBuffer,pBuffer,iSize);  
	MIoInfo.fccIOProc = FOURCC_MEM;
	MIoInfo.pchBuffer = m_pBuffer;
	MIoInfo.cchBuffer = m_iSize;
	m_hFile = mmioOpen(NULL,&MIoInfo,MMIO_READ);

	if(m_hFile == NULL) 
	{
		m_Mode = FILE_ERROR;
		return FALSE;
	}

	m_MMCKInfoParent.fccType = mmioFOURCC('W','A','V','E');
	MMRESULT mmResult = ::mmioDescend(m_hFile, &m_MMCKInfoParent,NULL,MMIO_FINDRIFF);
	if(mmResult)
	{
		AfxMessageBox("Error descending into file");
		mmioClose(m_hFile,0);
		m_hFile = NULL;
		m_Mode = FILE_ERROR;
		return FALSE;
	}
	m_MMCKInfoChild.ckid = mmioFOURCC('f','m','t',' ');
	mmResult = mmioDescend(m_hFile,&m_MMCKInfoChild,&m_MMCKInfoParent,MMIO_FINDCHUNK);
	if(mmResult)
	{
		AfxMessageBox("Error descending in wave file");
		mmioClose(m_hFile,0);
		m_Mode = FILE_ERROR;
		m_hFile = NULL;
		return FALSE;
	}
	DWORD bytesRead = mmioRead(m_hFile,(LPSTR)&m_Format,m_MMCKInfoChild.cksize);
	if(bytesRead < 0)
	{
		AfxMessageBox("Error reading PCM wave format record");
		mmioClose(m_hFile,0);
		m_Mode = FILE_ERROR;
		return FALSE;
	}
	
	// open output sound file
	mmResult = mmioAscend(m_hFile,&m_MMCKInfoChild,0);
	if(mmResult)
	{
		AfxMessageBox("Error ascending in File");
		mmioClose(m_hFile,0);
		m_hFile = NULL;
		m_Mode = FILE_ERROR;
		return FALSE;
	}
	m_MMCKInfoChild.ckid = mmioFOURCC('d','a','t','a');
	mmResult = mmioDescend(m_hFile,&m_MMCKInfoChild,
		&m_MMCKInfoParent,MMIO_FINDCHUNK);
	if(mmResult)
	{
		AfxMessageBox("error reading data chunk");
		mmioClose(m_hFile,0);
		m_hFile = NULL;
		m_Mode = FILE_ERROR;
		return FALSE;
	}

	return TRUE;
}

EREADWRITE CSoundFile::GetMode()
{
	return m_Mode;
}

long CSoundFile::GetLength()
{
  return (m_iSize/(GetSamplesPerSecond()*(GetBitsPerSample()/8)))/GetNumberOfChannels();
}

bool CSoundFile::IsOK()
{
	if(m_Mode == FILE_ERROR)
		return false;
	else
		return true;
}

void CSoundFile::ExportAsWav(LPCSTR szFilename)
{
  if (m_pBuffer && szFilename)
  {
    CFile File;
    File.Open(szFilename,CFile::modeCreate|CFile::modeWrite);
    File.Write(m_pBuffer,m_iSize);
    File.Close();  
  }
}

bool CSoundFile::OpenXAFile(_entry *pData)
{ 
  if(m_hFile) 
	  return FALSE; 
	   
  DecodeXA(pData);
  


	MMIOINFO MIoInfo;						// Used already loaded blocks
	ZeroMemory(&MIoInfo,sizeof(MMIOINFO));		
	MIoInfo.fccIOProc = FOURCC_MEM;
	MIoInfo.pchBuffer = m_pBuffer;
	MIoInfo.cchBuffer = m_iSize;
	m_hFile = mmioOpen(NULL,&MIoInfo,MMIO_READ);

	if(m_hFile == NULL) 
	{
		m_Mode = FILE_ERROR;
		return FALSE;
	}

	m_MMCKInfoParent.fccType = mmioFOURCC('W','A','V','E');
	MMRESULT mmResult = ::mmioDescend(m_hFile, &m_MMCKInfoParent,NULL,MMIO_FINDRIFF);
	if(mmResult)
	{
		AfxMessageBox("Error descending into file");
		mmioClose(m_hFile,0);
		m_hFile = NULL;
		m_Mode = FILE_ERROR;
		return FALSE;
	}
	m_MMCKInfoChild.ckid = mmioFOURCC('f','m','t',' ');
	mmResult = mmioDescend(m_hFile,&m_MMCKInfoChild,&m_MMCKInfoParent,MMIO_FINDCHUNK);
	if(mmResult)
	{
		AfxMessageBox("Error descending in wave file");
		mmioClose(m_hFile,0);
		m_Mode = FILE_ERROR;
		m_hFile = NULL;
		return FALSE;
	}
	DWORD bytesRead = mmioRead(m_hFile,(LPSTR)&m_Format,m_MMCKInfoChild.cksize);
	if(bytesRead < 0)
	{
		AfxMessageBox("Error reading PCM wave format record");
		mmioClose(m_hFile,0);
		m_Mode = FILE_ERROR;
		return FALSE;
	}
	
	// open output sound file
	mmResult = mmioAscend(m_hFile,&m_MMCKInfoChild,0);
	if(mmResult)
	{
		AfxMessageBox("Error ascending in File");
		mmioClose(m_hFile,0);
		m_hFile = NULL;
		m_Mode = FILE_ERROR;
		return FALSE;
	}
	m_MMCKInfoChild.ckid = mmioFOURCC('d','a','t','a');
	mmResult = mmioDescend(m_hFile,&m_MMCKInfoChild,
		&m_MMCKInfoParent,MMIO_FINDCHUNK);
	if(mmResult)
	{
		AfxMessageBox("error reading data chunk");
		mmioClose(m_hFile,0);
		m_hFile = NULL;
		m_Mode = FILE_ERROR;
		return FALSE;
	}




  return TRUE;
}

#define HINIBBLE(byte) (((byte) >> 4) & 0x0F)
#define LONIBBLE(byte) ((byte) & 0x0F)

LONG Clip16BitSample(LONG sample)
{
  if (sample>32767)
     return 32767;
  else if (sample<-32768)
     return (-32768);
  else
     return sample;
}

long CSoundFile::DecodeXA(_entry *pData)
{
  WORD  wBits;
  WORD  wChannels,wTag;
  DWORD dwOutSize;
  DWORD dwSampleRate,dwAvgByteRate;
  long  lIdx(0);
  LONG  lCurSampleLeft(0), lCurSampleRight(0), lPrevSampleLeft(0), lPrevSampleRight(0);
  char * pBuffer;
  ULONG iSize;
  char * Header = new char[sizeof(XAHeader)];
  pData->GetFile(&pBuffer,&iSize);
  memcpy(Header,pBuffer,sizeof(XAHeader));
  
  dwOutSize		  = *(DWORD*)(Header+4);
  wTag			    = *(WORD*)(Header+8);  
  wChannels		  = *(WORD*)(Header+10);  
  dwSampleRate	= *(DWORD*)(Header+12); 
  dwAvgByteRate	= *(DWORD*)(Header+16); 
  wBits			    = *(WORD*)(Header+22);  // 8 or 16 bits  
  
  CMemRFile OutData;  
  char * InputBuffer  = pBuffer + sizeof(XAHeader);
  char * OutputBuffer = new char [dwOutSize+50];
  int	iInputSize    = iSize-sizeof(XAHeader);

	BYTE  bInput;
	DWORD i;
//LONG  c1left,c2left,c1right,c2right,left,right,c1,c2,dleft,dright;
	LONG  d,c1,c2,left;

	if (wChannels == 2)
	{
	/*	for (int iX = 0; iX < iInputSize/0x1E; iX++)
		{
			bInput= *(char*)(InputBuffer+iX);
			c1left=EATable[HINIBBLE(bInput)];   // predictor coeffs for left channel
			c2left=EATable[HINIBBLE(bInput)+4];
			dleft=LONIBBLE(bInput)+8;   // shift value for left channel
		
			bInput=*(char*)(InputBuffer+iX+1);
			c1right=EATable[HINIBBLE(bInput)];  // predictor coeffs for right channel
			c2right=EATable[HINIBBLE(bInput)+4];
			dright=LONIBBLE(bInput)+8;  // shift value for right channel
		
			for (i=2;i<0x1E;i+=2)
			{
			 left=HINIBBLE(InputBuffer[iX+i]);  // HIGHER nibble for left channel
			 left=(left<<0x1c)>>dleft;
			 left=(left+lCurSampleLeft*c1left+lPrevSampleLeft*c2left+0x80)>>8;
			 left=Clip16BitSample(left);
			 lPrevSampleLeft=lCurSampleLeft;
			 lCurSampleLeft=left;
			
			 right=HINIBBLE(InputBuffer[iX+i+1]); // HIGHER nibble for right channel
			 right=(right<<0x1c)>>dright;
			 right=(right+lCurSampleRight*c1right+lPrevSampleRight*c2right+0x80)>>8;
			 right=Clip16BitSample(right);
			 lPrevSampleRight=lCurSampleRight;
			 lCurSampleRight=right;
			
			 // Now we've got lCurSampleLeft and lCurSampleRight which form one stereo
			 // sample and all is set for the next step...
			 *(SHORT*)(OutputBuffer+lIdx)   = (SHORT)lCurSampleLeft;
			 *(SHORT*)(OutputBuffer+lIdx+1) = (SHORT)lCurSampleRight;
			 lIdx+=2;
			 
			 //Output((SHORT)lCurSampleLeft,(SHORT)lCurSampleRight); // send the sample to output
			
			 // now do just the same for LOWER nibbles...
			 // note that nubbles for each channel are packed pairwise into one byte
			
			 left=LONIBBLE(InputBuffer[iX+i]);  // LOWER nibble for left channel
			 left=(left<<0x1c)>>dleft;
			 left=(left+lCurSampleLeft*c1left+lPrevSampleLeft*c2left+0x80)>>8;
			 left=Clip16BitSample(left);
			 lPrevSampleLeft=lCurSampleLeft;
			 lCurSampleLeft=left;
			
			 right=LONIBBLE(InputBuffer[iX+i+1]); // LOWER nibble for right channel
			 right=(right<<0x1c)>>dright;
			 right=(right+lCurSampleRight*c1right+lPrevSampleRight*c2right+0x80)>>8;
			 right=Clip16BitSample(right);
			 lPrevSampleRight=lCurSampleRight;
			 lCurSampleRight=right;
		
			// Now we've got lCurSampleLeft and lCurSampleRight which form one stereo
			// sample and all is set for the next step...
			 *(SHORT*)(OutputBuffer+lIdx)   = (SHORT)lCurSampleLeft;
			 *(SHORT*)(OutputBuffer+lIdx+1) = (SHORT)lCurSampleRight;
			 lIdx+=2;
			//Output((SHORT)lCurSampleLeft,(SHORT)lCurSampleRight); // send the sample to output
			}
		}	 */
	}
	else
	if (wChannels == 1)
	{	
    lCurSampleLeft = 0;
		lPrevSampleLeft= 0;
		for (int iX = 0; iX < iInputSize; iX)
		{
			bInput=InputBuffer[iX];
			c1=EATable[HINIBBLE(bInput)];	// predictor coeffs
			c2=EATable[HINIBBLE(bInput)+4];
			d=LONIBBLE(bInput)+8;  // shift value
					
			for (i=1;i<0xF;i++)
			{
			  left=HINIBBLE(InputBuffer[iX+i]);  // HIGHER nibble for left channel
			  left=(left<<0x1c)>>d;
			  left=(left+lCurSampleLeft*c1+lPrevSampleLeft*c2+0x80);
        left=left>>8;
			  left=Clip16BitSample(left);
			  lPrevSampleLeft=lCurSampleLeft;
			  lCurSampleLeft=left;
			
			  // Now we've got lCurSampleLeft which is one mono sample and all is set
			  // for the next input nibble...		  
			  *(WORD*)(OutputBuffer+lIdx)   = (WORD)lCurSampleLeft;		  
			  lIdx+=2;					 
			
			  left=LONIBBLE(InputBuffer[iX+i]);  // LOWER nibble for left channel
			  left=(left<<0x1c)>>d;
			  left=(left+lCurSampleLeft*c1+lPrevSampleLeft*c2+0x80)>>8;
			  left=Clip16BitSample(left);
			  lPrevSampleLeft=lCurSampleLeft;
			  lCurSampleLeft=left;
			
			  // Now we've got lCurSampleLeft which is one mono sample and all is set
			  // for the next input byte...		  
			  *(WORD*)(OutputBuffer+lIdx)   = (WORD)lCurSampleLeft;		  
			  lIdx+=2;		
			}
			iX += 0x0f;
		}
	}

	int iXAHeader = sizeof(XAHeader)-8;
	
	m_iSize = iXAHeader+dwOutSize+20+4+4;
	m_pBuffer = new char[m_iSize];		   
	ZeroMemory(m_pBuffer,m_iSize);
	memcpy(m_pBuffer,"RIFF",4);
	*(DWORD*)(m_pBuffer+4) = m_iSize;
	memcpy(m_pBuffer+8,"WAVE",4);
	memcpy(m_pBuffer+12,"fmt ",4);
	*(DWORD*)(m_pBuffer+16) =  iXAHeader;
	memcpy(m_pBuffer+16+4,Header+8,iXAHeader);
	memcpy(m_pBuffer+16+4+iXAHeader,"data",4);
  *(DWORD*)(m_pBuffer+16+4+iXAHeader+4) =  dwOutSize;
	memcpy(m_pBuffer+16+4+iXAHeader+4+4,OutputBuffer,dwOutSize);	


	delete []Header;
	delete []OutputBuffer;
  return 0;
}

