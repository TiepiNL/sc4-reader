// FormEffMain.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "FormEffMain.h"
#include "TabEffS1.h"
#include "TabEffS2.h"
#include "TabEffS5.h"
#include "TabEffS12.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormEffMain

IMPLEMENT_DYNCREATE(CFormEffMain, CFormView)

CFormEffMain::CFormEffMain()
	: CFormView(CFormEffMain::IDD)
{
	//{{AFX_DATA_INIT(CFormEffMain)
	//}}AFX_DATA_INIT
  m_iCX = m_iCY = 0;    
  m_pDoc = NULL; 
  m_pSelected = NULL;
}

CFormEffMain::~CFormEffMain()
{
}

void CFormEffMain::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormEffMain)
	DDX_Control(pDX, LC_dir, m_LC_dir);
	DDX_Control(pDX, TC_tab, m_TC_tab);
	DDX_Control(pDX, LC_index, m_LC_index);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormEffMain, CFormView)
	//{{AFX_MSG_MAP(CFormEffMain)
	ON_WM_SIZE()
	ON_NOTIFY(LVN_ITEMCHANGED, LC_index, OnItemchangedindex)
	ON_NOTIFY(LVN_ITEMCHANGED, LC_dir, OnItemchangeddir)
	ON_BN_CLICKED(BT_alternate, OnAlternate)
	ON_NOTIFY(NM_RCLICK, LC_dir, OnRclickDir)
	ON_NOTIFY(NM_RCLICK, LC_index, OnRclickIndex)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormEffMain message handlers
void CFormEffMain::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
  CRect rect;
	m_LC_index.GetClientRect(&rect);
	int nColIntervalF = rect.Width()/8; 
	
 	m_LC_index.InsertColumn(0, _T("Effect"));
  m_LC_index.SetColumnWidth(0, nColIntervalF*8);	
  
  ListView_SetExtendedListViewStyle(m_LC_index.m_hWnd,LVS_EX_FULLROWSELECT);	
 

  m_LC_dir.GetClientRect(&rect);
	nColIntervalF = rect.Width()/8; 
	
 	m_LC_dir.InsertColumn(0, _T("Name"));  
  m_LC_dir.InsertColumn(1, _T("Indx"));
  m_LC_dir.InsertColumn(2, _T("P/S"));  
  m_LC_dir.SetColumnWidth(0, nColIntervalF*6);	
  m_LC_dir.SetColumnWidth(1, nColIntervalF*2);	
  m_LC_dir.SetColumnWidth(2, nColIntervalF);	  
  
  ListView_SetExtendedListViewStyle(m_LC_dir.m_hWnd,LVS_EX_FULLROWSELECT);	
 


  OnSize(0,m_iCX,m_iCY);		
}

void CFormEffMain::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;

	
}

void  CFormEffMain::SetData(_entry *pData,CDocument *pDoc)
{		
	m_pEntry = pData;
	
	if (!pData) return;

  m_pDoc = (pDoc)?(CReaderDoc*)pDoc:GetDocument();
  
  m_Data.DecodeEFFD(m_pEntry);

  Display();

}

/////////////////////////////////////////////////////////////////////////////
void CFormEffMain::Display()
{
 
  LVITEM		lvi;
  POSITION  pos,oldPos;
  _effdir_s13 *pS13;
  int       iX=0;

  m_LC_index.DeleteAllItems();

  for (pos = m_Data.s13.GetHeadPosition(); pos; iX++)
  {
    oldPos= pos;
    pS13  = &m_Data.s13.GetNext(pos);
    if (pS13->str != "end")
    {
      lvi.mask     = LVIF_TEXT | LVIF_PARAM;
      lvi.iItem    = iX;
  	  lvi.iSubItem = 0;  				
  		lvi.iImage   = 0;      
      lvi.lParam   = (long)oldPos;				
      lvi.pszText  = (LPSTR)(LPCSTR)pS13->str;
  		int iIdx = m_LC_index.InsertItem(&lvi);      
    }
  }

}

void CFormEffMain::OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
  LVITEM		lvi;
  POSITION  pos,oldPos;
  CString   csTmp;
  int       iRow,iTmp;

  m_pSelected = NULL;
 	*pResult = 0;

 	if (pNMListView->uNewState != 3) return;
  lvi.mask     = LVIF_PARAM;
	lvi.iItem    = pNMListView->iItem;	  
	m_LC_index.GetItem(&lvi);	

  int iActive = m_TC_tab.GetSSLActivePage();
  for (int iX = m_TC_tab.GetSSLPageCount()-1; iX >=0 ; iX--)	
      m_TC_tab.RemoveSSLPage(iX);
       
  m_aTab.RemoveAll(); 

  if (!lvi.lParam) return;
  
  _effdir_s13 *pDir = &m_Data.s13.GetAt((POSITION)lvi.lParam);	
  if (pDir)
  {
    m_LC_dir.DeleteAllItems();
    
    if (pDir->indx_key < m_Data.s12.GetCount())
    {
      _effdir_prim_indx *pPrim;
      _effdir_sec_indx  *pSec;
      pos = m_Data.s12.FindIndex(pDir->indx_key);
      if (pos)
      {
        m_pSelected = &m_Data.s12.GetAt(pos);
        iRow = 0;
        for (pos = m_pSelected->prim_indx_list.GetHeadPosition(); pos;iRow++)
        {
          oldPos= pos;
          pPrim = &m_pSelected->prim_indx_list.GetNext(pos);
          csTmp = (pPrim->str_len == 0)?"<unknown>":pPrim->str;
          iTmp = m_LC_dir.InsertItem(iRow,csTmp);          
          switch (pPrim->indx_flg)
          {
            case 0: csTmp = "#1"; break;
            case 1: csTmp = "#2"; break;
            case 2: csTmp = "#13"; break;
            case 3: csTmp = "#4"; break;
            case 4: csTmp = "#6"; break;
            case 5: csTmp = "#7"; break;
            case 6: csTmp = "#8"; break;
            case 7: csTmp = "#9"; break;
            case 8: csTmp = "#10"; break;
            case 10: csTmp = "#11"; break;
          }
          m_LC_dir.SetItemText(iTmp,1,csTmp);
          m_LC_dir.SetItemText(iTmp,2,"P");
          m_LC_dir.SetItemData(iTmp,(long)oldPos);
        }
        for (pos = m_pSelected->sec_indx_list.GetHeadPosition(); pos;iRow++)
        {
          oldPos= pos;
          pSec  = &m_pSelected->sec_indx_list.GetNext(pos);
          csTmp = (pSec->str_len == 0)?"<unknown>":pSec->str;
          iTmp = m_LC_dir.InsertItem(iRow,csTmp); 
          m_LC_dir.SetItemText(iTmp,2,"S");
          m_LC_dir.SetItemData(iTmp,(long)oldPos);
        }
      }
    }    
  }
}

void CFormEffMain::OnItemchangeddir(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
  if (pNMListView->uNewState != 3) return;

  CTabPageSSL * pTab;
  int iPage = 0;
  LVITEM		lvi;
  CString   csTmp;
  POSITION  pos;

  lvi.mask     = LVIF_PARAM;
	lvi.iItem    = pNMListView->iItem;	  
	m_LC_dir.GetItem(&lvi);	

  int iActive = m_TC_tab.GetSSLActivePage();
  for (int iX = m_TC_tab.GetSSLPageCount()-1; iX >=0 ; iX--)	
    m_TC_tab.RemoveSSLPage(iX);
       
  m_aTab.RemoveAll();  

  _effdir_prim_indx *pPrim = NULL;
  _effdir_sec_indx  *pSec = NULL;

  if (!lvi.lParam) return;
  
  if (lvi.iItem>=m_pSelected->prim_indx_list.GetCount())
    pSec = &m_pSelected->sec_indx_list.GetAt((POSITION)lvi.lParam);
  else
    pPrim  = &m_pSelected->prim_indx_list.GetAt((POSITION)lvi.lParam);

  if (pPrim)
  {    
    if (pPrim->indx_flg == 1)
    {        
       _effdir_s2 *pS2;
       pos = m_Data.s2.FindIndex(pPrim->indx_key);        
       pS2 = &m_Data.s2.GetAt(pos);
  
       pTab = new CTabEffS2(m_pDoc,pS2);
       pTab->Create(IDD_PREV_EFF_S2,this);
       m_TC_tab.AddSSLPage("Section 2",iPage++,pTab);
       m_aTab.AddTail(pTab);               
    }
    if (pPrim->indx_flg == 0)
    {        
       _effdir_s1 *pS1;
       pos = m_Data.s1.FindIndex(pPrim->indx_key);        
       pS1 = &m_Data.s1.GetAt(pos);
  
       pTab = new CTabEffS1(m_pDoc,pS1);
       pTab->Create(IDD_PREV_EFF_S1,this);
       m_TC_tab.AddSSLPage("Section 1",iPage++,pTab);
       m_aTab.AddTail(pTab);               
    }

    
    pTab = new CTabEffS12(m_pDoc,pPrim);
    pTab->Create(IDD_PREV_EFF_S12,this);
    m_TC_tab.AddSSLPage("Section 12",iPage++,pTab);
    m_aTab.AddTail(pTab);  

    if (iActive!= -1 && iActive<m_TC_tab.GetSSLPageCount())
      m_TC_tab.ActivateSSLPage(iActive);
  }


	*pResult = 0;
}

void CFormEffMain::OnAlternate() 
{
	 AfxGetMainWnd()->SendMessage(WM_USER_SWITCH_VIEW,-6,(long)m_pEntry);	
}

void CFormEffMain::OnRclickDir(NMHDR* pNMHDR, LRESULT* pResult) 
{	
  long lRet;
  long nItem=0;
  BOOL bCopy=FALSE;
	CPoint point;
	GetCursorPos(&point); 
	CMenu Menu;		
	Menu.LoadMenu(IDR_EFF);

  POSITION pos = m_LC_dir.GetFirstSelectedItemPosition();
  if (pos)
  {
     nItem = m_LC_dir.GetNextSelectedItem(pos);
     bCopy = m_LC_dir.GetItemData(nItem)!=0;
  }
	
	CMenu* popup = Menu.GetSubMenu(0);
  popup->EnableMenuItem(ID_MENU_EFF_COPY,MF_BYCOMMAND| (bCopy)?MF_ENABLED:MF_GRAYED); 
	lRet = popup->TrackPopupMenu(TPM_LEFTALIGN|TPM_RETURNCMD, point.x, point.y, this, NULL); 
  switch (lRet)
  {
    case ID_MENU_EFF_COPY:  CopyDir(nItem);
         break;
  }
  

	*pResult = 0;
}

void CFormEffMain::OnRclickIndex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	
	*pResult = 0;
}

void CFormEffMain::CopyDir(int nItem)
{
  _effdir_prim_indx *pPrim = NULL;
  _effdir_sec_indx  *pSec = NULL;  
  
  POSITION pos = (POSITION)m_LC_dir.GetItemData(nItem);
  if (!pos) return;

  if (nItem>=m_pSelected->prim_indx_list.GetCount())
    pSec = &m_pSelected->sec_indx_list.GetAt(pos);
  else
    pPrim  = &m_pSelected->prim_indx_list.GetAt(pos);

  if (pPrim)
  {

  }

}
