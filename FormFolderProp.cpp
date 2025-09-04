// FormFolderProp.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "FormList.h"
#include "FormFolderProp.h"
#include "formtext.h"
#include "DlgPropEdit.h"
#include "FrameFolderProp.h"
#include "FormList.h"
#include "FormProperty.h"
#include <afxadv.h>




#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormFolderProp

IMPLEMENT_DYNCREATE(CFormFolderProp, CFormList)

CFormFolderProp::CFormFolderProp()
	: CFormList()
{
	//{{AFX_DATA_INIT(CFormFolderProp)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_bDrag   = FALSE;
  m_bSingle = FALSE;
  m_pDoc    = NULL;
  m_pProp   = NULL;
}

CFormFolderProp::~CFormFolderProp()
{
}

void CFormFolderProp::DoDataExchange(CDataExchange* pDX)
{
	CFormList::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormFolderProp)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormFolderProp, CFormList)
	//{{AFX_MSG_MAP(CFormFolderProp)
  ON_NOTIFY(NM_DBLCLK, LC_index, OnDblclkfound)
	ON_NOTIFY(NM_RCLICK, LC_index, OnRclickfound)
	ON_WM_SIZE()
  ON_NOTIFY(LVN_BEGINDRAG, LC_index, OnBegindragIndex)
	ON_WM_LBUTTONUP()
	ON_COMMAND(ID_EDIT_SELECT_ALL, OnEditSelectAll)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormFolderProp message handlers

void CFormFolderProp::OnInitialUpdate() 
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

  DisplayProperties();
}


void CFormFolderProp::OnSize(UINT nType, int cx, int cy) 
{
	CFormList::OnSize(nType, cx, cy);
		
	if (m_LC_index.m_hWnd)	
		m_LC_index.SetWindowPos(NULL,0,0,cx,cy,SWP_NOZORDER);				
	
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormFolderProp::SetPtr(CReaderDoc* pDoc,_examplar_file* pProp)
{
  m_pDoc       = pDoc;  
  m_pProp      = pProp;
}

void CFormFolderProp::DisplayProperties()
{
  if (!m_pProp) return;

	m_LC_index.DeleteAllItems();	
			
	POSITION    pos,oldPos;
	_examplar_prop *pProp;	

	for (pos = m_pProp->prop_list.GetHeadPosition(); pos;)
	{			
		oldPos = pos;
		pProp = &m_pProp->prop_list.GetNext(pos);					       
    DisplayProperty(pProp,oldPos);
	}			
}

void CFormFolderProp::DisplayProperty(_examplar_prop *pProp,POSITION pos)
{ 
  LVITEM		  lvi;
  CString	    csTmp,csValue;  
  if (pProp)
	{		
			csTmp = GetNameFromDesc(pProp->dwDesc);			
	
			lvi.mask     = LVIF_TEXT | LVIF_PARAM;
			lvi.iItem    = m_LC_index.GetItemCount();
			lvi.iSubItem = 0;  				
			lvi.iImage   = 0;      
			lvi.lParam   = (long)pos;				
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

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormFolderProp::OnRclickfound(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CPoint point;
	GetCursorPos(&point); 
	CMenu Menu;		
	Menu.LoadMenu(IDR_LC_FOLDER_PROP);
	
	CMenu* popup = Menu.GetSubMenu(0);
	long lRet = popup->TrackPopupMenu(TPM_LEFTALIGN|TPM_RETURNCMD , point.x, point.y, this, NULL);
  switch (lRet)
  {
    case ID_MENU_REFRESH: DisplayProperties(); break;
    case ID_MENU_REMOVE:  OnRemove(); break;
    case ID_MENU_SAVE:    OnSave(); break;
    case ID_MENU_LOAD:    OnLoad(); break;
    case ID_MENU_MODIFY:  OnModify(); break;
    case ID_EDIT_COPY:    Copy(); break;
    case ID_EDIT_PASTE:   Paste(); break;
    case ID_EDIT_SELECT_ALL:OnEditSelectAll(); break;
  }
		
	*pResult = 0;
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormFolderProp::OnRemove()
{
  LVITEM lvi;
  POSITION posLC;	

  lvi.mask     = LVIF_PARAM;
  posLC = m_LC_index.GetFirstSelectedItemPosition();
	while (posLC)  
	{						
			lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
			m_LC_index.GetItem(&lvi);

			if (lvi.lParam)																	    
      {
				 m_pProp->prop_list.RemoveAt((POSITION)lvi.lParam);        			
         m_LC_index.DeleteItem(lvi.iItem);
         posLC = m_LC_index.GetFirstSelectedItemPosition();
      }		
  }
}

void CFormFolderProp::OnSave()
{
  m_pDoc->SavePropFolder(m_pProp);  
  CFrameFolderProp * pFrame = (CFrameFolderProp*)GetParentFrame();
  pFrame->RefreshFiles();
}

void CFormFolderProp::OnLoad()
{
  m_pDoc->LoadPropFolder(m_pProp);
  DisplayProperties();
}


void CFormFolderProp::OnModify()
{
  LVITEM lvi;
  POSITION posLC;	

  lvi.mask     = LVIF_PARAM;
  posLC = m_LC_index.GetFirstSelectedItemPosition();
	if (posLC)  
	{						
			lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
			m_LC_index.GetItem(&lvi);

			if (lvi.lParam)																	    
      {
        _examplar_prop *pProp;
        pProp = &m_pProp->prop_list.GetAt((POSITION)lvi.lParam);  
        CDlgPropEdit dlg(NULL,pProp,FALSE);
				if (dlg.DoModal()==IDOK)        
          DisplayProperties();
      }
  }
}

void CFormFolderProp::OnDblclkfound(NMHDR* pNMHDR, LRESULT* pResult) 
{
  OnModify();
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormFolderProp::OnBegindragIndex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
  POSITION posLC;	
  posLC = m_LC_index.GetFirstSelectedItemPosition();
  if (posLC)
  {	
    m_bDrag = TRUE;
    SetCapture();     
    HCURSOR hCursor = LoadCursor(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDC_FOLDER));
    SetCursor(hCursor);
  }
	  
	*pResult = 0;
}

void CFormFolderProp::OnLButtonUp(UINT nFlags, CPoint point) 
{
  if (m_bDrag)
  {
    CWnd* pWnd;
    LVITEM lvi;
    POSITION posLC;	
    _examplar_prop *pProp;
    lvi.mask     = LVIF_PARAM;

                           
    m_bDrag = FALSE;
    SetCursor(LoadCursor(NULL,IDC_ARROW));
    ReleaseCapture();    
    ClientToScreen(&point);
    HWND hWnd = ::WindowFromPoint(point);
    while (hWnd && hWnd != m_hWnd)
    {       
      pWnd = FromHandlePermanent(hWnd);
      CRuntimeClass * pRuntime = pWnd->GetRuntimeClass();            
      if (pRuntime && pWnd->IsKindOf(RUNTIME_CLASS(CFormProperty))) 
      {        
        posLC = m_LC_index.GetFirstSelectedItemPosition();
	      while (posLC)  
	      {						
			    lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
			    m_LC_index.GetItem(&lvi);
			    if (lvi.lParam)																	    
          {            
				    pProp = &m_pProp->prop_list.GetAt((POSITION)lvi.lParam);        			                     
            pWnd->SendMessage(WM_USER_ADD_PROP,(WPARAM)pProp,0);
          }
        }         
        break;
      }
      else if (pRuntime && pWnd->IsKindOf(RUNTIME_CLASS(CFormText)))
      {
        CFormText *pText = (CFormText*)pWnd;
        if (pText->m_ED_decode.m_bLock) 
        {
          AfxMessageBox("The target window is locked. Push the Edit button to unlock it.");
          break;
        }
        else
        {
          posLC = m_LC_index.GetFirstSelectedItemPosition();
	        while (posLC)  
	        {						
			      lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
			      m_LC_index.GetItem(&lvi);
			      if (lvi.lParam)																	    
            {
				      pProp = &m_pProp->prop_list.GetAt((POSITION)lvi.lParam);    
              pWnd->SendMessage(WM_USER_ADD_PROP,(WPARAM)pProp,0);
            }
          }
        }         
        break;
      }      
      else
      {
        pWnd = pWnd->GetParent();      
        hWnd = (pWnd)?pWnd->m_hWnd:NULL;
      }
    }
  }
  
	CFormList::OnLButtonUp(nFlags, point);
}

///////////////////////////////////////////////////
///////////////////////////////////////////////////
void CFormFolderProp::OnEditSelectAll() 
{
	int iCount = m_LC_index.GetItemCount();
	
  for (int iX = 0; iX < iCount ; iX++)  
    m_LC_index.SetItemState(iX,LVIS_SELECTED,LVIS_SELECTED);   
}

void CFormFolderProp::OnEditCopy() 
{
  LVITEM lvi;
  POSITION posLC;	
  _examplar_prop *pProp;
  lvi.mask     = LVIF_PARAM;

  m_pDoc->m_aSelectedProp.RemoveAll();

  posLC = m_LC_index.GetFirstSelectedItemPosition();
	while (posLC)  
	{						
	  lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
	  m_LC_index.GetItem(&lvi);
	  if (lvi.lParam)																	    
    {            
	    pProp = &m_pProp->prop_list.GetAt((POSITION)lvi.lParam);        			                     
      m_pDoc->m_aSelectedProp.AddTail(*pProp);
    }
  }                 
}

///////////////////////////////////////////////////
///////////////////////////////////////////////////
void CFormFolderProp::Copy()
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
        pProp = &m_pProp->prop_list.GetAt((POSITION)lvi.lParam);   				       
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

void CFormFolderProp::Paste()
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
        m_pProp->prop_list.AddTail(Prop);
      }

      ar.Close ();
      mf.Detach ();
      ::GlobalUnlock (hClipboardData);      
      DisplayProperties();
    }
  }
}


BOOL CFormFolderProp::PreTranslateMessage(MSG* pMsg) 
{
  if (pMsg->message == WM_KEYDOWN)
  {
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
