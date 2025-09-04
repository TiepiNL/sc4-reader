// DlgPrev3DMAdd.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "DlgPrev3DMAdd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgPrev3DMAdd dialog


CDlgPrev3DMAdd::CDlgPrev3DMAdd(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgPrev3DMAdd::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgPrev3DMAdd)
	m_ED_number = 1;
	//}}AFX_DATA_INIT
}


void CDlgPrev3DMAdd::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgPrev3DMAdd)
	DDX_Text(pDX, ED_number, m_ED_number);
	DDV_MinMaxUInt(pDX, m_ED_number, 0, 65535);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgPrev3DMAdd, CDialog)
	//{{AFX_MSG_MAP(CDlgPrev3DMAdd)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgPrev3DMAdd message handlers
