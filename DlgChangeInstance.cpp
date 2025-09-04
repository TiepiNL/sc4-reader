// DlgChangeInstance.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "DlgChangeInstance.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgChangeInstance dialog


CDlgChangeInstance::CDlgChangeInstance(DWORD dwInstance,CString csName, CWnd* pParent /*=NULL*/)
	: CDialog(CDlgChangeInstance::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgChangeInstance)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_dwInstance = dwInstance;
  m_csName     = csName;
}


void CDlgChangeInstance::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgChangeInstance)
	DDX_Control(pDX, ED_name, m_ED_name);
	DDX_Control(pDX, ED_instance, m_ED_instance);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgChangeInstance, CDialog)
	//{{AFX_MSG_MAP(CDlgChangeInstance)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgChangeInstance message handlers

BOOL CDlgChangeInstance::OnInitDialog() 
{
	CDialog::OnInitDialog();

  CString csTmp;
	csTmp.Format("0x%08x",m_dwInstance);
  m_ED_instance.SetWindowText(csTmp);
  m_ED_name.SetWindowText(m_csName);

	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgChangeInstance::OnOK() 
{	
  char * stopstring;
  CString csTmp;
  m_ED_instance.GetWindowText(csTmp);

  if (csTmp.Find("0x")!=-1)  csTmp = csTmp.Right(csTmp.GetLength()-2);
  m_dwInstance = strtoul(csTmp,&stopstring,16);   
  m_ED_name.GetWindowText(m_csName);

	CDialog::OnOK();
}
