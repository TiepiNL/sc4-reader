// DlgXmlGenName.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "DlgXmlGenName.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgXmlGenName dialog


CDlgXmlGenName::CDlgXmlGenName(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgXmlGenName::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgXmlGenName)
	m_ED_name = _T("");
	//}}AFX_DATA_INIT
}


void CDlgXmlGenName::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgXmlGenName)
	DDX_Text(pDX, ED_name, m_ED_name);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgXmlGenName, CDialog)
	//{{AFX_MSG_MAP(CDlgXmlGenName)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgXmlGenName message handlers
