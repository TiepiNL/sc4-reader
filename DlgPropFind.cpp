//////////////////////////////////////////////////////////////////////
///////                                                        ///////
///////    'Find a property' dialog                            ///////
///////                                                        ///////
///////                                                        ///////
//////////////////////////////////////////////////////////////////////
// Resource ID : IDD_EX_PROP_SEARCH
// DlgPropFind.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "common.h"
#include "ModDialog.h"
#include "DlgPropFind.h"
#include "dlgpropedit.h"
#include "TreePropertiesFrame.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgPropFind dialog

IMPLEMENT_DYNAMIC(CDlgPropFind, CModDialog)


CDlgPropFind::CDlgPropFind(CReaderDoc *pDoc, CWnd* pParent /*=NULL*/, int iTypeScreen)
	: CModDialog(CDlgPropFind::IDD,WM_USER_FILTER_EX,NULL, pParent)
{
	//{{AFX_DATA_INIT(CDlgPropFind)
	//}}AFX_DATA_INIT
  m_pDoc = pDoc;
  m_iSortCol    = 0;
  m_iSortAsc    = -1;
  m_dwValue     = 0;
  m_pExemplar   = NULL;
  m_pSave       = NULL;
  m_iTypeScreen = iTypeScreen;

}


void CDlgPropFind::DoDataExchange(CDataExchange* pDX)
{
	CModDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgPropFind)
	DDX_Control(pDX, BT_help, m_BT_help);
	DDX_Control(pDX, ST_found, m_ST_found);
	DDX_Control(pDX, LC_value, m_LC_value);
	DDX_Control(pDX, ED_name_value, m_ED_name_value);
	DDX_Control(pDX, CB_name, m_CB_name);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgPropFind, CModDialog)
	//{{AFX_MSG_MAP(CDlgPropFind)
	ON_WM_SIZE()
	ON_BN_CLICKED(PB_find, OnFind)
	ON_CBN_SELCHANGE(CB_name, OnSelchangename)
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
	ON_BN_CLICKED(BT_help, OnHelp)
	ON_COMMAND(ID_MENU_RECORD, OnMenuRecord)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgPropFind message handlers

BOOL CDlgPropFind::OnInitDialog() 
{
	CModDialog::OnInitDialog();
  
  CRect rect;
  m_LC_value.GetClientRect(&rect);
  int nColIntervalI = rect.Width()/6; 	
	  
	m_LC_value.InsertColumn(0, _T("Number"));
	m_LC_value.InsertColumn(1, _T("Exemplar"));
  m_LC_value.InsertColumn(2, _T("Value"));
	m_LC_value.SetColumnWidth(0, nColIntervalI);							  
	m_LC_value.SetColumnWidth(1, nColIntervalI*3);  		
  m_LC_value.SetColumnWidth(2, nColIntervalI*2); 

	SetIcon(::LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_EX)),0);

  m_CB_name.SetItemData(m_CB_name.AddString("## Unknown ##"),0);
  m_ED_name_value.SetReadOnly(TRUE);
   
   POSITION pos,pos2;
   _property_group *pGroup;
   _property_name *pName;

  for (pos = g_aProperties.GetHeadPosition(); pos;) 
 	{
    pGroup = &g_aProperties.GetNext(pos);   
    for (pos2 = pGroup->properties.GetHeadPosition(); pos2;)     
    {
      pName = &pGroup->properties.GetNext(pos2);
      m_CB_name.SetItemData(m_CB_name.AddString(pName->name),(long)pName->id);			          
    }
  }
     
  m_BT_help.SetIcon(::LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_inter)));

  m_CB_name.SetCurSel(0);

  ListView_SetExtendedListViewStyle(m_LC_value.m_hWnd,LVS_EX_FULLROWSELECT);	  
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgPropFind::Show()
{
  BOOL bIsVisible = FALSE;
  if (m_hWnd)
    bIsVisible = IsWindowVisible();
  CModDialog::Show();
  if (!bIsVisible)
    m_CB_name.SetFocus();
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
static int CALLBACK CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
  CDlgPropFind* pDlg = (CDlgPropFind*)lParamSort;
  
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
      {
        CString csTmp1,csTmp2;
        _examplar_prop *pProp1,*pProp2;
        pProp1  = pEx1->FindProp(pDlg->m_dwValue);	
        pProp2  = pEx2->FindProp(pDlg->m_dwValue);	
        if (pProp1 && pProp2)
        {
          csTmp1 = GetTextFromProp(pProp1);
          csTmp2 = GetTextFromProp(pProp2);
          if (csTmp1 > csTmp2) return -1*pDlg->m_iSortAsc;
    	    if (csTmp1 < csTmp2) return 1*pDlg->m_iSortAsc;
	        else return 0;
        }
      }

  }
  return 0;
 /* else
  {
    CString  csTmp1,csTmp2;
    int      iRel;
    
    csTmp1 = pDlg->m_LC_value.GetItemText(lParam1,pDlg->m_iSortCol);
    csTmp2 = pDlg->m_LC_value.GetItemText(lParam2,pDlg->m_iSortCol);  
    iRel   = strcmp(csTmp1,csTmp2);
    return iRel;
  }*/
} 


void CDlgPropFind::OnColumnclickvalue(NMHDR* pNMHDR, LRESULT* pResult) 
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

void CDlgPropFind::OnSelchangename() 
{
  CString csTmp;
	int iIdx = m_CB_name.GetCurSel();
	if (iIdx != -1)
	{
		DWORD dwType = m_CB_name.GetItemData(iIdx);		
    m_CB_name.GetWindowText(csTmp);
    m_ED_name_value.SetReadOnly(csTmp!="## Unknown ##");
		csTmp.Format("0x%08X",dwType);
		m_ED_name_value.SetWindowText(csTmp);
	}	
}

void CDlgPropFind::OnSize(UINT nType, int cx, int cy) 
{
	CModDialog::OnSize(nType, cx, cy);
	
	if (m_LC_value.m_hWnd)
    m_LC_value.SetWindowPos(NULL,0,0,cx-27,cy-100,SWP_NOMOVE|SWP_NOZORDER);	
	
}

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////

void CDlgPropFind::OnFind() 
{
  CString csTmp;
  int     iX,iData,iFound(0); 	
  char    *stopstring;
  LVITEM	lvi;
  POSITION pos,oldPos;
  _examplar *pEx;
  _entry    *pEntry;
  _examplar_prop *pProp;

  m_pExemplar = (m_iTypeScreen==0)?&m_pDoc->GetSave()->m_aExemplar:&m_pDoc->GetSave()->m_aCohort;  
  m_pSave = m_pDoc->GetSave();

  if (!m_pSave || !m_pExemplar) return;

	m_ED_name_value.GetWindowText(csTmp);
	
  iX = csTmp.Find("x");	// if x , base 16 else base 10
  if (iX != -1)
	{
			csTmp = csTmp.Right(csTmp.GetLength()-iX-1);
			m_dwValue = strtoul(csTmp,&stopstring,16);
	}
	else	
			m_dwValue = strtoul(csTmp,&stopstring,10);
	
  m_LC_value.DeleteAllItems();    
  for (pos = m_pExemplar->GetHeadPosition(),iData = 0; pos; iData++)
  {
    oldPos = pos;
    pEx    = &m_pExemplar->GetNext(pos);
    pProp  = pEx->FindProp(m_dwValue);	
    if (pProp && pProp->dwDesc == m_dwValue)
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
      csTmp = GetTextFromProp(pProp);
      m_LC_value.SetItemText(iIdx,2,csTmp);     
      iFound++;			
    }
  }
  csTmp.Format("%d properties found",iFound);
  m_ST_found.SetWindowText(csTmp);
}


////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////

void CDlgPropFind::OnRclickvalue(NMHDR* pNMHDR, LRESULT* pResult) 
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
void CDlgPropFind::OnMenuSync() 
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
    SyncProp.dwProp = m_dwValue;
		m_pParent->SendMessage(WM_USER_FILTER_EX,2,(long)&SyncProp);
	}		
}


void CDlgPropFind::OnUpdateMenuSync(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_LC_value.GetSelectedCount()==1);	
}

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////

void CDlgPropFind::OnMenuDelete() 
{
  LVITEM   lvi;
  POSITION posLC = m_LC_value.GetFirstSelectedItemPosition();

  if (!posLC) return;
	if (AfxMessageBox("Do you want to DELETE this property from selected exemplars/cohorts ?",MB_ICONWARNING|MB_YESNO)==IDNO)
    return;
  
  CString     csTmp;   
  _examplar   *pEx;
  _examplar_prop *pProp;
  POSITION    pos,oldPos;
  BOOL        bFind;

  lvi.mask     = LVIF_PARAM;		
  while (posLC)
  {        	      
     bFind = FALSE;
	   lvi.iItem    =  m_LC_value.GetNextSelectedItem(posLC);	
	   m_LC_value.GetItem(&lvi);	
     pEx  = (_examplar*)lvi.lParam;   
     for (pos = pEx->aExamplar.GetHeadPosition(); pos;)
     {
       oldPos = pos;
       pProp  = &pEx->aExamplar.GetNext(pos);
       if (pProp->dwDesc == m_dwValue)
       {
         pEx->aExamplar.RemoveAt(oldPos);
         bFind = TRUE;
       }
     }     
     if (bFind)
      m_pSave->RebuildExemplar(pEx);     
  }		   
  OnFind();
}

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////

void CDlgPropFind::OnMenuEdit() 
{
  CString  csTmp;
  POSITION posLC;
	posLC = m_LC_value.GetFirstSelectedItemPosition();
  if (posLC)
	{	   
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_value.GetNextSelectedItem(posLC);	
		m_LC_value.GetItem(&lvi);	

    _examplar_prop Prop,*pProp;		
    _examplar      *pEx = (_examplar*)lvi.lParam;     
    _property_name *pPropName = GetPropertyFromDesc(m_dwValue);        
    Prop = *pEx->FindProp(m_dwValue);
    
    CDlgPropEdit dlg(pEx->csName,&Prop,FALSE);
    if (dlg.DoModal()==IDOK)
		{	
       posLC = m_LC_value.GetFirstSelectedItemPosition();
       while (posLC)
       {        	      
		      lvi.iItem    =  m_LC_value.GetNextSelectedItem(posLC);	
		      m_LC_value.GetItem(&lvi);	
          pEx  = (_examplar*)lvi.lParam;     
          pProp= pEx->FindProp(m_dwValue);
          *pProp = Prop;
          m_pSave->RebuildExemplar(pEx);
          csTmp = GetTextFromProp(pProp);
          m_LC_value.SetItemText(lvi.iItem,2,csTmp);     
       }		   
		}
	}	
}

void CDlgPropFind::OnDblclkvalue(NMHDR* pNMHDR, LRESULT* pResult) 
{
	OnMenuEdit();
	*pResult = 0;
}


////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
void CDlgPropFind::OnDel() 
{
  OnMenuDelete();	
}

void CDlgPropFind::OnEdit() 
{
	OnMenuEdit();	
}

void CDlgPropFind::OnSync() 
{
	OnMenuSync();	
}

void CDlgPropFind::OnHelp() 
{
  DWORD dwID = 0;
  int iIdx = m_CB_name.GetCurSel();
  if (iIdx != -1)
    dwID = m_CB_name.GetItemData(iIdx);
	
  CTreePropertiesFrame * pFrame = new CTreePropertiesFrame(this);
  pFrame->Show();
  pFrame->SetSelectMenu();
  if (dwID)
    pFrame->Select(dwID);       
  dwID = pFrame->DoModal(this);   
	
  if (dwID)
  {
    _property_name* pPropSel = GetPropertyFromDesc(dwID);
    if (pPropSel)
    {
       m_CB_name.SelectString(-1,pPropSel->name);
       OnSelchangename();
    }
  }
}

BOOL CDlgPropFind::PreTranslateMessage(MSG* pMsg) 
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

void CDlgPropFind::OnMenuRecord() 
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
