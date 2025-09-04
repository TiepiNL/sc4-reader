// FrameExemplar.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "common.h"
#include "readerview.h"
#include "ModDialog.h"
#include "DlgFiltersEx.h"
#include "formempty.h"
#include "FormList.h"
#include "FormExemplar.h"
#include "FormExemplarTree.h"
#include "FormProperty.h"
#include "DlgPropFind.h"
#include "DlgPropFindValue.h"
#include "DlgPropFindPCohort.h"
#include "FrameLot.h"
#include "DlgLotTexPreview.h"
#include "FrameExemplar.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
  ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};


/////////////////////////////////////////////////////////////////////////////
// CFrameExemplar

IMPLEMENT_DYNCREATE(CFrameExemplar, CFrameWnd)

CFrameExemplar::CFrameExemplar()
{
  m_pDoc       = NULL;
  m_pParent    = NULL;
  m_lMessageID = 0;
  m_bFilters	 = FALSE;
  m_pFilter		 = NULL;
  m_bFind      = FALSE;
  m_bFindValue = FALSE;
  m_bFindCohort= FALSE;
  m_pFind      = NULL;
  m_pFindValue = NULL;
  m_iTypeScreen= 0;
  m_bRecord    = FALSE;
  m_bTree      = FALSE;
  m_bSearch    = FALSE;  
  m_pUserScreen= NULL;  
  m_pLotTexPreview = NULL;
}

CFrameExemplar::CFrameExemplar(CReaderDoc	* pDoc,CWnd* pParent,int lMessageID, int iTypeScreen, BOOL bStayAlive)
{
  m_pDoc      = pDoc;
  m_pParent   = pParent;
  m_lMessageID= lMessageID;
  m_bFilters	= FALSE;
  m_pFilter		= NULL;
  m_bFind     = FALSE;
  m_bFindValue= FALSE;
  m_bFindCohort= FALSE;
  m_pFind     = NULL;
  m_pFindValue = NULL;
  m_iTypeScreen = iTypeScreen;
  m_bRecord     = FALSE;
  m_bTree       = FALSE;
  m_bSearch     = FALSE;
  m_bStayAlive  = bStayAlive;  
  m_pUserScreen= NULL;
  m_pLotTexPreview = NULL;
}


CFrameExemplar::~CFrameExemplar()
{
  if (m_pFilter)		 delete m_pFilter;
  if (m_pFind)       delete m_pFind;
  if (m_pFindValue)  delete m_pFindValue;
  if (m_pFindCohort) delete m_pFindCohort;
}


BEGIN_MESSAGE_MAP(CFrameExemplar, CFrameWnd)
	//{{AFX_MSG_MAP(CFrameExemplar)
	ON_WM_SYSCOMMAND()
	ON_WM_CREATE()
	ON_UPDATE_COMMAND_UI(ID_EX_FILTER, OnUpdateExFilter)
  ON_UPDATE_COMMAND_UI(ID_EX_PROP, OnUpdateExFind)
  ON_UPDATE_COMMAND_UI(ID_EX_PROP_VALUE, OnUpdateExFindValue)
  ON_UPDATE_COMMAND_UI(ID_EX_PROP_COHORT, OnUpdateExFindCohort)
	ON_UPDATE_COMMAND_UI(ID_EX_SEARCH, OnUpdateExSearch)
	ON_COMMAND(ID_EX_FILTER, OnExFilter)
  ON_COMMAND(ID_EX_PROP, OnExFind)
  ON_COMMAND(ID_EX_PROP_VALUE, OnExFindValue)
  ON_COMMAND(ID_EX_PROP_COHORT, OnExFindCohort)
  ON_COMMAND(ID_EX_LOT, OnExLot)
	ON_COMMAND(ID_EX_SEARCH, OnExSearch)
	ON_UPDATE_COMMAND_UI(ID_EX_RECORD, OnUpdateExRecord)
	ON_COMMAND(ID_EX_RECORD, OnExRecord)
	ON_WM_SHOWWINDOW()
	ON_COMMAND(ID_EX_TREE, OnExTree)
	ON_UPDATE_COMMAND_UI(ID_EX_TREE, OnUpdateExTree)
	ON_UPDATE_COMMAND_UI(ID_EX_PROP, OnUpdateExProp)	
  ON_UPDATE_COMMAND_UI(ID_EX_LOT, OnUpdateExLot)
	ON_WM_DESTROY()
	ON_UPDATE_COMMAND_UI(ID_MEX_CLIPBOARD_ALL, OnUpdateMenu)
	ON_COMMAND(ID_MEX_CLIPBOARD_ALL, OnMexClipboardAll)
	ON_COMMAND(ID_MEX_FILE_SYNC, OnMexFileSync)
	ON_COMMAND(ID_MEX_HEXEDITOR, OnMexHexeditor)
	ON_COMMAND(ID_MEX_LRK_SYNC, OnMexLrkSync)
	ON_COMMAND(ID_MEX_PARENTCOHORT, OnMexParentcohort)
	ON_COMMAND(ID_MEX_PARENTCOHORT_SYNC, OnMexParentcohortSync)
	ON_COMMAND(ID_MEX_RECORD, OnMexRecord)
	ON_COMMAND(ID_MEX_SEARCH, OnMexSearch)
	ON_COMMAND(ID_MEX_SEARCH_NEXT, OnMexSearchNext)
	ON_COMMAND(ID_PROP_CLIPBOARD, OnPropClipboard)
	ON_COMMAND(ID_PROP_COHORT, OnPropCohort)
	ON_COMMAND(ID_PROP_COPY_FOLDER, OnPropCopyFolder)
	ON_COMMAND(ID_PROP_EDITOR, OnPropEditor)
	ON_COMMAND(ID_PROP_FILE_SYNC, OnPropFileSync)
	ON_COMMAND(ID_PROP_PASTE, OnPropPaste)
	ON_COMMAND(ID_PROP_PROP_ADD, OnPropPropAdd)
	ON_COMMAND(ID_PROP_PROP_DEL, OnPropPropDel)
	ON_COMMAND(ID_PROP_REINDEX_LOT, OnPropReindexLot)
	ON_UPDATE_COMMAND_UI(ID_ANALYSER_IDX, OnUpdateAnalyserIdx)
	ON_COMMAND(ID_ANALYSER_IDX, OnAnalyserIdx)
	ON_COMMAND(ID_REFRESH, OnExSearch)
	ON_UPDATE_COMMAND_UI(ID_MEX_FILE_SYNC, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_MEX_HEXEDITOR, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_MEX_LRK_SYNC, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_MEX_PARENTCOHORT, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_MEX_PARENTCOHORT_SYNC, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_MEX_RECORD, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_MEX_SEARCH, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_MEX_SEARCH_NEXT, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_PROP_CLIPBOARD, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_PROP_COHORT, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_PROP_COPY_FOLDER, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_PROP_EDITOR, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_PROP_FILE_SYNC, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_PROP_PASTE, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_PROP_PROP_ADD, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_PROP_PROP_DEL, OnUpdateMenu)
	ON_UPDATE_COMMAND_UI(ID_PROP_REINDEX_LOT, OnUpdateMenu)
	//}}AFX_MSG_MAP
  ON_MESSAGE(WM_USER_FILTER_EX,   OnFilterWnd)
  ON_MESSAGE(WM_USER_SELENTRY,    OnSelEntry)
  ON_MESSAGE(WM_USER_SHOWPROP,    OnShowProp)
  ON_MESSAGE(WM_USER_FILE_INFO,   OnShowFileInfo)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFrameExemplar message handlers
int CFrameExemplar::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

  if (m_iTypeScreen == 0)
    m_pUserScreen = new CUserScreen("FrameExemplar",m_hWnd);
  else
    m_pUserScreen = new CUserScreen("FrameCohort",m_hWnd);

  m_pUserScreen->Resize();

 if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
		| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndToolBar.LoadToolBar(IDR_EXEMPLAR))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}				   

	 m_wndToolBar.ModifyStyle(0,TBSTYLE_FLAT);//Fix 	 
	 m_wndToolBar.LoadTrueColorToolBar(
        TOOLBAR_DRAW_BUTTON_WIDTH,
        IDB_EXEMPLAR,
        IDB_EXEMPLAR,
        IDB_EXEMPLAR);


	if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		  sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}

  UINT nID,nStyle;
  int  csWidth;
  m_wndStatusBar.GetPaneInfo(0,nID,nStyle,csWidth);
  m_wndStatusBar.SetPaneInfo(0,nID,nStyle,csWidth-100);
  m_wndStatusBar.GetPaneInfo(1,nID,nStyle,csWidth);
  m_wndStatusBar.SetPaneInfo(1,nID,nStyle,csWidth+100);
	   
  m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_EX_SEARCH),_T("Search"));    
  m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_EX_FILTER),_T("Filter"));    		
  m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_EX_RECORD),_T("Rec."));    		
  m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_EX_TREE),_T("Tree"));    		
  m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_EX_PROP),_T("Prop."));    		
  m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_EX_PROP_VALUE),_T("Prop."));    		
  m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_EX_PROP_COHORT),_T("Prop."));    		
  m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_EX_LOT),_T("Lot"));    		
  m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_ANALYSER_IDX),_T("Index")); 
  m_wndToolBar.SetSizes(CSize(40,38),CSize(16,15)); 		  

  SetTitle();  

	return 0;
}


BOOL CFrameExemplar::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
	if (!m_wndSplitter.CreateStatic(this, 1, 2))
		return FALSE;

	if (!m_wndSplitter.CreateView(0, 0, RUNTIME_CLASS(CFormExemplar), CSize(350, 100), pContext) ||
		!m_wndSplitter.CreateView(0, 1, RUNTIME_CLASS(CFormProperty), CSize(450, 100), pContext))
	{
		m_wndSplitter.DestroyWindow();
		return FALSE;
	}

  m_pFilter	    = new CDlgFiltersEx(this);    
  m_pFind       = new CDlgPropFind(m_pDoc,this,m_iTypeScreen);  
  m_pFindValue  = new CDlgPropFindValue(m_pDoc,this,m_iTypeScreen);  
  m_pFindCohort = new CDlgPropFindPCohort(m_pDoc,this,m_iTypeScreen);  
  ((CFormExemplar*)m_wndSplitter.GetPane(0,0))->SetPtr(m_pDoc,m_lMessageID,m_iTypeScreen,m_pFilter);
  ((CFormProperty*)m_wndSplitter.GetPane(0,1))->SetPtr(m_pDoc,m_lMessageID);
	
  LoadAccelTable(MAKEINTRESOURCE(IDR_MAINFRAME));

  m_menu.LoadMenu(MAKEINTRESOURCE(IDR_EXEMPLAR));
  SetMenu(&m_menu);
  DrawMenuBar();

  SetIcon(::LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_EX)),0);
	return CFrameWnd::OnCreateClient(lpcs, pContext);
}

void CFrameExemplar::OnDestroy() 
{
  if (m_pUserScreen)
    delete m_pUserScreen;
  m_pParent->SendMessage(m_lMessageID,2,(LPARAM)this);
	CFrameWnd::OnDestroy();		
}


static RECT positionFen = {0, 44, 800, 574};
void CFrameExemplar::OpenWindow()
{	
  CString csTitle;
  if (m_pDoc && m_pDoc->GetSave())
    csTitle = m_pDoc->GetSave()->m_csFilename+" - ";
  if (m_iTypeScreen == 0)
    csTitle += "Exemplar Analyser";
  else
    csTitle += "Cohort Analyser";
  if (!m_hWnd) 
	  Create(NULL,csTitle, WS_OVERLAPPEDWINDOW| WS_POPUP|WS_VISIBLE,positionFen,m_pParent);	
  else
    SetWindowText(csTitle);
}

void CFrameExemplar::Show()
{
	OpenWindow();	
	ShowWindow(SW_SHOW);
	BringWindowToTop();
}

void CFrameExemplar::Hide()
{
	if (!m_hWnd)
		OpenWindow();	
	ShowWindow(SW_HIDE);
}

void CFrameExemplar::OnSysCommand( UINT nID, LPARAM lParam )
{
	if (nID == SC_CLOSE && m_bStayAlive)
	{
		m_pParent->SendMessage(m_lMessageID,0,0);
    ShowWindow(SW_HIDE);
    return;
	}
	CFrameWnd::OnSysCommand(nID,lParam);
}

LRESULT CFrameExemplar::OnSelEntry(WPARAM wParam, LPARAM lParam)
{
  return m_pParent->SendMessage(WM_USER_SELENTRY,wParam,lParam);
}

LRESULT CFrameExemplar::OnShowProp(WPARAM wParam, LPARAM lParam)
{
  return ((CFormProperty*)m_wndSplitter.GetPane(0,1))->SendMessage(WM_USER_SHOWPROP,wParam,lParam);
}

LRESULT CFrameExemplar::OnShowFileInfo(WPARAM wParam, LPARAM lParam)
{
  if (!wParam) return 0;
  _entry *pEntry;
  CString csTmp;
  
  pEntry = (_entry*)wParam;
  if (pEntry)
  {
    csTmp.Format("TGI : 0x%08x / 0x%08x / 0x%08x ; Num : %d", *(DWORD*)(pEntry->buffer), *(DWORD*)(pEntry->buffer+4), *(DWORD*)(pEntry->buffer+8),pEntry->order);
    m_wndStatusBar.SetPaneText(1,csTmp);
  }  
  if (m_pLotTexPreview && m_pLotTexPreview->m_hWnd)      
  {   
    _examplar * pEx=NULL;
    if (m_bTree)
    {
      CFormExemplarTree *pWnd = ((CFormExemplarTree*)m_wndSplitter.GetPane(0,0));
      if (pWnd) pEx = pWnd->GetSelected();
    }
    else
    {
      CFormExemplar *pWnd = ((CFormExemplar*)m_wndSplitter.GetPane(0,0));
      if (pWnd) pEx = pWnd->GetSelected();
    }
    if (pEx && pEx->dwType == 0x21)
      m_pLotTexPreview->SetData(pEx);     
  }

  return 1;
}

            
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

void CFrameExemplar::SetTitle()
{    
    switch (m_iTypeScreen)
    {
        case 0: SetIcon(::LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_EX)),0);
                break;
        case 1: SetIcon(::LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_CH)),0);
                break;
    }
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFrameExemplar::Reset()
{	
  if (m_hWnd && m_pDoc)
  {
    CString csTitle;
    if (m_pDoc && m_pDoc->GetSave())
      csTitle = m_pDoc->GetSave()->m_csFilename+" - ";
    if (m_iTypeScreen == 0)
      csTitle += "Exemplar Analyser";
    else
      csTitle += "Cohort Analyser";
    SetWindowText(csTitle);
  }
  

  if (m_wndSplitter.GetColumnCount()!=0)
  {    
    (m_wndSplitter.GetPane(0,0))->SendMessage(WM_USER_RESET,0,0);
    ((CFormProperty*)m_wndSplitter.GetPane(0,1))->Reset();
  }
}


void CFrameExemplar::OnUpdateExFilter(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(!m_bSearch);
  pCmdUI->SetCheck(m_bFilters);	
}

void CFrameExemplar::OnUpdateExFind(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(!m_bSearch);
  pCmdUI->SetCheck(m_bFind);	
}

void CFrameExemplar::OnUpdateExFindValue(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(!m_bSearch);
  pCmdUI->SetCheck(m_bFindValue);	
}

void CFrameExemplar::OnUpdateExFindCohort(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(!m_bSearch);
  pCmdUI->SetCheck(m_bFindCohort);	
}


void CFrameExemplar::OnUpdateExLot(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(!m_bSearch && m_iTypeScreen==0);    
}

void CFrameExemplar::OnUpdateExSearch(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(!m_bSearch);	
}

void CFrameExemplar::OnUpdateExRecord(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(TRUE);		
  pCmdUI->SetCheck(m_bRecord);
}

void CFrameExemplar::OnUpdateExTree(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(!m_bSearch);
}

void CFrameExemplar::OnExFilter() 
{
  m_bFilters = !m_bFilters;
	if (m_bFilters)
		m_pFilter->Show();
	else
		m_pFilter->Hide();
}

void CFrameExemplar::OnExFind() 
{
  m_bFind = !m_bFind;
	if (m_bFind)
		m_pFind->Show();
	else
		m_pFind->Hide();
}

void CFrameExemplar::OnExFindValue() 
{
  m_bFindValue = !m_bFindValue;
	if (m_bFindValue)
		m_pFindValue->Show();
	else
		m_pFindValue->Hide();
}

void CFrameExemplar::OnExFindCohort() 
{
  m_bFindCohort = !m_bFindCohort;
	if (m_bFindCohort)
		m_pFindCohort->Show();
	else
		m_pFindCohort->Hide();
}


void CFrameExemplar::OnExLot() 
{  
  CFrameLot     * pFrameLot;
  _examplar * pEx=NULL;

  if (m_bTree)
  {
    CFormExemplarTree *pWnd = ((CFormExemplarTree*)m_wndSplitter.GetPane(0,0));
    if (pWnd) pEx = pWnd->GetSelected();
  }
  else
  {
    CFormExemplar *pWnd = ((CFormExemplar*)m_wndSplitter.GetPane(0,0));
    if (pWnd) pEx = pWnd->GetSelected();
  }
  if (pEx)
  {
    if (pEx->dwType != 0x10 && pEx->dwType != 0x21)
    {
      AfxMessageBox("Only 0x10 and 0x21 type can be viewed as a lot");
      return;
    }
    if (pEx->dwType == 0x10)
    {
      pFrameLot   = new CFrameLot(m_pDoc,this,WM_USER_LOTFRAME,pEx);        
      pFrameLot->Show();	        
    }
    if (pEx->dwType == 0x21)
    {
      if (!m_pLotTexPreview)
        m_pLotTexPreview = new CDlgLotTexPreview(m_pDoc,pEx,this);
      m_pLotTexPreview->Show();
      m_pLotTexPreview->SetData(pEx);      
    }

  }
}


LRESULT CFrameExemplar::OnFilterWnd(WPARAM wParam, LPARAM lParam)
{
	switch (wParam)
	{
		case 0:
			m_bFilters = FALSE;
			break;
		case 1:		
      if (m_bSearch) return 0;
			Refresh();
			break;
    case 2:
      if (m_bSearch) return 0;
      _sync_prop *pSyncProp = (_sync_prop*)lParam;      
      (m_wndSplitter.GetPane(0,0))->SendMessage(WM_USER_SELENTRY,(WPARAM)pSyncProp->pEx,0);
      (m_wndSplitter.GetPane(0,1))->SendMessage(WM_USER_SELENTRY,(WPARAM)pSyncProp->dwProp,0);
			break;
	}

	return 1;
}


void CFrameExemplar::Refresh()
{
  if (m_hWnd)
  {
    (m_wndSplitter.GetPane(0,0))->SendMessage(WM_USER_DISPLAY,0,0);		  
    (m_wndSplitter.GetPane(0,1))->SendMessage(WM_USER_DISPLAY,0,0);
  }
}

void CFrameExemplar::Search()
{
  m_bSearch  = TRUE;
  (m_wndSplitter.GetPane(0,0))->SendMessage(WM_USER_ANALYSE,0,0);		    
  m_pParent->SendMessage(m_lMessageID,1,0);
  m_bSearch  = FALSE;
}

void CFrameExemplar::Select(_examplar *pEx)
{  
  (m_wndSplitter.GetPane(0,0))->SendMessage(WM_USER_SELENTRY,(WPARAM)pEx,(LPARAM)0);
}


void CFrameExemplar::OnExSearch() 
{
 Search();
}


void CFrameExemplar::OnExRecord() 
{
	m_bRecord = !m_bRecord;	
	((CFormProperty*)m_wndSplitter.GetPane(0,1))->m_bRecord = m_bRecord;	
}

void CFrameExemplar::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CFrameWnd::OnShowWindow(bShow, nStatus);
	
  if (!m_pDoc->m_pLocalDat)
    m_wndStatusBar.SetPaneText(1,"SimCityLocale.dat file not loaded. Use the option menu to configure the Reader");
}

void CFrameExemplar::OnExTree() 
{
  if (m_bSearch) return;
        
  _examplar * pEx=NULL;
  if (m_bTree)
  {
    CFormExemplarTree *pWnd = ((CFormExemplarTree*)m_wndSplitter.GetPane(0,0));
    if (pWnd) pEx = pWnd->GetSelected();
  }
  else
  {
    CFormExemplar *pWnd = ((CFormExemplar*)m_wndSplitter.GetPane(0,0));
    if (pWnd) pEx = pWnd->GetSelected();
  }

  CCreateContext context;  
  CRuntimeClass* pNewViewClass = (!m_bTree)?RUNTIME_CLASS(CFormExemplarTree):RUNTIME_CLASS(CFormExemplar);
  context.m_pNewViewClass = pNewViewClass;
  context.m_pCurrentDoc = m_pDoc;
  m_wndSplitter.DeleteView(0,0);
  m_wndSplitter.CreateView(0, 0, (!m_bTree)?RUNTIME_CLASS(CFormExemplarTree):RUNTIME_CLASS(CFormExemplar), CSize(350, 100),&context);
  CView* pNewView = (CView*)m_wndSplitter.GetPane(0,0);
  if (pNewView != NULL)
  {
      // the new view is there, but invisible and not active...
      pNewView->ShowWindow(SW_SHOW);
      pNewView->OnInitialUpdate();
      SetActiveView(pNewView);
      m_wndSplitter.RecalcLayout();

      if (!m_bTree)    
        ((CFormExemplarTree*)m_wndSplitter.GetPane(0,0))->SetPtr(m_pDoc,m_lMessageID,m_iTypeScreen,m_pFilter);
      else
        ((CFormExemplar*)m_wndSplitter.GetPane(0,0))->SetPtr(m_pDoc,m_lMessageID,m_iTypeScreen,m_pFilter);
      (m_wndSplitter.GetPane(0,0))->SendMessage(WM_USER_DISPLAY,0,0);
      m_bTree = !m_bTree;
      m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_EX_TREE),(!m_bTree)?_T("Tree"):_T("List"));    		      

      if (pEx)
        (m_wndSplitter.GetPane(0,0))->SendMessage(WM_USER_SELENTRY,(WPARAM)pEx,(LPARAM)0);
  }  
}


void CFrameExemplar::OnUpdateExProp(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(TRUE);	
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////


void CFrameExemplar::OnUpdateMenu(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(TRUE);	
}

void CFrameExemplar::OnMexClipboardAll() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,0))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_CLIPBOARD_ALL,0),0);  
}

void CFrameExemplar::OnMexFileSync() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,0))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_FILE_SYNC,0),0);  
	
}

void CFrameExemplar::OnMexHexeditor() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,0))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_HEXEDITOR,0),0);  
	
}

void CFrameExemplar::OnMexLrkSync() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,0))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_LRK_SYNC,0),0);  	
}

void CFrameExemplar::OnMexParentcohort() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,0))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_PARENTCOHORT,0),0);  	
}

void CFrameExemplar::OnMexParentcohortSync() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,0))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_PARENTCOHORT_SYNC,0),0);  
}

void CFrameExemplar::OnMexRecord() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,0))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_RECORD,0),0);  	
}

void CFrameExemplar::OnMexSearch() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,0))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_SEARCH,0),0);  
}

void CFrameExemplar::OnMexSearchNext() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,0))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_SEARCH_NEXT,0),0);  
}

void CFrameExemplar::OnPropClipboard() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,1))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_CLIPBOARD,0),0);  	
}

void CFrameExemplar::OnPropCohort() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,1))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_COHORT,0),0);  	
}

void CFrameExemplar::OnPropCopyFolder() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,1))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_COPY_FOLDER,0),0);  		
}

void CFrameExemplar::OnPropEditor() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,1))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_EDITOR,0),0);  	
}

void CFrameExemplar::OnPropFileSync() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,1))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_FILE_SYNC,0),0);  	
}

void CFrameExemplar::OnPropPaste() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,1))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_EDIT_PASTE,0),0);  	
}

void CFrameExemplar::OnPropPropAdd() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,1))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_PROP_ADD,0),0);  	
}

void CFrameExemplar::OnPropPropDel() 
{
if (m_hWnd)  
    (m_wndSplitter.GetPane(0,1))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_PROP_DEL,0),0);  	
}

void CFrameExemplar::OnPropReindexLot() 
{
	if (m_hWnd)  
    (m_wndSplitter.GetPane(0,1))->SendMessage(WM_COMMAND,MAKEWPARAM(ID_MENU_REINDEX_LOT,0),0);  		
}

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
void CFrameExemplar::OnUpdateAnalyserIdx(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(TRUE);
}

void CFrameExemplar::OnAnalyserIdx() 
{
	AfxGetMainWnd()->SendMessage(WM_USER_SEARCH_IDX,0,0);	
}


BOOL CFrameExemplar::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN && IsCTRLpressed())
  {    
    if (pMsg->wParam == 'A')
    {
        m_bFind = TRUE;
		    m_pFind->Show();
        return 1;
    }
   }
	return CFrameWnd::PreTranslateMessage(pMsg);
}
