// TreePropertiesFrame.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "common.h"
#include "TreePropertiesFrame.h"
#include "TreePropertiesView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTreePropertiesFrame

IMPLEMENT_DYNCREATE(CTreePropertiesFrame, CFrameWnd)

CTreePropertiesFrame::CTreePropertiesFrame()
{
  m_pParent    = NULL;
  m_pUserScreen= NULL;
  m_bModal     = FALSE;
  m_dwID       = 0;
  m_pUserScreen= NULL;
}

CTreePropertiesFrame::CTreePropertiesFrame(CWnd* pParent)
{
  m_pParent    = pParent;
  m_pUserScreen= NULL;
  m_bModal     = FALSE;
  m_dwID       = 0;
  m_pUserScreen= NULL;
}

CTreePropertiesFrame::~CTreePropertiesFrame()
{
}


BEGIN_MESSAGE_MAP(CTreePropertiesFrame, CFrameWnd)
	//{{AFX_MSG_MAP(CTreePropertiesFrame)
	ON_WM_DESTROY()
	ON_WM_CLOSE()
	ON_COMMAND(ID_SELECTIT, OnSelectit)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTreePropertiesFrame message handlers

BOOL CTreePropertiesFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
  CCreateContext Context;
  Context.m_pCurrentDoc   = NULL;
  Context.m_pNewViewClass = RUNTIME_CLASS(CTreePropertiesView);  
	CView *pView = (CView*)CreateView(&Context);
  pView->OnInitialUpdate();
  SetActiveView(pView);

  SetIcon(::LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDR_MAINFRAME)),0);
	//return CFrameWnd::OnCreateClient(lpcs, pContext);

  m_pUserScreen = new CUserScreen("TreePropFrame",m_hWnd);
  m_pUserScreen->Resize();  

  return 1;
}

static RECT positionFen = {0, 44, 800, 674};                  
void CTreePropertiesFrame::OpenWindow()
{	
  CString csTitle;  
  csTitle = "Properties";
     
  if (!m_hWnd)   
	  Create(NULL,csTitle, WS_OVERLAPPEDWINDOW| WS_POPUP|WS_VISIBLE,positionFen,m_pParent);	  
  else
    SetWindowText(csTitle);
}


void CTreePropertiesFrame::Show()
{
	OpenWindow();	
	ShowWindow(SW_SHOW);                         
	BringWindowToTop();      
}


void CTreePropertiesFrame::OnDestroy() 
{
  if (m_pUserScreen)
    delete m_pUserScreen;
  
  CFrameWnd::OnDestroy();   
}

/////////////////////////////////////////////////////////////////////////////
void CTreePropertiesFrame::SetSelectMenu()
{
  m_Menu.LoadMenu(MAKEINTRESOURCE(IDR_PROPERTY));
  SetMenu(&m_Menu);
}

/////////////////////////////////////////////////////////////////////////////
DWORD CTreePropertiesFrame::DoModal(CWnd *pParent)
{  
  m_bModal = TRUE;  
	DWORD dwFlags = MLF_SHOWONIDLE;
  if (GetStyle() & DS_NOIDLEMSG)
		dwFlags |= MLF_NOIDLEMSG;
  if (pParent) pParent->EnableWindow(FALSE);
  RunModalLoop(dwFlags);    
  if (pParent) pParent->EnableWindow(TRUE);  
  m_bModal = FALSE;
  PostMessage(WM_CLOSE,0,0); //CFrameWnd::OnClose();  
  return m_dwID;
}

/////////////////////////////////////////////////////////////////////////////
void CTreePropertiesFrame::OnClose() 
{	
  if (m_bModal)  
    EndModalLoop(0);  
  else 
	  CFrameWnd::OnClose();
}

/////////////////////////////////////////////////////////////////////////////
void CTreePropertiesFrame::Select(DWORD dwID)
{
  CTreePropertiesView * pView = (CTreePropertiesView*)GetActiveView();
  if (pView)
    pView->Select(dwID);
}

/////////////////////////////////////////////////////////////////////////////
void CTreePropertiesFrame::OnSelectit() 
{
	CTreePropertiesView * pView = (CTreePropertiesView*)GetActiveView(); 

  if (pView)
    m_dwID = pView->OnSelectit();  
  OnClose();
}

