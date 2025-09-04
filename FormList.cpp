// FormList.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "FormList.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormList

IMPLEMENT_DYNCREATE(CFormList, CFormView)

CFormList::CFormList()
	: CFormView(CFormList::IDD)
{
	//{{AFX_DATA_INIT(CFormList)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_bSingle = TRUE;
}

CFormList::CFormList(UINT iDD)
	: CFormView(iDD)
{
	//{{AFX_DATA_INIT(CFormList)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_bSingle = TRUE;
}

CFormList::~CFormList()
{
}

void CFormList::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormList)
	DDX_Control(pDX, LC_index, m_LC_index);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormList, CFormView)
	//{{AFX_MSG_MAP(CFormList)
	ON_NOTIFY(NM_RCLICK, LC_index, OnRclickindex)
	ON_NOTIFY(LVN_ITEMCHANGED, LC_index, OnItemchangedindex)
	ON_WM_SIZE()
	ON_NOTIFY(LVN_BEGINDRAG, LC_index, OnBegindragIndex)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormList message handlers

void CFormList::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();

  if (m_bSingle)
  {
    long lStyle = GetWindowLong(m_LC_index.m_hWnd,GWL_STYLE);
    lStyle |= LVS_SINGLESEL;
    SetWindowLong(m_LC_index.m_hWnd,GWL_STYLE,lStyle);
  }
	
	OnSize(0,m_iCX,m_iCY);
}

void CFormList::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
		
  SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;
	
	if (m_LC_index.m_hWnd)
		m_LC_index.SetWindowPos(NULL,0,0,cx,cy,SWP_NOZORDER);	
}

void CFormList::OnRclickindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	
	*pResult = 0;
}

void CFormList::OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
	*pResult = 0;
}


void CFormList::OnBegindragIndex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	// TODO: Add your control notification handler code here
	
	*pResult = 0;
}
