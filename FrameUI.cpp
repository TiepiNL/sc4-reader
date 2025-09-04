// FrameUI.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "FrameUI.h"
#include "formUI.h"
#include "formUIPrev.h"
#include "formempty.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFrameUI

IMPLEMENT_DYNCREATE(CFrameUI, CFrameWnd)

CFrameUI::CFrameUI()
{
  m_pData     = NULL;
  m_pDoc      = NULL; 
  m_pwndSplitter = NULL;
  m_b2Col     = FALSE;
  m_bUIBtn    = m_bUIFlg  = m_bUIGrid  = m_bUITxt  = m_bUIWnd  = FALSE;
}  

CFrameUI::CFrameUI(CReaderDoc *pDoc,_entry *pData)
{
  m_pData = pData;  
  m_pDoc  = pDoc;
  m_pwndSplitter = NULL;
  m_b2Col     = FALSE;
  m_bUIBtn    = m_bUIFlg  = m_bUIGrid  = m_bUITxt  = m_bUIWnd  = FALSE;
}

CFrameUI::~CFrameUI()
{
  if (m_pwndSplitter) delete m_pwndSplitter;
}


BEGIN_MESSAGE_MAP(CFrameUI, CFrameWnd)
	//{{AFX_MSG_MAP(CFrameUI)
	ON_WM_CREATE()
	ON_UPDATE_COMMAND_UI(ID_2COL, OnUpdate2col)
	ON_UPDATE_COMMAND_UI(ID_2ROW, OnUpdate2row)
	ON_COMMAND(ID_2COL, On2col)
	ON_COMMAND(ID_2ROW, On2row)
	ON_UPDATE_COMMAND_UI(ID_UI_BTN, OnUpdateUiBtn)
	ON_UPDATE_COMMAND_UI(ID_UI_FLG, OnUpdateUiFlg)
	ON_UPDATE_COMMAND_UI(ID_UI_GRID, OnUpdateUiGrid)
	ON_UPDATE_COMMAND_UI(ID_UI_TXT, OnUpdateUiTxt)
	ON_UPDATE_COMMAND_UI(ID_UI_WND, OnUpdateUiWnd)
	ON_COMMAND(ID_UI_BTN, OnUiBtn)
	ON_COMMAND(ID_UI_FLG, OnUiFlg)
	ON_COMMAND(ID_UI_GRID, OnUiGrid)
	ON_COMMAND(ID_UI_TXT, OnUiTxt)
	ON_COMMAND(ID_UI_WND, OnUiWnd)
	ON_UPDATE_COMMAND_UI(ID_SAVE, OnUpdateSave)
	ON_COMMAND(ID_SAVE, OnSave)
	//}}AFX_MSG_MAP
  ON_MESSAGE(WM_USER_CANEXIT, OnCanExit)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFrameUI message handlers

static SIZE posForm  = {0,250};
                  
int CFrameUI::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	 if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
		| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndToolBar.LoadToolBar(IDR_UI))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}				   
	
	return 0;
}


BOOL CFrameUI::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
  m_pwndSplitter = new CSplitterWnd;
  if (!m_pwndSplitter->CreateStatic(this, 2, 1))
		return FALSE;
	
 	if (!m_pwndSplitter->CreateView(0, 0, RUNTIME_CLASS(CFormUI), CSize(750, 400), NULL) ||
		  !m_pwndSplitter->CreateView(1, 0, RUNTIME_CLASS(CFormUIPrev), CSize(750, 200), NULL))
	{
		m_pwndSplitter->DestroyWindow();
		return FALSE;
	}
  m_pwndSplitter->RecalcLayout(); 
  RecalcLayout();  

	return CFrameWnd::OnCreateClient(lpcs, NULL);
}

void  CFrameUI::SetData(_entry *pData,CDocument *pDoc)
{		 
  m_pData = pData;
  m_pDoc  = (CReaderDoc*)pDoc;
  ((CFormUI*)m_pwndSplitter->GetPane(0,0))->SetData(m_pDoc,m_pData,((CFormUIPrev*)m_pwndSplitter->GetPane(1,0)));    
}

LRESULT CFrameUI::OnChangeUI(WPARAM wParam, LPARAM lParam)
{
  if (wParam)
  { 
    CWnd* pPane;
    int iRow = m_pwndSplitter->GetRowCount();
    int iCol = m_pwndSplitter->GetColumnCount();
    for (int iY = 0; iY < iRow; iY++)
      for (int iX = 0; iX < iCol; iX++)
      {
        pPane = m_pwndSplitter->GetPane(iY, iX);
	      pPane->DestroyWindow();
      }
    

    m_pwndSplitter->DestroyWindow();
    delete m_pwndSplitter;
    if (lParam == 0)  //2 cols
    {
       m_pwndSplitter = new CSplitterWnd;
       if (!m_pwndSplitter->CreateStatic(this, 1, 2))
      		return FALSE;
      	
      	if (!m_pwndSplitter->CreateView(0, 0, RUNTIME_CLASS(CFormUI), CSize(350, 200), NULL) ||
      		  !m_pwndSplitter->CreateView(0, 1, RUNTIME_CLASS(CFormUIPrev), CSize(750, 200), NULL))
      	{
      		 SendMessage(WM_CLOSE,0,0); 
           return 1;
      	}
       
       RecalcLayout();  
    }
    else  // 2 rows
    {
       m_pwndSplitter = new CSplitterWnd;
       if (!m_pwndSplitter->CreateStatic(this, 2, 1))
      		return FALSE;
      	
      	if (!m_pwndSplitter->CreateView(0, 0, RUNTIME_CLASS(CFormUI), CSize(750, 400), NULL) ||
      		  !m_pwndSplitter->CreateView(1, 0, RUNTIME_CLASS(CFormUIPrev), CSize(750, 200), NULL))
      	{
      		 SendMessage(WM_CLOSE,0,0); 
           return 1;
      	}
       m_pwndSplitter->RecalcLayout();        
    }
    m_pwndSplitter->RecalcLayout(); 
    RecalcLayout();  

    iRow = m_pwndSplitter->GetRowCount();
    if (iRow == 2)
      ((CFormUI*)m_pwndSplitter->GetPane(0,0))->SetData(m_pDoc,m_pData,((CFormUIPrev*)m_pwndSplitter->GetPane(1,0)));    
    else
      ((CFormUI*)m_pwndSplitter->GetPane(0,0))->SetData(m_pDoc,m_pData,((CFormUIPrev*)m_pwndSplitter->GetPane(0,1)));    
  }
  return 1;
}

//////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////
void CFrameUI::OnUpdate2col(CCmdUI* pCmdUI) 
{
  pCmdUI->SetCheck(m_b2Col);
	pCmdUI->Enable(TRUE);	
}

void CFrameUI::OnUpdate2row(CCmdUI* pCmdUI) 
{
  pCmdUI->SetCheck(!m_b2Col);
	pCmdUI->Enable(TRUE);	
}

void CFrameUI::On2col() 
{
  m_b2Col = TRUE;
	OnChangeUI(1,0);
}

void CFrameUI::On2row() 
{
  m_b2Col = FALSE;
	OnChangeUI(1,1);
}

//////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////

void CFrameUI::OnUpdateUiBtn(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bUIBtn);
  pCmdUI->Enable(TRUE);	
}

void CFrameUI::OnUpdateUiFlg(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bUIFlg);
  pCmdUI->Enable(TRUE);	
}

void CFrameUI::OnUpdateUiGrid(CCmdUI* pCmdUI) 
{
  pCmdUI->SetCheck(m_bUIGrid);
  pCmdUI->Enable(TRUE);	
}

void CFrameUI::OnUpdateUiTxt(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bUITxt);
  pCmdUI->Enable(TRUE);
}

void CFrameUI::OnUpdateUiWnd(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck(m_bUIWnd);
  pCmdUI->Enable(TRUE);
}

void CFrameUI::OnUiBtn() 
{	
	m_bUIBtn = !m_bUIBtn;
  ((CFormUI*)m_pwndSplitter->GetPane(0,0))->RefreshColumn();
}

void CFrameUI::OnUiFlg() 
{
	m_bUIFlg = !m_bUIFlg;	
  ((CFormUI*)m_pwndSplitter->GetPane(0,0))->RefreshColumn();
}

void CFrameUI::OnUiGrid() 
{
	m_bUIGrid = !m_bUIGrid;	
  ((CFormUI*)m_pwndSplitter->GetPane(0,0))->RefreshColumn();
}

void CFrameUI::OnUiTxt() 
{
	m_bUITxt = !m_bUITxt;	
  ((CFormUI*)m_pwndSplitter->GetPane(0,0))->RefreshColumn();
}

void CFrameUI::OnUiWnd() 
{
	m_bUIWnd = !m_bUIWnd;	
  ((CFormUI*)m_pwndSplitter->GetPane(0,0))->RefreshColumn();
}


//////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////
LRESULT CFrameUI::OnCanExit(WPARAM wParam, LPARAM lParam)
{
  return ((CFormUI*)m_pwndSplitter->GetPane(0,0))->SendMessage(WM_USER_CANEXIT,wParam,lParam); 
}

//////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////
void CFrameUI::OnUpdateSave(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(TRUE);
}

void CFrameUI::OnSave() 
{
  ((CFormUI*)m_pwndSplitter->GetPane(0,0))->Save();  
}
