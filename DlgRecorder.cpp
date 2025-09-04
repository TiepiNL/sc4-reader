//////////////////////////////////////////////////////////////////////
///////                                                        ///////
///////    Patch Manager dialog                                ///////
///////                                                        ///////
///////                                                        ///////
//////////////////////////////////////////////////////////////////////
// Resource ID : IDD_RECORDER
// DlgRecorder.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "DlgPatchInfo.h"
#include "DlgRecorder.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgRecorder dialog


CDlgRecorder::CDlgRecorder(CSave *pSave, CWnd* pParent /*=NULL*/)
	: CDialog(CDlgRecorder::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgRecorder)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pSave = pSave;
}


void CDlgRecorder::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgRecorder)
	DDX_Control(pDX, PB_create, m_PB_create);
	DDX_Control(pDX, PB_remove, m_PB_remove);
	DDX_Control(pDX, LC_list, m_LC_list);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgRecorder, CDialog)
	//{{AFX_MSG_MAP(CDlgRecorder)
	ON_BN_CLICKED(PB_remove, OnRemove)
	ON_BN_CLICKED(PB_create, OnCreate)
	ON_BN_CLICKED(PB_convert, OnConvert)
	ON_BN_CLICKED(PB_merge, OnMerge)
	ON_BN_CLICKED(PB_create_date, OnCreateDat)
	ON_BN_CLICKED(PB_dat, OnConvertDat)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgRecorder message handlers

BOOL CDlgRecorder::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CRect rect;
	m_LC_list.GetClientRect(&rect);
	int nColIntervalI = rect.Width()/6; 	
	  
	m_LC_list.InsertColumn(0, _T("Entry"));
	m_LC_list.InsertColumn(1, _T("Group"));
  m_LC_list.InsertColumn(2, _T("Num"));
	m_LC_list.SetColumnWidth(0, nColIntervalI*4);							  
	m_LC_list.SetColumnWidth(1, nColIntervalI);  		
  m_LC_list.SetColumnWidth(2, nColIntervalI);  	
  
  if (!m_pSave)
  {
    m_PB_remove.EnableWindow(FALSE);
    m_PB_create.EnableWindow(FALSE);
  }

  ListView_SetExtendedListViewStyle(m_LC_list.m_hWnd,LVS_EX_FULLROWSELECT);	  
	
  Display();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgRecorder::Display()
{
  _entry   *pEntry;
 	LVITEM   lvi;
  POSITION pos,oldPos;
  CString  csPreview;    

  if (!m_pSave) return;

  m_pSave->CleanRecord();
  for (pos = m_pSave->m_aRecorded.GetHeadPosition(); pos;)
  {
    oldPos = pos;
    pEntry = &m_pSave->m_aRecorded.GetNext(pos);

  	csPreview = GetPreview(pEntry->flag);		

    if (pEntry->flag == FLG_EQZB) 
    {
      _examplar Data;			
			Data.ExemplarDecode(pEntry);
      csPreview = Data.csName;
    }
		
		lvi.mask     = LVIF_TEXT | LVIF_PARAM;
		lvi.iItem    = m_LC_list.GetItemCount();
		lvi.iSubItem = 0;  
		lvi.pszText  = (LPSTR)(LPCSTR)csPreview;
		lvi.iImage   = 0;      
		lvi.lParam   = (long)oldPos;
		int iIdx = m_LC_list.InsertItem(&lvi);  	      	 
        
		csPreview = GetNameFromTypeID(pEntry->GetType());
		m_LC_list.SetItemText(iIdx,1,csPreview);          
		
		csPreview.Format("%d",pEntry->order);
		m_LC_list.SetItemText(iIdx,2,csPreview);               
  }
}

void CDlgRecorder::OnRemove() 
{
  if (!m_pSave) return;

  POSITION posLC = m_LC_list.GetFirstSelectedItemPosition();
	while (posLC)  
	{	
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_list.GetNextSelectedItem(posLC);	
		m_LC_list.GetItem(&lvi);
    m_LC_list.DeleteItem(lvi.iItem);
		m_pSave->m_aRecorded.RemoveAt((POSITION)lvi.lParam);	
    posLC = m_LC_list.GetFirstSelectedItemPosition();
  }	
}

static char BASED_CODE szFilter[] = "RPatch Files (*.kbi)|*.kbi|All Files (*.*)|*.*||";
static char BASED_CODE szFilterDat[] = "DAT Files (*.dat)|*.dat|All Files (*.*)|*.*||";
void CDlgRecorder::OnCreate() 
{
  CString csInfo;
  
  CDlgPatchInfo DlgInfo;
  if (DlgInfo.DoModal()==IDOK)
    csInfo = DlgInfo.m_ED_info;
  
  CXFileDialog dlg(FALSE,"kbi",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter); 
  if (dlg.DoModal()==IDCANCEL) return;
  
  m_pSave->SaveRecord(dlg.GetPathName(),csInfo,NULL);
}

void CDlgRecorder::OnCreateDat() 
{
	CString csInfo;
  CXFileDialog dlg(FALSE,"dat",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilterDat); 
  if (dlg.DoModal()==IDCANCEL) return;
  
  m_pSave->SaveDat(dlg.GetPathName(),csInfo,NULL);
}


void CDlgRecorder::OnConvert() 
{
  CString csInfo;
	CXFileDialog dlg(TRUE,"kbi",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter); 
  if (dlg.DoModal()==IDCANCEL) return;
  
  CSave * pSave = new CSave(dlg.GetPathName(),NULL);
  pSave->ReadPatch(dlg.GetPathName());

  CDlgPatchInfo DlgInfo;
  if (DlgInfo.DoModal()==IDOK)
    csInfo = DlgInfo.m_ED_info;

  switch (pSave->SaveRecord(dlg.GetPathName(),csInfo,&pSave->m_aEntries))
  {
    case 1 : AfxMessageBox("RPatch file converted"); break;
    case 0 : AfxMessageBox("Failed to convert the RPatch file"); break;
    default: AfxMessageBox("Unknown error");
  }
  delete pSave;
}

void CDlgRecorder::OnMerge() 
{
  CString csInfo;
	CXFileDialog dlg(TRUE,"kbi",NULL,OFN_ALLOWMULTISELECT| OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter); 
  dlg.m_ofn.lpstrTitle = "Open (multiple selection allowed)";
  if (dlg.DoModal()==IDCANCEL) return;
  
  CSave * pSave = new CSave(NULL,NULL);
	POSITION pos = dlg.GetStartPosition();
  while (pos)
  {
    pSave->ReadPatch(dlg.GetNextPathName(pos));
  }

  CXFileDialog DlgSave(FALSE,"kbi",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter); 
  if (DlgSave.DoModal()==IDCANCEL) return;
  
  CDlgPatchInfo DlgInfo;
  if (DlgInfo.DoModal()==IDOK)
    csInfo = DlgInfo.m_ED_info;

  switch (pSave->SaveRecord(DlgSave.GetPathName(),csInfo,&pSave->m_aEntries))
  {    
    case 1 : AfxMessageBox("RPatch files merged"); break;
    case 0 : AfxMessageBox("Failed to convert the RPatch file"); break;
    default: AfxMessageBox("Unknown error");
  }

  delete pSave;
}


void CDlgRecorder::OnConvertDat() 
{
  CString csInfo;
	CXFileDialog dlg(TRUE,"kbi",NULL,OFN_ALLOWMULTISELECT| OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter); 
  dlg.m_ofn.lpstrTitle = "Open (multiple selection allowed)";
  if (dlg.DoModal()==IDCANCEL) return;
  
  CSave * pSave = new CSave(NULL,NULL);
	POSITION pos = dlg.GetStartPosition();
  while (pos)
  {
    pSave->ReadPatch(dlg.GetNextPathName(pos));
  }	

  CXFileDialog DlgSave(FALSE,"dat",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilterDat); 
  if (DlgSave.DoModal()==IDCANCEL) return;
    
  pSave->ReIndex();
  switch (pSave->SaveDat(DlgSave.GetPathName(),csInfo,&pSave->m_aEntries))
  {    
    case 1 : AfxMessageBox("kbi files converted"); break;
    case 0 : AfxMessageBox("Failed to convert the kbi file"); break;
    default: AfxMessageBox("Unknown error");
  }

  delete pSave;

}
