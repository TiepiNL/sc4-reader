// DlgCohort.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "ModDialog.h"
#include "DlgCohort.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNAMIC(CDlgCohort, CModDialog)

/////////////////////////////////////////////////////////////////////////////
// CDlgCohort dialog


CDlgCohort::CDlgCohort(CReaderDoc	* pDoc, CWnd* pParent /*=NULL*/)
	: CModDialog(CDlgCohort::IDD, 0 ,pDoc, pParent)
{
	//{{AFX_DATA_INIT(CDlgCohort)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT	
	m_iSortAsc = -1;	
}


void CDlgCohort::DoDataExchange(CDataExchange* pDX)
{
	CModDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgCohort)
	DDX_Control(pDX, LC_index, m_LC_index);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgCohort, CModDialog)
	//{{AFX_MSG_MAP(CDlgCohort)
	ON_WM_SIZE()
	ON_NOTIFY(LVN_COLUMNCLICK, LC_index, OnColumnclickindex)
	ON_NOTIFY(NM_RCLICK, LC_index, OnRclickindex)
	ON_COMMAND(ID_MENU_PARENTCOHORT_SYNC, OnMenuParentcohortSync)	
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgCohort message handlers

BOOL CDlgCohort::OnInitDialog() 
{
	CModDialog::OnInitDialog();

	_examplar	*pEx;
	LVITEM		lvi;
	POSITION    pos,oldPos;
	CString		csTmp;
	int			iIdx;

	lvi.mask     = LVIF_TEXT | LVIF_PARAM;
	lvi.iSubItem = 0;  
	lvi.iImage   = 0;   
		
	CRect rect;
	m_LC_index.GetClientRect(&rect);
	int nColIntervalI = rect.Width()/5; 
  
	m_LC_index.InsertColumn(0, _T("Exemplar"));
	m_LC_index.InsertColumn(1, _T("Parent 1"));
	m_LC_index.InsertColumn(2, _T("Parent 2"));
	m_LC_index.InsertColumn(3, _T("Parent 3"));
	m_LC_index.SetColumnWidth(0, nColIntervalI*2);							  
	m_LC_index.SetColumnWidth(1, nColIntervalI);  
	m_LC_index.SetColumnWidth(2, nColIntervalI);  
	m_LC_index.SetColumnWidth(3, nColIntervalI);

	ListView_SetExtendedListViewStyle(m_LC_index.m_hWnd,LVS_EX_FULLROWSELECT);
	
	CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return TRUE;

	for (pos = pSave->m_aExemplar.GetHeadPosition(); pos;)
	{
		oldPos = pos;
		pEx = &pSave->m_aExemplar.GetNext(pos);
		
		lvi.pszText  = (LPSTR)(LPCSTR)pEx->csName;	   
		lvi.iItem    = m_LC_index.GetItemCount();				
		lvi.lParam   = (long)oldPos;
		iIdx = m_LC_index.InsertItem(&lvi);  

		csTmp.Format("0x%08X",pEx->dwParentCohort[0]);
		m_LC_index.SetItemText(iIdx,1,csTmp);    	
		csTmp.Format("0x%08X",pEx->dwParentCohort[1]);
		m_LC_index.SetItemText(iIdx,2,csTmp);    				
		csTmp.Format("0x%08X",pEx->dwParentCohort[2]);
		m_LC_index.SetItemText(iIdx,3,csTmp);
	}
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CDlgCohort::OnSize(UINT nType, int cx, int cy) 
{
	CModDialog::OnSize(nType, cx, cy);
	
	if (m_LC_index.m_hWnd)	
		m_LC_index.SetWindowPos(NULL,0,0,cx-10,cy-10,SWP_NOMOVE|SWP_NOZORDER);			
}


static int CALLBACK CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
  CDlgCohort* pDlg = (CDlgCohort*)lParamSort;

  CSave	* pSave = pDlg->m_pDoc->GetSave();		
  
  _examplar	*pData1,*pData2;
  pData1 = &pSave->m_aExemplar.GetAt((POSITION)lParam1);	
  pData2 = &pSave->m_aExemplar.GetAt((POSITION)lParam2);	
  switch (pDlg->m_iSortCol)
  {
    case 0:
	  if (pData1->csName > pData2->csName) return -1*pDlg->m_iSortAsc;
	  if (pData1->csName < pData2->csName) return 1*pDlg->m_iSortAsc;
	  else return 0;
    case 1:
	case 2:
	case 3:
      if (pData1->dwParentCohort[pDlg->m_iSortCol-1] > pData2->dwParentCohort[pDlg->m_iSortCol-1]) return -1*pDlg->m_iSortAsc;
      if (pData1->dwParentCohort[pDlg->m_iSortCol-1] < pData2->dwParentCohort[pDlg->m_iSortCol-1]) return 1*pDlg->m_iSortAsc;
      else return 0;      
  }
  return 0;
} 

void CDlgCohort::OnColumnclickindex(NMHDR* pNMHDR, LRESULT* pResult) 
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

void CDlgCohort::OnRclickindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
 	CPoint point;
	GetCursorPos(&point); 
	CMenu Menu;		
	Menu.LoadMenu(IDR_LC_COHORT);
	
	CMenu* popup = Menu.GetSubMenu(0);
	popup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this, NULL); 
		
	*pResult = 0;
}

void CDlgCohort::OnMenuParentcohortSync() 
{
	CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return;

	_examplar      *pEx;
	_entry		   *pEntry;
    DWORD			dwHType,dwHGroup,dwHInstance;
	POSITION		pos;
	
	POSITION posLC = m_LC_index.GetFirstSelectedItemPosition();
	if (posLC)  
	{
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
		m_LC_index.GetItem(&lvi);
		pEx = &pSave->m_aExemplar.GetAt((POSITION)lvi.lParam);
		if (pEx)
		{
			for (pos = pSave->m_aEntries.GetHeadPosition();pos;)
			{			   
			   pEntry = &pSave->m_aEntries.GetNext(pos);			   
			   dwHType     = *(DWORD*)(pEntry->buffer);
		     dwHGroup    = *(DWORD*)(pEntry->buffer+4);
		     dwHInstance = *(DWORD*)(pEntry->buffer+8);     
			   if (dwHType==pEx->dwParentCohort[0] && 
				     dwHGroup==pEx->dwParentCohort[1] && 
				     dwHInstance==pEx->dwParentCohort[2])
				AfxGetMainWnd()->SendMessage(WM_USER_SELENTRY,1,(long)pEntry);
			}		
		}
	}	
}

void CDlgCohort::PostNcDestroy() 
{	
	CModDialog::PostNcDestroy();
	delete this;
}
