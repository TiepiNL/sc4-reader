// DlgGoto.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "DlgGoto.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CString g_csGotoNum;
CString g_csGotoInstance;
/////////////////////////////////////////////////////////////////////////////
// CDlgGoto dialog


CDlgGoto::CDlgGoto(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgGoto::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgGoto)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_iMode = 0;
}

                                                                   
void CDlgGoto::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgGoto)
	DDX_Control(pDX, RB_num, m_RB_num);
  DDX_Control(pDX, RB_instance, m_RB_instance);
	DDX_Control(pDX, ED_num, m_ED_num);
	DDX_Control(pDX, ED_instance, m_ED_instance);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgGoto, CDialog)
	//{{AFX_MSG_MAP(CDlgGoto)
	ON_BN_CLICKED(RB_num, OnNum)
	ON_BN_CLICKED(RB_instance, OnInstance)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgGoto message handlers
BOOL CDlgGoto::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
  m_RB_num.SetCheck(1);
  m_RB_instance.SetCheck(0);
  OnNum();  

  m_ED_num.SetWindowText(g_csGotoNum);
  m_ED_instance.SetWindowText(g_csGotoInstance);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CDlgGoto::OnNum() 
{	
	long lCheck = m_RB_num.GetCheck();
  m_ED_num.EnableWindow(lCheck);
  m_ED_instance.EnableWindow(!lCheck);
  m_ED_num.SetFocus();
}

void CDlgGoto::OnInstance() 
{
	long lCheck = m_RB_instance.GetCheck();
  m_ED_num.EnableWindow(!lCheck);
  m_ED_instance.EnableWindow(lCheck);	
  m_ED_instance.SetFocus();
}

void CDlgGoto::OnOK() 
{
  if (m_RB_num.GetCheck()) 
  {
    m_iMode	= 0;
    m_ED_num.GetWindowText(m_csTxt);
  }
  else if (m_RB_instance.GetCheck())
  {
    m_iMode	= 1;
    m_ED_instance.GetWindowText(m_csTxt);
  }

  m_ED_num.GetWindowText(g_csGotoNum);
  m_ED_instance.GetWindowText(g_csGotoInstance);

	
	CDialog::OnOK();
}

