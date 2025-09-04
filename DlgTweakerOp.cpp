// DlgTweakerOp.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "common.h"
#include "DlgTweakerOp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgTweakerOp dialog


CDlgTweakerOp::CDlgTweakerOp(_bld_prop *pProp,CWnd* pParent /*=NULL*/)
	: CDialog(CDlgTweakerOp::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgTweakerOp)
	m_ED_field = 0;
	m_ED_op = 0;
	//}}AFX_DATA_INIT
  m_pProp = pProp;
}


void CDlgTweakerOp::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgTweakerOp)
	DDX_Control(pDX, ED_op, m_ED_op_ctrl);
	DDX_Control(pDX, CB_op, m_CB_op);
	DDX_Text(pDX, ED_field, m_ED_field);
	DDX_Text(pDX, ED_op, m_ED_op);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgTweakerOp, CDialog)
	//{{AFX_MSG_MAP(CDlgTweakerOp)
	ON_CBN_SELCHANGE(CB_op, OnSelchangeop)
	ON_EN_KILLFOCUS(ED_op, OnKillfocusop)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgTweakerOp message handlers
BOOL CDlgTweakerOp::OnInitDialog() 
{
  CString csTmp;
	CDialog::OnInitDialog();

  m_CB_op.AddString("<none>");
  m_CB_op.AddString("/");
  m_CB_op.AddString("*");
  m_CB_op.AddString("+");
  m_CB_op.AddString("-");
  m_CB_op.AddString("1/x");

  m_ED_field = m_pProp->field;
  m_ED_op    = m_pProp->op_value;
  switch (m_pProp->op)
  {
    case 0: csTmp = "<none>"; break;
    case 1: csTmp = "/"; break;
    case 2: csTmp = "*"; break;
    case 3: csTmp = "+"; break;
    case 4: csTmp = "-"; break;
    case 5: csTmp = "1/x"; break;             
    default :
      csTmp = "<none>";
  }

  m_CB_op.SelectString(-1,csTmp);
  UpdateData(FALSE);

  OnSelchangeop();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgTweakerOp::OnOK() 
{
	
  UpdateData(TRUE);

  m_pProp->op_value = m_ED_op;
  m_pProp->field    = m_ED_field; 
  m_pProp->op       = m_CB_op.GetCurSel();
  
	CDialog::OnOK();
}


void CDlgTweakerOp::OnSelchangeop() 
{
  int iSel = m_CB_op.GetCurSel();
  m_ED_op_ctrl.EnableWindow(iSel != 0 && iSel != 5);
  if (iSel == 5)
    m_ED_op_ctrl.SetWindowText("1");
  if (iSel == 1)
    OnKillfocusop();
}

void CDlgTweakerOp::OnKillfocusop() 
{
  CString csTmp;
  m_ED_op_ctrl.GetWindowText(csTmp);	
  int iSel = m_CB_op.GetCurSel();
  if (iSel == 1 && csTmp == "0")
    m_ED_op_ctrl.SetWindowText("1");
  
}
