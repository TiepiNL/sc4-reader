// FormExemplar.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "ModDialog.h"
#include "DlgFiltersEx.h"
#include "dlgprogress.h"
#include "FormList.h"
#include "FormExemplar.h"
#include "HexEditDlg.h"
#include "dlgfind.h"
#include "DlgCohort.h"
#include "DlgGroupPatch.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormExemplar

IMPLEMENT_DYNCREATE(CFormExemplar, CFormList)

CFormExemplar::CFormExemplar()
	: CFormList()
{
	//{{AFX_DATA_INIT(CFormExemplar)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_iTypeScreen = 0;
  m_pDoc        = 0;
  m_lMessageID  = 0;
  m_pFilter     = 0;
  m_iSortCol    = 0;
  m_iSortAsc    = -1;
  m_iFind       = 0;  
  
  m_bExtendFind = 0;
  m_bText       = 0;
  m_bHex        = 1;
  m_bAddress    = 0;
  m_bSingle     = FALSE;
}

CFormExemplar::~CFormExemplar()
{
}

void CFormExemplar::DoDataExchange(CDataExchange* pDX)
{
	CFormList::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormExemplar)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormExemplar, CFormList)
	//{{AFX_MSG_MAP(CFormExemplar)
  ON_NOTIFY(LVN_ITEMCHANGED, LC_index, OnItemchangedindex)
  ON_NOTIFY(LVN_COLUMNCLICK, LC_index, OnColumnclickindex)
  ON_NOTIFY(NM_RCLICK, LC_index, OnRclickindex)
  ON_COMMAND(ID_MENU_HEXEDITOR, OnMenuHexeditor)
	ON_COMMAND(ID_MENU_SEARCH, OnMenuSearch)
	ON_COMMAND(ID_MENU_SEARCH_NEXT, OnMenuSearchNext)
	ON_COMMAND(ID_MENU_PARENTCOHORT, OnMenuParentcohort)
  ON_COMMAND(ID_MENU_PARENTCOHORT_SYNC, OnMenuParentcohortSync)		
	ON_COMMAND(ID_MENU_CLIPBOARD_ALL, OnMenuClipboardAll)		
	ON_COMMAND(ID_MENU_RECORD, OnMenuRecord)
	ON_COMMAND(ID_MENU_FILE_SYNC, OnMenuSync)
	ON_COMMAND(ID_MENU_LRK_SYNC, OnMenuLrkSync)
	ON_COMMAND(ID_MENU_RECORD_GROUP, OnMenuRecordGroup)
	//}}AFX_MSG_MAP
  ON_MESSAGE(WM_USER_ANALYSE, OnAnalyse)
  ON_MESSAGE(WM_USER_RESET, OnReset)
  ON_MESSAGE(WM_USER_DISPLAY, OnDisplay)
  ON_MESSAGE(WM_USER_SELENTRY, OnSelEntry)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFormExemplar message handlers

void CFormExemplar::OnInitialUpdate() 
{
	CFormList::OnInitialUpdate();
		
 // m_hAccel=LoadAccelerators(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_MAINFRAME));

	CRect rect;
	m_LC_index.GetClientRect(&rect);
	int nColIntervalI = rect.Width()/7; 	
	  
	m_LC_index.InsertColumn(0, _T("Number"));
	m_LC_index.InsertColumn(1, _T("Exemplar"));
  m_LC_index.InsertColumn(2, _T("Type"));
	m_LC_index.SetColumnWidth(0, nColIntervalI);							  
	m_LC_index.SetColumnWidth(1, nColIntervalI*4);  		
  m_LC_index.SetColumnWidth(2, nColIntervalI*2);  		
	
	ListView_SetExtendedListViewStyle(m_LC_index.m_hWnd,LVS_EX_FULLROWSELECT);	  
}

void CFormExemplar::SetPtr(CReaderDoc* pDoc, int lMessageID, int iTypeScreen, CDlgFiltersEx *pFilter)
{
  m_pDoc       = pDoc;
  m_lMessageID = lMessageID;
  m_iTypeScreen= iTypeScreen;
  m_pFilter    = pFilter;  
}


LRESULT CFormExemplar::OnReset(WPARAM,LPARAM)
{
  Reset();
  return 1;
}

void CFormExemplar::Reset()
{
	if (!m_LC_index.m_hWnd) return;
	
	m_LC_index.DeleteAllItems();
}


BOOL CFormExemplar::PreTranslateMessage(MSG* pMsg) 
{
/*	if (pMsg->message >= WM_KEYFIRST && pMsg->message <= WM_KEYLAST) {    
       return ::TranslateAccelerator(m_hWnd, m_hAccel, pMsg);
    }
	*/
	return CFormList::PreTranslateMessage(pMsg);
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
CExamplarList* CFormExemplar::GetExemplarList(CSave *pSave)
{
    switch (m_iTypeScreen)
    {
        case 0: return &pSave->m_aExemplar;
        case 1: return &pSave->m_aCohort;
    }
    return NULL;
}

int CFormExemplar::GetFlag()
{
    switch (m_iTypeScreen)
    {
        case 0: return FLG_EQZB;
        case 1: return FLG_CQZB;
    }
    return NULL;    
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
static int CALLBACK CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
  CFormExemplar* pDlg = (CFormExemplar*)lParamSort;

  CSave	* pSave = pDlg->m_pDoc->GetSave();

  _examplar	*pData1,*pData2;
  pData1 = (_examplar*)lParam1;
  pData2 = (_examplar*)lParam2;
  switch (pDlg->m_iSortCol)
  {
    case 0:
  	  if (pData1->entry > pData2->entry) return -1*pDlg->m_iSortAsc;
  	  if (pData1->entry < pData2->entry) return 1*pDlg->m_iSortAsc;
  	  else return 0;
    case 1:
      if (pData1->csName > pData2->csName) return -1*pDlg->m_iSortAsc;
      if (pData1->csName < pData2->csName) return 1*pDlg->m_iSortAsc;
      else return 0;      
    case 2:
      if (pData1->dwType > pData2->dwType) return -1*pDlg->m_iSortAsc;
      if (pData1->dwType < pData2->dwType) return 1*pDlg->m_iSortAsc;
      else return 0;      
  }
  return 0;
} 


void CFormExemplar::OnColumnclickindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
	m_iSortCol = pNMListView->iSubItem;
	m_iSortAsc *= -1;
	m_LC_index.SortItems(&CompareFunc,(DWORD)this);
	POSITION posLC = m_LC_index.GetFirstSelectedItemPosition();
	if(posLC)
		m_LC_index.EnsureVisible(m_LC_index.GetNextSelectedItem(posLC),FALSE);

	*pResult = 0;
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////


void CFormExemplar::OnRclickindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CPoint point;
	GetCursorPos(&point); 
	CMenu Menu;		
	Menu.LoadMenu(IDR_LC_EX);
	
	CMenu* popup = Menu.GetSubMenu(0);
  popup->EnableMenuItem(ID_MENU_ASSOC_CHILD, MF_GRAYED|MF_BYCOMMAND);   
	popup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this, NULL); 
	
	*pResult = 0;
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
LRESULT CFormExemplar::OnAnalyse(WPARAM,LPARAM)
{
  Analyse();
  return 1;
}

void CFormExemplar::Analyse()
{   		
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

  CExamplarList *pList = GetExemplarList(pSave);
  if (pList->GetCount())
  {
    if (AfxMessageBox("The exemplars/cohorts list is already filled. Do you want to do a search again ?",MB_ICONWARNING|MB_YESNO)==IDNO)
      return;
  }

  pSave->BuildExemplarList(GetFlag(),*GetExemplarList(pSave));
}

LRESULT CFormExemplar::OnDisplay(WPARAM,LPARAM)
{
  Display();
  return 1;
}

void CFormExemplar::Display()
{
	LVITEM      lvi;
	POSITION    pos,oldPos;
	_examplar	*pEx;
	_examplar_prop *pPropName,*pPropType,*pPropLngName;
	_entry		*pEntry;
	CString     csTmp;
	int			iIdx;

	CLocalDat* pLocal = m_pDoc->m_pLocalDat;	
	CSave	 * pSave = m_pDoc->GetSave();
	if (!pSave) return;

	m_LC_index.DeleteAllItems();   	

  _int64 lFilter = m_pFilter->GetFilter();
  CExamplarList* pExemplar = GetExemplarList(pSave);	    
	for (pos = pExemplar->GetHeadPosition(); pos;)
	{
		oldPos = pos; 
		pEx    = &pExemplar->GetNext(pos);
    pPropType  = pEx->FindProp(0x10);	
		pPropName  = pEx->FindProp(0x20);	
		pEntry     = pEx->entry;
    pPropLngName = NULL;
		if (!pEntry) continue;
		csTmp.Format("%d",pEntry->order);		
		
    if (!m_pFilter->IsType(pEx->dwType))
    {
      continue;
    }
		if (!CheckFilter(pEx,pPropName,pPropType,lFilter)) continue;

		lvi.mask     = LVIF_TEXT | LVIF_PARAM;
		lvi.iItem    = m_LC_index.GetItemCount();
		lvi.iSubItem = 0;  
		lvi.pszText  = (LPSTR)(LPCSTR)csTmp;
		lvi.iImage   = 0;      
    lvi.lParam   = (long)pEx; 
		iIdx = m_LC_index.InsertItem(&lvi);  

			
		if (pLocal)
		{
		   pPropLngName  = pEx->FindProp(0x8a416a99); // User Visible Name Key
		   if (pPropLngName)
		   {
			   if (pPropLngName->dwValue.GetSize()==3)
			   {				  
				  DWORD dwInstance = pPropLngName->dwValue.GetAt(2);
				  csTmp = pLocal->SearchLocal(dwInstance);
				  if (!csTmp.IsEmpty())
				  	 m_LC_index.SetItemText(iIdx,1,csTmp);    		
				  else
					 pPropLngName = NULL;
			   }
			   else
				   pPropLngName = NULL;
		   }

		}		
		if (pPropName && !pPropLngName) 				
			m_LC_index.SetItemText(iIdx,1,pPropName->csValue);    						

    if (pPropType && pPropType->dwValue.GetSize())
    {      
      csTmp = GetNameFromExemplarType(pPropType->dwValue.GetAt(0));
      if (csTmp.IsEmpty())
        csTmp.Format("0x%02X",pPropType->dwValue.GetAt(0));
      m_LC_index.SetItemText(iIdx,2,csTmp);    						
    }
	}
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
LRESULT CFormExemplar::OnSelEntry(WPARAM wParam,LPARAM lParam)
{
	int iNB = m_LC_index.GetItemCount();

 	CSave	 * pSave = m_pDoc->GetSave();
	if (!pSave) return 1;

  _examplar * pEx;
  if (lParam)
     pEx = &GetExemplarList(pSave)->GetAt((POSITION)lParam);	  
  else if (wParam)
    pEx = (_examplar*)wParam;

	for (int iX = 0; iX < iNB ;iX++)
	{
	  if ((_examplar*)m_LC_index.GetItemData(iX) == pEx)
		{
			// unselect previous selection
			POSITION posLC = m_LC_index.GetFirstSelectedItemPosition();
			while (posLC)						
				m_LC_index.SetItemState(m_LC_index.GetNextSelectedItem(posLC),0, LVIS_SELECTED | LVIS_FOCUSED);						

			m_LC_index.SetItemState(iX, LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
			m_LC_index.EnsureVisible(iX, FALSE);

      GetParentFrame()->SendMessage(WM_USER_SHOWPROP,(long)pEx,0);
      if (pEx->entry)
        AfxGetMainWnd()->SendMessage(WM_USER_FILE_INFO,(WPARAM)pEx->entry,0);

			break;
		}
	}  
  return 1;
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormExemplar::OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
	_examplar	*pEx;	
	LVITEM		lvi;		

	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

	if (pNMListView->uNewState != 3) return;	

	lvi.mask     = LVIF_PARAM;
	lvi.iItem    = pNMListView->iItem;	  
	m_LC_index.GetItem(&lvi);
  pEx = (_examplar*)lvi.lParam;
	if (pEx)
  {
	  GetParentFrame()->SendMessage(WM_USER_SHOWPROP,(long)pEx,0);
    if (pEx->entry)
    {
      GetParentFrame()->SendMessage(WM_USER_FILE_INFO,(WPARAM)pEx->entry,0);
      AfxGetMainWnd()->SendMessage(WM_USER_FILE_INFO,(WPARAM)pEx->entry,0);
    }
  }

	*pResult = 0;
}




/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////


void CFormExemplar::OnMenuHexeditor() 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;
	
	_examplar	*pEx;
	_entry		*pEntry;
	unsigned char * pBuffer;
	ULONG		iSize;

	POSITION posLC = m_LC_index.GetFirstSelectedItemPosition();
	if (posLC)  
	{
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
		m_LC_index.GetItem(&lvi);
    pEx = (_examplar*)lvi.lParam;
		if (pEx && pEx->entry)
		{
			pEntry	= pEx->entry;
      pEntry->GetFile((char**)&pBuffer,&iSize);			
			CHexEditDlg dlg(pBuffer,iSize,this);
			if (dlg.DoModal()==IDOK)
			{	
				pBuffer = dlg.m_pData;
				iSize   = dlg.m_iSize;

				pSave->UpdateInput(pBuffer,iSize,pEntry);								
        pEntry->GetFile((char**)&pBuffer,&iSize);
				pEx->ExemplarDecode((char*)pBuffer,iSize);
			}

		}
	}   
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

void CFormExemplar::OnMenuSearch() 
{
	CDlgFind dlg(TRUE);
	dlg.m_ED_find = m_csFind;	
  dlg.m_bExtendFind = m_bExtendFind;
  dlg.m_bText = m_bText;
  dlg.m_bHex = m_bHex;
  dlg.m_bAddress = m_bAddress;
	if (dlg.DoModal()==IDOK)
	{		
		m_csFind = dlg.m_ED_find;
    m_bExtendFind = dlg.m_bExtendFind;
    m_bText = dlg.m_bText;
    m_bHex  = dlg.m_bHex;
    m_bAddress = dlg.m_bAddress;
		m_iFind = Find(m_csFind,0,m_bExtendFind,m_bText,m_bHex,m_bAddress);		
	}
}

void CFormExemplar::OnMenuSearchNext() 
{	
	m_iFind = Find(m_csFind,m_iFind,m_bExtendFind,m_bText,m_bHex,m_bAddress);	
}



long CFormExemplar::Find(LPCSTR szSearch,long iFind,BOOL bExtend,BOOL bText,BOOL bHex,BOOL bAddress)
{
	_examplar	     *pEx;
  _examplar_prop *pProp;
	LVITEM  lvi;
  int     iX,iZ;
  CString csSearch = szSearch;
	CString csTxt,csHiPart,csLoPart;
  char * stopstring;  
  ULONGLONG llValue(0);  
  ULONGLONG llFound;
  DWORD     dwFound;
	
	csSearch.MakeUpper();
  if ((bExtend && bHex) || m_bAddress)
  {
     DWORD     lValue(0);
     iX = csSearch.Find("x");
		 if (iX != -1)
			 csSearch = csSearch.Right(csSearch.GetLength()-iX-1);

     if (csSearch.GetLength()>8)				  
			  csHiPart = csSearch.Left(csSearch.GetLength()-8);
		 csLoPart = csSearch.Right(min(csSearch.GetLength(),8));
				  
     llValue = strtoul(csHiPart,&stopstring,16);
		 llValue<<=32;
		 lValue  = strtoul(csLoPart,&stopstring,16);
		 llValue += lValue;				       
  }
	
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return 0;
	
	lvi.mask     = LVIF_PARAM;		
	int iCount   = m_LC_index.GetItemCount();
	for (iX = iFind; iX < iCount ; iX++)
	{
	   lvi.iItem    =  iX;
	   m_LC_index.GetItem(&lvi);
			   
     pEx = (_examplar*)lvi.lParam;
	   if (pEx)		   
	   {
       if (!bExtend)
       {
          if (!m_bAddress)
          {
		         csTxt = pEx->csName;
		         csTxt.MakeUpper();
		         if (csTxt.Find(csSearch)!=-1) 
		         {
			         m_LC_index.SetItemState(iX,LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
			         m_LC_index.EnsureVisible(iX, FALSE);
			         return iX+1;
		         }
          }
          else
          {
            if (pEx->entry)
            {
              _entry *pEntry = pEx->entry;
              if (pEntry && *(DWORD*)(pEntry->buffer+8)==(DWORD)llValue)
              {
                m_LC_index.SetItemState(iX,LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
	              m_LC_index.EnsureVisible(iX, FALSE);
	              return iX+1;
              }
            }
          }
       }
       else
       {        
          if (bHex && (pEx->dwParentCohort[0] == llValue || 
                       pEx->dwParentCohort[1] == llValue ||
                       pEx->dwParentCohort[2] == llValue))
          {
             m_LC_index.SetItemState(iX,LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
	           m_LC_index.EnsureVisible(iX, FALSE);
	           return iX+1;
          }

          for (POSITION pos = pEx->aExamplar.GetHeadPosition(); pos;)
          {
             pProp = &pEx->aExamplar.GetNext(pos);
             if (bText)
             {
               csTxt = pProp->csValue;
     		       csTxt.MakeUpper();
               if (csTxt.Find(csSearch)!=-1) 
               {
			           m_LC_index.SetItemState(iX,LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
			           m_LC_index.EnsureVisible(iX, FALSE);
			           return iX+1;
		           }
             }
             if (bHex)
             {
                for (iZ = 0; iZ < pProp->dwValue.GetSize(); iZ++)
                {
                  dwFound = (DWORD)pProp->dwValue.GetAt(iZ);
                  if (llValue == dwFound)
                  {
                     m_LC_index.SetItemState(iX,LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    			           m_LC_index.EnsureVisible(iX, FALSE);
		    	           return iX+1;
		              }            
                }
                for (iZ = 0; iZ < pProp->llValue.GetSize(); iZ++)
                {     
                  llFound = (ULONGLONG)pProp->llValue.GetAt(iZ);
                  if (llValue == llFound)
                  {
                     m_LC_index.SetItemState(iX,LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    			           m_LC_index.EnsureVisible(iX, FALSE);
		    	           return iX+1;
		              }            
                }
             }
          }
       }
	   }
	}
	return 0;
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
_examplar* CFormExemplar::GetSelected()
{
  CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return NULL;

	POSITION posLC = m_LC_index.GetFirstSelectedItemPosition();
	if (posLC)  
	{
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
		m_LC_index.GetItem(&lvi);
		return (_examplar*)lvi.lParam;	
	}
  return NULL;
}

void CFormExemplar::OnMenuParentcohort() 
{
	CDlgCohort	*pDlg = new CDlgCohort(m_pDoc,this);
	pDlg->OpenWindow();
	pDlg->Show();
}

void CFormExemplar::OnMenuParentcohortSync() 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

	_examplar      *pEx;	    	
	POSITION posLC = m_LC_index.GetFirstSelectedItemPosition();
	if (posLC)  
	{
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
		m_LC_index.GetItem(&lvi);		
    pEx = (_examplar*)lvi.lParam;
		if (pEx)		
			SyncFile(pEx->dwParentCohort[0],pEx->dwParentCohort[1],pEx->dwParentCohort[2]);		
	}
}


void CFormExemplar::SyncFile(DWORD dwType,DWORD dwGroup,DWORD dwInstance)
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

	BOOL			  bFound = FALSE;
	_entry		 *pEntry;
	POSITION		pos;
	DWORD			  dwHType,dwHGroup,dwHInstance;	
	for (pos = pSave->m_aEntries.GetHeadPosition();pos && !bFound;)
	{	   
	   pEntry = &pSave->m_aEntries.GetNext(pos);			   
	   dwHType     = *(long*)(pEntry->buffer);
	   dwHGroup    = *(long*)(pEntry->buffer+4);
	   dwHInstance = *(long*)(pEntry->buffer+8);     
	   bFound =  (dwHType==dwType && dwHGroup==dwGroup && dwHInstance==dwInstance);	   	   
	}
	if (bFound)
  {
     CFrameWnd *pWnd = GetParentFrame();
		 pWnd->SendMessage(WM_USER_SELENTRY,1,(long)pEntry);		 
  }
	else	 
		AfxMessageBox("Nothing found");
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormExemplar::OnMenuRecord() 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

	_examplar      *pEx;	    	
	POSITION posLC = m_LC_index.GetFirstSelectedItemPosition();
	while (posLC)  
	{
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
		m_LC_index.GetItem(&lvi);		
    pEx = (_examplar*)lvi.lParam;
		if (pEx && pEx->entry)	
    {
      _entry *pEntry = pEx->entry,*pRecord;
      BOOL bFound = FALSE;
      for (POSITION pos = pSave->m_aRecorded.GetHeadPosition(); pos && !bFound;)
      {
        pRecord = &pSave->m_aRecorded.GetNext(pos);
        bFound  = (pRecord->IsSameTGI(*pEntry));
      }
      if (bFound)
      {
        if (AfxMessageBox("This entry has already been added. Do you want to overwrite it ?",MB_ICONWARNING|MB_YESNO|MB_DEFBUTTON2) == IDNO)
          continue;
      }
      pSave->m_aRecorded.AddTail(*pEntry);
    }
  }
}

void CFormExemplar::OnMenuRecordGroup() 
{
	_examplar      *pEx;    

 CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;		

  POSITION posLC = m_LC_index.GetFirstSelectedItemPosition();
  if (!posLC) return;  

	LVITEM lvi;
	lvi.mask     = LVIF_PARAM;
	lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
	m_LC_index.GetItem(&lvi);
	pEx = (_examplar*)lvi.lParam;
  if (pEx && pEx->entry)
  {        
    //m_pDoc->AddGroupPatch(pSave,pEx->entry,TRUE);
    CDlgGroupPatch dlg(m_pDoc,pEx->entry);
    dlg.DoModal();
  }  
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////


void CFormExemplar::OnMenuClipboardAll() 
{
	CString			csClipboard,csTmp,csPath;        
	POSITION		pos;
	_examplar		*pEx;
	_examplar_prop  *pProp,*pPropName;
	_entry			*pEntry;
	int				iX;
	CStdioFile		File;

	CLocalDat* pLocal = m_pDoc->m_pLocalDat;	
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;
	
	CXFileDialog dlg(FALSE);
	if (dlg.DoModal()==IDCANCEL) return;
	
	csPath = dlg.GetPathName();
  
  _int64 lFilter = m_pFilter->GetFilter();

	if (File.Open(csPath,CFile::modeCreate|CFile::modeWrite)) 	
	{
		CExamplarList* pExemplar = GetExemplarList(pSave);	    
	
		CDlgProgress Dlg(pExemplar->GetCount(),this);
		Dlg.OpenWindow();	
	
		for (pos = pExemplar->GetHeadPosition(),iX=0; pos;iX++)
		{		
			pEx = &pExemplar->GetNext(pos);
			csClipboard.Empty();
			
			pProp  = pEx->FindProp(0x20);
			pEntry = pEx->entry;
			if (!ProgressCallBack((long)&Dlg,iX)) break;
			if (!pEntry) continue;

      if (!m_pFilter->IsType(pEx->dwType)) continue;
			if (!CheckFilter(pEx,pProp,NULL,lFilter)) continue;
	
			csTmp.Format("%d",pEntry->order);
			csClipboard += csTmp;
			csClipboard+=char(0x09);		
			
			if (pLocal)
			{
			   pPropName  = pEx->FindProp(0x8a416a99); // User Visible Name Key
			   if (pPropName)
			   {
				   if (pPropName->dwValue.GetSize()==3)
				   {				  
					  DWORD dwInstance = pPropName->dwValue.GetAt(2);
					  csTmp = pLocal->SearchLocal(dwInstance);
					  if (!csTmp.IsEmpty())
					  	 csClipboard+=csTmp;    		
					  else
						 pPropName = NULL;
				   }
				   else
					   pPropName = NULL;
			   }
		
			}		
			if (pProp && !pPropName) 		
				csClipboard += pProp->csValue;			
			csClipboard+=char(0x09);
			
			csClipboard += GetStrProperties(pEx);			
			csClipboard += CString("\n");
			File.WriteString(csClipboard);
			
		}
		File.Close();
	}        
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormExemplar::OnMenuSync() 
{
 	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

  _examplar      *pEx;	    	
	POSITION posLC = m_LC_index.GetFirstSelectedItemPosition();
	if (posLC)  
	{
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
		m_LC_index.GetItem(&lvi);		
    pEx = (_examplar*)lvi.lParam;
		if (pEx && pEx->entry)	      
		 GetParentFrame()->SendMessage(WM_USER_SELENTRY,1,(long)pEx->entry);		 
  }  
}

void CFormExemplar::OnMenuLrkSync() 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

  _examplar       *pEx;
  _examplar_prop  *pPropName;
	POSITION posLC = m_LC_index.GetFirstSelectedItemPosition();
	if (posLC)  
	{
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
		m_LC_index.GetItem(&lvi);		
    pEx = (_examplar*)lvi.lParam;
    if (pEx)
    {
       pPropName  = pEx->FindProp(0xea260589); // Lot resource key
       if (!pPropName) 
         pPropName = pEx->FindProp(0x8A2602BB); // Alternative Lot resource key
       if (pPropName)
			 {          
				 if (pPropName->dwValue.GetSize()==1)
				 {	
            posLC = pSave->SearchEntry(ENT_EXEMP,GRP_EXEMP_LOT,(DWORD)pPropName->dwValue.GetAt(0));
					  if (posLC)
            {
                GetParentFrame()->SendMessage(WM_USER_SELENTRY,1,(long)&pSave->m_aEntries.GetAt(posLC));		 
            }
            else
              AfxMessageBox("No file found for Lot resource key property");
				 }
				 else
				    AfxMessageBox("No value found for Lot resource key property");
			 }       
       else 
         AfxMessageBox("No Lot resource key property found");
    }
  }		  
}


