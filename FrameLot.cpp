// FrameLot.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "FormList.h"
#include "FormEmpty.h"
#include "FrameLot.h"
#include "formlottab.h"
#include "formlotpreview.h"
#include "formlotpreview3d.h"
#include "FormLotElem.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFrameLot

IMPLEMENT_DYNCREATE(CFrameLot, CFrameWnd)

CFrameLot::CFrameLot()
{
  m_pDoc    = NULL;
  m_pParent = NULL;  
  m_lMessageID = 0;
  m_pEx     = NULL; 
}

CFrameLot::CFrameLot(CReaderDoc	* pDoc,CWnd* pParent,int lMessageID,_examplar* pEx)
{
  m_pDoc    = pDoc;
  m_pParent = pParent;
  m_lMessageID = lMessageID;  
  m_Ex      = *pEx;
  m_pEx     = pEx;   
}


CFrameLot::~CFrameLot()
{  
}


BEGIN_MESSAGE_MAP(CFrameLot, CFrameWnd)
	//{{AFX_MSG_MAP(CFrameLot)
	ON_WM_SYSCOMMAND()  
	//}}AFX_MSG_MAP
  ON_MESSAGE(WM_USER_LOTEXCL, OnLotExcl)
  ON_MESSAGE(WM_USER_GETINFO, OnGetInfo)
  ON_MESSAGE(WM_USER_APPLY, OnApply)
  ON_MESSAGE(WM_USER_DISPLAY, OnDisplaySel)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFrameLot message handlers

BOOL CFrameLot::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
  if (!m_wndSplitterH.CreateStatic(this, 2, 1))
		return FALSE;  

  m_wndSplitterH.CreateView(0, 0, RUNTIME_CLASS(CFormLotTab), CSize(250, 220), pContext);
  m_wndSplitterH.CreateView(1, 0, RUNTIME_CLASS(CFormEmpty), CSize(250, 250), pContext);
  m_wndSplitterH.RecalcLayout();
  m_wndSplitterH.DeleteView(1, 0);                 
  
  if (!m_wndSplitterV.CreateStatic(&m_wndSplitterH, 1, 2,WS_CHILD | WS_VISIBLE,m_wndSplitterH.IdFromRowCol(1, 0)))
		return FALSE;
	
  m_wndSplitterV.CreateView(0, 0, RUNTIME_CLASS(CFormEmpty), CSize(250, 100), pContext);
  m_wndSplitterV.CreateView(0, 1, RUNTIME_CLASS(CFormLotPreview3D), CSize(350, 100), pContext);    
  m_wndSplitterV.RecalcLayout();
  m_wndSplitterV.DeleteView(0, 0);            

  if (!m_wndSplitterBL.CreateStatic(&m_wndSplitterV, 2, 1,WS_CHILD | WS_VISIBLE,m_wndSplitterV.IdFromRowCol(0, 0)))
		return FALSE;
	
  m_wndSplitterBL.CreateView(0, 0, RUNTIME_CLASS(CFormLotPreview), CSize(250, 150), pContext);
  m_wndSplitterBL.CreateView(1, 0, RUNTIME_CLASS(CFormLotElem), CSize(350, 100), pContext);    
      
  ((CFormLotPreview3D*)m_wndSplitterV.GetPane(0,1))->SetPtr(m_pDoc,&m_Ex);
  ((CFormLotTab*)m_wndSplitterH.GetPane(0,0))->SetPtr(&m_Ex);  
  ((CFormLotPreview*)m_wndSplitterBL.GetPane(0,0))->SetPtr(m_pDoc,&m_Ex);   
  
  CLotDoc *pLotDoc = &((CFormLotPreview3D*)m_wndSplitterV.GetPane(0,1))->m_LotDoc;
  ((CFormLotElem*)m_wndSplitterBL.GetPane(1,0))->SetPtr(m_pDoc,pLotDoc,&m_Ex);

  SetIcon(::LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_LOT)),0);
	return CFrameWnd::OnCreateClient(lpcs, pContext);
}

static RECT positionFen = {0, 44, 950, 700};
void CFrameLot::OpenWindow()
{	
  CString csTitle;  
  csTitle = "Lot Viewer";  
	Create(NULL,csTitle, WS_OVERLAPPEDWINDOW| WS_POPUP|WS_VISIBLE,positionFen,m_pParent);	  
}

void CFrameLot::Show()
{
	if (!m_hWnd)	
		OpenWindow();	
	ShowWindow(SW_SHOW);
	BringWindowToTop();
}

void CFrameLot::Hide()
{
	if (!m_hWnd)
		OpenWindow();	
	ShowWindow(SW_HIDE);
}

void CFrameLot::OnSysCommand( UINT nID, LPARAM lParam )
{
/*	if (nID == SC_CLOSE)
	{
		m_pParent->SendMessage(m_lMessageID,0,0);
    ShowWindow(SW_HIDE);
    return;
	}*/
	CFrameWnd::OnSysCommand(nID,lParam);
}

//////////////////////////////////////////////////////////////////

LRESULT CFrameLot::OnLotExcl(WPARAM wParam, LPARAM lParam)
{
  m_wndSplitterBL.GetPane(0,0)->SendMessage(WM_USER_LOTEXCL,wParam,lParam);
  m_wndSplitterV.GetPane(0,1)->SendMessage(WM_USER_LOTEXCL,wParam,lParam);
  return 1;
}

LRESULT CFrameLot::OnGetInfo(WPARAM wParam, LPARAM lParam)
{  
  return m_wndSplitterV.GetPane(0,1)->SendMessage(WM_USER_GETINFO,wParam,lParam);  
}

LRESULT CFrameLot::OnApply(WPARAM wParam, LPARAM lParam)
{ 
  CSave *pSave = m_pDoc->GetSave();
  if (!pSave) return 1;

  *m_pEx = m_Ex;
  pSave->RebuildExemplar(m_pEx);
  return 1;
}

LRESULT CFrameLot::OnDisplaySel(WPARAM wParam, LPARAM lParam)
{  
  m_wndSplitterV.GetPane(0,1)->SendMessage(WM_USER_DISPLAY,wParam,lParam);
  m_wndSplitterBL.GetPane(1,0)->SendMessage(WM_USER_DISPLAY,wParam,lParam);
  return 1;
}


