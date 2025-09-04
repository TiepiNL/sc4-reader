// DlgProperties.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "DlgProperties.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgProperties dialog


CDlgProperties::CDlgProperties(LPCSTR szXML, CWnd* pParent /*=NULL*/)
	: CDialog(CDlgProperties::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgProperties)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_csXML = szXML;
}


void CDlgProperties::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgProperties)
	DDX_Control(pDX, ED_xml, m_ED_xml);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgProperties, CDialog)
	//{{AFX_MSG_MAP(CDlgProperties)
	ON_BN_CLICKED(PB_browse_xml, OnBrowseXml)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgProperties message handlers

BOOL CDlgProperties::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_ED_xml.SetWindowText(m_csXML);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgProperties::OnBrowseXml() 
{
	CXFileDialog Dlg(TRUE);
	if (Dlg.DoModal()==IDOK) m_ED_xml.SetWindowText(Dlg.GetPathName());			
}

void CDlgProperties::OnOK() 
{
  m_ED_xml.GetWindowText(m_csXML);
  
	CDialog::OnOK();
}
