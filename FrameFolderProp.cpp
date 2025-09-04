// FrameFolderProp.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "FormList.h"
#include "FrameFolderProp.h"
#include "FormFolderProp.h"
#include "FormPropertyFolder.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFrameFolderProp

IMPLEMENT_DYNCREATE(CFrameFolderProp, CFrameWnd)

CFrameFolderProp::CFrameFolderProp()
{
  m_pDoc    = NULL;
  m_pParent = NULL;
  m_lMessageID = 0;
  m_pUserScreen = NULL;
}

CFrameFolderProp::CFrameFolderProp(CReaderDoc	* pDoc,CWnd* pParent,int lMessageID)
{
  m_pDoc    = pDoc;
  m_pParent = pParent;
  m_lMessageID = lMessageID;
  m_pUserScreen = NULL;
}


CFrameFolderProp::~CFrameFolderProp()
{
}


BEGIN_MESSAGE_MAP(CFrameFolderProp, CFrameWnd)
	//{{AFX_MSG_MAP(CFrameFolderProp)
  ON_WM_SYSCOMMAND()
	ON_WM_CREATE()
  ON_WM_SHOWWINDOW()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFrameFolderProp message handlers
int CFrameFolderProp::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

  m_pUserScreen = new CUserScreen("FrameFolderProp",m_hWnd);
  m_pUserScreen->Resize();

	return 0;
}

BOOL CFrameFolderProp::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
 /* const UINT WM_INITIALUPDATE = 0x0364;

  CCreateContext context;  
  context.m_pNewViewClass = RUNTIME_CLASS(CFormFolderProp);
  context.m_pCurrentDoc   = m_pDoc;
  context.m_pCurrentFrame = this;
  CFormFolderProp *pView  = (CFormFolderProp*)CreateView(&context);
  if (pView)
  {
    SetActiveView(pView);
    pView->SetPtr(m_pDoc);  
    SendMessageToDescendants(WM_INITIALUPDATE, 0, 0, TRUE, TRUE);
  }*/

  if (!m_wndSplitter.CreateStatic(this, 1, 2))
		return FALSE;

	if (!m_wndSplitter.CreateView(0, 0, RUNTIME_CLASS(CFormPropertyFolder), CSize(100, 100), pContext) ||
		!m_wndSplitter.CreateView(0, 1, RUNTIME_CLASS(CFormFolderProp), CSize(550, 100), pContext))
	{
		m_wndSplitter.DestroyWindow();
		return FALSE;
	}
  ((CFormPropertyFolder*)m_wndSplitter.GetPane(0,0))->SetPtr(m_pDoc);
  ((CFormFolderProp*)m_wndSplitter.GetPane(0,1))->SetPtr(m_pDoc,&m_pDoc->m_aPropFolder);

  LoadAccelTable(MAKEINTRESOURCE(IDR_PROP_FOLDER));
	
  SetIcon(::LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_FOLDER)),0);
	return CFrameWnd::OnCreateClient(lpcs, pContext);
}

static RECT positionFen = {0, 44, 650, 500};
void CFrameFolderProp::OpenWindow()
{	
  CString csTitle;  

  if (m_pDoc && m_pDoc->GetSave())
    csTitle = m_pDoc->GetSave()->m_csFilename+" - ";

  csTitle += "Properties Folder";  
  if (!m_hWnd)
	  Create(NULL,csTitle, WS_OVERLAPPEDWINDOW| WS_POPUP|WS_VISIBLE,positionFen,m_pParent);	
  else
    SetWindowText(csTitle);
}

void CFrameFolderProp::Show()
{		
	OpenWindow();	
	ShowWindow(SW_SHOW);
	BringWindowToTop();
}

void CFrameFolderProp::Hide()
{
	if (!m_hWnd)
		OpenWindow();	
	ShowWindow(SW_HIDE);
}

void CFrameFolderProp::OnSysCommand( UINT nID, LPARAM lParam )
{
	if (nID == SC_CLOSE)
	{
		m_pParent->SendMessage(m_lMessageID,0,0);
    ShowWindow(SW_HIDE);
    return;
	}
	CFrameWnd::OnSysCommand(nID,lParam);
}

void CFrameFolderProp::OnRefresh()
{
  if (m_hWnd)
  {
     ((CFormFolderProp*)m_wndSplitter.GetPane(0,1))->DisplayProperties();
     // CFormFolderProp *pView  = (CFormFolderProp*)GetActiveView();
     // if (pView)
     //   pView->DisplayProperties();
  }
}

void CFrameFolderProp::Refresh(_examplar_file *pFile)
{
  ((CFormFolderProp*)m_wndSplitter.GetPane(0,1))->SetPtr(m_pDoc,pFile);
  ((CFormFolderProp*)m_wndSplitter.GetPane(0,1))->DisplayProperties();
}


void CFrameFolderProp::RefreshFiles()
{
  m_pDoc->RescanPropFolder();  
  ((CFormPropertyFolder*)m_wndSplitter.GetPane(0,0))->SetPtr(m_pDoc);
}

void CFrameFolderProp::OnDestroy() 
{
  delete m_pUserScreen;
	CFrameWnd::OnDestroy();	
}
