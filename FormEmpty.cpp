// FormEmpty.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "FormEmpty.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormEmpty

IMPLEMENT_DYNCREATE(CFormEmpty, CFormView)

CFormEmpty::CFormEmpty()
	: CFormView(CFormEmpty::IDD)
{
	//{{AFX_DATA_INIT(CFormEmpty)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CFormEmpty::~CFormEmpty()
{
}

void CFormEmpty::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormEmpty)
	DDX_Control(pDX, ST_4, m_ST_4);
	DDX_Control(pDX, ST_3, m_ST_3);
	DDX_Control(pDX, ST_2, m_ST_2);
	DDX_Control(pDX, ST_1, m_ST_1);
	DDX_Control(pDX, BT_fill, m_BT_fill);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormEmpty, CFormView)
	//{{AFX_MSG_MAP(CFormEmpty)
	ON_BN_CLICKED(BT_fill, OnFill)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
// CFormEmpty message handlers

void CFormEmpty::OnFill() 
{
	 CWnd* pWnd = GetParentFrame();
   if (pWnd)
      pWnd->SendMessage(WM_USER_FILTER,1,0);	
}
