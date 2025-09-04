// FormProperty.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"               
#include "ReaderDoc.h"
#include "FormList.h"
#include "FormProperty.h"
#include "DlgPropEdit.h"
#include "DlgChooseCohort.h"




#include <afxadv.h>
#include <afxcmn.h>
#include <afxconv.h>  
#include <afxole.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormProperty

IMPLEMENT_DYNCREATE(CFormProperty, CFormList)

CFormProperty::CFormProperty()
	: CFormList(IDD_PREV_PROP)
{
	//{{AFX_DATA_INIT(CFormProperty)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pEx     = NULL;
  m_bRecord = FALSE;
  m_bSingle = FALSE;
}

CFormProperty::~CFormProperty()
{
}

void CFormProperty::DoDataExchange(CDataExchange* pDX)
{
	CFormList::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormProperty)
	//}}AFX_DATA_MAP  
  m_ED_desc.SubclassDlgItem( ED_desc				, this ) ;
}


BEGIN_MESSAGE_MAP(CFormProperty, CFormList)
	//{{AFX_MSG_MAP(CFormProperty)
	ON_NOTIFY(NM_DBLCLK, LC_index, OnDblclkfound)
	ON_NOTIFY(NM_RCLICK, LC_index, OnRclickfound)
  ON_NOTIFY(LVN_ITEMCHANGED, LC_index, OnItemchangedindex)
  ON_COMMAND(ID_MENU_EDITOR, OnMenuEditor)
	ON_COMMAND(ID_MENU_PROP_DEL, OnMenuPropDel)
	ON_COMMAND(ID_MENU_PROP_ADD, OnMenuPropAdd)	
  ON_COMMAND(ID_MENU_FILE_SYNC, OnMenuFileSync)
  ON_COMMAND(ID_MENU_CLIPBOARD, OnMenuClipboard)
	ON_COMMAND(ID_MENU_COPY_FOLDER, OnMenuCopyFolder)
	ON_COMMAND(ID_MENU_COHORT, OnMenuCohort)
	ON_COMMAND(ID_MENU_REINDEX_LOT, OnMenuReindexLot)
	ON_COMMAND(ID_EDIT_PASTE, OnEditPaste)
	ON_COMMAND(ID_MENU_IDX_ANALYSE, OnMenuIdxAnalyse)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	//}}AFX_MSG_MAP
  ON_MESSAGE(WM_USER_SHOWPROP,    OnShowProp)
  ON_MESSAGE(WM_USER_ADD_PROP,    OnAddProp)
  ON_MESSAGE(WM_USER_DISPLAY,     OnShowProp)
  ON_COMMAND(ID_MENU_REMOVEFILE,  OnMenuPropDel)  
  ON_MESSAGE(WM_USER_SELENTRY,    OnSelectProp)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormProperty message handlers

void CFormProperty::OnInitialUpdate() 
{
	CFormList::OnInitialUpdate();
	
	CRect rect;
	m_LC_index.GetClientRect(&rect);
	int nColIntervalF = rect.Width()/8; 
 
	m_LC_index.InsertColumn(0, _T("Name"));
	m_LC_index.InsertColumn(1, _T("Name value"));
	m_LC_index.InsertColumn(2, _T("Data type"));
	m_LC_index.InsertColumn(3, _T("Rep"));
	m_LC_index.InsertColumn(4, _T("Value"));	

	m_LC_index.SetColumnWidth(0, nColIntervalF*2);							  
	m_LC_index.SetColumnWidth(1, nColIntervalF);
	m_LC_index.SetColumnWidth(2, nColIntervalF);
	m_LC_index.SetColumnWidth(3, nColIntervalF/2);
	m_LC_index.SetColumnWidth(4, (int)(nColIntervalF*3.5));	

	ListView_SetExtendedListViewStyle(m_LC_index.m_hWnd,LVS_EX_FULLROWSELECT);
	
}

void CFormProperty::Reset()
{
	if (!m_LC_index.m_hWnd) return;
	
  m_pEx = NULL;
	m_LC_index.DeleteAllItems();
}

void CFormProperty::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
		
  SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;
	
	if (m_LC_index.m_hWnd)
  {
		m_LC_index.SetWindowPos(NULL,0,0,cx,cy-75,SWP_NOZORDER);	
    m_ED_desc.SetWindowPos(NULL,0,cy-75,cx,75,SWP_NOZORDER);	
  }
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormProperty::SetPtr(CReaderDoc* pDoc, int lMessageID)
{
  m_pDoc       = pDoc;
  m_lMessageID = lMessageID;  
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

LRESULT CFormProperty::OnShowProp(WPARAM wParam, LPARAM lParam)
{
  m_pEx = (_examplar*)wParam;
  DisplayProperties(m_pEx);
  return 1;
}

void CFormProperty::DisplayProperties(_examplar	*pEx)
{
	m_LC_index.DeleteAllItems();
	if (!pEx) return;
	
	CString	    csTmp,csValue;	
	LVITEM		  lvi;
	POSITION    pos,oldPos;
	_examplar_prop *pProp; 

	lvi.mask     = LVIF_TEXT;
	lvi.iItem    = m_LC_index.GetItemCount();
	lvi.iSubItem = 0;  				
	lvi.iImage   = 0;      		
	lvi.pszText  = (LPSTR)(LPCSTR)"ParentCohort";
	int iIdx     = m_LC_index.InsertItem(&lvi);  
				
	csTmp.Format("0x%08X,0x%08X,0x%08X",pEx->dwParentCohort[0],pEx->dwParentCohort[1],pEx->dwParentCohort[2]);	
	m_LC_index.SetItemText(iIdx,4,csTmp);  

	for (pos = pEx->aExamplar.GetHeadPosition(); pos;)
	{			
		oldPos = pos;
		pProp = &pEx->aExamplar.GetNext(pos);
		if (pProp)
		{		
			csTmp = GetNameFromDesc(pProp->dwDesc);			
	
			lvi.mask     = LVIF_TEXT | LVIF_PARAM;
			lvi.iItem    = m_LC_index.GetItemCount();
			lvi.iSubItem = 0;  				
			lvi.iImage   = 0;      
			lvi.lParam   = (long)oldPos;				
			lvi.pszText  = (LPSTR)(LPCSTR)csTmp;
			int iIdx = m_LC_index.InsertItem(&lvi);  
			
			csTmp.Format("0x%08X",pProp->dwDesc);				
			m_LC_index.SetItemText(iIdx,1,csTmp); 
							
			m_LC_index.SetItemText(iIdx,2,GetNameFromType(pProp->wType));          
	
			csTmp.Format("%d",pProp->wRep);
			m_LC_index.SetItemText(iIdx,3,csTmp);          
			
      csValue = GetTextFromProp(pProp);
			m_LC_index.SetItemText(iIdx,4,csValue);               								
		}						       
	}				
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormProperty::OnRclickfound(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CPoint point;
	GetCursorPos(&point); 
	CMenu Menu;		
	Menu.LoadMenu(IDR_LC_PROP);
	
	CMenu* popup = Menu.GetSubMenu(0);
	popup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this, NULL); 
		
	*pResult = 0;
}

void CFormProperty::OnMenuEditor() 
{
	LRESULT lResult;
	OnDblclkfound(NULL,&lResult);
}


void CFormProperty::OnDblclkfound(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

  LVITEM lvi;
  int    iPrev(-1);
  POSITION posLC;
	_examplar_prop *pProp;		
		
  lvi.mask     = LVIF_PARAM;
	if (m_pEx)
	{
		posLC = m_LC_index.GetFirstSelectedItemPosition();
		if (posLC)  
		{						
			lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
      iPrev        =  lvi.iItem;
			m_LC_index.GetItem(&lvi);

      if (lvi.iItem == 0) // line  = 0 => ParentCohort
      {
         OnMenuCohort();
      }
			if (lvi.lParam)
			{														    
				pProp = &m_pEx->aExamplar.GetAt((POSITION)lvi.lParam);
				if (pProp)
				{
					CDlgPropEdit dlg(m_pEx->csName,pProp,FALSE);
					if (dlg.DoModal()==IDOK)
					{
					   DisplayProperties(m_pEx);
					   pSave->RebuildExemplar(m_pEx);						   
					   if (m_bRecord && m_pEx->entry)
             {
                _entry *pEntry = m_pEx->entry;
						    pSave->m_aRecorded.AddTail(*pEntry);
             }
					}
				}
			}
      if (iPrev != -1)
      {
        m_LC_index.SetItemState(iPrev,LVIS_FOCUSED| LVIS_SELECTED, LVIS_SELECTED | LVIS_FOCUSED);
        m_LC_index.EnsureVisible(iPrev,FALSE);
      }
		}
	}
	
	
	*pResult = 0;
}

////////////////////////////////////////////////////////////////////////
void CFormProperty::OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

  LVITEM lvi;
  int    iPrev(-1);
  POSITION posLC;
	_examplar_prop *pProp;		
		
  lvi.mask     = LVIF_PARAM;
	if (m_pEx)
	{
		posLC = m_LC_index.GetFirstSelectedItemPosition();
		if (posLC)  
		{						
			lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
      iPrev        =  lvi.iItem;
			m_LC_index.GetItem(&lvi);

      if (lvi.iItem != 0)
       if (lvi.lParam)
	  		{														    
	  			pProp = &m_pEx->aExamplar.GetAt((POSITION)lvi.lParam);
	  			if (pProp)
	  			{              
              m_csRE = GetDescFromDesc(pProp->dwDesc);
              if (!m_csRE.IsEmpty())              
            	  m_csRE += '}';
              m_ED_desc.SetRTF(m_csRE);            	              
	  			}
	  		}
       if (iPrev != -1)
       {
         m_LC_index.SetItemState(iPrev,LVIS_FOCUSED| LVIS_SELECTED, LVIS_SELECTED | LVIS_FOCUSED);
         m_LC_index.EnsureVisible(iPrev,FALSE);
       }
		}
	}
	
	
	*pResult = 0;
}


////////////////////////////////////////////////////////////////////////
void CFormProperty::OnMenuCohort() 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;  
		  
	if (m_pEx)
	{
		CDlgChooseCohort dlg(m_pEx);
  	if (dlg.DoModal()==IDOK)
    {
      DisplayProperties(m_pEx);
			pSave->RebuildExemplar(m_pEx);						   					   
    }
	}
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormProperty::OnMenuPropDel() 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

  LVITEM      lvi;
  POSITION    posLC;	
  int         iPrev(-1);
	CString			csTmp;
	
  lvi.mask     = LVIF_PARAM;

  if (!m_pEx) return;

  csTmp.Format("Do you want to delete the selected property ?");
  if (AfxMessageBox(csTmp,MB_ICONQUESTION|MB_YESNO|MB_DEFBUTTON2)==IDNO) return;
							
  
	posLC = m_LC_index.GetFirstSelectedItemPosition();    
	while (posLC)
	{						      
		lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
    if (iPrev == -1) iPrev = lvi.iItem-1;
		m_LC_index.GetItem(&lvi);

		if (lvi.lParam)
		{														    
			//pProp = &m_pEx->aExamplar.GetAt((POSITION)lvi.lParam);
			//if (pProp)		
      m_LC_index.DeleteItem(lvi.iItem);
		  m_pEx->aExamplar.RemoveAt((POSITION)lvi.lParam);				  				  			      
		}
    else
      break;

    posLC = m_LC_index.GetFirstSelectedItemPosition();
	}	
  DisplayProperties(m_pEx);
  pSave->RebuildExemplar(m_pEx);						   			
  if (iPrev != -1)
    m_LC_index.EnsureVisible(iPrev,FALSE);
	
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormProperty::OnMenuPropAdd() 
{	
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;
	
	CString			csTmp;
		
	if (m_pEx)
	{						
		_examplar_prop Prop;
		CDlgPropEdit dlg(m_pEx->csName,&Prop,TRUE);
		if (dlg.DoModal()==IDOK)		
      PropAdd(&Prop);      		
	}	
}

void CFormProperty::PropAdd(_examplar_prop* pProp)
{
  CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;
	
  int iPrev = -1;
  POSITION posSel = m_LC_index.GetFirstSelectedItemPosition();
  if (posSel)
      iPrev = m_LC_index.GetNextSelectedItem(posSel)-1;
  if (m_pEx && pProp)
	{
    POSITION pos,oldPos;
    _examplar_prop   *pEx;
    BOOL bFound = FALSE;    
    for (pos = m_pEx->aExamplar.GetHeadPosition();pos && !bFound;)
    {
      oldPos = pos;
      pEx    = &m_pEx->aExamplar.GetNext(pos);
      if (pEx->dwDesc >= pProp->dwDesc)
      {    
         m_pEx->aExamplar.InsertBefore(oldPos,*pProp);			
         bFound =TRUE;       
      }
    }
    if (!bFound)
	    m_pEx->aExamplar.AddTail(*pProp);    
	  DisplayProperties(m_pEx);    
	  pSave->RebuildExemplar(m_pEx);						       
    if (m_bRecord && m_pEx->entry)
    {
      _entry *pEntry = m_pEx->entry;
	    pSave->m_aRecorded.AddTail(*pEntry);
    }

    if (iPrev != -1)
    {
      m_LC_index.SetItemState(iPrev,LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
      m_LC_index.EnsureVisible(iPrev,FALSE);
    }
  }
}

LRESULT CFormProperty::OnAddProp(WPARAM wParam, LPARAM lParam)
{  
  PropAdd((_examplar_prop*)wParam);
  return 1;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

void CFormProperty::OnMenuCopyFolder() 
{		
  LVITEM lvi;
  POSITION posLC;
	_examplar_prop *pProp;		
		
  lvi.mask     = LVIF_PARAM;
	if (m_pEx)
	{
		posLC = m_LC_index.GetFirstSelectedItemPosition();
		while (posLC)  
		{						
			lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
			m_LC_index.GetItem(&lvi);

			if (lvi.lParam)
			{														    
				pProp = &m_pEx->aExamplar.GetAt((POSITION)lvi.lParam);
				if (pProp) 
        {
          m_pDoc->m_aPropFolder.prop_list.AddTail(*pProp);        
          CWnd * pWnd = AfxGetMainWnd();
          pWnd->SendMessage(WM_USER_ADD_PROP,0,0);
        }
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////


void CFormProperty::OnMenuClipboard() 
{
    char szBuffer[1024];
    DWORD cchBuf(1024);
    LVITEM lvi;
    CString csClipboard;
    USES_CONVERSION;    
    CSharedFile sf(GMEM_MOVEABLE | GMEM_DDESHARE | GMEM_ZEROINIT);
	

    int iRow = m_LC_index.GetItemCount();
    for (int iY = 0; iY < iRow ; iY++)
    {        
        lvi.iItem = iY;
        for (int iX = 0; iX < 5; iX++)
        {
            lvi.iSubItem = iX;
            lvi.mask = LVIF_TEXT;
            lvi.pszText = szBuffer;
            lvi.cchTextMax = cchBuf;
            m_LC_index.GetItem(&lvi);
            csClipboard+=szBuffer;
            csClipboard+=char(0x09);
        }
        csClipboard += CString("\r\n");
    }        					       
    
    sf.Write(T2A(csClipboard.GetBuffer(1)), csClipboard.GetLength());
    csClipboard.ReleaseBuffer();
  
    BeginWaitCursor();
  
    char c = '\0';                                     
    sf.Write(&c, 1);                                         

    DWORD dwLen = sf.GetLength();
    HGLOBAL hMem = sf.Detach();
    if (hMem)
    {   
        hMem = ::GlobalReAlloc(hMem, dwLen, GMEM_MOVEABLE | GMEM_DDESHARE | GMEM_ZEROINIT);
        if (hMem)
        {     
            // Cache data
            COleDataSource* pSource = new COleDataSource();      
            pSource->CacheGlobalData(CF_TEXT, hMem); 
    	    pSource->SetClipboard();
        }
    }
    EndWaitCursor();
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

void CFormProperty::OnMenuFileSync() 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;
	
  LVITEM lvi;
  POSITION posLC;	
	_examplar_prop *pProp;		
	
	if (m_pEx)
	{
		posLC = m_LC_index.GetFirstSelectedItemPosition();
		if (posLC)  
		{						
			lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
			m_LC_index.GetItem(&lvi);

			if (lvi.lParam)
			{														    
				pProp = &m_pEx->aExamplar.GetAt((POSITION)lvi.lParam);
				if (pProp)
				{
					if (pProp->wType == 0x300 && pProp->wRep == 3 && pProp->dwValue.GetSize() == 3)							
						SyncFile(pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1),pProp->dwValue.GetAt(2));						
					else
						AfxMessageBox("Property incorrect (Not a Uint32 type with Rep == 3)");
				}
				
			}
		}
	}
	
}
        

void CFormProperty::SyncFile(DWORD dwType,DWORD dwGroup,DWORD dwInstance)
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
void CFormProperty::OnMenuReindexLot() 
{
  CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;
  
	_examplar_prop *pProp;	
  DWORD  dwBase = 0x88EDC900;
		  
	if (m_pEx)
	{
	  for (POSITION pos = m_pEx->aExamplar.GetHeadPosition(); pos;)
    {
      pProp = &m_pEx->aExamplar.GetNext(pos);
      if (pProp->dwDesc >= 0x88EDC900 && pProp->dwDesc < 0x88EDCDFF)
        pProp->dwDesc = dwBase++;
    }
    DisplayProperties(m_pEx);    
	  pSave->RebuildExemplar(m_pEx);						           
	}	
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

void CFormProperty::OnEditPaste() 
{
  /*_examplar_prop *pProp;
  for (POSITION pos = m_pDoc->m_aSelectedProp.GetHeadPosition(); pos;)
  {
	  pProp = &m_pDoc->m_aSelectedProp.GetNext(pos);
    PropAdd(pProp);
  } */
  Paste();
}

void CFormProperty::OnEditCopy() 
{
  Copy();	
}
 
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormProperty::OnMenuIdxAnalyse() 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;
	
  LVITEM lvi;
  POSITION posLC;	
	_examplar_prop *pProp;		
	
	if (m_pEx)
	{
		posLC = m_LC_index.GetFirstSelectedItemPosition();
		if (posLC)  
		{						
			lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
			m_LC_index.GetItem(&lvi);

			if (lvi.lParam)
			{														    
				pProp = &m_pEx->aExamplar.GetAt((POSITION)lvi.lParam);
				if (pProp && pProp->dwDesc >= 0x88EDC900 && pProp->dwDesc < 0x88EDCDFF)
				{
           DWORD dwInstance  = pProp->dwValue.GetAt(pProp->dwValue.GetSize()-1);
					 AfxGetMainWnd()->SendMessage(WM_USER_SEARCH_IDX,dwInstance,1);
				}	
        else
          AfxMessageBox("Not a LotConfigPropertyLotObject");
			}
		}
	}	                                
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
BOOL CFormProperty::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN)
  {
    if (pMsg->wParam == VK_DELETE && IsCTRLpressed())
    {
      OnMenuPropDel();      
      return 1;
    }
    if (pMsg->wParam == VK_F2)
    {
      OnMenuEditor();
      return 1;
    }
    if (pMsg->wParam == 'C' && IsCTRLpressed())
    {
      Copy();
      return 1;
    }  
    if (pMsg->wParam == 'V' && IsCTRLpressed())
    {
      Paste();
      return 1;
    }

  }
  
	return CFormList::PreTranslateMessage(pMsg);
}

LRESULT CFormProperty::OnSelectProp(WPARAM wParam, LPARAM lParam)
{
  CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return 0;
	  
  POSITION pos;	
	_examplar_prop *pProp;		
	
	if (m_pEx)
	{  
    int iCount = m_LC_index.GetItemCount();
    for (int iX = 0; iX < iCount; iX++)
    {
      pos = (POSITION)m_LC_index.GetItemData(iX);
      if (pos)
      {
        pProp = &m_pEx->aExamplar.GetAt(pos);
        if (pProp && pProp->dwDesc == (DWORD)wParam) 
        {
          m_LC_index.SetItemState(iX,LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
          m_LC_index.EnsureVisible(iX,FALSE);
          break;
        }
      }
    }	
  }
  return 1;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
void CFormProperty::Copy()
{
  UINT CF_RowFormatA = ::RegisterClipboardFormat(_T("Ilive-Reader-prop"));

  POSITION  pos=NULL;  
  LVITEM    lvi;  
  int       iCount(0);  
  _examplar_prop *pProp;

	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;  
	     
  lvi.mask     = LVIF_PARAM;
  pos = m_LC_index.GetFirstSelectedItemPosition();
	while (pos)  
	{						
			lvi.iItem    =  m_LC_index.GetNextSelectedItem(pos);	
			m_LC_index.GetItem(&lvi);

			if (lvi.lParam)																	          
       iCount++;             
  }  

  CSharedFile         sf (GMEM_MOVEABLE|GMEM_DDESHARE|GMEM_ZEROINIT);
  CArchive            ar (&sf, CArchive::store);
  ar << iCount;

  pos = m_LC_index.GetFirstSelectedItemPosition();
	while (pos)  
	{						
			lvi.iItem    =  m_LC_index.GetNextSelectedItem(pos);	
			m_LC_index.GetItem(&lvi);

			if (lvi.lParam)																	          
      {        
        pProp = &m_pEx->aExamplar.GetAt((POSITION)lvi.lParam);   				       
        pProp->Serialize(ar);
      }
  }         
  ar.Flush ();
  ar.Close ();
  
  if (OpenClipboard())
  {
    EmptyClipboard();
    SetClipboardData(CF_RowFormatA,sf.Detach ());
    CloseClipboard();
  }	  
}


void CFormProperty::Paste()
{
  CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

  UINT CF_RowFormatA = ::RegisterClipboardFormat(_T("Ilive-Reader-prop"));  

  int iSelected = -1;

  if (OpenClipboard()) 
  {
    if (::IsClipboardFormatAvailable(CF_RowFormatA))
    {     
      UINT            iCount;
      CMemFile        mf;
      HANDLE hClipboardData = GetClipboardData(CF_RowFormatA);      
      mf.Attach ((BYTE *)::GlobalLock (hClipboardData), ::GlobalSize (hClipboardData));
      CArchive ar (&mf, CArchive::load);

      ar >> iCount;
      for (int iX = 0; iX < iCount; iX++)
      {
        _examplar_prop  Prop;
        Prop.Serialize(ar);
        PropAdd(&Prop);        
      }

      ar.Close ();
      mf.Detach ();
      ::GlobalUnlock (hClipboardData);                  
    }
    CloseClipboard();
  }
}
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

