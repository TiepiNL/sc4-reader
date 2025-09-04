// DlgFind.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "DlgFind.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// CDlgFind dialog


CDlgFind::CDlgFind(BOOL bExt,CWnd* pParent /*=NULL*/)
	: CDialog(CDlgFind::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgFind)
	m_ED_find = _T("");
	//}}AFX_DATA_INIT
  m_bExtendFind = FALSE;
  m_bText       = FALSE;
  m_bHex        = TRUE;
  m_bAddress    = FALSE;
  m_bExt        = bExt;
}


void CDlgFind::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgFind)
	DDX_Control(pDX, CB_address, m_CB_address);
	DDX_Control(pDX, CB_property, m_CB_property);
  DDX_Control(pDX, RB_text, m_RB_text);
  DDX_Control(pDX, RB_hex, m_RB_hex);
	DDX_Text(pDX, ED_find, m_ED_find);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgFind, CDialog)
	//{{AFX_MSG_MAP(CDlgFind)
	ON_BN_CLICKED(CB_property, OnProperty)
	ON_BN_CLICKED(CB_address, OnAddress)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgFind message handlers

void CDlgFind::OnOK() 
{
	UpdateData();	
  
  m_bExtendFind = m_CB_property.GetCheck();
  m_bAddress    = m_CB_address.GetCheck();
  m_bHex  = m_RB_hex.GetCheck();
  m_bText = m_RB_text.GetCheck();
	CDialog::OnOK();
}

BOOL CDlgFind::OnInitDialog() 
{
	CDialog::OnInitDialog();  
	
  m_RB_hex.EnableWindow(m_bExt);
  m_RB_text.EnableWindow(m_bExt);
  m_CB_property.EnableWindow(m_bExt);
  m_CB_address.EnableWindow(m_bExt);

  if (m_bExt)
  {
    m_CB_property.SetCheck(m_bExtendFind);
    m_CB_address.SetCheck(m_bAddress);
    m_RB_hex.SetCheck(m_bHex);
    m_RB_text.SetCheck(m_bText);    
    OnProperty();
  }
	UpdateData(FALSE);		
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgFind::OnProperty() 
{
  long lCheck = m_CB_property.GetCheck();
  
  m_RB_text.EnableWindow(lCheck);
  m_RB_hex.EnableWindow(lCheck);
  if (lCheck) m_CB_address.SetCheck(!lCheck);
}

void CDlgFind::OnAddress() 
{
  long lCheck = m_CB_address.GetCheck();
	
  if (lCheck)
  {
    m_CB_property.SetCheck(!lCheck);
    OnProperty();
  }
}
