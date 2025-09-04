// SoundFile.h: interface for the CSoundFile class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SOUNDFILE_H__5536C963_E9A9_44AE_844A_DAE974E3C457__INCLUDED_)
#define AFX_SOUNDFILE_H__5536C963_E9A9_44AE_844A_DAE974E3C457__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "soundbase.h"

typedef enum{
	FILE_ERROR = 0,
	READ = 1,
	WRITE = 2
}EREADWRITE;

//==================
// EA ADPCM Table
//==================

struct XAHeader
{
  char	szID[4];
  DWORD dwOutSize;
  WORD	wTag;
  WORD	wChannels;
  DWORD dwSampleRate;
  DWORD dwAvgByteRate;
  WORD	wAlign;
  WORD	wBits;
};

struct _entry;
class CSoundFile : public CSoundBase
{
public:
	bool IsOK();
	void Close();
	EREADWRITE GetMode();
	bool Read(CBuffer* buffer);
	CBuffer* Read();	
	
  CSoundFile() {}
	CSoundFile(_entry *pData);
	virtual ~CSoundFile();
  
  void ExportAsWav(LPCSTR szFilename);
  long GetLength();
  long GetBufferSize() { return m_iSize; }  


protected:
	bool OpenWaveFile(_entry *pData);	
  bool OpenXAFile(_entry *pData);
  long DecodeXA(_entry *pData);   

	
private:
	char*         m_pBuffer;
	UINT		      m_iSize;
	HMMIO		      m_hFile;	
	EREADWRITE	  m_Mode;
	MMCKINFO	  m_MMCKInfoData;
	MMCKINFO	  m_MMCKInfoParent;
	MMCKINFO	  m_MMCKInfoChild;
};

#endif // !defined(AFX_SOUNDFILE_H__5536C963_E9A9_44AE_844A_DAE974E3C457__INCLUDED_)
