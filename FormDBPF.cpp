// FormDBPF.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "FormDBPF.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormDBPF

IMPLEMENT_DYNCREATE(CFormDBPF, CFormView)

CFormDBPF::CFormDBPF()
	: CFormView(CFormDBPF::IDD)
{
	//{{AFX_DATA_INIT(CFormDBPF)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CFormDBPF::~CFormDBPF()
{
}

void CFormDBPF::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormDBPF)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormDBPF, CFormView)
	//{{AFX_MSG_MAP(CFormDBPF)
	ON_BN_CLICKED(BT_open, OnOpen)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormDBPF message handlers
/////////////////////////////////////////////////////////////////////////////
void  CFormDBPF::SetData(_entry *pData,CReaderDoc *pDoc)
{
  m_pEntry = pData;
  m_pDoc   = pDoc;
}


void CFormDBPF::OnOpen() 
{  
  CString csPath,csTmp;
  GetModuleFileName(NULL,csPath.GetBuffer(MAX_PATH),MAX_PATH);  
	
  BOOL bAutoload =  GetPrivateProfileInt("READER","AUTOLOAD",0,m_pDoc->m_csPath+"READER.INI");	 
	WritePrivateProfileString("READER","AUTOLOAD","0",m_pDoc->m_csPath+"READER.INI");

  PROCESS_INFORMATION processInfo;
  STARTUPINFO startupInfo;
  ::ZeroMemory(&startupInfo, sizeof(startupInfo));
  startupInfo.cb = sizeof(startupInfo);
  CreateProcess(csPath,NULL,NULL,NULL,FALSE,CREATE_DEFAULT_ERROR_MODE,NULL,NULL,&startupInfo,&processInfo);

  WaitForInputIdle(processInfo.hProcess, INFINITE );
  HANDLE hEvent = CreateEvent(NULL,0,0,NULL);
  WaitForSingleObject(hEvent,1000);
  CloseHandle(hEvent);

  csTmp.Format("%d",bAutoload);
  WritePrivateProfileString("READER","AUTOLOAD",csTmp,m_pDoc->m_csPath+"READER.INI");

  CReaderApp *pApp = (CReaderApp*)AfxGetApp();
  if (pApp)
  {
    ULONG lSize;
    char * input;
    m_pEntry->GetFile(&input,&lSize);
  
    COPYDATASTRUCT cpd;
    cpd.dwData = 0;
		cpd.cbData = lSize;
    cpd.lpData = (void*)input;

    pApp->SendMessageToProcess(&processInfo,WM_COPYDATA ,(WPARAM)0,(LPARAM)&cpd);
  }
}
