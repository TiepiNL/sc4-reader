//////////////////////////////////////////////////////////////////////
///////                                                        ///////
///////    Edit RPatch info                                    ///////
///////                                                        ///////
///////                                                        ///////
//////////////////////////////////////////////////////////////////////
// Resource ID : IDD_RPATCH
// DlgPatchInfo.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "DlgPatchInfo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgPatchInfo dialog


CDlgPatchInfo::CDlgPatchInfo(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgPatchInfo::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgPatchInfo)
	m_ED_info = _T("");
	//}}AFX_DATA_INIT
}


void CDlgPatchInfo::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgPatchInfo)
	DDX_Text(pDX, ED_info, m_ED_info);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgPatchInfo, CDialog)
	//{{AFX_MSG_MAP(CDlgPatchInfo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgPatchInfo message handlers

void CDlgPatchInfo::OnOK() 
{
  UpdateData();  
	CDialog::OnOK();
}
