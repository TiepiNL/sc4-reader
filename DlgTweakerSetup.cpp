// DlgTweakerSetup.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "DlgTweakerSetup.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgTweakerSetup dialog


CDlgTweakerSetup::CDlgTweakerSetup(LPCSTR szSC4,LPCSTR szLocale,CWnd* pParent /*=NULL*/)
	: CDialog(CDlgTweakerSetup::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgTweakerSetup)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_csSC4   = szSC4;
  m_csLocal = szLocale;
}


void CDlgTweakerSetup::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgTweakerSetup)
	DDX_Control(pDX, ED_local, m_ED_local);
	DDX_Control(pDX, ED_sc4, m_ED_sc4);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgTweakerSetup, CDialog)
	//{{AFX_MSG_MAP(CDlgTweakerSetup)
	ON_BN_CLICKED(PB_browse_sc4, OnBrowseSC4)
	ON_BN_CLICKED(PB_browse, OnBrowse)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgTweakerSetup message handlers

BOOL CDlgTweakerSetup::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
  m_ED_sc4.SetWindowText(m_csSC4);
  m_ED_local.SetWindowText(m_csLocal);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgTweakerSetup::OnBrowseSC4() 
{
	TCHAR path[MAX_PATH];
	BROWSEINFO bi = { 0 }; 	
	LPITEMIDLIST pidl = SHBrowseForFolder ( &bi ); 
	if ( pidl != 0 ) 
	{ 
		SHGetPathFromIDList ( pidl, path ); 
	  IMalloc * imalloc = 0; 
		if ( SUCCEEDED( SHGetMalloc ( &imalloc )) ) 
		{ 
			imalloc->Free ( pidl ); 
			imalloc->Release ( ); 
		} 		
		m_ED_sc4.SetWindowText(path);
	}		
}

void CDlgTweakerSetup::OnBrowse() 
{
	CXFileDialog Dlg(TRUE);
	if (Dlg.DoModal()==IDOK) m_ED_local.SetWindowText(Dlg.GetPathName());	
}


void CDlgTweakerSetup::OnOK() 
{
	m_ED_sc4.GetWindowText(m_csSC4);
  m_ED_local.GetWindowText(m_csLocal);
	
	CDialog::OnOK();
}


