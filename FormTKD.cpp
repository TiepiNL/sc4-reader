// FormTKD.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "FormTKD.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormTKD

IMPLEMENT_DYNCREATE(CFormTKD, CFormView)

static void GetDataToSoundOut(CBuffer* buffer, void* Owner)
{
	((CFormTKD*) Owner)->ReadSoundDataFromFile(buffer);
}


CFormTKD::CFormTKD()
	: CFormView(CFormTKD::IDD)
{
	//{{AFX_DATA_INIT(CFormTKD)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_iCX = m_iCY = 0;

  m_pSound   = NULL;  
  m_SoundOut = new CSoundOut;
	m_SoundOut->GetDataToSoundOut = GetDataToSoundOut;  // assign pointer to callback function
  m_SoundOut->m_pOwner = this; 

}

CFormTKD::~CFormTKD()
{
   if (m_pSound)			delete m_pSound;
}

void CFormTKD::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormTKD)
	DDX_Control(pDX, BT_stop, m_BT_stop);
	DDX_Control(pDX, BT_play, m_BT_play);
	DDX_Control(pDX, ED_decode, m_ED_decode);
	DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormTKD, CFormView)
	//{{AFX_MSG_MAP(CFormTKD)
	ON_WM_SIZE()
	ON_BN_CLICKED(PB_apply, OnApply)
	ON_BN_CLICKED(BT_play, OnPlay)
	ON_BN_CLICKED(BT_stop, OnStop)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFormTKD message handlers

void CFormTKD::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
  m_BT_play.SetIcon(IDI_play);
  m_BT_stop.SetIcon(IDI_stop);

	OnSize(0,m_iCX,m_iCY);
}

void CFormTKD::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;
	
	if (m_Grid.m_hWnd)
		m_Grid.SetWindowPos(NULL,10,50,cx-20,cy-60,SWP_NOZORDER);		
}

/////////////////////////////////////////////////////////////////////////////
void  CFormTKD::SetData(_entry *pData)
{
	m_pEntry = pData;

	char *pBuffer;
	ULONG  iSize;
	
	if (!pData) return;

	BOOL bEnable = (pData->compressed==1);
	
  pData->GetRawFile(&pBuffer,&iSize);
	
	m_Data.value.RemoveAll();
	m_Data.DecodeTKD(pBuffer,iSize);  
	Display(pBuffer,iSize);
}
  
/////////////////////////////////////////////////////////////////////////////
void CFormTKD::Display(char *pBuffer, int iSize) 
{
	CString csTmp;

	 m_Grid.DeleteAllItems();  
	m_Grid.SetColumnCount(2);
	m_Grid.SetRowCount(m_Data.value.GetSize()+3);

	m_Grid.SetItemText(0,0,"Header");
	m_Grid.SetItemBkColour(0,0,RGB(31,102,182));
	m_Grid.SetItemText(0,1,m_Data.header);

	m_Grid.SetItemText(2,1,"Values");
	m_Grid.SetItemBkColour(2,0,RGB(31,102,182));
	m_Grid.SetItemBkColour(2,1,RGB(31,102,182));
	for (int iX = 0; iX < m_Data.value.GetSize(); iX++)
	{
	  m_Grid.SetItemText(iX+3,1,m_Data.value.GetAt(iX));
	  csTmp.Format("Field %d",iX);
	  m_Grid.SetItemText(iX+3,0,csTmp);
	}
	m_Grid.SetItemText(2+3,0,"XA instance");
	m_Grid.SetItemText(3+3,0,"TLO instance");
	m_Grid.SetItemText(14+3,0,"HLS instance");
	

	CString csText;
	LPSTR szBuffer = csText.GetBufferSetLength(iSize);			
	for	(iX = 0; iX < iSize; iX++)								
		szBuffer[iX] = (pBuffer[iX]==0)?'.':pBuffer[iX];					
	csText.ReleaseBuffer(iSize);			
			
	m_ED_decode.SetWindowText(csText);

}

/////////////////////////////////////////////////////////////////////////////
void CFormTKD::OnApply() 
{
  CSave	* pSave = GetDocument()->GetSave();	 
	if (!pSave) return;	

	_entry* pData = m_pEntry;
	if (!pData) return;

	char *pInput;
	int  iSize;

	GetData();

	if (m_Data.EncodeTKD(&pInput,&iSize))
	{
    pData->UpdateInput((unsigned char*)pInput,iSize);		
		delete []pInput;
	}
	SetData(pData);
}

/////////////////////////////////////////////////////////////////////////////
void CFormTKD::GetData()
{   
   int  iRow    = m_Grid.GetRowCount();      

   m_Data.value.RemoveAll();
   for (int iY = 0; iY < iRow-3 ; iY++)   
	    m_Data.value.Add(m_Grid.GetItemText(iY+3,1));   
}


/////////////////////////////////////////////////////////////////////////////


void CFormTKD::OnPlay() 
{
	DWORD dwInstance;
	CString csText;
  csText = m_Grid.GetItemText(2+3,1); 
  if (csText.Find("0x")==-1 || csText.Find("0X")==-1) csText = "0x"+csText;
  dwInstance = TextToDWORD(csText);

  CReaderDoc *pDoc = GetDocument();

         
  _entry *pSound = pDoc->SearchFastInstance(dwInstance,0x2026960B,0);
  if (pSound)
  {
    m_SoundOut->Stop();
		if (m_pSound) 
    {    
      delete m_pSound;
    }
    char * input;
    ULONG   size;

    pSound->GetFile(&input,&size);
    m_pSound = new CSoundFile(pSound);       
    if (m_pSound->IsOK())
    {      
  	 	m_SoundOut->Start(m_pSound->GetFormat());
    }
  	 else AfxMessageBox("Unable to play this sound");  
  }  

}

void CFormTKD::OnStop() 
{
	m_SoundOut->Stop();
}

void CFormTKD::ReadSoundDataFromFile(CBuffer* buffer)
{
	if(m_pSound)
	{
		if (m_pSound->Read(buffer))
		{
      MMTIME mmTime;
      mmTime.wType = TIME_BYTES;
      m_SoundOut->GetPosition(mmTime);          
    }
	}
}
