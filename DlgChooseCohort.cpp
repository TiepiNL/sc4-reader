// DlgChooseCohort.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "DlgChooseCohort.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgChooseCohort dialog


CDlgChooseCohort::CDlgChooseCohort(_examplar *pEx)
	: CDialog(CDlgChooseCohort::IDD, NULL)
{
	//{{AFX_DATA_INIT(CDlgChooseCohort)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT  
  m_pEx   = pEx;    
}


void CDlgChooseCohort::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgChooseCohort)	
	DDX_Control(pDX, ED_type, m_ED_type);
	DDX_Control(pDX, ED_instance, m_ED_instance);
	DDX_Control(pDX, ED_group, m_ED_group);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgChooseCohort, CDialog)
	//{{AFX_MSG_MAP(CDlgChooseCohort)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgChooseCohort message handlers

BOOL CDlgChooseCohort::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
  CString csTmp;
  
  csTmp.Format("0x%08x",m_pEx->dwParentCohort[0]);
  m_ED_type.SetWindowText(csTmp);
  csTmp.Format("0x%08x",m_pEx->dwParentCohort[1]);
  m_ED_group.SetWindowText(csTmp);
  csTmp.Format("0x%08x",m_pEx->dwParentCohort[2]);
  m_ED_instance.SetWindowText(csTmp);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgChooseCohort::OnOK() 
{  
  CString csTmp;
  char * stopstring;

  m_ED_type.GetWindowText(csTmp);
  if (csTmp.Find("0x")!=-1)  csTmp = csTmp.Right(csTmp.GetLength()-2);
  m_pEx->dwParentCohort[0] = strtoul(csTmp,&stopstring,16);   

  m_ED_group.GetWindowText(csTmp);
  if (csTmp.Find("0x")!=-1)  csTmp = csTmp.Right(csTmp.GetLength()-2);
  m_pEx->dwParentCohort[1] = strtoul(csTmp,&stopstring,16);

  m_ED_instance.GetWindowText(csTmp);
  if (csTmp.Find("0x")!=-1)  csTmp = csTmp.Right(csTmp.GetLength()-2);
  m_pEx->dwParentCohort[2] = strtoul(csTmp,&stopstring,16);
  
	CDialog::OnOK();
}
