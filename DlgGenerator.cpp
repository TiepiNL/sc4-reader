// DlgGenerator.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "DlgGenerator.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgGenerator dialog


CDlgGenerator::CDlgGenerator(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgGenerator::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgGenerator)
	//}}AFX_DATA_INIT
}


void CDlgGenerator::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgGenerator)
	DDX_Control(pDX, ED_instance, m_ED_instance);
	DDX_Control(pDX, ED_group, m_ED_group);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgGenerator, CDialog)
	//{{AFX_MSG_MAP(CDlgGenerator)
	ON_BN_CLICKED(BT_generate, OnGenerate)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgGenerator message handlers

void CDlgGenerator::OnGenerate() 
{
  CString csText;

	GUID guid;
  CoCreateGuid(&guid);  
	  
  csText.Format("%08x",guid.Data1);
  m_ED_group.SetWindowText(csText);

  CoCreateGuid(&guid);  
  csText.Format("%08x",guid.Data1);
  m_ED_instance.SetWindowText(csText);
	
}
