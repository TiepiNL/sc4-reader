// DlgClone.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "DlgClone.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgClone dialog


CDlgClone::CDlgClone(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgClone::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgClone)
	//}}AFX_DATA_INIT
}


void CDlgClone::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgClone)
	DDX_Control(pDX, ED_copy, m_ED_copy);
	DDX_Control(pDX, ED_type, m_ED_type);
	DDX_Control(pDX, ED_instance, m_ED_instance);
	DDX_Control(pDX, ED_group, m_ED_group);
	DDX_Control(pDX, CB_type, m_CB_type);
	DDX_Control(pDX, CB_instance, m_CB_instance);
	DDX_Control(pDX, CB_group, m_CB_group);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgClone, CDialog)
	//{{AFX_MSG_MAP(CDlgClone)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgClone message handlers

BOOL CDlgClone::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
  m_ED_copy.SetWindowText("1");
  m_ED_instance.SetWindowText("0x00000000");
  m_ED_group.SetWindowText("0x00000000");
  m_ED_type.SetWindowText("0x00000000");
  
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgClone::OnOK() 
{
  CString csTmp;
  m_iIncType = m_iIncGroup = m_iIncInstance = 0;

  m_ED_copy.GetWindowText(csTmp);
  m_iCopy = atoi(csTmp);

  m_ED_type.GetWindowText(csTmp);
  if (m_CB_type.GetCheck())     m_iIncType = TextToDWORD(csTmp);
  m_ED_group.GetWindowText(csTmp);
  if (m_CB_group.GetCheck())    m_iIncGroup = TextToDWORD(csTmp);
  m_ED_instance.GetWindowText(csTmp);
  if (m_CB_instance.GetCheck()) m_iIncInstance = TextToDWORD(csTmp);
  
	CDialog::OnOK();
}
