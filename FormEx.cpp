// FormEx.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "FormList.h"
#include "FormProperty.h"
#include "FormEx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormEx


IMPLEMENT_DYNCREATE(CFormEx, CFormProperty)

CFormEx::CFormEx()
	: CFormProperty()
{
	//{{AFX_DATA_INIT(CFormEx)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_iCX = m_iCY = 0;
}

CFormEx::~CFormEx()
{
}

void CFormEx::DoDataExchange(CDataExchange* pDX)
{
	CFormProperty::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormEx)	
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormEx, CFormProperty)
	//{{AFX_MSG_MAP(CFormEx)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
// CFormEx message handlers

void CFormEx::OnInitialUpdate() 
{
	CFormProperty::OnInitialUpdate();
		
	ListView_SetExtendedListViewStyle(m_LC_index.m_hWnd,LVS_EX_FULLROWSELECT);

  OnSize(0,m_iCX,m_iCY);
}

void CFormEx::OnSize(UINT nType, int cx, int cy) 
{
	CFormProperty::OnSize(nType, cx, cy);
	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;
	
	if (m_LC_index.m_hWnd)
  {		
    CRect rect;
	  m_LC_index.GetClientRect(&rect);
    int nColIntervalF = rect.Width()/8; 
    m_LC_index.SetColumnWidth(0, nColIntervalF*2);							  
	  m_LC_index.SetColumnWidth(1, nColIntervalF);
	  m_LC_index.SetColumnWidth(2, nColIntervalF);
	  m_LC_index.SetColumnWidth(3, nColIntervalF/2);
	  m_LC_index.SetColumnWidth(4, (int)(nColIntervalF*3.5));	
  }
} 
/////////////////////////////////////////////////////////////////////////////
void  CFormEx::SetData(_entry* pData)
{
	m_pEntry = pData;
	if (!pData) return;
	
  try
  {
    m_Data.ExemplarDecode(pData);	
    m_pEx = &m_Data;	
    m_pEx->entry = m_pEntry;
    m_pDoc= GetDocument();
    DisplayProperties(m_pEx);
  }
  catch (...)
  {
    AfxMessageBox("This entry is invalid (you have to refresh your list)",MB_ICONERROR);
    DisplayProperties(NULL);
  }
}


BOOL CFormEx::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CFormProperty::PreTranslateMessage(pMsg);
}
