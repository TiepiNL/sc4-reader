// ReaderView.cpp : implementation of the CReaderView class
//

#include "stdafx.h"
#include "Reader.h"
#include "resource.h"
#include "ximage.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "ModDialog.h"
#include "DlgFindEx.h"
#include "DlgIdxAnalyser.h"
#include "DlgFiltersEx.h"
#include "DlgPropFind.h"  
#include "DlgPropFindValue.h"
#include "DlgPropFindPCohort.h"
#include "DlgLotTexPreview.h"
#include "FrameExemplar.h"
#include "FrameFolderProp.h"
#include "DlgProgress.h"
#include "DlgFilters.h"
#include "DlgFileInfo.h"                    
#include "DlgDatInfo.h"
#include "DlgDirectory.h"
#include "DlgFileType.h"
#include "ReaderView.h"
#include "HexEditDlg.h"
#include "DlgGoto.h"
#include "DlgListHeader.h"
#include "DlgGroupPatch.h"


#include "soundfile.h"
#include <io.h>
#include "fshtool.h"

#include "mainfrm.h"
#include "dlgclone.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

int g_iFile=0;

/////////////////////////////////////////////////////////////////////////////
// CReaderView

IMPLEMENT_DYNCREATE(CReaderView, CFormView)

BEGIN_MESSAGE_MAP(CReaderView, CFormView)
	//{{AFX_MSG_MAP(CReaderView)	
	ON_COMMAND(ID_MENU_EXTRACTFILE, OnCreateFile)	
  ON_COMMAND(ID_MENU_REMOVEFILE, OnRemove)
	ON_NOTIFY(LVN_ITEMCHANGED, LC_file, OnItemChangedFile)
	ON_NOTIFY(LVN_COLUMNCLICK, LC_file, OnColumnclickfile)		
	ON_COMMAND(ID_MENU_SAVEDECODEDFILE, OnSaveDecode)
	ON_WM_SIZE()
	ON_COMMAND(ID_MENU_REINDEX, OnReIndex)
	ON_COMMAND(ID_MENU_COPYID, OnCopyEntryId)
	ON_COMMAND(ID_MENU_PASTEID, OnPasteEntryId)	
	ON_NOTIFY(NM_RCLICK, LC_file, OnRclickfile)
	ON_COMMAND(ID_MENU_INSERT, OnMenuInsert)
	ON_COMMAND(ID_MENU_INSERTCOMPRESS, OnMenuInsertcompress)
	ON_COMMAND(ID_OPTION_DISABLEPREVIEW, OnOptionDisablePreview)
	ON_UPDATE_COMMAND_UI(ID_OPTION_DISABLEPREVIEW, OnUpdateOptionDisablePreview)	
	ON_COMMAND(ID_MENU_HEXEDITOR, OnMenuHexeditor)
	ON_COMMAND(ID_MENU_HEXEDITOR_DE, OnMenuHexeditorDecoded)
	ON_COMMAND(ID_MENU_SAVEHEADER, OnMenuSaveHeader)
	ON_COMMAND(ID_MENU_SAVEHEADER_TXT, OnMenuSaveHeaderTxt)
	ON_COMMAND(ID_MENU_RECORD, OnMenuRecord)
	ON_COMMAND(ID_MENU_DIRECTORY, OnMenuDirectory)	
	ON_COMMAND(ID_MENU_TEXTVIEW, OnMenuTextview)
	ON_NOTIFY(NM_DBLCLK, LC_file, OnDblclkfile)
	ON_COMMAND(ID_MENU_CLONE, OnMenuClone)	
	ON_COMMAND(ID_MENU_INSERT_BATCH, OnMenuInsertBatch)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_EDIT_PASTE, OnEditPaste)
	ON_COMMAND(ID_MENU_INSERT_TEMPLATE, OnMenuInsertTemplate)
	ON_COMMAND(ID_MENU_GOTO, OnMenuGoto)
	ON_COMMAND(ID_MENU_RECORD_GROUP, OnMenuRecordGroup)
	ON_COMMAND(ID_MENU_HEXVIEW, OnMenuHexview)
	ON_COMMAND(ID_MENU_PREVIEW, OnMenuPreview)
	ON_COMMAND(ID_MENU_EXPORTSELECTEDFILESINFORMATION, OnMenuExportInformationSelFiles)
	ON_COMMAND(ID_MENU_EXPORTALLFILESINFORMATION, OnMenuExportInformationAll)
	ON_COMMAND(ID_MENU_GEN_INST, OnMenuGenInst)
	ON_COMMAND(ID_MENU_GEN_GROUP, OnMenuGenGroup)
	ON_NOTIFY(LVN_ITEMCHANGING, LC_file, OnItemChangingFile)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_USER_SELENTRY, OnSelEntry)		
  ON_MESSAGE(WM_USER_FILE_INFO, OnFileInfo)
  ON_MESSAGE(WM_USER_RCLICK,OnHeaderRClick)  
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CReaderView construction/destruction


CReaderView::CReaderView()
	: CFormView(CReaderView::IDD)
{
	//{{AFX_DATA_INIT(CReaderView)
	//}}AFX_DATA_INIT
	// TODO: add construction code here  
  m_iSortCol = 0;
  m_iSortAsc = -1;  
  
  m_bPreview = TRUE;
  m_iOldSelected = -1;
  
  m_rRefFile.SetRectEmpty();  
}

CReaderView::~CReaderView()
{      
}

void CReaderView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CReaderView)	
	DDX_Control(pDX, LC_file, m_LC_file);		
	//}}AFX_DATA_MAP
}



BOOL CReaderView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CFormView::PreCreateWindow(cs);
}

static int CALLBACK CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
  CReaderView* pView = (CReaderView*)lParamSort;

  CReaderDoc *pDoc = pView->GetDocument();
  CSave	* pSave = pDoc->GetSave();

  _entry	*pData1,*pData2;
  pData1 = (_entry*)lParam1;	
  pData2 = (_entry*)lParam2;
  int    iX;
  _column_header *pCol;
  BOOL   bFound = FALSE;
  POSITION pos;

  for (pos = pDoc->m_aColHeader.GetHeadPosition(), iX = 0; pos && !bFound; )
  {
    pCol = &pDoc->m_aColHeader.GetNext(pos);
    if (pCol->visible)   
    {
      bFound = (pView->m_iSortCol == iX);    
      iX++;
    }
  }
  
  if (bFound && pCol)
  {
    switch (pCol->id)
    {
     case 0:
    	  if (pData1->flag > pData2->flag) return -1*pView->m_iSortAsc;
    	  if (pData1->flag < pData2->flag) return 1*pView->m_iSortAsc;
    	  else return 0;
  	 case 2:
        if ((pData1->compressed) > (pData2->compressed)) return -1*pView->m_iSortAsc;
        if ((pData1->compressed) < (pData2->compressed)) return 1*pView->m_iSortAsc;
        else return 0;  
      case 3:
        if (pData1->filesize > pData2->filesize) return -1*pView->m_iSortAsc;
        if (pData1->filesize < pData2->filesize) return 1*pView->m_iSortAsc;
        else return 0;  
      case 4:
        if (pData1->filelocation > pData2->filelocation) return -1*pView->m_iSortAsc;
        if (pData1->filelocation < pData2->filelocation) return 1*pView->m_iSortAsc;
        else return 0;  
      case 5:
        if (pData1->order > pData2->order) return -1*pView->m_iSortAsc;
        if (pData1->order < pData2->order) return 1*pView->m_iSortAsc;
        else return 0;    
      case 6:
        if (*(DWORD*)(pData1->buffer+0) > *(DWORD*)(pData2->buffer+0)) return -1*pView->m_iSortAsc;
        if (*(DWORD*)(pData1->buffer+0) < *(DWORD*)(pData2->buffer+0)) return 1*pView->m_iSortAsc;
        else return 0;  
      case 7:
        if (*(DWORD*)(pData1->buffer+4) > *(DWORD*)(pData2->buffer+4)) return -1*pView->m_iSortAsc;
        if (*(DWORD*)(pData1->buffer+4) < *(DWORD*)(pData2->buffer+4)) return 1*pView->m_iSortAsc;
        else return 0;  
      case 8:
        if (*(DWORD*)(pData1->buffer+8) > *(DWORD*)(pData2->buffer+8)) return -1*pView->m_iSortAsc;
        if (*(DWORD*)(pData1->buffer+8) < *(DWORD*)(pData2->buffer+8)) return 1*pView->m_iSortAsc;
        else return 0;  
    }
  }
  return 0;
}

void CReaderView::OnInitialUpdate()
{
  CFormView::OnInitialUpdate();
  
  if (!m_rRefFile.IsRectEmpty()) return; 

  CreateColumns();
 
  m_LC_file.GetWindowRect(m_rRefFile);
  ScreenToClient(m_rRefFile);     
}

void CReaderView::CreateColumns()
{
  CHeaderCtrl* pHeader = (CHeaderCtrl*) m_LC_file.GetDlgItem(0);
  int nColumnCount = pHeader->GetItemCount();
  
  for (int iX = 0; iX < nColumnCount; iX++)
    m_LC_file.DeleteColumn(0);

  POSITION     pos;  
  double       fMul;
  _column_header *pCol;

   CReaderDoc * pDoc = GetDocument();

   CRect rect;
  m_LC_file.GetClientRect(&rect);
  int nColInterval = rect.Width()/7;  

  for (pos = pDoc->m_aColHeader.GetHeadPosition(), iX = 0; pos;)
  {
    pCol = &pDoc->m_aColHeader.GetNext(pos);
    if (pCol->visible && pCol->id != 1)
    {
        m_LC_file.InsertColumn(iX,GetColHeader(pCol->id));  
        switch (pCol->id)
        {
           case COL_H_ENTRY:     fMul = 2; break;
           case COL_H_COMPRESS:  
           case COL_H_FILESIZE:  
           case COL_H_LOCATION:  
           case COL_H_NUM:       fMul = 1; break;
           case COL_H_TYPE:      
           case COL_H_GROUP:     
           case COL_H_INSTANCE:  fMul = 1.5; break;
           default : fMul = 1;
        }
        m_LC_file.SetColumnWidth(iX, nColInterval*fMul);							  
        iX++;
    }
  }

  ListView_SetExtendedListViewStyleEx(m_LC_file.GetSafeHwnd(), LVS_EX_FULLROWSELECT,LVS_EX_FULLROWSELECT);


}

LRESULT CReaderView::OnHeaderRClick(WPARAM wParam, LPARAM lParam)
{
  CDlgListHeader dlg(GetDocument());
  if (dlg.DoModal()==IDOK)
  {      
      CreateColumns();      
      GetDocument()->WriteColumns();
      OnUpdate(NULL,1,0);      
  }
  return 1;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
_entry *CReaderView::GetSelectedEntry()
{
	_entry * pEntry = NULL;
	POSITION pos=NULL;
	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return NULL;
	   
	POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
	if (posLC)  
	{
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
		m_LC_file.GetItem(&lvi);
		pEntry = (_entry*)lvi.lParam;		
	}   
	return pEntry;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

void CReaderView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) 
{	  
  if ((lHint != 1 && lHint != 2  && lHint != 3 && lHint != 4) || !m_LC_file.m_hWnd) return;
	
	_entry	*pData = NULL;
	POSITION pos = NULL,oldPos = NULL;   
	long		 iLastSelected(0),iStep(0); 
  CDlgFilters	 *pFilter = NULL;

  pFilter = ((CMainFrame*)GetParentFrame())->m_pFilter;
	
  m_iOldSelected = -1;

  BeginWaitCursor();
  m_LC_file.DeleteAllItems();    
  EndWaitCursor();

	if (lHint == 2 || lHint == 3)
	{
		CMainFrame *pFrame = ((CMainFrame*)GetParentFrame());		
		
    pFrame->ResetExAnalyser();
    pFrame->ResetChAnalyser();
    pFrame->ResetFindEx();
//    pFrame->ResetIdxanalyser();
    if (pFrame->m_pDatInfo->m_hWnd) pFrame->m_pDatInfo->Display();
	}  
  if (lHint == 3)
  {
    ShowInDecode(NULL,0);
    return;
  }

	CString  csPreview;
	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;	

	
  ShowInDecode(NULL,0);

	POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
	if (posLC)	
		iLastSelected =  m_LC_file.GetNextSelectedItem(posLC);		
	
  m_LC_file.SetItemCount(pSave->m_aEntries.GetCount());
  
	CDlgProgress Dlg(pSave->m_aEntries.GetCount(),this);
	Dlg.OpenWindow();	
	
  if (lHint == 4)
  {
    LVITEM      lvi;  
    _profile_info* pProfileInfo = NULL;
    CSaveProfile * pProfile = GetDocument()->GetProfile();
    if (pProfile)
    {
      pProfileInfo = pProfile->GetProfileInfo();    
      for (POSITION pos = pProfileInfo->filled.GetHeadPosition(); pos;)
      {
        pData  = (_entry*)pProfileInfo->filled.GetNext(pos);

        csPreview = ""; //GetPreview(pData->flag);		
  		
  	  	lvi.mask     = LVIF_TEXT | LVIF_PARAM;
  	  	lvi.iItem    = m_LC_file.GetItemCount();
  	  	lvi.iSubItem = 0;  
  	  	lvi.pszText  = (LPSTR)(LPCSTR)csPreview;
  	  	lvi.iImage   = 0;      
  	  	lvi.lParam   = (long)pData;
  	  	int iIdx = m_LC_file.InsertItem(&lvi);  	      	 
          
        DisplayItem(pData,iIdx);	
      }
    }
  }
  else
  {
  	LVITEM      lvi;  
    m_LC_file.SetRedraw(FALSE);
  	for (pos = pSave->m_aEntries.GetHeadPosition(),iStep=0; pos;iStep++)
  	{
  		oldPos = pos; 
  		pData  = &pSave->m_aEntries.GetNext(pos);	 
  
  		if (!ProgressCallBack((long)&Dlg,iStep)) break;
      
  		if (!pFilter->IsChecked(pData->flag))     
        continue;          
  		
  		csPreview = ""; //GetPreview(pData->flag);		
  		
  		lvi.mask     = LVIF_TEXT | LVIF_PARAM;
  		lvi.iItem    = m_LC_file.GetItemCount();
  		lvi.iSubItem = 0;  
  		lvi.pszText  = (LPSTR)(LPCSTR)csPreview;
  		lvi.iImage   = 0;      
  		lvi.lParam   = (long)pData;
  		int iIdx = m_LC_file.InsertItem(&lvi);  	      	 
        
      DisplayItem(pData,iIdx);	
  	}	
    m_LC_file.SetRedraw(TRUE);
    m_LC_file.Invalidate();
  }

	m_LC_file.SetItemState(iLastSelected, LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
	m_LC_file.EnsureVisible(iLastSelected, FALSE);

	Dlg.DestroyWindow();
}



void CReaderView::DisplayItem(_entry	*pData, int iIdx)
{
  CReaderDoc *pDoc = GetDocument();
  CString csPreview;  
  _column_header *pCol; 
  POSITION pos;
  int      iX;

  for (pos = pDoc->m_aColHeader.GetHeadPosition(),iX=0;pos;)
  {
     pCol = &pDoc->m_aColHeader.GetNext(pos);
     if (pCol->visible && pCol->id != 1)
     {
       csPreview = GetItemInfo(pData,pCol->id);
       m_LC_file.SetItemText(iIdx,iX,csPreview);   
       iX++;
     }
  }          
}


void CReaderView::OnItemChangingFile(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
	*pResult = 0;
}


void CReaderView::OnItemChangedFile(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;  
  *pResult = 0;

	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;
	
	if (pNMListView->uNewState != 3) return;  
  
 	_entry	*pData;
	LVITEM lvi;	
	lvi.mask     = LVIF_PARAM;
	lvi.iItem    = pNMListView->iItem;	  
	m_LC_file.GetItem(&lvi);  
	pData = (_entry*)lvi.lParam;	
	if (pData)
	{	
		OnFileInfo(lvi.lParam,0);
    if (ShowInDecode(pData,(_entry*)pData))       
    {
      m_iOldSelected =  lvi.iItem;
      DisplayItem(pData,lvi.iItem);
    }   
  }  		
}

void CReaderView::OnDblclkfile(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;

  if (pNMListView->iItem < 0) return;
	
	 _entry	*pData;
	LVITEM lvi;	
	lvi.mask     = LVIF_PARAM;
	lvi.iItem    = pNMListView->iItem;	  
	m_LC_file.GetItem(&lvi);
  pData = (_entry*)lvi.lParam;
	if (pData)
  {
    BOOL bSearch=FALSE,bFound;
    CFrameExemplar *pAnalyser = NULL;
    _examplar *pEx = NULL;
    if (pData->flag == FLG_EQZB)
    {
      pAnalyser = ((CMainFrame*)GetParentFrame())->CreateNewExAnalyser();
      bSearch = (pSave->m_aExemplar.GetCount());      
    }
    if (pData->flag == FLG_CQZB)
    {
      pAnalyser = ((CMainFrame*)GetParentFrame())->CreateNewChAnalyser();
      bSearch = (pSave->m_aCohort.GetCount());         
    }
    if (pAnalyser)
    { 
      if (!bSearch)
        pAnalyser->Search();

      pAnalyser->Refresh();      

      bFound  = FALSE;
      if (pData->flag == FLG_EQZB)
      {
        for (POSITION pos = pSave->m_aExemplar.GetHeadPosition(); pos && !bFound;)
        {
          pEx    = &pSave->m_aExemplar.GetNext(pos);
          bFound = (pEx->entry == (_entry*)lvi.lParam);
        } 
      }
      if (pData->flag == FLG_CQZB)
      {
        for (POSITION pos = pSave->m_aCohort.GetHeadPosition(); pos && !bFound;)
        {
          pEx    = &pSave->m_aCohort.GetNext(pos);
          bFound = (pEx->entry == (_entry*)lvi.lParam);
        }   
      }

      if (bFound)
        pAnalyser->Select(pEx);
    }
  } 

	*pResult = 0;
}


LRESULT CReaderView::OnFileInfo(WPARAM wParam, LPARAM lParam)
{
 	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return 1;

  _entry	*pData;
  pData = (_entry*)wParam;	
	if (pData)
	{					
    char *input;
    DWORD iSize;
    pData->GetFile(&input,&iSize);
		((CMainFrame*)GetParentFrame())->m_pFileInfo->m_lFileLocation = pData->filelocation;
		((CMainFrame*)GetParentFrame())->m_pFileInfo->m_lSize = pData->filesize;
		((CMainFrame*)GetParentFrame())->m_pFileInfo->m_lEntryLocation = pData->entrylocation;
		((CMainFrame*)GetParentFrame())->m_pFileInfo->Refresh(pData);					
	} 
  return 1;
}

void CReaderView::OnColumnclickfile(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
	m_iSortCol = pNMListView->iSubItem;
	m_iSortAsc *= -1;
	m_LC_file.SortItems(&CompareFunc,(DWORD)this);
	POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
	if(posLC)
		m_LC_file.EnsureVisible(m_LC_file.GetNextSelectedItem(posLC),FALSE);
	
	*pResult = 0;
}

////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////

void CReaderView::OnCreateFile() 
{  
	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;
	int iX = 0, iFirst = g_iFile;
	CString csFile,csExt;
  char * pBuffer;
  ULONG  iSize;
     
	
	POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
	while (posLC)
	{    
		_entry	*pData;
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
		m_LC_file.GetItem(&lvi);
		pData = (_entry*)lvi.lParam;
		if (pData)
		{			
      if (!pSave->m_pOption->asksave)
      {
			  csExt = GetExt(pData->flag);			
			  
        csFile.Format("%sfile%08d%s",pSave->m_pOption->def_folder,g_iFile++,csExt);      
        while ((_access( csFile, 0 )) != -1)
          csFile.Format("%sfile%08d%s",pSave->m_pOption->def_folder,g_iFile++,csExt);      
      }
      else
      {
        CXFileDialog Dlg(FALSE);
        if (!pSave->m_pOption->def_folder.IsEmpty())
          Dlg.m_ofn.lpstrInitialDir = pSave->m_pOption->def_folder;
        if (Dlg.DoModal()!=IDOK) return;
        csFile = Dlg.GetPathName();
      }           
      CFile File;	
			File.Open(csFile,CFile::modeCreate|CFile::modeWrite);
      pData->GetRawFile(&pBuffer,&iSize);
			File.Write(pBuffer,iSize);
			File.Close();

      CString csFileTGI,csType,csGroup,csInstance;
      csFileTGI = csFile + ".TGI";
      csType.Format("%08X\r\n",*(DWORD*)(pData->buffer+0));
      csGroup.Format("%08X\r\n",*(DWORD*)(pData->buffer+4));
      csInstance.Format("%08X\r\n",*(DWORD*)(pData->buffer+8));
      CStdioFile FileTGI;	
  	  FileTGI.Open(csFileTGI,CFile::modeCreate|CFile::modeWrite);
  	  FileTGI.WriteString(csType);
      FileTGI.WriteString(csGroup);
      FileTGI.WriteString(csInstance);
  	  FileTGI.Close();

			iX++;
		}
	}
	if (iX)
	{
		if (iX == 1)
			csFile += " saved";
		else
			csFile.Format("All files saved (file%06d..file%06d)",iFirst,g_iFile-1);

		AfxMessageBox(csFile);
	}

	
}


////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////

BOOL CReaderView::ShowInDecode(_entry *pData, _entry* pEntry)
{
	CString csText;
	
	if (!m_bPreview) return TRUE;	
	
	CMainFrame* pMainFrame = (CMainFrame*)GetParentFrame();	
  
  return pMainFrame->SwitchToView((pData)?pData->flag:-1,(pData)?pData->GetType():-1,pEntry);	
}



////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////

void CReaderView::OnSaveDecode() 
{
	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;
	int iX = 0, iFirst = g_iFile;
	CString csFile,csExt;

  POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
	while (posLC)
  {
      if (!pSave->m_pOption->asksave)
      {
  	  	struct _finddata_t c_file;
  	  	csFile.Format("%sfile_dec%06d%s",pSave->m_pOption->def_folder,g_iFile,csExt);
  	  	while (_findfirst( csFile,& c_file )!=-1)
  	  	{
  	  		g_iFile++;
  	  		csFile.Format("%sfile_dec%06d%s",pSave->m_pOption->def_folder,g_iFile,csExt);			
  	  	}		
      }
  
  		_entry	*pData;
  		LVITEM lvi;
  		lvi.mask     = LVIF_PARAM;
  		lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
  		m_LC_file.GetItem(&lvi);
  		pData = (_entry*)lvi.lParam;

      char *pBuffer;
      ULONG iSize;      

  		if (pData)
  		{			
        pData->GetFile(&pBuffer,&iSize);   

        if (!pSave->m_pOption->asksave)
        {
  	    	  csExt = GetExt(pData->flag);			
  	    	  csFile.Format("%sfile_dec%08d%s",pSave->m_pOption->def_folder,g_iFile++,csExt);
            while ((_access( csFile, 0 )) != -1)
              csFile.Format("%sfile_dec%08d%s",pSave->m_pOption->def_folder,g_iFile++,csExt);      
   
        }
        else
        {
          CXFileDialog Dlg(FALSE);
          if (!pSave->m_pOption->def_folder.IsEmpty())
            Dlg.m_ofn.lpstrInitialDir = pSave->m_pOption->def_folder;
          if (Dlg.DoModal()!=IDOK) return;
          csFile = Dlg.GetPathName();
        }
        CFile File;	
  	    File.Open(csFile,CFile::modeCreate|CFile::modeWrite);
  	    File.Write(pBuffer,iSize);
  	    File.Close();

        CString csFileTGI,csType,csGroup,csInstance;
        csFileTGI = csFile + ".TGI";
        csType.Format("%08X\r\n",*(DWORD*)(pData->buffer+0));
        csGroup.Format("%08X\r\n",*(DWORD*)(pData->buffer+4));
        csInstance.Format("%08X\r\n",*(DWORD*)(pData->buffer+8));
        CStdioFile FileTGI;	
  	    FileTGI.Open(csFileTGI,CFile::modeCreate|CFile::modeWrite);
  	    FileTGI.WriteString(csType);
        FileTGI.WriteString(csGroup);
        FileTGI.WriteString(csInstance);
  	    FileTGI.Close();

  	    iX++;       
  		}
  }
  if (iX)
  {
  	if (iX == 1)
  		csFile += " saved";
  	else
  		csFile.Format("All files saved (file%06d..file%06d)",iFirst,g_iFile-1);
  
  	AfxMessageBox(csFile);
  }
}

////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////


void CReaderView::OnSaveHeader(BOOL bText) 
{
	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;
	int iX = 0, iFirst = g_iFile;
	CString csFile;
	
	POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
	while (posLC)
	{
    if (!pSave->m_pOption->asksave)
    {
	  	struct _finddata_t c_file;
	  	csFile.Format("file%04d.hdr",g_iFile);
	  	while (_findfirst( csFile,& c_file )!=-1)
	  	{
	  		g_iFile++;
	  		csFile.Format("file%04d.hdr",g_iFile);			
	  	}		
    }

		_entry	*pData;
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
		m_LC_file.GetItem(&lvi);
		pData = (_entry*)lvi.lParam;
		if (pData)
		{			
      if (!pSave->m_pOption->asksave)
      {			  
			  csFile.Format("file%04d.hdr",g_iFile++);
      }
      else
      {
        CXFileDialog Dlg(FALSE);
        if (Dlg.DoModal()!=IDOK) return;
        csFile = Dlg.GetPathName();
      }
      CFile File;	
			File.Open(csFile,CFile::modeCreate|CFile::modeWrite);
      if (!bText)      
			  File.Write(pData->buffer,20);
      else
      {
        CString csTxt,csTmp;
        for (int iY = 0; iY < 20;iY++)
        {
          csTmp.Format("%02X",*(BYTE*)(pData->buffer+iY));
          csTxt += csTmp + CString(" ");
        }
        csTxt += CString(0x0D)+CString(0x0A);
        File.Write(csTxt,csTxt.GetLength());
      }
			File.Close();
			iX++;
		}
	}
	if (iX)
	{
		if (iX == 1)
			csFile += " saved";
		else
			csFile.Format("All files saved (file%04d..file%04d)",iFirst,g_iFile-1);

		AfxMessageBox(csFile);
	}

	
}


////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////

void CReaderView::OnRemove() 
{
	if (AfxMessageBox("Remove ?",MB_YESNO)==IDNO) return;
	
	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;
		
	POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
  POSITION pos;
	while (posLC)
	{
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
		m_LC_file.GetItem(&lvi);
		m_LC_file.DeleteItem(lvi.iItem);
    
    pos = pSave->GetPos((_entry*)lvi.lParam);
    if (pos)
    {
		  pSave->m_aEntries.RemoveAt(pos);					
      posLC = m_LC_file.GetFirstSelectedItemPosition();
    }
	}			
  pSave->ReIndex();
}


void CReaderView::InsertFile(BOOL bCompressed)
{
  char buffer[64000];
  int  bufferlen = 64000;
  memset(buffer,0,64000);

	POSITION pos=NULL;
  BOOL bAlreadyAnswer=FALSE,bStatus = TRUE;
  int iSelected(-1);
	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;
  DWORD dwType(0),dwGroup(0),dwInstance(0);
	   
	CXFileDialog dlg(TRUE,"*.*",NULL,OFN_ALLOWMULTISELECT);
  if (!pSave->m_pOption->def_folder.IsEmpty())
    dlg.m_ofn.lpstrInitialDir = pSave->m_pOption->def_folder;
  dlg.m_ofn.lpstrFile = buffer;
  dlg.m_ofn.nMaxFile = bufferlen;

	if (dlg.DoModal()==IDCANCEL) return;
  
 	POSITION posDlg = dlg.GetStartPosition();
  while (posDlg)
  {    
    CStdioFile FileTGI;
    CString csFileBase = dlg.GetNextPathName(posDlg);
    CString csFileTGI=csFileBase+".TGI";    
  
    if (FileTGI.Open(csFileTGI,CFile::modeRead))
    {
      char *stopstring;
      CString csTmp;
  
      try
      {
        FileTGI.ReadString(csTmp);
        dwType = strtoul(csTmp,&stopstring,16);
        FileTGI.ReadString(csTmp);
        dwGroup = strtoul(csTmp,&stopstring,16);
        FileTGI.ReadString(csTmp);
        dwInstance = strtoul(csTmp,&stopstring,16);
      }
      catch (CFileException)
      {
        dwType = dwGroup = dwInstance = 0;
      }
    }
    else
    {	
  	  CDlgFileType dlgType(csFileBase);
  	  if (dlgType.DoModal()==IDCANCEL) return;
      dwType = dlgType.m_iSel;
    }
	
  	POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
  	if (!posLC)
  	{
      if (!bAlreadyAnswer)
      {
  		  if (AfxMessageBox("No entry selected. Append to end ?",MB_YESNO)==IDNO) return;		
        bAlreadyAnswer = TRUE;
      }
  	}
  	else
  	{    
  		LVITEM lvi;
  		lvi.mask     = LVIF_PARAM;
  		lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
  		m_LC_file.GetItem(&lvi);			  
      pos = pSave->GetPos((_entry*)lvi.lParam);    		
      if (iSelected == -1)
        iSelected = lvi.iItem;
  	}   
    try
    {
  	  bStatus = pSave->AddFile(csFileBase,pos,bCompressed,dwType,dwGroup,dwInstance);  		    	        
    }
    catch (...)
    {
      AfxMessageBox("Insert File : exception");
      break;
    }
  }

  if (!bStatus)
    AfxMessageBox("Failed to import at least one file");

  OnUpdate(NULL,1,0);      
  m_LC_file.SetItemState(iSelected, LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
  m_LC_file.EnsureVisible(iSelected, FALSE);  
}

void CReaderView::InsertFile(LPCSTR szFilename,BOOL bCompressed)
{  
	POSITION pos=NULL;
  BOOL bStatus = TRUE;
  int iSelected(-1);
	CSave	* pSave = GetDocument()->GetSave();  
	if (!pSave) return;
  DWORD dwType(0),dwGroup(0),dwInstance(0);
	   	
  CStdioFile FileTGI;
  CString csFileBase = szFilename;
  CString csFileTGI=csFileBase+".TGI";    
  
  if (FileTGI.Open(csFileTGI,CFile::modeRead))
  {
     char *stopstring;
     CString csTmp;
  
     try
     {
        FileTGI.ReadString(csTmp);
        dwType = strtoul(csTmp,&stopstring,16);
        FileTGI.ReadString(csTmp);
        dwGroup = strtoul(csTmp,&stopstring,16);
        FileTGI.ReadString(csTmp);
        dwInstance = strtoul(csTmp,&stopstring,16);
      }
      catch (CFileException)
      {
        dwType = dwGroup = dwInstance = 0;
      }
  }
  
  POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
  if (!posLC)
  {        
  	if (AfxMessageBox("No entry selected. Append to end ?",MB_YESNO)==IDNO) return;		    
  }
  else
  {    
  		LVITEM lvi;
  		lvi.mask     = LVIF_PARAM;
  		lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
  		m_LC_file.GetItem(&lvi);			  
      pos = pSave->GetPos((_entry*)lvi.lParam);    		
      if (iSelected == -1)
        iSelected = lvi.iItem;
  }   
  
  try
  {
    bStatus = pSave->AddFile(csFileBase,pos,bCompressed,dwType,dwGroup,dwInstance);  		    	        
  }
  catch (...)
  {
     AfxMessageBox("Insert File : exception");     
  }

  if (!bStatus)
    AfxMessageBox("Failed to import at least one file");

  OnUpdate(NULL,1,0);      
  m_LC_file.SetItemState(iSelected, LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
  m_LC_file.EnsureVisible(iSelected, FALSE);  
}


void CReaderView::OnMenuClone() 
{
	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;
  _entry* pEntry,*pNew;
  int iSelected,iType,iGroup,iInst;
		
  POSITION pos;
	POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
  if (posLC)
  {
    CDlgClone dlg;
    if (dlg.DoModal()==IDOK)
    {  
        if (dlg.m_iCopy>0)
        {
         	while (posLC)
         	{
         		LVITEM lvi;
         		lvi.mask     = LVIF_PARAM;
         		lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
         		m_LC_file.GetItem(&lvi);		
         		pEntry = (_entry*)lvi.lParam;		
            
            iType  = pEntry->GetType();
            iGroup = pEntry->GetGroup();
            iInst  = pEntry->GetInst();
            for (int iX = 0; iX < dlg.m_iCopy; iX++)
            {
              pos = pSave->AddEntry(pEntry);                      
              pNew = &pSave->m_aEntries.GetAt(pos);
              if (dlg.m_iIncType)   iType += dlg.m_iIncType;
              if (dlg.m_iIncGroup)  iGroup += dlg.m_iIncGroup;
              if (dlg.m_iIncInstance)   iInst += dlg.m_iIncInstance;
              pNew->SetType(iType);
              pNew->SetGroup(iGroup);
              pNew->SetInstance(iInst);
            }
            iSelected = lvi.iItem;
         	}			
          pSave->ReIndex();
          OnUpdate(NULL,1,0);
          m_LC_file.SetItemState(iSelected, LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
         	m_LC_file.EnsureVisible(iSelected, FALSE);  
        }
    }
  }
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void CReaderView::OnReIndex() 
{
	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;
	
	pSave->ReIndex();
	OnUpdate(NULL,1,0);
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void CReaderView::OnCopyEntryId() 
{
	CString csClip,csTmp;
	_entry * pEntry = GetSelectedEntry();
	if (pEntry)
	{
		memcpy(((CMainFrame*)GetParentFrame())->m_pFileInfo->m_cClipEntry,pEntry->buffer,12);
		((CMainFrame*)GetParentFrame())->m_pFileInfo->Refresh(pEntry);			
	}	
}

void CReaderView::OnPasteEntryId() 
{
	_entry * pEntry = GetSelectedEntry();
	if (pEntry)
	{		
		memcpy(pEntry->buffer,((CMainFrame*)GetParentFrame())->m_pFileInfo->m_cClipEntry,12);
	}	
}



//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////


void CReaderView::OnMenuHexeditor() 
{
   MenuHexeditor(FALSE);
}

void CReaderView::OnMenuHexeditorDecoded() 
{
   MenuHexeditor(TRUE);	
}


void CReaderView::MenuHexeditor(BOOL bDecoded)
{
	unsigned char * pBuffer;
	ULONG	iSize,iPrevSize;
	BOOL	bReIndex;
	
	_entry * pData = GetSelectedEntry();
	if (pData)
	{
		if (bDecoded && (pData->compressed==1))
		  pData->GetDecodedFile((char**)&pBuffer,&iSize);					
		else		
      pData->GetRawFile((char**)&pBuffer,&iSize);						
		    

		CHexEditDlg dlg(pBuffer,iSize,this);
		if (dlg.DoModal()==IDOK)
		{
			pBuffer = dlg.m_pData;
			iSize   = dlg.m_iSize;

			iPrevSize = pData->GetRawSize();
			if (bDecoded && (pData->compressed==1))
			{				
        char * pTmpBuf = pData->Alloc(iSize);				
				compress_data(pBuffer,(int*)&iSize,(unsigned char*)pTmpBuf+4);
        pData->SetRawSize(iSize+4);				
				*(long*)(pTmpBuf)  = pData->filesize+4;				
			}
			else
			{			 								
        char * pTmpBuf = pData->Alloc(iSize);								
				memcpy(pTmpBuf, pBuffer, iSize);        				
			}
			
			bReIndex = pData->GetRawSize() != iPrevSize;
			if (bReIndex)
			{
				CSave	* pSave = GetDocument()->GetSave();
				if (!pSave) return;	
				pSave->ReIndex();
			}
				
		}
	}	
}


//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////

void CReaderView::OnMenuRecord() 
{
 	_entry * pEntry = NULL, *pRecord;
	POSITION pos=NULL;
	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;
	   
	POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
	while (posLC)  
	{
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
		m_LC_file.GetItem(&lvi);
		pEntry = (_entry*)lvi.lParam;	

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

void CReaderView::OnMenuRecordGroup() 
{      
  _entry * pEntry = NULL;    

  CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;	

  POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
  if (!posLC) return;  

	LVITEM lvi;
	lvi.mask     = LVIF_PARAM;
	lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
	m_LC_file.GetItem(&lvi);
	pEntry = (_entry*)lvi.lParam;	
  if (pEntry->flag == FLG_EQZB)
  { 
     CDlgGroupPatch dlg(GetDocument(),pEntry);
     dlg.DoModal();

//    GetDocument()->AddGroupPatch(pSave,pEntry,TRUE);
  }  
}


void CReaderView::OnMenuDirectory() 
{
  CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;

  pSave->RebuildDirectory();
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////


void CReaderView::OnMenuTextview() 
{    
	_entry * pEntry = GetSelectedEntry();
	if (pEntry)
    AfxGetMainWnd()->SendMessage(WM_USER_SWITCH_VIEW,0,(long)pEntry);
}

void CReaderView::OnMenuHexview() 
{
	_entry * pEntry = GetSelectedEntry();
	if (pEntry)
    AfxGetMainWnd()->SendMessage(WM_USER_SWITCH_VIEW,-4,(long)pEntry);
}

void CReaderView::OnMenuPreview() 
{
	_entry * pEntry = GetSelectedEntry();
	if (pEntry)
    AfxGetMainWnd()->SendMessage(WM_USER_SWITCH_VIEW,-5,(long)pEntry);	
}




//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////

void CReaderView::OnEditCopy() 
{
  Copy();	
}

void CReaderView::OnEditPaste() 
{
	Paste();
}
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////


void CReaderView::Copy()
{
  UINT CF_RowFormatA = ::RegisterClipboardFormat(_T("Ilive-Reader-Entry"));

  POSITION  pos=NULL;
  _entry    *pEntry;
  LVITEM    lvi;
  char      *pData;
  ULONG     iEntrySize;
  int       iOffsetB,iOffsetE;
	
  lvi.mask  = LVIF_PARAM;

	CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;

  _copy_paste_entry cCopy;
	   
  cCopy.file       = 0;
  cCopy.entry_size = 0;
	POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
	while (posLC)  
	{
		lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
    m_LC_file.GetItem(&lvi);
		pEntry = (_entry*)lvi.lParam;	
    pEntry->GetRawFile(&pData,&iEntrySize);
    cCopy.file++;
    cCopy.entry_size += iEntrySize;
  }

  cCopy.buffer = new char[20*cCopy.file];
  cCopy.entry  = new char[cCopy.entry_size];

  posLC    = m_LC_file.GetFirstSelectedItemPosition();
  iOffsetB = 0;
  iOffsetE = 0;
	while (posLC)  
	{		
		lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	  
		m_LC_file.GetItem(&lvi);
		pEntry = (_entry*)lvi.lParam;	        
    pEntry->GetRawFile(&pData,&iEntrySize);
    memcpy(cCopy.buffer+iOffsetB,pEntry->buffer,20);
    memcpy(cCopy.entry+iOffsetE,pData,iEntrySize);
    iOffsetB += 20;
    iOffsetE += iEntrySize;
  }
    
  HGLOBAL hGlobal= GlobalAlloc(GMEM_FIXED,cCopy.entry_size+8+20*cCopy.file);    
  char* pGlobal = (char*)GlobalLock(hGlobal);
  *(int*)(pGlobal)  = cCopy.file;
  *(int*)(pGlobal+4) = cCopy.entry_size;
  memcpy(pGlobal+8,cCopy.buffer,20*cCopy.file);  
  memcpy(pGlobal+8+20*cCopy.file,cCopy.entry,cCopy.entry_size);  
  GlobalUnlock(hGlobal);
  if (OpenClipboard())
  {
    EmptyClipboard();
    SetClipboardData(CF_RowFormatA,hGlobal);
    CloseClipboard();
  }	  
}

void CReaderView::Paste()
{
  CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;

  UINT CF_RowFormatA = ::RegisterClipboardFormat(_T("Ilive-Reader-Entry"));
  _copy_paste_entry cPaste;

  int iSelected = -1;

  if (OpenClipboard()) 
  {
    if (::IsClipboardFormatAvailable(CF_RowFormatA))
    {
      HANDLE hClipboardData = GetClipboardData(CF_RowFormatA);
      unsigned char *pchData = (unsigned char*)GlobalLock(hClipboardData);
      int iSize = GlobalSize(hClipboardData);
      int iEntrySize;
      int iOffset;
      if (iSize)
      {
        POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
        POSITION pos = NULL;
      	if (posLC)  
        {
          LVITEM lvi;
	      	lvi.mask     = LVIF_PARAM;
	      	lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
	      	m_LC_file.GetItem(&lvi);
          iSelected = lvi.iItem;
          pos = pSave->GetPos((_entry*)lvi.lParam);
        }
        cPaste.file       = *(int*)(pchData);
        cPaste.entry_size = *(int*)(pchData+4);
        cPaste.buffer = new char[20*cPaste.file];
        cPaste.entry  = new char[cPaste.entry_size];
        memcpy(cPaste.buffer,pchData+8,20*cPaste.file);
        memcpy(cPaste.entry,pchData+8+20*cPaste.file,cPaste.entry_size);

        iOffset = 0;
        for (int iX = 0; iX < cPaste.file; iX++)
        {
           _entry  Entry;
           memcpy(Entry.buffer, cPaste.buffer+iX*20, 20);
           iEntrySize = *(long*)(cPaste.buffer+iX*20+0x10);
           Entry.compressed = FALSE;
           Entry.UpdateInput((unsigned char*)(cPaste.entry+iOffset),iEntrySize);
           Entry.SetFlag();
           Entry.SetGroup();
           if (pos)
            pos = pSave->m_aEntries.InsertAfter(pos,Entry);
           else
            pSave->m_aEntries.AddTail(Entry);
           iOffset+=iEntrySize;
        }
      }
      GlobalUnlock(hClipboardData);
    }
    CloseClipboard();
    pSave->ReIndex();
    OnUpdate(NULL,1,0);      
    m_LC_file.SetItemState(iSelected, LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    m_LC_file.EnsureVisible(iSelected, FALSE);  
  }   
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void CReaderView::OnMenuExportInformationAll() 
{
  CSave	* pSave = GetDocument()->GetSave();
  CReaderDoc *pDoc = GetDocument();  
	if (!pSave) return;
	
  CString    csFile,csPreview;
   int       iStep;
  _entry    *pData;
  
  if (pSave->m_aEntries.GetCount())
  {
    CXFileDialog Dlg(FALSE);     
    Dlg.m_ofn.lpstrInitialDir = pSave->m_pOption->def_folder;
    if (Dlg.DoModal()!=IDOK) return;
    csFile = Dlg.GetPathName();
  
    CStdioFile File;	
  	File.Open(csFile,CFile::modeCreate|CFile::modeWrite);  	  

    CDlgProgress Dlg2(pSave->m_aEntries.GetCount(),this);
    Dlg2.OpenWindow();	
    iStep = 0;

    POSITION posLC;
    for (posLC = pSave->m_aEntries.GetHeadPosition(); posLC;)
    {  		
        if (!ProgressCallBack((long)&Dlg2,iStep++)) break;
    
    		pData  = &pSave->m_aEntries.GetNext(posLC);	 
    
        csPreview = GetItemInfo(pData,COL_H_ENTRY)+ ";";
        csPreview += GetItemInfo(pData,COL_H_COMPRESS)+ ";";
        csPreview += GetItemInfo(pData,COL_H_FILESIZE)+ ";";
        csPreview += GetItemInfo(pData,COL_H_LOCATION)+ ";";
        csPreview += GetItemInfo(pData,COL_H_NUM)+ ";";
        csPreview += GetItemInfo(pData,COL_H_TYPE)+ ";";
        csPreview += GetItemInfo(pData,COL_H_GROUP)+ ";";
        csPreview += GetItemInfo(pData,COL_H_INSTANCE)+"\r\n";      
        File.WriteString(csPreview);
      }
      File.Close();
      Dlg2.DestroyWindow();
  }
}

void CReaderView::OnMenuExportInformationSelFiles() 
{
  CSave	* pSave = GetDocument()->GetSave();
  CReaderDoc *pDoc = GetDocument();  
	if (!pSave) return;
	
  CString    csFile,csPreview;  
  int       iStep;
  _entry    *pData;
  LVITEM    lvi; 
  lvi.mask  = LVIF_PARAM;
  
	POSITION posLC = m_LC_file.GetFirstSelectedItemPosition();
  if (posLC)
  {
     CXFileDialog Dlg(FALSE);     
     Dlg.m_ofn.lpstrInitialDir = pSave->m_pOption->def_folder;
     if (Dlg.DoModal()!=IDOK) return;
     csFile = Dlg.GetPathName();

      CStdioFile File;	
  	  File.Open(csFile,CFile::modeCreate|CFile::modeWrite);  	  

      CDlgProgress Dlg2(m_LC_file.GetSelectedCount(),this);
	    Dlg2.OpenWindow();	
	    iStep = 0;

	    while (posLC)  
	    {                   
       	if (!ProgressCallBack((long)&Dlg2,iStep++)) break;
    
		    lvi.iItem    =  m_LC_file.GetNextSelectedItem(posLC);	
        m_LC_file.GetItem(&lvi);
		    pData = (_entry*)lvi.lParam;	 
               
        csPreview = GetItemInfo(pData,COL_H_ENTRY)+ ";";
        csPreview += GetItemInfo(pData,COL_H_COMPRESS)+ ";";
        csPreview += GetItemInfo(pData,COL_H_FILESIZE)+ ";";
        csPreview += GetItemInfo(pData,COL_H_LOCATION)+ ";";
        csPreview += GetItemInfo(pData,COL_H_NUM)+ ";";
        csPreview += GetItemInfo(pData,COL_H_TYPE)+ ";";
        csPreview += GetItemInfo(pData,COL_H_GROUP)+ ";";
        csPreview += GetItemInfo(pData,COL_H_INSTANCE)+"\r\n";            
        File.WriteString(csPreview);
      }
      File.Close();
      Dlg2.DestroyWindow();
  }
	
}


//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void CReaderView::Goto()
{
  CDlgGoto dlg;
  if (dlg.DoModal()==IDOK)
  {   
    _entry *pEntry;    
    if (dlg.m_csTxt.Find("0x")==-1) dlg.m_csTxt = "0x"+dlg.m_csTxt;
    DWORD dwValue = TextToDWORD(dlg.m_csTxt);
    LVITEM lvi;
    lvi.mask     = LVIF_PARAM;
    
    int  iCount = m_LC_file.GetItemCount();
    BOOL bFound = FALSE;
    for (int iX = 0; iX < iCount && !bFound; iX++)
    {
      lvi.iItem    = iX;	  
      m_LC_file.GetItem(&lvi);  
      pEntry = (_entry*)lvi.lParam;		
      if (pEntry)
      {
         if (dlg.m_iMode == 0)         
            bFound = (pEntry->order == dwValue);         
         else
         if (dlg.m_iMode == 1)         
            bFound = (*(DWORD*)(pEntry->buffer+8) == dwValue);         
      }
    }    
    if (bFound)
    {
      m_LC_file.SetItemState(lvi.iItem, LVIS_SELECTED| LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    	m_LC_file.EnsureVisible(lvi.iItem, FALSE);
    }
  }
}
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////

BOOL CReaderView::PreTranslateMessage(MSG* pMsg) 
{
  if (pMsg->message == WM_KEYDOWN)
  {
    if (pMsg->wParam == VK_DELETE && IsCTRLpressed())
    {
      OnRemove();      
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
    if (pMsg->wParam == 'G' && IsCTRLpressed())
    {
      Goto();
      return 1;
    }

  }
  
	return CFormView::PreTranslateMessage(pMsg);
}








