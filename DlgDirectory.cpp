//////////////////////////////////////////////////////////////////////
///////                                                        ///////
///////    Display Directory info (based on directory file )   ///////
///////                                                        ///////
///////                                                        ///////
//////////////////////////////////////////////////////////////////////
// Resource ID : IDD_DIRECTORY
// DlgDirectory.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "ModDialog.h"
#include "DlgDirectory.h"
#include "dlgprogress.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNAMIC(CDlgDirectory, CModDialog)

/////////////////////////////////////////////////////////////////////////////
// CDlgDirectory dialog


CDlgDirectory::CDlgDirectory(CReaderDoc	* pDoc,CWnd* pParent /*=NULL*/)
	: CModDialog(CDlgDirectory::IDD,WM_USER_DIRINFO,pDoc, pParent)
{
	//{{AFX_DATA_INIT(CDlgDirectory)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
    m_iSortAsc = -1;  
}


void CDlgDirectory::DoDataExchange(CDataExchange* pDX)
{
	CModDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgDirectory)
	DDX_Control(pDX, LC_index, m_LC_index);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgDirectory, CModDialog)
	//{{AFX_MSG_MAP(CDlgDirectory)
	ON_NOTIFY(NM_RCLICK, LC_index, OnRclickindex)
	ON_WM_SIZE()    
	ON_BN_CLICKED(PB_search, OnSearch)
	ON_COMMAND(ID_MENU_SYNC, OnMenuSync)
	ON_NOTIFY(LVN_COLUMNCLICK, LC_index, OnColumnclickindex)
	ON_WM_DESTROY()
  ON_WM_SYSCOMMAND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgDirectory message handlers

BOOL CDlgDirectory::OnInitDialog() 
{
	CModDialog::OnInitDialog();			
	
	SetIcon(::LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_HELP)),0);

	CRect rect;
	m_LC_index.GetClientRect(&rect);
	int nColIntervalI = rect.Width()/3; 
  
  m_LC_index.InsertColumn(0, _T("Num"));
	m_LC_index.InsertColumn(1, _T("Entry"));
	m_LC_index.InsertColumn(2, _T("Group"));	
	m_LC_index.InsertColumn(3, _T("Uncomp. size"));
  m_LC_index.SetColumnWidth(0, 40);
	m_LC_index.SetColumnWidth(1, nColIntervalI-13);							  
	m_LC_index.SetColumnWidth(2, nColIntervalI-13);  
	m_LC_index.SetColumnWidth(3, nColIntervalI-14);  	

	ListView_SetExtendedListViewStyle(m_LC_index.m_hWnd,LVS_EX_FULLROWSELECT);
	
  Search();
    
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgDirectory::OnSearch() 
{
    Search();	
}

void CDlgDirectory::Search()
{
  CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return;

    POSITION    pos,oldPos;
    _entry *pEntry;
    BOOL    bFound = FALSE;
    for (pos = pSave->m_aEntries.GetHeadPosition(); pos && !bFound;)
    {
        oldPos = pos;
        pEntry = &pSave->m_aEntries.GetNext(pos);
        bFound = (pEntry->GetType() == ENT_DIR);
    }

    if (bFound)    
        Display(pEntry);    	
}

void CDlgDirectory::Reset()
{
	if (!m_LC_index.m_hWnd) return;
	
	m_LC_index.DeleteAllItems();			
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

void CDlgDirectory::Display(_entry* pEntry)
{  
  LVITEM	   lvi;  
  BOOL       bFound;
  int        iIdx,iY,iBlock = pEntry->filesize/16;
  DWORD      dwType,dwGroup,dwInstance,dwUnknown;
  DWORD      dwHType,dwHGroup,dwHInstance;
  _entry    *pFile;
  POSITION   pos,oldPos;  
  CString    csNum,csType,csGroup,csInstance,csUnknown,csTmp;
  _directory dirData,*pDirData;
  char      *pBuffer;
  ULONG      iSize;
  
  CSave	* pSave = m_pDoc->GetSave();		
  if (!pSave) return;
  
  lvi.mask     = LVIF_TEXT | LVIF_PARAM;
  lvi.iSubItem = 0;  
  lvi.iImage   = 0;  
  
  CDlgProgress Dlg(iBlock,this);
  Dlg.OpenWindow();
  
  oldPos = NULL;
  m_LC_index.DeleteAllItems();
  m_aDir.RemoveAll();

  pEntry->GetRawFile(&pBuffer,&iSize);
  for (int iX = 0; iX < iBlock; iX++)
  {
    if (!ProgressCallBack((long)&Dlg,iX)) break;
    
    dwType     = *(long*)(pBuffer+iX*16);
    dwGroup    = *(long*)(pBuffer+iX*16+4);
    dwInstance = *(long*)(pBuffer+iX*16+8);
    dwUnknown  = *(long*)(pBuffer+iX*16+12);
    
    bFound = FALSE;
    if (oldPos)
    {
      for (pos = oldPos, iY = 0; pos && !bFound && iY<100; iY++)
      {
        oldPos      = pos;
        pFile       = &pSave->m_aEntries.GetNext(pos);
        dwHType     = *(long*)(pFile->buffer);
        dwHGroup    = *(long*)(pFile->buffer+4);
        dwHInstance = *(long*)(pFile->buffer+8);       
        bFound      = (dwType == dwHType && dwGroup == dwHGroup && dwInstance == dwHInstance);
      }
    }
    if (!bFound)
      for (pos = pSave->m_aEntries.GetHeadPosition(); pos && !bFound;)
      {
        oldPos      = pos;
        pFile       = &pSave->m_aEntries.GetNext(pos);
        dwHType     = *(long*)(pFile->buffer);
        dwHGroup    = *(long*)(pFile->buffer+4);
        dwHInstance = *(long*)(pFile->buffer+8);       
        bFound      = (dwType == dwHType && dwGroup == dwHGroup && dwInstance == dwHInstance);			   
      }
      
      dirData.order	= (bFound && pFile)?pFile->order:-1;
      dirData.type	= dwType;
      dirData.group	= dwGroup;
      dirData.instance= dwInstance;
      dirData.unknown = dwUnknown;
      dirData.entry		= (bFound)?pFile:0;
      m_aDir.AddTail(dirData);
  }
  
  for (pos = m_aDir.GetHeadPosition(); pos;)
  {
    oldPos = pos;
    pDirData = &m_aDir.GetNext(pos);
    if (pDirData->entry)        
    {	
      pFile = pDirData->entry;
      csNum.Format("%d",pFile->order);
      csType = GetPreview(pFile->flag);
      csGroup = GetNameFromTypeID(pFile->GetType());
    }
    else
    {            
      csNum.Format("0x%08X",pDirData->instance);
      csType.Format("0x%08X",pDirData->type);
      csGroup.Format("0x%08X",pDirData->group);            			
    }        
    csUnknown.Format("0x%08X",pDirData->unknown);  
    
    lvi.pszText  = (LPSTR)(LPCSTR)csNum;	   
    lvi.iItem    = m_LC_index.GetItemCount();				
    lvi.lParam   = (long)oldPos;
    iIdx = m_LC_index.InsertItem(&lvi);          
    m_LC_index.SetItemText(iIdx,1,csType);    			
    m_LC_index.SetItemText(iIdx,2,csGroup);    					
    m_LC_index.SetItemText(iIdx,3,csUnknown);
  }
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CDlgDirectory::OnSize(UINT nType, int cx, int cy) 
{
	CModDialog::OnSize(nType, cx, cy);
	
	if (m_LC_index.m_hWnd)	
		m_LC_index.SetWindowPos(NULL,0,0,cx-20,cy-50,SWP_NOMOVE|SWP_NOZORDER);				
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CDlgDirectory::OnRclickindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CPoint point;
	GetCursorPos(&point); 
	CMenu Menu;		
	Menu.LoadMenu(IDR_LCFOUND);
	
	CMenu* popup = Menu.GetSubMenu(0);
	popup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this, NULL); 
	
	*pResult = 0;
}

void CDlgDirectory::OnMenuSync() 
{
	_directory	*pData;
	POSITION posLC = m_LC_index.GetFirstSelectedItemPosition();
	if (posLC)
	{	   
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_index.GetNextSelectedItem(posLC);	
		m_LC_index.GetItem(&lvi);
		pData = &m_aDir.GetAt((POSITION)lvi.lParam);    
		m_pParent->SendMessage(WM_USER_SELENTRY,1,(long)pData->entry);
	}	
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
static int CALLBACK CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
  CDlgDirectory* pDlg = (CDlgDirectory*)lParamSort;

  CSave	* pSave = pDlg->m_pDoc->GetSave();		
  
  _directory	*pData1,*pData2;
  pData1 = &pDlg->m_aDir.GetAt((POSITION)lParam1);	
  pData2 = &pDlg->m_aDir.GetAt((POSITION)lParam2);	
  switch (pDlg->m_iSortCol)
  {
	case 0:
      if (pData1->order > pData2->order) return -1*pDlg->m_iSortAsc;
      if (pData1->order < pData2->order) return 1*pDlg->m_iSortAsc;
      else return 0;  
    case 1:
	  if (pData1->type > pData2->type) return -1*pDlg->m_iSortAsc;
	  if (pData1->type < pData2->type) return 1*pDlg->m_iSortAsc;
	  else return 0;
	case 2:
      if (pData1->group > pData2->group) return -1*pDlg->m_iSortAsc;
      if (pData1->group < pData2->group) return 1*pDlg->m_iSortAsc;
      else return 0;  	
	case 3:
      if (pData1->unknown > pData2->unknown) return -1*pDlg->m_iSortAsc;
      if (pData1->unknown < pData2->unknown) return 1*pDlg->m_iSortAsc;
      else return 0; 
  }

  return 0;
} 



void CDlgDirectory::OnColumnclickindex(NMHDR* pNMHDR, LRESULT* pResult) 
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

void CDlgDirectory::OnDestroy() 
{
	CModDialog::OnDestroy();
  //delete this;		
}

void CDlgDirectory::OnSysCommand( UINT nID, LPARAM lParam )
{	
  CModDialog::OnSysCommand(nID,lParam);
  if (nID == SC_CLOSE)   
    ShowWindow(SW_HIDE);
}

