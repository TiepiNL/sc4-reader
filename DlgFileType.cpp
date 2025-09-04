// DlgFileType.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "DlgFileType.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgFileType dialog


CDlgFileType::CDlgFileType(LPCSTR szTitle, CWnd* pParent /*=NULL*/)
	: CDialog(CDlgFileType::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgFileType)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_iSel = 0;
  m_csTitle = szTitle;
}


void CDlgFileType::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgFileType)
	DDX_Control(pDX, LB_type, m_LB_type);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgFileType, CDialog)
	//{{AFX_MSG_MAP(CDlgFileType)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgFileType message handlers

BOOL CDlgFileType::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	int iIndex;

  if (!m_csTitle.IsEmpty())
    SetWindowText("File type - "+m_csTitle);

	m_LB_type.AddString("Not defined");
    int iX = 0;
	do
	{
        iIndex = m_LB_type.AddString(g_aFileType[iX].name+CString(" file"));
		m_LB_type.SetItemData(iIndex,g_aFileType[iX].id);		

	}
	while (g_aFileType[++iX].id);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgFileType::OnOK()
{
	int iCur = m_LB_type.GetCurSel();
	if (iCur != -1)
	{
		m_iSel = m_LB_type.GetItemData(iCur);
		CDialog::OnOK();
	}
}
