//////////////////////////////////////////////////////////////////////
///////                                                        ///////
///////    Display Options                                     ///////
///////                                                        ///////
///////                                                        ///////
//////////////////////////////////////////////////////////////////////
// Resource ID : IDD_OPTION
// DlgOption.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "DlgOption.h"
#include "DlgProperties.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgOption dialog


CDlgOption::CDlgOption(_option* pOption,CWnd* pParent /*=NULL*/)
	: CDialog(CDlgOption::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgOption)
	//}}AFX_DATA_INIT
	m_pOption = pOption;
}


void CDlgOption::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgOption)
	DDX_Control(pDX, ED_hash, m_ED_hash);
	DDX_Control(pDX, LB_xml, m_LB_xml);
	DDX_Control(pDX, CB_exit, m_CB_exit);
	DDX_Control(pDX, CB_ui_preview, m_CB_ui_preview);
	DDX_Control(pDX, ED_xml_blg, m_ED_xml_blg);
	DDX_Control(pDX, SL_hex, m_SL_hex);
	DDX_Control(pDX, CB_virtual_dat, m_CB_virtual_dat);
	DDX_Control(pDX, CB_preload_plugins, m_CB_preload_plugins);
	DDX_Control(pDX, ED_def_folder, m_ED_def_folder);
	DDX_Control(pDX, ED_lot, m_ED_lot);
	DDX_Control(pDX, CB_sidebar, m_CB_sidebar);
	DDX_Control(pDX, CB_loading_mode, m_CB_loading_mode);
	DDX_Control(pDX, ED_prop, m_ED_prop);
	DDX_Control(pDX, CB_autofill, m_CB_autofill);
	DDX_Control(pDX, CB_save, m_CB_save);
	DDX_Control(pDX, ED_sc4, m_ED_sc4);
	DDX_Control(pDX, CB_autoload, m_CB_autoload);
	DDX_Control(pDX, PB_browse, m_PB_browse);
	DDX_Control(pDX, ED_local, m_ED_local);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgOption, CDialog)
	//{{AFX_MSG_MAP(CDlgOption)
	ON_BN_CLICKED(PB_browse, OnBrowse)
	ON_BN_CLICKED(PB_browse_sc4, OnBrowseSc4)
	ON_BN_CLICKED(PB_browse_prop, OnBrowseProp)
	ON_BN_CLICKED(PB_browse_lot, OnBrowseLot)
	ON_BN_CLICKED(PB_browse_def_folder, OnBrowseDefFolder)
	ON_BN_CLICKED(PB_browse_xml_blg, OnBrowseXmlBlg)
	ON_BN_CLICKED(PB_xml_add, OnXmlAdd)
	ON_BN_CLICKED(PB_xml_remove, OnXmlRemove)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgOption message handlers

BOOL CDlgOption::OnInitDialog() 
{
	CDialog::OnInitDialog();
		
	m_CB_autoload.SetCheck(m_pOption->autoload);
	m_ED_local.SetWindowText(m_pOption->local);
  m_ED_lot.SetWindowText(m_pOption->lot);
	m_ED_sc4.SetWindowText(m_pOption->sc4);
  m_ED_prop.SetWindowText(m_pOption->FPRdir);
  m_ED_def_folder.SetWindowText(m_pOption->def_folder);  
  m_ED_xml_blg.SetWindowText(m_pOption->building_tweaker);
  m_CB_save.SetCheck(m_pOption->asksave);
  m_CB_autofill.SetCheck(m_pOption->autofill);
  m_CB_loading_mode.SetCheck(!m_pOption->loading_mode);
  m_CB_sidebar.SetCheck(m_pOption->sidebar);
  m_CB_preload_plugins.SetCheck(m_pOption->preload_plugins);
  m_CB_virtual_dat.SetCheck(m_pOption->virtual_dat);
  m_CB_ui_preview.SetCheck(m_pOption->ui_preview);
  m_CB_exit.SetCheck(m_pOption->prompt_exit);
  
  CString csTmp;
  csTmp.Format("%d",m_pOption->hash);
  m_ED_hash.SetWindowText(csTmp);
  
  for (int iX = 0; iX < m_pOption->properties.GetSize(); iX++)
    m_LB_xml.AddString(m_pOption->properties.GetAt(iX));

	m_SL_hex.SetRange(1, 20);
	m_SL_hex.SetPos(m_pOption->hex_editor);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgOption::OnBrowse() 
{
	CXFileDialog Dlg(TRUE);
	if (Dlg.DoModal()==IDOK) m_ED_local.SetWindowText(Dlg.GetPathName());	
}

void CDlgOption::OnBrowseLot() 
{
	CXFileDialog Dlg(TRUE);
	if (Dlg.DoModal()==IDOK) m_ED_lot.SetWindowText(Dlg.GetPathName());		
}


void CDlgOption::OnBrowseXmlBlg() 
{
	CXFileDialog Dlg(TRUE);
	if (Dlg.DoModal()==IDOK) m_ED_xml_blg.SetWindowText(Dlg.GetPathName());			
}


void CDlgOption::OnBrowseSc4() 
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

void CDlgOption::OnBrowseProp() 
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
		m_ED_prop.SetWindowText(path);
	}
}

void CDlgOption::OnBrowseDefFolder() 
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
		m_ED_def_folder.SetWindowText(path);
	}	
}


void CDlgOption::OnOK() 
{
	m_pOption->autoload= m_CB_autoload.GetCheck();
  m_pOption->asksave = m_CB_save.GetCheck();
  m_pOption->autofill = m_CB_autofill.GetCheck();
  m_pOption->loading_mode = !m_CB_loading_mode.GetCheck();
  m_pOption->sidebar = m_CB_sidebar.GetCheck();
  m_pOption->preload_plugins = m_CB_preload_plugins.GetCheck();
  m_pOption->virtual_dat = m_CB_virtual_dat.GetCheck();
  m_pOption->ui_preview = m_CB_ui_preview.GetCheck();
  m_pOption->prompt_exit = m_CB_exit.GetCheck();
	m_ED_local.GetWindowText(m_pOption->local);
  m_ED_lot.GetWindowText(m_pOption->lot);
	m_ED_sc4.GetWindowText(m_pOption->sc4);
  m_ED_prop.GetWindowText(m_pOption->FPRdir);
  m_ED_def_folder.GetWindowText(m_pOption->def_folder);    
  m_ED_xml_blg.GetWindowText(m_pOption->building_tweaker); 
  
  CString csTmp;
  m_ED_hash.GetWindowText(csTmp);
  m_pOption->hash = atoi(csTmp);

  m_pOption->hex_editor = m_SL_hex.GetPos();

  if (!m_pOption->FPRdir.IsEmpty() && m_pOption->FPRdir[m_pOption->FPRdir.GetLength()-1]!='\\')
    m_pOption->FPRdir += '\\';

   if (!m_pOption->sc4.IsEmpty() && m_pOption->sc4[m_pOption->sc4.GetLength()-1]!='\\')
    m_pOption->sc4 += '\\';

   if (!m_pOption->def_folder.IsEmpty() && m_pOption->def_folder[m_pOption->def_folder.GetLength()-1]!='\\')
    m_pOption->def_folder += '\\';
	

   
   m_pOption->properties.RemoveAll();
   for (int iX = 0; iX < m_LB_xml.GetCount(); iX++)  
   {
     m_LB_xml.GetText(iX,csTmp);  
     m_pOption->properties.Add(csTmp);
   }
 

	CDialog::OnOK();
}



void CDlgOption::OnXmlAdd() 
{
	CDlgProperties dlg;
  if (dlg.DoModal()==IDOK)  
    m_LB_xml.AddString(dlg.m_csXML);  	
}

void CDlgOption::OnXmlRemove() 
{
	int iSel = m_LB_xml.GetCurSel();
  if (iSel != LB_ERR)
  {
    if (AfxMessageBox("Are you sure ?",MB_YESNO)==IDYES)
      m_LB_xml.DeleteString(iSel);
  }	
}
