// TabLotList.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "common.h"
#include "TabLotList.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTabLotList dialog


CTabLotList::CTabLotList(int iForm,CWnd* pParent /*=NULL*/)
	: CTabPageSSL(CTabLotList::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTabLotList)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pEx = NULL;
  m_iForm = iForm;
}


void CTabLotList::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTabLotList)
	DDX_Control(pDX, LC_index, m_LC_index);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTabLotList, CTabPageSSL)
	//{{AFX_MSG_MAP(CTabLotList)
	ON_NOTIFY(LVN_ITEMCHANGED, LC_index, OnItemchangedindex)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTabLotList message handlers



BOOL CTabLotList::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();
	
 	CRect rect;
	m_LC_index.GetClientRect(&rect);
	int nColIntervalF = rect.Width()/8; 

  m_LC_index.InsertColumn(0, _T("Property"));  
  m_LC_index.InsertColumn(1, _T("Name"));
  m_LC_index.InsertColumn(2, _T("Value"));
  m_LC_index.SetColumnWidth(0, nColIntervalF*3);  
  m_LC_index.SetColumnWidth(1, nColIntervalF*5);  
  m_LC_index.SetColumnWidth(2, nColIntervalF*10);  

  ListView_SetExtendedListViewStyle(m_LC_index.m_hWnd, LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT);  

	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

/////////////////////////////////////////////////////////////////////////////
void CTabLotList::SetPtr(_examplar *pEx)
{
  m_pEx = pEx; 
  
  Display();
}

/////////////////////////////////////////////////////////////////////////////
void CTabLotList::Reset()
{
  if (!m_LC_index.m_hWnd) return;

  m_LC_index.DeleteAllItems();  
}

/////////////////////////////////////////////////////////////////////////////
void CTabLotList::UpdateDisplay(POSITION pos)
{
  LVITEM      lvi;
  int iCount = m_LC_index.GetItemCount();
  for (int iX = 0; iX < iCount ; iX++)
  {
    lvi.mask     = LVIF_PARAM;
    lvi.iItem    = iX;
    m_LC_index.GetItem(&lvi);		
    if (lvi.lParam == (long)pos)
    {
      _examplar_prop *pProp = &m_pEx->aExamplar.GetAt(pos);
      CString csTmp = GetTextFromProp(pProp);
      m_LC_index.SetItemText(iX,2,csTmp); 
    }
  }
}

/////////////////////////////////////////////////////////////////////////////
void CTabLotList::Display()
{
 	LVITEM      lvi;
  POSITION    pos,oldPos;
  _examplar_prop *pProp;
  CString     csTmp; 
  CListCtrl   *pList=NULL;
  BOOL        bFound;

  if (!m_pEx) return;

  Reset();	

  lvi.mask     = LVIF_TEXT | LVIF_PARAM;

  for (pos = m_pEx->aExamplar.GetHeadPosition(); pos;)
  {
    oldPos= pos;
    pProp = &m_pEx->aExamplar.GetNext(pos);    
    if (pProp->dwDesc >= 0x88EDC900 && pProp->dwDesc < 0x88EDCDFF && pProp->dwValue.GetSize())
    {
      pList  = NULL;      
      switch (m_iForm)
      {
        case 0: bFound = (pProp->dwValue.GetAt(0)==0x00); break;
        case 1: bFound = (pProp->dwValue.GetAt(0)==0x02 && !pProp->dwValue.GetAt(1)); break;
        case 2: bFound = (pProp->dwValue.GetAt(0)==0x02 && pProp->dwValue.GetAt(1)); break;
        case 3: bFound = (pProp->dwValue.GetAt(0)==0x01); break;
        case 4: bFound = (pProp->dwValue.GetAt(0)==0x04); break;
        default:bFound = FALSE;
      }    
       
      if (bFound)
      {
          lvi.iItem    = m_LC_index.GetItemCount();
		    	lvi.iSubItem = 0;  				
		    	lvi.iImage   = 0;      
		    	lvi.lParam   = (long)oldPos;	
          csTmp.Format("0x%08X",pProp->dwDesc);						      
		    	lvi.pszText  = (LPSTR)(LPCSTR)csTmp;    
		    	int iIdx = m_LC_index.InsertItem(&lvi);  
                  
          CFrameWnd *pFrame = GetParentFrame();
          if (pFrame)
          {
            _img_lot_3d *pLot = (_img_lot_3d*)pFrame->SendMessage(WM_USER_GETINFO,1,pProp->dwDesc);
            if (pLot)
              m_LC_index.SetItemText(iIdx,1,pLot->m_csName); 
          }

          csTmp = GetTextFromProp(pProp);
          m_LC_index.SetItemText(iIdx,2,csTmp); 

          ListView_SetItemState (m_LC_index.m_hWnd, iIdx,UINT((int(TRUE) + 1) << 12), LVIS_STATEIMAGEMASK);
      }
    }
  }
}

/////////////////////////////////////////////////////////////////////////////

void CTabLotList::OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;	
	
	*pResult = 0;

  if (pNMListView->uOldState == 0 && pNMListView->uNewState == 0)
		return;	// No change

  BOOL bPrevState = (BOOL)(((pNMListView->uOldState & 
				LVIS_STATEIMAGEMASK)>>12)-1);   // Old check box state
	if (bPrevState < 0)	// On startup there's no previous state 
		bPrevState = 0; // so assign as false (unchecked)

	// New check box state
	BOOL bChecked=(BOOL)(((pNMListView->uNewState & LVIS_STATEIMAGEMASK)>>12)-1);   
	if (bChecked < 0) // On non-checkbox notifications assume false
		bChecked = 0; 

  if (pNMListView->uNewState == 3)
  {
	  LVITEM lvi;	
	  lvi.mask     = LVIF_PARAM;
	  lvi.iItem    = pNMListView->iItem;	  
	  m_LC_index.GetItem(&lvi);	      
    GetParent()->GetParent()->SendMessage(WM_USER_DISPLAY,lvi.lParam,0);
  }

	if (bPrevState == bChecked) // No change in check box
		return;
  
  GetParent()->GetParent()->SendMessage(WM_USER_GET_DATA,0,0);
}

POSITION CTabLotList::GetSel()
{
  POSITION pos = m_LC_index.GetFirstSelectedItemPosition();
  if (pos)
  {
    LVITEM lvi;	
	  lvi.mask     = LVIF_PARAM;
	  lvi.iItem    = m_LC_index.GetNextSelectedItem(pos);
	  m_LC_index.GetItem(&lvi);	
    return (POSITION)lvi.lParam;
  }
  return NULL;
}

/////////////////////////////////////////////////////////////////////////////

void CTabLotList::GetData(CDWordArray &aExcl)
{
  LVITEM          lvi;  
  _examplar_prop *pProp;	    	
	
  lvi.mask     = LVIF_PARAM;		
  for (int iX = 0; iX < m_LC_index.GetItemCount(); iX++)
  {
    if (!ListView_GetCheckState(m_LC_index.m_hWnd,iX))
    {
      lvi.iItem    =  iX;
		  m_LC_index.GetItem(&lvi);		
      pProp = &m_pEx->aExamplar.GetAt((POSITION)lvi.lParam);
      if (pProp)      
         aExcl.Add(pProp->dwDesc);         
    }
  }
}

void CTabLotList::OnSize(UINT nType, int cx, int cy) 
{
	CTabPageSSL::OnSize(nType, cx, cy);
	
  if (m_LC_index.m_hWnd)
    m_LC_index.SetWindowPos(NULL,0,0,cx,cy,SWP_NOZORDER);
	
}
