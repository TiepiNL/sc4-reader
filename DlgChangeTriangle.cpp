// DlgChangeTriangle.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "DlgChangeTriangle.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgChangeTriangle dialog


CDlgChangeTriangle::CDlgChangeTriangle(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgChangeTriangle::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgChangeTriangle)
	m_ED_t1 = 0;
	m_ED_t2 = 0;
	m_ED_t3 = 0;
	//}}AFX_DATA_INIT
}


void CDlgChangeTriangle::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgChangeTriangle)
	DDX_Text(pDX, ED_t1, m_ED_t1);
	DDX_Text(pDX, ED_t2, m_ED_t2);
	DDX_Text(pDX, ED_t3, m_ED_t3);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgChangeTriangle, CDialog)
	//{{AFX_MSG_MAP(CDlgChangeTriangle)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgChangeTriangle message handlers

void CDlgChangeTriangle::OnOK() 
{
  UpdateData(TRUE);
	CDialog::OnOK();
}
