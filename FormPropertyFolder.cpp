// FormPropertyFolder.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "FormPropertyFolder.h"
#include "framefolderprop.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormPropertyFolder

IMPLEMENT_DYNCREATE(CFormPropertyFolder, CFormView)

CFormPropertyFolder::CFormPropertyFolder()
	: CFormView(CFormPropertyFolder::IDD)
{
	//{{AFX_DATA_INIT(CFormPropertyFolder)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pDoc = NULL;
}

CFormPropertyFolder::~CFormPropertyFolder()
{
}

void CFormPropertyFolder::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormPropertyFolder)
	DDX_Control(pDX, LC_index, m_LC_index);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormPropertyFolder, CFormView)
	//{{AFX_MSG_MAP(CFormPropertyFolder)
	ON_WM_SIZE()
	ON_NOTIFY(NM_RCLICK, LC_index, OnRclickindex)
	ON_NOTIFY(LVN_ITEMCHANGED, LC_index, OnItemchangedindex)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormPropertyFolder message handlers

void CFormPropertyFolder::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
		
  CBitmap cBmp;
  HIMAGELIST hList = ImageList_Create(16,16, ILC_COLOR8 | ILC_MASK , 8, 1);
  m_cImageList.Attach(hList);
  
  cBmp.LoadBitmap(IDB_FOLDER);
  m_cImageList.Add(&cBmp, RGB(0,128 , 128));

  m_LC_index.SetImageList(&m_cImageList, LVSIL_SMALL);

  Refresh();
}

void CFormPropertyFolder::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	  	
	if (m_LC_index.m_hWnd)	
		m_LC_index.SetWindowPos(NULL,0,0,cx,cy,SWP_NOZORDER);			
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormPropertyFolder::SetPtr(CReaderDoc* pDoc)
{
  m_pDoc       = pDoc;  
  Refresh();
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormPropertyFolder::Refresh()
{
  LVITEM lvi;
  int    iItem(0);
  char   drive[_MAX_DRIVE];
  char   dir[_MAX_DIR];
  char   fname[_MAX_FNAME];
  char   ext[_MAX_EXT];


  m_LC_index.DeleteAllItems();

  lvi.mask =  LVIF_TEXT|LVIF_PARAM|LVIF_IMAGE;	
  lvi.lParam    = 0;
	lvi.iItem     = iItem;
	lvi.iSubItem  = 0;
  lvi.iImage    = 0;
	lvi.pszText   = (LPTSTR)(LPCTSTR)"Current";
  lvi.iImage    = 0;
	m_LC_index.InsertItem(&lvi);

  if (!m_pDoc) return;  
  
  m_pDoc->RescanPropFolder();
  
  _examplar_file *pFile;
  POSITION pos,oldPos;  
  for (pos = m_pDoc->m_aPropFiles.GetHeadPosition(); pos;)
  {
    oldPos = pos;
    pFile  = &m_pDoc->m_aPropFiles.GetNext(pos);
    lvi.lParam  = (long)oldPos;
    lvi.iItem   = iItem++;
    _splitpath( pFile->filename, drive, dir, fname, ext );
    lvi.pszText = fname;
    m_LC_index.InsertItem(&lvi);
  }     
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormPropertyFolder::OnRclickindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CPoint point;
	GetCursorPos(&point); 
	CMenu Menu;		
	Menu.LoadMenu(IDR_LC_FOLDER_PROP_D);
	
	CMenu* popup = Menu.GetSubMenu(0);
	long lRet = popup->TrackPopupMenu(TPM_LEFTALIGN|TPM_RETURNCMD , point.x, point.y, this, NULL);
  switch (lRet)
  {
    case ID_MENU_REFRESH: Refresh(); break;    
  }
	
	*pResult = 0;
}

void CFormPropertyFolder::OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
  if (pNMListView->uNewState != 3) return;	

  LVITEM		  lvi;		
  lvi.mask     = LVIF_PARAM;
	lvi.iItem    = pNMListView->iItem;	  
	m_LC_index.GetItem(&lvi);
	
  _examplar_file *pFile;
  if (lvi.lParam)      
    pFile = &m_pDoc->m_aPropFiles.GetAt((POSITION)lvi.lParam);  
  else  
    pFile = &m_pDoc->m_aPropFolder;  

  ((CFrameFolderProp*)GetParentFrame())->Refresh(pFile);

	*pResult = 0;
}

