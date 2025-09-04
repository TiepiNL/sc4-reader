// FormSound.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "FormSound.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormSound

IMPLEMENT_DYNCREATE(CFormSound, CFormView)

static void GetDataToSoundOut(CBuffer* buffer, void* Owner)
{
	((CFormSound*) Owner)->ReadSoundDataFromFile(buffer);
}



CFormSound::CFormSound()
	: CFormView(CFormSound::IDD)
{
	//{{AFX_DATA_INIT(CFormSound)
	m_ED_channel = 0;
	m_ED_bits = 0;
	m_ED_sample = 0;
	m_ED_length = 0.0;
	//}}AFX_DATA_INIT
	m_pSound   = NULL;  
  m_SoundOut = new CSoundOut;
	m_SoundOut->GetDataToSoundOut = GetDataToSoundOut;  // assign pointer to callback function
  m_SoundOut->m_pOwner = this; 
  m_bPlay = FALSE;
}

CFormSound::~CFormSound()
{
  if (m_pSound)			delete m_pSound;
}

void CFormSound::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormSound)
	DDX_Control(pDX, BT_stop, m_BT_stop);
	DDX_Control(pDX, BT_reward, m_BT_reward);
	DDX_Control(pDX, BT_play, m_BT_play);
	DDX_Control(pDX, PG_bar, m_PG_bar);
	DDX_Control(pDX, ST_msg, m_ST_msg);
	DDX_Text(pDX, ED_channel, m_ED_channel);
	DDX_Text(pDX, ED_bits, m_ED_bits);
	DDX_Text(pDX, ED_sample, m_ED_sample);
	DDX_Text(pDX, ED_length, m_ED_length);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormSound, CFormView)
	//{{AFX_MSG_MAP(CFormSound)	
	ON_BN_CLICKED(BT_wav, OnWav)
	ON_BN_CLICKED(BT_play, OnPlay)
	ON_BN_CLICKED(BT_reward, OnReward)
	ON_BN_CLICKED(BT_stop, OnStop)	
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormSound message handlers

void CFormSound::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
  m_hPlay  = (HICON)LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_play),IMAGE_ICON,16,16,LR_DEFAULTCOLOR);
  m_hPause = (HICON)LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_pause),IMAGE_ICON,16,16,LR_DEFAULTCOLOR);
  m_hStop  = (HICON)LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_stop),IMAGE_ICON,16,16,LR_DEFAULTCOLOR);
  m_hRewind= (HICON)LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_rewind),IMAGE_ICON,16,16,LR_DEFAULTCOLOR);  
  m_BT_play.SetIcon(m_hPlay);
  m_BT_reward.SetIcon(m_hRewind);
  m_BT_stop.SetIcon(m_hStop);
}


void CFormSound::OnListen() 
{
	_entry* pData = m_pEntry;
	if (!pData) return;

	if (pData->flag == FLG_WAVE || pData->flag == FLG_XA) 
	{
    m_SoundOut->Stop();
		if (m_pSound) 
    {    
      delete m_pSound;
    }
	  	
    char * input;
    ULONG   size;
    pData->GetFile(&input,&size);
    m_pSound = new CSoundFile(pData);       
	  			
	  m_ED_channel = m_pSound->GetNumberOfChannels();		
	  m_ED_bits    = m_pSound->GetBitsPerSample();
	  m_ED_sample	 = m_pSound->GetSamplesPerSecond();
    m_ED_length  = m_pSound->GetLength();
    int iSize = m_pSound->GetBufferSize();
    m_PG_bar.SetRange(0,m_pSound->GetBufferSize()/1000);
         
	  if (m_pSound->IsOK())
    {      
      m_bPlay = TRUE;
      m_BT_play.SetIcon(m_hPlay);
      m_BT_play.SetCheck(0);        
	  	m_SoundOut->Start(m_pSound->GetFormat());
    }
	  else
	  	m_ST_msg.SetWindowText("Unable to play this sound");    
	}
	else
		m_ST_msg.SetWindowText("Sound format not supported");

	UpdateData(FALSE);
}

void  CFormSound::SetData(_entry *pData)
{
  CSave	* pSave = GetDocument()->GetSave();	 
	if (!pSave) return;

	m_ST_msg.SetWindowText("");

	m_pEntry = pData;
			  
	//OnListen();		

}

////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////
void CFormSound::ReadSoundDataFromFile(CBuffer* buffer)
{
	if(m_pSound)
	{
		if (!m_pSound->Read(buffer))
		{			
      m_bPlay = FALSE;
      m_BT_play.SetCheck(0);    
		}
    else
    {
      MMTIME mmTime;
      mmTime.wType = TIME_BYTES;
      m_SoundOut->GetPosition(mmTime);      
      m_PG_bar.SetPos(mmTime.u.cb/1000);
    }
	}
}


static char BASED_CODE szFilter[] = "WAV Files (*.wav)|*.wav|All Files (*.*)|*.*||";

void CFormSound::OnWav() 
{
  if (m_pSound)
  {
    CXFileDialog Dlg(FALSE,"wav",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
    if (Dlg.DoModal()==IDOK)     
      m_pSound->ExportAsWav(Dlg.GetPathName());    
  }
}


void CFormSound::OnPlay() 
{
  int iCheck = m_BT_play.GetCheck();
  if (!m_bPlay)
  {
    m_BT_play.SetCheck(0);        
    OnListen();	
  }
  else
  {
    if (iCheck)
    {
      m_BT_play.SetIcon(m_hPause);
      m_SoundOut->Pause();	
    }
    else
    {
      m_BT_play.SetIcon(m_hPlay);
      m_SoundOut->Restart();
    }
  }  
}

void CFormSound::OnReward() 
{
	OnStop();
  OnPlay();
}

void CFormSound::OnStop() 
{
  m_bPlay = FALSE;
  m_BT_play.SetIcon(m_hPlay);
  m_BT_play.SetCheck(0);  
	m_SoundOut->Stop();
  m_PG_bar.SetPos(0);
}


void CFormSound::OnDestroy() 
{
  m_SoundOut->Stop();  
  m_SoundOut->PostQuit();

  HANDLE hEvent = CreateEvent(NULL,0,0,NULL);
  WaitForSingleObject(hEvent,1000);
  CloseHandle(hEvent);

	CFormView::OnDestroy();
		
}
