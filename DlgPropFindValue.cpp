// DlgPropFindValue.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "common.h"
#include "ModDialog.h"
#include "DlgPropFindValue.h"
#include "DlgProgress.h"
#include "dlgpropedit.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgPropFindValue dialog
          
IMPLEMENT_DYNAMIC(CDlgPropFindValue, CModDialog)


CDlgPropFindValue::CDlgPropFindValue(CReaderDoc *pDoc, CWnd* pParent,int iTypeScreen)
	: CModDialog(CDlgPropFindValue::IDD,WM_USER_FILTER_EX,NULL, pParent)
{
	//{{AFX_DATA_INIT(CDlgPropFindValue)
	//}}AFX_DATA_INIT 
  m_pDoc        = pDoc;
  m_iSortCol    = 0;
  m_iSortAsc    = -1;   
  m_pExemplar   = NULL;
  m_pSave       = NULL;
  m_iTypeScreen = iTypeScreen;

}


void CDlgPropFindValue::DoDataExchange(CDataExchange* pDX)
{
	CModDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgPropFindValue)
	DDX_Control(pDX, ST_found2, m_ST_found);
	DDX_Control(pDX, LC_value, m_LC_value);
	DDX_Control(pDX, ED_name_value, m_ED_name_value);
	DDX_Control(pDX, CB_uint8, m_CB_uint8);
	DDX_Control(pDX, CB_uint32, m_CB_uint32);
	DDX_Control(pDX, CB_str, m_CB_str);
	DDX_Control(pDX, CB_sint64, m_CB_sint64);
	DDX_Control(pDX, CB_float32, m_CB_float32);
	DDX_Control(pDX, CB_sint32, m_CB_sint32);
	DDX_Control(pDX, CB_bool, m_CB_bool);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgPropFindValue, CModDialog)
	//{{AFX_MSG_MAP(CDlgPropFindValue)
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
// CDlgPropFindValue message handlers

BOOL CDlgPropFindValue::OnInitDialog() 
{
	CModDialog::OnInitDialog();

  CRect rect;
  m_LC_value.GetClientRect(&rect);
  int nColIntervalI = rect.Width()/8; 	
	  
	m_LC_value.InsertColumn(0, _T("Number"));
	m_LC_value.InsertColumn(1, _T("Exemplar"));
  m_LC_value.InsertColumn(2, _T("Prop."));
  m_LC_value.InsertColumn(3, _T("Value"));
	m_LC_value.SetColumnWidth(0, nColIntervalI);							  
	m_LC_value.SetColumnWidth(1, nColIntervalI*3);  		
  m_LC_value.SetColumnWidth(2, nColIntervalI*2);							  
  m_LC_value.SetColumnWidth(3, nColIntervalI*2); 

  SetIcon(::LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_EX)),0);

  ListView_SetExtendedListViewStyle(m_LC_value.m_hWnd,LVS_EX_FULLROWSELECT);	  

	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgPropFindValue::OnSize(UINT nType, int cx, int cy) 
{
	CModDialog::OnSize(nType, cx, cy);
			
	if (m_LC_value.m_hWnd)
  {
    m_LC_value.SetWindowPos(NULL,0,0,cx-27,cy-120,SWP_NOMOVE|SWP_NOZORDER);	    
  }
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
static int CALLBACK CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
  CDlgPropFindValue* pDlg = (CDlgPropFindValue*)lParamSort;

  _find_value *pData1 = &pDlg->m_aValue.GetAt((POSITION)lParam1);
  _find_value *pData2 = &pDlg->m_aValue.GetAt((POSITION)lParam2);
  
  _examplar * pEx1= (pData1)?pData1->pEx:NULL;
  _examplar * pEx2= (pData2)?pData2->pEx:NULL;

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
        pProp1  = pData1->pProp;	
        pProp2  = pData2->pProp;	
        if (pProp1 && pProp2)
        {         
          if (pProp1->dwDesc > pProp2->dwDesc) return -1*pDlg->m_iSortAsc;
    	    if (pProp1->dwDesc < pProp2->dwDesc) return 1*pDlg->m_iSortAsc;
	        else return 0;
        }
      }
    case 3:
      {
        CString csTmp1,csTmp2;
        _examplar_prop *pProp1,*pProp2;
        pProp1  = pData1->pProp;	
        pProp2  = pData2->pProp;	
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
} 


void CDlgPropFindValue::OnColumnclickvalue(NMHDR* pNMHDR, LRESULT* pResult) 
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

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CDlgPropFindValue::OnFind() 
{
  CString   csTmp,csValue,csHiPart,csLoPart;
  int       iX,iFound(0); 	
  float     fValue(0.);
  DWORD     dwValue(0);
  ULONGLONG llValue(0);
  BOOL      bValue(-1);
  POSITION  pos,pos2;
  LVITEM	  lvi;
  _examplar *pEx;
  _entry    *pEntry;
  _examplar_prop *pProp;
  BOOL      bStr,bSint32,bSint64,bUint32,bUint8,bFloat,bBool,bHex;
  char      cVal[4];
  char      *stopstring;

  m_pExemplar = (m_iTypeScreen==0)?&m_pDoc->GetSave()->m_aExemplar:&m_pDoc->GetSave()->m_aCohort;  
  m_pSave = m_pDoc->GetSave();

	if (!m_pSave || !m_pExemplar) return;

  bStr   = m_CB_str.GetCheck();
  bSint32= m_CB_sint32.GetCheck();
  bSint64= m_CB_sint64.GetCheck();
  bUint32= m_CB_uint32.GetCheck();
  bUint8 = m_CB_uint8.GetCheck();
  bBool  = m_CB_bool.GetCheck();
  bFloat = m_CB_float32.GetCheck();

  m_ED_name_value.GetWindowText(csTmp);
  m_LC_value.DeleteAllItems();
  m_aValue.RemoveAll();

  if (bStr) 
    csValue = csTmp;  
  
  iX   = csTmp.Find("x");  
  bHex = iX != -1;
  if (bHex)
	  csTmp = csTmp.Right(csTmp.GetLength()-iX-1);
	if (csTmp>8)				  
	  csHiPart = csTmp.Left(csTmp.GetLength()-8);
	csLoPart = csTmp.Right(min(csTmp.GetLength(),8));

  if (bSint32 || bSint64 || bUint32 || bUint8)
  {     
     if (!csHiPart.IsEmpty())   // ULONGLONG only possible with hex value
     {
    	  llValue = strtoul(csHiPart,&stopstring,16);
    	  llValue<<=32;
     }
     if (!csLoPart.IsEmpty())
     {    
       if (bHex)
    	    dwValue  = strtoul(csLoPart,&stopstring,16);    
       else
         dwValue  = strtoul(csLoPart,&stopstring,10);
    	  llValue += dwValue;				  
     }
  }

  if (bBool)
  {
    if (csTmp.CollateNoCase("TRUE")==0)  bValue = 1;
    else if (csTmp.CollateNoCase("FALSE")==0) bValue = 0;
    else
      bValue  = strtoul(csLoPart,&stopstring,10);
  }

  if (bFloat)
  {
    if (bHex)
    {
      *(DWORD*)cVal  = strtoul(csLoPart,&stopstring,16);    
      fValue         = *(float*)cVal;
    }
    else    
      fValue = (float)atof(csTmp);         
  }
				  
  CDlgProgress Dlg(m_pExemplar->GetCount(),this);
  Dlg.OpenWindow();

  for (pos = m_pExemplar->GetHeadPosition(),iX = 0; pos; iX++)
  {    
    if (!ProgressCallBack((long)&Dlg,iX)) break;

    pEx    = &m_pExemplar->GetNext(pos);
    for (pos2 = pEx->aExamplar.GetHeadPosition(); pos2;)
    {
      pProp = &pEx->aExamplar.GetNext(pos2);
      if ((bStr && pProp->HasValue(csValue)) ||
          (bSint32 && pProp->HasValue(llValue,0x700)) ||
          (bSint64 && pProp->HasValue(llValue,0x800)) ||
          (bUint32 && pProp->HasValue(llValue,0x300)) ||
          (bUint8 && pProp->HasValue(llValue,0x100)) ||
          (bBool  && pProp->HasValue(bValue,0xB00)) ||
          (bFloat && pProp->HasValue(fValue)))
      {        
        _find_value Data;
        Data.pEx  = pEx;
        Data.pProp= pProp;        
        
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
	    	lvi.lParam   = (long)m_aValue.AddTail(Data);				
	    	lvi.pszText  = (LPSTR)(LPCSTR)csTmp;
	    	int iIdx = m_LC_value.InsertItem(&lvi);    
	    		     			
	    	m_LC_value.SetItemText(iIdx,1,pEx->csName);       
        csTmp.Format("0x%08X",pProp->dwDesc);
        m_LC_value.SetItemText(iIdx,2,csTmp);   
        csTmp = GetTextFromProp(pProp);
        m_LC_value.SetItemText(iIdx,3,csTmp);   
        iFound++;
      }
    }
  }  
  csTmp.Format("%d properties found",iFound);
  m_ST_found.SetWindowText(csTmp);
}

/////////////////////////////////////////////////////////////////////////////
void CDlgPropFindValue::OnRclickvalue(NMHDR* pNMHDR, LRESULT* pResult) 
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
void CDlgPropFindValue::OnMenuSync() 
{
	POSITION posLC = m_LC_value.GetFirstSelectedItemPosition();
	if (posLC)
	{	   
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_value.GetNextSelectedItem(posLC);	
		m_LC_value.GetItem(&lvi);	    
    _find_value *pData = &m_aValue.GetAt((POSITION)lvi.lParam);
    _sync_prop  SyncProp;
    SyncProp.pEx    = pData->pEx;
    SyncProp.dwProp = pData->pProp->dwDesc;
		m_pParent->SendMessage(WM_USER_FILTER_EX,2,(long)&SyncProp);
	}		
}


void CDlgPropFindValue::OnUpdateMenuSync(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(m_LC_value.GetSelectedCount()==1);		
}


////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////

void CDlgPropFindValue::OnMenuDelete() 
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
     _find_value *pData = &m_aValue.GetAt((POSITION)lvi.lParam);
     pEx = pData->pEx;
     for (pos = pEx->aExamplar.GetHeadPosition(); pos;)
     {
       oldPos = pos;
       pProp  = &pEx->aExamplar.GetNext(pos);
       if (pProp->dwDesc == pData->pProp->dwDesc)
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

void CDlgPropFindValue::OnMenuEdit() 
{
  _examplar *pEx;
  _examplar_prop *pProp,Prop;
  CString  csTmp;
  POSITION posLC;
	posLC = m_LC_value.GetFirstSelectedItemPosition();
  if (posLC)
	{	   
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_value.GetNextSelectedItem(posLC);	
		m_LC_value.GetItem(&lvi);
    _find_value *pData = &m_aValue.GetAt((POSITION)lvi.lParam);
    pEx = pData->pEx;          
    Prop = *pData->pProp;
    
    CDlgPropEdit dlg(pEx->csName,&Prop,FALSE,NULL,TRUE);
    if (dlg.DoModal()==IDOK)
		{	
       posLC = m_LC_value.GetFirstSelectedItemPosition();
       while (posLC)
       {        	      
		      lvi.iItem    =  m_LC_value.GetNextSelectedItem(posLC);	
		      m_LC_value.GetItem(&lvi);	
          pData = &m_aValue.GetAt((POSITION)lvi.lParam);
          pEx = pData->pEx;              
          pProp= pData->pProp;          
          pProp->csValue= Prop.csValue;
          pProp->dwValue.RemoveAll();
          pProp->llValue.RemoveAll();
          for (int iX = 0; iX < Prop.dwValue.GetSize(); iX++)
         	  pProp->dwValue.Add(Prop.dwValue.GetAt(iX));
          for (iX = 0; iX < Prop.llValue.GetSize(); iX++)
         	  pProp->llValue.Add(Prop.llValue.GetAt(iX));	  

          m_pSave->RebuildExemplar(pEx);
          csTmp = GetTextFromProp(pProp);
          m_LC_value.SetItemText(lvi.iItem,3,csTmp);     
       }		   
		}
	}	
}

void CDlgPropFindValue::OnDblclkvalue(NMHDR* pNMHDR, LRESULT* pResult) 
{
	OnMenuEdit();
	*pResult = 0;
}

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////

void CDlgPropFindValue::OnDel() 
{
	OnMenuDelete();
}

void CDlgPropFindValue::OnEdit() 
{
	OnMenuEdit();
}

void CDlgPropFindValue::OnSync() 
{
	OnMenuSync();
}

BOOL CDlgPropFindValue::PreTranslateMessage(MSG* pMsg) 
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

void CDlgPropFindValue::OnMenuRecord() 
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
