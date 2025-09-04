// DlgListHeader.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgListHeader.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgListHeader dialog


CDlgListHeader::CDlgListHeader(CReaderDoc *pDoc, CWnd* pParent /*=NULL*/)
	: CDialog(CDlgListHeader::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgListHeader)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pDoc = pDoc;
}


void CDlgListHeader::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgListHeader)
	DDX_Control(pDX, PB_up, m_PB_up);
	DDX_Control(pDX, PB_down, m_PB_down);
	DDX_Control(pDX, LC_index, m_LC_index);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgListHeader, CDialog)
	//{{AFX_MSG_MAP(CDlgListHeader)
	ON_NOTIFY(LVN_ITEMCHANGED, LC_index, OnItemchangedindex)
	ON_BN_CLICKED(PB_down, OnDown)
	ON_BN_CLICKED(PB_up, OnUp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgListHeader message handlers
BOOL CDlgListHeader::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
  m_bInit = TRUE;
  ListView_SetExtendedListViewStyle(m_LC_index.m_hWnd, LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT);
	  
  m_PB_up.SetIcon(::LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_up)));
  m_PB_down.SetIcon(::LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_down)));

   CRect rect;
  m_LC_index.GetClientRect(&rect);
  int nColInterval = rect.Width();  

  m_LC_index.InsertColumn(0, _T("Columns"));
  m_LC_index.SetColumnWidth(0, nColInterval);		
  
  POSITION pos;                              
  _column_header *pCol;  

  for (pos = m_pDoc->m_aColHeader.GetHeadPosition(); pos;)
  {
    pCol = &m_pDoc->m_aColHeader.GetNext(pos);      
    if (pCol->id != 1)
      m_aColHeader.AddTail(*pCol);
  }
  Display();
  m_bInit = FALSE;
  return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE

}


void CDlgListHeader::Display()
{
  POSITION pos,oldPos;
  int      iX;
  CString  csTmp;
  _column_header *pCol; 

  LVITEM      lvi;
  lvi.mask     = LVIF_TEXT | LVIF_PARAM;	
  lvi.iImage   = 0;      
	lvi.iSubItem = 0;  

  m_LC_index.DeleteAllItems();
 					 

  for (pos = m_aColHeader.GetHeadPosition(),iX=0; pos;iX++)
  {
      oldPos = pos;
      pCol = &m_aColHeader.GetNext(pos);      
      lvi.iItem    = iX;
      lvi.lParam   = (long)oldPos;
      csTmp = GetColHeader(pCol->id);
      lvi.pszText  = (LPSTR)(LPCSTR)csTmp;
      int iIdx = m_LC_index.InsertItem(&lvi);  	         
      SetLVCheck(iIdx,pCol->visible);      
  }
	
}

void CDlgListHeader::SetLVCheck (WPARAM ItemIndex, BOOL bCheck)
{
	ListView_SetItemState (m_LC_index.m_hWnd, ItemIndex, 
		UINT((int(bCheck) + 1) << 12), LVIS_STATEIMAGEMASK);
}

void CDlgListHeader::OnOK() 
{
	POSITION pos;  
  _column_header *pCol;  

  m_pDoc->m_aColHeader.RemoveAll();
  for (pos = m_aColHeader.GetHeadPosition(); pos;)
  {
    pCol = &m_aColHeader.GetNext(pos);          
    m_pDoc->m_aColHeader.AddTail(*pCol);
  }
	
	CDialog::OnOK();
}


void CDlgListHeader::OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
 	*pResult = 0;

  if (!pNMListView->uOldState && !pNMListView->uNewState)
    return;

  if (m_bInit) return;

  BOOL bChecked = ListView_GetCheckState(m_LC_index.m_hWnd, pNMListView->iItem);

  LVITEM lvi;
  lvi.mask     = LVIF_PARAM;
  lvi.iItem    = pNMListView->iItem;	
  m_LC_index.GetItem(&lvi);	 
  if (lvi.lParam)
  {
    _column_header *pCol;
    pCol = &m_aColHeader.GetAt((POSITION)lvi.lParam);
    pCol->visible = bChecked;
  }  
	
	*pResult = 0;
}

void CDlgListHeader::OnDown() 
{	
  POSITION posLC = m_LC_index.GetFirstSelectedItemPosition();
  m_bInit = TRUE;
  if (posLC)
  {
    _column_header Col;  
    LVITEM lvi;
  	lvi.mask     = LVIF_PARAM;
  	lvi.iItem    = m_LC_index.GetNextSelectedItem(posLC);	
    m_LC_index.GetItem(&lvi);	    
    if (lvi.iItem != m_aColHeader.GetCount()-1)
    {
       Col = m_aColHeader.GetAt((POSITION)lvi.lParam);
       POSITION pos = (POSITION)lvi.lParam;
       m_aColHeader.GetNext(pos);       
       m_aColHeader.InsertAfter(pos,Col);
       m_aColHeader.RemoveAt((POSITION)lvi.lParam);       
       Display();
       m_LC_index.SetItemState(lvi.iItem+1, LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
  	   m_LC_index.EnsureVisible(lvi.iItem+1, FALSE);
    }    
  }	
  m_bInit = FALSE;
}

void CDlgListHeader::OnUp() 
{
  POSITION posLC = m_LC_index.GetFirstSelectedItemPosition();
  m_bInit = TRUE;
  if (posLC)
  {
    _column_header Col;  
    LVITEM lvi;
  	lvi.mask     = LVIF_PARAM;
  	lvi.iItem    = m_LC_index.GetNextSelectedItem(posLC);	
    m_LC_index.GetItem(&lvi);	    
    if (lvi.iItem != 0)
    {
       Col = m_aColHeader.GetAt((POSITION)lvi.lParam);
       POSITION pos,oldPos;
       for (pos = m_aColHeader.GetHeadPosition();pos;)
       {
         oldPos = pos;         
         m_aColHeader.GetNext(pos);         
         if (pos == (POSITION)lvi.lParam)                    
           break;         
       }

       if (pos)
       {
          m_aColHeader.InsertBefore(oldPos,Col);
          m_aColHeader.RemoveAt((POSITION)lvi.lParam);
          Display();
          m_LC_index.SetItemState(lvi.iItem-1, LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
  	      m_LC_index.EnsureVisible(lvi.iItem-1, FALSE);
       }
    }   
  }	
  m_bInit = FALSE;
}
