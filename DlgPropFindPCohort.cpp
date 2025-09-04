
//////////////////////////////////////////////////////////////////////
///////                                                        ///////
///////    'Find parent cohort' dialog                            ///////
///////                                                        ///////
///////                                                        ///////
//////////////////////////////////////////////////////////////////////
// Resource ID : IDD_EX_PROP_SEARCH_PCOHORT
// DlgPropFindPCohort.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "common.h"
#include "ModDialog.h"
#include "DlgPropFindPCohort.h"
#include "DlgChooseCohort.h"
#include "TreePropertiesFrame.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgPropFindPCohort dialog

IMPLEMENT_DYNAMIC(CDlgPropFindPCohort, CModDialog)


CDlgPropFindPCohort::CDlgPropFindPCohort(CReaderDoc *pDoc, CWnd* pParent /*=NULL*/, int iTypeScreen)
	: CModDialog(CDlgPropFindPCohort::IDD,WM_USER_FILTER_EX,NULL, pParent)
{
	//{{AFX_DATA_INIT(CDlgPropFindPCohort)
	//}}AFX_DATA_INIT
  m_pDoc = pDoc;
  m_iSortCol    = 0;
  m_iSortAsc    = -1;
  m_dwType      = 0;
  m_dwGroup     = 0;
  m_dwInstance  = 0;
  m_pExemplar   = NULL;
  m_pSave       = NULL;
  m_iTypeScreen = iTypeScreen;

}


void CDlgPropFindPCohort::DoDataExchange(CDataExchange* pDX)
{
	CModDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgPropFindPCohort)	
	DDX_Control(pDX, ST_found, m_ST_found);
	DDX_Control(pDX, LC_value, m_LC_value);
	DDX_Control(pDX, ED_name_type, m_ED_name_type);	
  DDX_Control(pDX, ED_name_group, m_ED_name_group);	
  DDX_Control(pDX, ED_name_instance, m_ED_name_instance);	
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgPropFindPCohort, CModDialog)
	//{{AFX_MSG_MAP(CDlgPropFindPCohort)
	ON_WM_SIZE()
	ON_BN_CLICKED(PB_find, OnFind)	
	ON_NOTIFY(NM_RCLICK, LC_value, OnRclickvalue)
  ON_COMMAND(ID_MENU_SYNC, OnMenuSync)
	ON_NOTIFY(LVN_COLUMNCLICK, LC_value, OnColumnclickvalue)
	ON_UPDATE_COMMAND_UI(ID_MENU_SYNC, OnUpdateMenuSync)
	ON_COMMAND(ID_MENU_EDIT, OnMenuEdit)
	ON_NOTIFY(NM_DBLCLK, LC_value, OnDblclkvalue)
	ON_COMMAND(ID_MENU_DELETE, OnMenuDelete)
	ON_BN_CLICKED(PB_del, OnDel)
	ON_BN_CLICKED(PB_edit, OnEdit)
	ON_BN_CLICKED(PB_sync, OnSync)	
	ON_COMMAND(ID_MENU_RECORD, OnMenuRecord)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgPropFindPCohort message handlers

BOOL CDlgPropFindPCohort::OnInitDialog() 
{
	CModDialog::OnInitDialog();
  
  CRect rect;
  m_LC_value.GetClientRect(&rect);
  int nColIntervalI = rect.Width()/7; 	
	  
	m_LC_value.InsertColumn(0, _T("Number"));
	m_LC_value.InsertColumn(1, _T("Exemplar"));
  m_LC_value.InsertColumn(2, _T("Cohort Type"));
  m_LC_value.InsertColumn(3, _T("Cohort Group"));
  m_LC_value.InsertColumn(4, _T("Cohort Instance"));
	m_LC_value.SetColumnWidth(0, nColIntervalI);							  
	m_LC_value.SetColumnWidth(1, nColIntervalI*3);  		
  m_LC_value.SetColumnWidth(2, nColIntervalI); 
  m_LC_value.SetColumnWidth(3, nColIntervalI); 
  m_LC_value.SetColumnWidth(4, nColIntervalI); 

	SetIcon(::LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_EX)),0);          

  ListView_SetExtendedListViewStyle(m_LC_value.m_hWnd,LVS_EX_FULLROWSELECT);	  
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
static int CALLBACK CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
  CDlgPropFindPCohort* pDlg = (CDlgPropFindPCohort*)lParamSort;
  
  _examplar * pEx1= (_examplar *)lParam1;
  _examplar * pEx2= (_examplar *)lParam2;

  switch (pDlg->m_iSortCol)
  {
    case 0 :
      {
        int iOrder1(0),iOrder2(0);
        if (pEx1->entry) iOrder1 = pEx1->entry->order;
        if (pEx2->entry) iOrder2 = pEx2->entry->order;
      
        if (iOrder1 > iOrder2) return -1*pDlg->m_iSortAsc;
        else if (iOrder1  < iOrder2) return 1*pDlg->m_iSortAsc;
        else return 0;
      }
    case 1:
      if (pEx1->csName > pEx2->csName) return -1*pDlg->m_iSortAsc;
	    if (pEx1->csName < pEx2->csName) return 1*pDlg->m_iSortAsc;
	    else return 0;
    case 2:      
      if (pEx1->dwParentCohort[0] > pEx2->dwParentCohort[0])  return -1*pDlg->m_iSortAsc;
      if (pEx1->dwParentCohort[0] < pEx2->dwParentCohort[0])  return 1*pDlg->m_iSortAsc;                
      else return 0;
    case 3:      
      if (pEx1->dwParentCohort[1] > pEx2->dwParentCohort[1])  return -1*pDlg->m_iSortAsc;
      if (pEx1->dwParentCohort[1] < pEx2->dwParentCohort[1])  return 1*pDlg->m_iSortAsc;                
      else return 0;
    case 4:      
      if (pEx1->dwParentCohort[2] > pEx2->dwParentCohort[2])  return -1*pDlg->m_iSortAsc;
      if (pEx1->dwParentCohort[2] < pEx2->dwParentCohort[2])  return 1*pDlg->m_iSortAsc;                
      else return 0;


  }
  return 0;
} 


void CDlgPropFindPCohort::OnColumnclickvalue(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
 	m_iSortCol = pNMListView->iSubItem;
	m_iSortAsc *= -1;
	m_LC_value.SortItems(&CompareFunc,(DWORD)this);
	POSITION posLC = m_LC_value.GetFirstSelectedItemPosition();
	if(posLC)
		m_LC_value.EnsureVisible(m_LC_value.GetNextSelectedItem(posLC),FALSE);

	*pResult = 0;
}

void CDlgPropFindPCohort::OnSize(UINT nType, int cx, int cy) 
{
	CModDialog::OnSize(nType, cx, cy);
	
	if (m_LC_value.m_hWnd)
    m_LC_value.SetWindowPos(NULL,0,0,cx-27,cy-120,SWP_NOMOVE|SWP_NOZORDER);	
	
}

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////

void CDlgPropFindPCohort::OnFind() 
{
  CString csType,csGroup,csInstance,csTmp;
  int     iData,iFound(0); 	  
  LVITEM	lvi;
  POSITION pos,oldPos;
  _examplar *pEx;
  _entry    *pEntry;

  m_pExemplar = (m_iTypeScreen==0)?&m_pDoc->GetSave()->m_aExemplar:&m_pDoc->GetSave()->m_aCohort;  
  m_pSave = m_pDoc->GetSave();

  if (!m_pSave || !m_pExemplar) return;

	m_ED_name_type.GetWindowText(csType);
  m_ED_name_group.GetWindowText(csGroup);
  m_ED_name_instance.GetWindowText(csInstance);
	
  m_dwType = TextToDWORD(csType);  
  m_dwGroup = TextToDWORD(csGroup);  
  m_dwInstance = TextToDWORD(csInstance);  
	
  m_LC_value.DeleteAllItems();    
  for (pos = m_pExemplar->GetHeadPosition(),iData = 0; pos; iData++)
  {
    oldPos = pos;
    pEx    = &m_pExemplar->GetNext(pos);    
    if ((pEx->dwParentCohort[0] == m_dwType || csType.IsEmpty()) && 
        (pEx->dwParentCohort[1] == m_dwGroup || csGroup.IsEmpty()) && 
        (pEx->dwParentCohort[2] == m_dwInstance || csInstance.IsEmpty()))
    {
      csTmp.Empty();
      if (pEx->entry)
      {
        pEntry = pEx->entry;
        csTmp.Format("%d",pEntry->order);
      }      
      lvi.mask     = LVIF_TEXT | LVIF_PARAM;
			lvi.iItem    = m_LC_value.GetItemCount();
			lvi.iSubItem = 0;  				
			lvi.iImage   = 0;      
			lvi.lParam   = (long)pEx;				
			lvi.pszText  = (LPSTR)(LPCSTR)csTmp;
			int iIdx = m_LC_value.InsertItem(&lvi);    
			     			
			m_LC_value.SetItemText(iIdx,1,pEx->csName);       
      csTmp.Format("0x%08X",pEx->dwParentCohort[0]);
      m_LC_value.SetItemText(iIdx,2,csTmp);     
      csTmp.Format("0x%08X",pEx->dwParentCohort[1]);
      m_LC_value.SetItemText(iIdx,3,csTmp);     
      csTmp.Format("0x%08X",pEx->dwParentCohort[2]);
      m_LC_value.SetItemText(iIdx,4,csTmp);     
      iFound++;			
    }
  }
  csTmp.Format("%d exemplars found",iFound);
  m_ST_found.SetWindowText(csTmp);
}


////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////

void CDlgPropFindPCohort::OnRclickvalue(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CPoint point;
	GetCursorPos(&point); 
	CMenu Menu;		
	Menu.LoadMenu(IDR_PROPFIND);
	
	CMenu* popup = Menu.GetSubMenu(0);
	popup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this, NULL); 
  
	*pResult = 0;
}

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
void CDlgPropFindPCohort::OnMenuSync() 
{	
	POSITION posLC = m_LC_value.GetFirstSelectedItemPosition();
	if (posLC)
	{	   
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_value.GetNextSelectedItem(posLC);	
		m_LC_value.GetItem(&lvi);	
    _sync_prop SyncProp;
    SyncProp.pEx    = (void*)lvi.lParam;
    SyncProp.dwProp = 0;
		m_pParent->SendMessage(WM_USER_FILTER_EX,2,(long)&SyncProp);
	}		
}


void CDlgPropFindPCohort::OnUpdateMenuSync(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_LC_value.GetSelectedCount()==1);	
}

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////

void CDlgPropFindPCohort::OnMenuDelete() 
{
  LVITEM   lvi;
  POSITION posLC = m_LC_value.GetFirstSelectedItemPosition();

  if (!posLC) return;
	if (AfxMessageBox("Do you want to SET TO ZERO the parent cohort from selected exemplars/cohorts ?",MB_ICONWARNING|MB_YESNO)==IDNO)
    return;
  
  CString     csTmp;   
  _examplar   *pEx;  

  lvi.mask     = LVIF_PARAM;		
  while (posLC)
  {        	           
	   lvi.iItem    =  m_LC_value.GetNextSelectedItem(posLC);	
	   m_LC_value.GetItem(&lvi);	
     pEx  = (_examplar*)lvi.lParam;   
     pEx->dwParentCohort[0] = pEx->dwParentCohort[1] = pEx->dwParentCohort[2] = 0;     
     m_pSave->RebuildExemplar(pEx);     
  }		   
  OnFind();
}

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////

void CDlgPropFindPCohort::OnMenuEdit() 
{
  CString  csTmp;
  POSITION posLC;
  DWORD    dwType,dwGroup,dwInstance;
	posLC = m_LC_value.GetFirstSelectedItemPosition();
  if (posLC)
	{	   
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_value.GetNextSelectedItem(posLC);	
		m_LC_value.GetItem(&lvi);	

    _examplar      *pEx = (_examplar*)lvi.lParam;     
        
    CDlgChooseCohort dlg(pEx);
    if (dlg.DoModal()==IDOK)
		{	
       dwType = pEx->dwParentCohort[0];
       dwGroup = pEx->dwParentCohort[1];
       dwInstance = pEx->dwParentCohort[2];
       posLC = m_LC_value.GetFirstSelectedItemPosition();
       while (posLC)
       {        	      
		      lvi.iItem    =  m_LC_value.GetNextSelectedItem(posLC);	
		      m_LC_value.GetItem(&lvi);	
          pEx  = (_examplar*)lvi.lParam;     
          pEx->dwParentCohort[0] = dwType;          
          pEx->dwParentCohort[1] = dwGroup;
          pEx->dwParentCohort[2] = dwInstance;
          m_pSave->RebuildExemplar(pEx);
          
          csTmp.Format("0x%08X",pEx->dwParentCohort[0]);
          m_LC_value.SetItemText(lvi.iItem,2,csTmp);    
          csTmp.Format("0x%08X",pEx->dwParentCohort[1]);
          m_LC_value.SetItemText(lvi.iItem,3,csTmp);    
          csTmp.Format("0x%08X",pEx->dwParentCohort[2]);
          m_LC_value.SetItemText(lvi.iItem,4,csTmp);     
       }		   
		}
	}	
}

void CDlgPropFindPCohort::OnDblclkvalue(NMHDR* pNMHDR, LRESULT* pResult) 
{
	OnMenuEdit();
	*pResult = 0;
}


////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
void CDlgPropFindPCohort::OnDel() 
{
  OnMenuDelete();	
}

void CDlgPropFindPCohort::OnEdit() 
{
	OnMenuEdit();	
}

void CDlgPropFindPCohort::OnSync() 
{
	OnMenuSync();	
}

BOOL CDlgPropFindPCohort::PreTranslateMessage(MSG* pMsg) 
{
  if (pMsg->message == WM_KEYDOWN)
  {
    if (pMsg->wParam == VK_F2)
    {
      OnMenuEdit();
      return 1;
    }
    if (pMsg->wParam == 'A' && IsCTRLpressed())
    {
      int iCount = m_LC_value.GetItemCount();
      for (int iItem = 0; iItem < iCount; iItem++)
        m_LC_value.SetItemState(iItem, LVIS_SELECTED, LVIS_SELECTED);
      return 1;
    }
    if (pMsg->wParam == VK_RETURN)
    {
      OnFind();
      return 1;
    }
  }

  
	return CModDialog::PreTranslateMessage(pMsg);
}

void CDlgPropFindPCohort::OnMenuRecord() 
{
  LVITEM   lvi;
  POSITION posLC = m_LC_value.GetFirstSelectedItemPosition();

  if (!posLC) return;
	
  _examplar   *pEx;  
  
  lvi.mask     = LVIF_PARAM;		
  while (posLC)
  {        	      
	   lvi.iItem    =  m_LC_value.GetNextSelectedItem(posLC);	
	   m_LC_value.GetItem(&lvi);	
     pEx  = (_examplar*)lvi.lParam;  
     if (pEx && pEx->entry)             
        m_pSave->m_aRecorded.AddTail(*pEx->entry);     
  }			
}
