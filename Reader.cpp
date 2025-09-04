// Reader.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "Reader.h"
#include "basesdi.h"


#include "sim015.h"
#include "ReaderDoc.h"
#include "ModDialog.h"
#include "DlgFilters.h"
#include "DlgFileInfo.h"
#include "DlgDatInfo.h"
#include "DlgDirectory.h"
#include "DlgFindEx.h"
#include "DlgIdxAnalyser.h"
#include "DlgFiltersEx.h"
#include "DlgPropFind.h"
#include "DlgPropFindValue.h"
#include "DlgPropFindPCohort.h"
#include "DlgLotTexPreview.h"
#include "FrameExemplar.h"
#include "FrameFolderProp.h"
#include "ReaderView.h"
#include "formempty.h"

#include "DlgFilters.h"
#include "DlgFileInfo.h"
#include "DlgDatInfo.h"
#include "DlgDirectory.h"
#include "MainFrm.h"




#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



/////////////////////////////////////////////////////////////////////////////
// CReaderApp

BEGIN_MESSAGE_MAP(CReaderApp, CWinApp)
	//{{AFX_MSG_MAP(CReaderApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
	ON_COMMAND(ID_FILE_OPEN_DOC_PLUG, OnFileOpenDocPlug)
	ON_COMMAND(ID_FILE_OPEN_SC_PLUG, OnFileOpenScPlug)
	ON_COMMAND(ID_FILE_OPEN, OnFileOpen)                                                           
	//}}AFX_MSG_MAP
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
	// Standard print setup command
	ON_COMMAND(ID_FILE_PRINT_SETUP, CWinApp::OnFilePrintSetup)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CReaderApp construction

CReaderApp::CReaderApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CReaderApp object

CReaderApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CReaderApp initialization

BOOL CReaderApp::InitInstance()
{
	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

  m_hBlackBox = LoadLibrary( "BlackBox.dll" );
  

	// Change the registry key under which our settings are stored.
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization.
	SetRegistryKey(_T("Local AppWizard-Generated Applications"));

	LoadStdProfileSettings();  // Load standard INI file options (including MRU)

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

  
	CBaseSDI* pDocTemplate;
	pDocTemplate = new CBaseSDI(
		IDR_MAINFRAME,
		RUNTIME_CLASS(CReaderDoc),
		RUNTIME_CLASS(CMainFrame),       // main SDI frame window
		RUNTIME_CLASS(CReaderView));
	AddDocTemplate(pDocTemplate);
      
	// Parse command line for standard shell commands, DDE, file open
	CCommandLineInfo cmdInfo;
  ParseCommandLine(cmdInfo);
 
  AfxInitRichEdit(); 
	AfxOleInit();

	// Dispatch commands specified on the command line
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;

	// The one and only window has been initialized, so show and update it.
	m_pMainWnd->ShowWindow(SW_SHOW);
	m_pMainWnd->UpdateWindow();

	return TRUE;
}


void CReaderApp:: SendMessageToProcess(LPPROCESS_INFORMATION lpProcessInformation, 
                                      UINT Msg, WPARAM wParam, LPARAM lParam)
{
	FINDWINDOWHANDLESTRUCT fwhs;
	fwhs.ProcessInfo = lpProcessInformation;
	fwhs.hWndFound  = NULL;

	EnumWindows ( EnumWindowCallBack, (LPARAM)&fwhs ) ;

  wParam = (WPARAM)fwhs.hWndFound;
	SendMessage ( fwhs.hWndFound, Msg, wParam, lParam );  
}

BOOL CALLBACK CReaderApp::EnumWindowCallBack(HWND hwnd, LPARAM lParam) 
{ 
	FINDWINDOWHANDLESTRUCT * pfwhs = (FINDWINDOWHANDLESTRUCT * )lParam; 
	DWORD ProcessId; 
	CString Title; 
	GetWindowThreadProcessId ( hwnd, &ProcessId ); 

	// note: In order to make sure we have the MainFrame, verify that the title 
	// has Zero-Length. Under Windows 98, sometimes the Client Window ( which doesn't 
	// have a title ) is enumerated before the MainFrame 

	CWnd::FromHandle( hwnd )->GetWindowText(Title);
	if ( ProcessId  == pfwhs->ProcessInfo->dwProcessId && Title.GetLength() != 0) 
	{ 
		pfwhs->hWndFound = hwnd; 
		return false; 
	} 
	else 
	{ 
		// Keep enumerating 
		return true; 
	} 
}


/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
		// No message handlers
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// App command to run the dialog
void CReaderApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// CReaderApp message handlers


int CReaderApp::ExitInstance() 
{
  if ( m_hBlackBox ) {
      FreeLibrary( m_hBlackBox );
  }

 	for (int iX=0;iX<m_FontArray.GetSize();iX++)
		delete m_FontArray.GetAt(iX).pAutoFont;


	
	return CWinApp::ExitInstance();
}

BOOL CReaderApp::ProcessMessageFilter(int code, LPMSG lpMsg) 
{
	
	return CWinApp::ProcessMessageFilter(code, lpMsg);
}

/////////////////////////////////////////////////////////////////////////////
static char BASED_CODE szFilter[] = "DAT Files (*.dat;*.SC4lot;*.SC4Model;*.SC4Desc;*.sc4)|*.dat;*.SC4lot;*.SC4Model;*.SC4Desc;*.sc4|All Files (*.*)|*.*||";

void CReaderApp::OnFileOpenDocPlug() 
{
  char  szData[255];
  CString csPath;
  if (SHGetSpecialFolderPath(0,(LPSTR)szData,CSIDL_PERSONAL,FALSE))
  {
     if (szData[0])            
       csPath = CString(szData)+CString("\\Simcity 4\\plugins\\");     
  } 
      
	CXFileDialog Dlg(TRUE,"dat",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
  Dlg.m_ofn.lpstrInitialDir = csPath;
	if (Dlg.DoModal()==IDOK) 
  { 
    OpenDocumentFile(Dlg.GetPathName());
  }	
}


void CReaderApp::OnFileOpen() 
{	
  CString csPath;       
  CXFileDialog Dlg(TRUE,"dat",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
  Dlg.m_ofn.lpstrInitialDir = csPath;
	if (Dlg.DoModal()==IDOK) 
  { 
    OpenDocumentFile(Dlg.GetPathName());
  }	

}

/////////////////////////////////////////////////////////////////////////////
void CReaderApp::OnFileOpenScPlug() 
{
   CString csPath;
   DWORD reserved=0,type(REG_SZ);
   LONG  lRet;
   char  szData[255];
   DWORD dwBufLen=254;  
   HKEY  keyHandle;
   if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, "Software\\Maxis\\SimCity 4", reserved,
       KEY_QUERY_VALUE | KEY_ENUMERATE_SUB_KEYS, &keyHandle) == ERROR_SUCCESS)
   { 
       lRet = RegQueryValueEx(keyHandle,_T("Install Dir"),NULL,NULL,(LPBYTE)szData,&dwBufLen);
       if (lRet ==ERROR_SUCCESS)                
         if (szData[0])         
            csPath = CString(szData)+CString("plugins\\");
   }

	CXFileDialog Dlg(TRUE,"dat",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
  Dlg.m_ofn.lpstrInitialDir = csPath;
	if (Dlg.DoModal()==IDOK) 
  { 
    OpenDocumentFile(Dlg.GetPathName());
  }	
}

