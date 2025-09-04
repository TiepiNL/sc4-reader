// DlgIdxAnalyser.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "resource.h"
#include "sim015.h"
#include "dlgprogress.h"
#include "ReaderDoc.h"
#include "ModDialog.h"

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
#include "DlgFindEx.h"
#include "mainfrm.h"

#include "FrameFastPreview.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNAMIC(CDlgIdxAnalyser, CModDialog)

/////////////////////////////////////////////////////////////////////////////
// CDlgIdxAnalyser dialog


CDlgIdxAnalyser::CDlgIdxAnalyser(CReaderDoc	* pDoc, CWnd *pParent,BOOL bDelete)
: CModDialog(CDlgIdxAnalyser::IDD,WM_USER_IDXANALYSER, pDoc, pParent)
{
  //{{AFX_DATA_INIT(CDlgIdxAnalyser)
	//}}AFX_DATA_INIT
  m_iSortCol = 0;
  m_iSortColIdx = 0;
  m_iSortAsc = -1;
  m_iSortAscIdx = -1;
  m_iLength  = 0;
  m_bDelete = bDelete;
}


void CDlgIdxAnalyser::DoDataExchange(CDataExchange* pDX)
{
	CModDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgIdxAnalyser)	
	DDX_Control(pDX, ED_where_t_type, m_ED_where_t_type);
	DDX_Control(pDX, ED_where_t_inst, m_ED_where_t_inst);
	DDX_Control(pDX, ED_where_t_group, m_ED_where_t_group);
	DDX_Control(pDX, ED_where_f_type, m_ED_where_f_type);
	DDX_Control(pDX, ED_where_f_inst, m_ED_where_f_inst);
	DDX_Control(pDX, ED_where_f_group, m_ED_where_f_group);
	DDX_Control(pDX, CB_ext_search_plugins, m_CB_ext_search_plugins);	
	DDX_Control(pDX, RB_mem, m_RB_mem);
  DDX_Control(pDX, RB_disk, m_RB_disk);
	DDX_Control(pDX, CB_ext_search, m_CB_ext_search);
	DDX_Control(pDX, CB_type, m_CB_type);
	DDX_Control(pDX, CB_instance, m_CB_instance);
	DDX_Control(pDX, CB_group, m_CB_group);
	DDX_Control(pDX, LC_index, m_LC_index);
	DDX_Control(pDX, LC_found, m_LC_found);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgIdxAnalyser, CModDialog)
	//{{AFX_MSG_MAP(CDlgIdxAnalyser)
	ON_BN_CLICKED(PB_search, OnSearch)
	ON_NOTIFY(LVN_COLUMNCLICK, LC_found, OnColumnclickfound)	
  ON_NOTIFY(LVN_COLUMNCLICK, LC_index, OnColumnclickindex)	
	ON_NOTIFY(LVN_ITEMCHANGED, LC_index, OnItemchangedindex)
	ON_NOTIFY(NM_RCLICK, LC_found, OnRclickfound)
	ON_COMMAND(ID_MENU_SYNC, OnMenuSync)
	ON_WM_SIZE()
	ON_BN_CLICKED(RB_mem, OnChangeDisplay)
	ON_NOTIFY(NM_DBLCLK, LC_found, OnDblclkfound)
	ON_WM_DESTROY()
  ON_WM_SYSCOMMAND()
	ON_BN_CLICKED(RB_disk, OnChangeDisplay)
	ON_BN_CLICKED(CB_group, OnGroup)
	ON_BN_CLICKED(CB_instance, OnInstance)
	ON_BN_CLICKED(CB_type, OnType)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgIdxAnalyser message handlers

void CDlgIdxAnalyser::OnSize(UINT nType, int cx, int cy) 
{
	CModDialog::OnSize(nType, cx, cy);
	
	if (m_LC_index.m_hWnd)
	{	
		m_LC_index.SetWindowPos(NULL,15,100,(cx-20)/2-5,cy-113,SWP_NOZORDER);
		m_LC_found.SetWindowPos(NULL,(cx-20)/2+15,100,(cx-20)/2,cy-113,SWP_NOZORDER);
	}
}


void CDlgIdxAnalyser::OnOK()	 // to avoid the close of the dlg when ENTER
{
}

void CDlgIdxAnalyser::Reset()
{
	if (!m_LC_found.m_hWnd) return;

	m_aPattern.RemoveAll();
	m_LC_found.DeleteAllItems();
	m_LC_index.DeleteAllItems();                        
		
  SetTitle(NULL); 
}

void CDlgIdxAnalyser::SetTitle(LPCSTR szTitle)
{
  CString csTitle;
  if (m_pDoc && m_pDoc->GetSave())
    csTitle = m_pDoc->GetSave()->m_csFilename+" - ";

  csTitle += "Index analyser";
  csTitle += szTitle;
	SetWindowText(csTitle);
}

BOOL CDlgIdxAnalyser::OnInitDialog() 
{
  CModDialog::OnInitDialog();
	
  SetIcon(::LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_HEADER)),0);

  m_RB_disk.SetCheck(0);
  m_RB_mem.SetCheck(1);

  CRect rect;
  m_LC_found.GetClientRect(&rect);
  int nColIntervalF = rect.Width()/6; 
  m_LC_index.GetClientRect(&rect);
  int nColIntervalI = rect.Width()/12; 
  
  m_LC_found.InsertColumn(0, _T("Entry"));
  m_LC_found.InsertColumn(1, _T("Compressed"));
  m_LC_found.InsertColumn(2, _T("Filesize"));
  m_LC_found.InsertColumn(3, _T("Location"));
  m_LC_found.InsertColumn(4, _T("Num"));
  m_LC_found.InsertColumn(5, _T("Type"));
  m_LC_found.InsertColumn(6, _T("Group"));
  m_LC_found.InsertColumn(7, _T("Instance"));

  m_LC_found.SetColumnWidth(0, nColIntervalF*2);							  
  m_LC_found.SetColumnWidth(1, nColIntervalF);
  m_LC_found.SetColumnWidth(2, nColIntervalF);
  m_LC_found.SetColumnWidth(3, nColIntervalF);
  m_LC_found.SetColumnWidth(4, nColIntervalF);  
  m_LC_found.SetColumnWidth(5, nColIntervalF);  
  m_LC_found.SetColumnWidth(6, nColIntervalF);  
  m_LC_found.SetColumnWidth(7, nColIntervalF);  

  m_LC_index.InsertColumn(0, _T("Type"));
  m_LC_index.InsertColumn(1, _T("Group"));
  m_LC_index.InsertColumn(2, _T("Instance"));
  m_LC_index.InsertColumn(3, _T("Number"));
  m_LC_index.InsertColumn(4, _T("File"));
  m_LC_index.SetColumnWidth(0, nColIntervalI*3);							  
  m_LC_index.SetColumnWidth(1, nColIntervalI*3);
  m_LC_index.SetColumnWidth(2, nColIntervalI*3);
  m_LC_index.SetColumnWidth(3, nColIntervalI*2);
  m_LC_index.SetColumnWidth(4, nColIntervalI*3);
  
  ListView_SetExtendedListViewStyle(m_LC_index.m_hWnd,LVS_EX_FULLROWSELECT);

  UpdateData(FALSE);

  	
 return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


static int CALLBACK CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
  CDlgIdxAnalyser* pDlg = (CDlgIdxAnalyser*)lParamSort;

  CSave	* pSave = pDlg->m_pDoc->GetSave();

  _entry	*pData1,*pData2;
  pData1 = (_entry*)lParam1;	
  pData2 = (_entry*)lParam2;	

  switch (pDlg->m_iSortCol)
  {
    case 0:
	  if (pData1->flag > pData2->flag) return -1*pDlg->m_iSortAsc;
	  if (pData1->flag < pData2->flag) return 1*pDlg->m_iSortAsc;
	  else return 0;
	case 1:
      if (pData1->compressed > pData2->compressed) return -1*pDlg->m_iSortAsc;
      if (pData1->compressed < pData2->compressed) return 1*pDlg->m_iSortAsc;
      else return 0;  
    case 2:
      if (pData1->filesize > pData2->filesize) return -1*pDlg->m_iSortAsc;
      if (pData1->filesize < pData2->filesize) return 1*pDlg->m_iSortAsc;
      else return 0;  
    case 3:
      if (pData1->filelocation > pData2->filelocation) return -1*pDlg->m_iSortAsc;
      if (pData1->filelocation < pData2->filelocation) return 1*pDlg->m_iSortAsc;
      else return 0;  
    case 4:
      if (pData1->order > pData2->order) return -1*pDlg->m_iSortAsc;
      if (pData1->order < pData2->order) return 1*pDlg->m_iSortAsc;
      else return 0;  
  }
  return 0;
}


static int CALLBACK CompareFuncIdx(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
  CDlgIdxAnalyser* pDlg = (CDlgIdxAnalyser*)lParamSort; 

  _pattern	*pData1,*pData2;
  pData1 = &pDlg->m_aPattern.GetAt((POSITION)lParam1);	
  pData2 = &pDlg->m_aPattern.GetAt((POSITION)lParam2);	

  switch (pDlg->m_iSortColIdx)
  {
    case 0:      
  	  if (pData1->type > pData2->type) return -1*pDlg->m_iSortAscIdx;
	    if (pData1->type < pData2->type) return 1*pDlg->m_iSortAscIdx;
      return 0;	  	  
	  case 1:     
	    if (pData1->group > pData2->group) return -1*pDlg->m_iSortAscIdx;
	    if (pData1->group < pData2->group) return 1*pDlg->m_iSortAscIdx;
	    return 0;	  	          
    case 2:      
	    if (pData1->inst > pData2->inst) return -1*pDlg->m_iSortAscIdx;
	    if (pData1->inst < pData2->inst) return 1*pDlg->m_iSortAscIdx;
	    return 0;	  	            
  }
  
  
  return 0;
}



void CDlgIdxAnalyser::OnSearch() 
{	
  if (!UpdateData()) return;
  
  if (!m_pDoc->GetSave()) return;
    
  CDlgProgress *pDlg;
  
  pDlg = new CDlgProgress(m_pDoc->GetSave()->m_aEntries.GetCount(),this);
  pDlg->OpenWindow();
  
  if (m_CB_type.GetCheck() && m_CB_instance.GetCheck()) m_CB_group.SetCheck(1);
  
  CString csWhereFT,csWhereFG,csWhereFI;
  CString csWhereTT,csWhereTG,csWhereTI;
  int iFlag=0;
  if (m_CB_type.GetCheck())     iFlag |= 1;
  if (m_CB_group.GetCheck())    iFlag |= 2;
  if (m_CB_instance.GetCheck()) iFlag |= 4;
  
  
  CString csFilename = m_pDoc->GetSave()->m_csFilename;
  csFilename.MakeUpper();
  BOOL bIs1 = csFilename.Find("SIMCITY_1.DAT")!=-1;
  BOOL bIs2 = csFilename.Find("SIMCITY_2.DAT")!=-1;
  BOOL bIs3 = csFilename.Find("SIMCITY_3.DAT")!=-1;
  BOOL bIs4 = csFilename.Find("SIMCITY_4.DAT")!=-1;
  BOOL bIs5 = csFilename.Find("SIMCITY_5.DAT")!=-1;

  BOOL bAsDisk = m_RB_disk.GetCheck();
  if (iFlag & 1)
  {
    m_ED_where_f_type.GetWindowText(csWhereFT);
    csWhereFT.Replace(" ","");
    csWhereFT.Replace("0x","");
    csWhereFT = csWhereFT.Left(24);
    m_ED_where_t_type.GetWindowText(csWhereTT);
    csWhereTT.Replace(" ","");
    csWhereTT.Replace("0x","");
    csWhereTT = csWhereTT.Left(24);
  }
  if (iFlag & 2)
  {
    m_ED_where_f_group.GetWindowText(csWhereFG);
    csWhereFG.Replace(" ","");
    csWhereFG.Replace("0x","");
    csWhereFG = csWhereFG.Left(24);
    m_ED_where_t_group.GetWindowText(csWhereTG);
    csWhereTG.Replace(" ","");
    csWhereTG.Replace("0x","");
    csWhereTG = csWhereFG.Left(24);
  }
  if (iFlag & 4)
  {
    m_ED_where_f_inst.GetWindowText(csWhereFI);
    csWhereFI.Replace(" ","");
    csWhereFI.Replace("0x","");
    csWhereFI = csWhereFI.Left(24);  
    m_ED_where_t_inst.GetWindowText(csWhereTI);
    csWhereTI.Replace(" ","");
    csWhereTI.Replace("0x","");
    csWhereTI = csWhereTI.Left(24);
  }
    
  m_aPattern.RemoveAll();
  m_pDoc->GetSave()->Analyse(m_aPattern, iFlag, csWhereFT, csWhereFG,csWhereFI,csWhereTT,csWhereTG,csWhereTI,bAsDisk, ProgressCallBack,(long)pDlg);	
  pDlg->DestroyWindow();
  delete pDlg;
  if (m_CB_ext_search.GetCheck())
  {
    CSaveLight *pLight;
    for (POSITION pos = m_pDoc->m_aSaveLight.GetHeadPosition(); pos;)
    {
      pLight = (CSaveLight *)m_pDoc->m_aSaveLight.GetNext(pos).GetSave();
      if ((pLight->m_bFile == 1 && bIs1) || (pLight->m_bFile == 2 && bIs2) || 
        (pLight->m_bFile == 3 && bIs3) || (pLight->m_bFile == 4 && bIs4) ||
        (pLight->m_bFile == 5 && bIs5))
        continue;
      pDlg = new CDlgProgress(m_pDoc->GetSave()->m_aEntries.GetCount(),this);
   		 pDlg->OpenWindow();
       
       pLight->Analyse(m_aPattern,iFlag, csWhereFT, csWhereFG,csWhereFI,csWhereTT,csWhereTG,csWhereTI, bAsDisk,ProgressCallBack,(long)pDlg);	
       
       pDlg->DestroyWindow();
       delete pDlg;
    }
  }	
  
  if (m_CB_ext_search_plugins.GetCheck())
  {
    CSaveLight *pLight;
    for (POSITION pos = m_pDoc->m_aPlugins.GetHeadPosition(); pos;)
    {
      pLight = (CSaveLight *)m_pDoc->m_aPlugins.GetNext(pos).GetSave();            
      pDlg = new CDlgProgress(m_pDoc->GetSave()->m_aEntries.GetCount(),this);
   		pDlg->OpenWindow();
      
      pLight->Analyse(m_aPattern,iFlag,csWhereFT, csWhereFG,csWhereFI,csWhereTT,csWhereTG,csWhereTI, bAsDisk,ProgressCallBack,(long)pDlg);	
      
      pDlg->DestroyWindow();
      delete pDlg;
    }
  }

  Display();
}


void CDlgIdxAnalyser::Display()
{
  LVITEM      lvi;
  POSITION    pos,oldPos;
  _pattern  * pPattern;
  CString     csTmp,csTitle;
  int			    iIdx,iTest(0); 

  BOOL        bMem = m_RB_mem.GetCheck();
  
  m_LC_index.DeleteAllItems();   
  
  for (pos = m_aPattern.GetHeadPosition(); pos;)
  {
    oldPos = pos; 
    pPattern = &m_aPattern.GetNext(pos);
    
    csTitle.Empty();    
    if (m_CB_type.GetCheck())    
    {
      csTitle.Format("%08X",pPattern->type);    
      if (bMem)
      csTitle = CString(csTitle[0])+CString(csTitle[1])+CString(" ")+CString(csTitle[2])+CString(csTitle[3])+CString(" ")+
                CString(csTitle[4])+CString(csTitle[5])+CString(" ")+CString(csTitle[6])+CString(csTitle[7]);
      else
      csTitle = CString(csTitle[6])+CString(csTitle[7])+CString(" ")+CString(csTitle[4])+CString(csTitle[5])+CString(" ")+
                CString(csTitle[2])+CString(csTitle[3])+CString(" ")+CString(csTitle[0])+CString(csTitle[1]);

    }
    
    lvi.mask     = LVIF_TEXT | LVIF_PARAM;
    lvi.iItem    = m_LC_index.GetItemCount();
    lvi.iSubItem = 0;  
    lvi.pszText  = (LPSTR)(LPCSTR)csTitle;
    lvi.iImage   = 0;      
    lvi.lParam   = (long)oldPos;
    iIdx = m_LC_index.InsertItem(&lvi);  
    
    if (m_CB_group.GetCheck())
    {
       csTitle.Format("%08X",pPattern->group); 
       if (bMem)
       csTitle = CString(csTitle[0])+CString(csTitle[1])+CString(" ")+CString(csTitle[2])+CString(csTitle[3])+CString(" ")+
                CString(csTitle[4])+CString(csTitle[5])+CString(" ")+CString(csTitle[6])+CString(csTitle[7]);
       else
       csTitle = CString(csTitle[6])+CString(csTitle[7])+CString(" ")+CString(csTitle[4])+CString(csTitle[5])+CString(" ")+
                CString(csTitle[2])+CString(csTitle[3])+CString(" ")+CString(csTitle[0])+CString(csTitle[1]);
       m_LC_index.SetItemText(iIdx,1,csTitle); 
    }		        		
    
    if (m_CB_instance.GetCheck())
    {
      csTitle.Format("%08X",pPattern->inst);   
      if (bMem)
      csTitle = CString(csTitle[0])+CString(csTitle[1])+CString(" ")+CString(csTitle[2])+CString(csTitle[3])+CString(" ")+
                CString(csTitle[4])+CString(csTitle[5])+CString(" ")+CString(csTitle[6])+CString(csTitle[7]);
      else
      csTitle = CString(csTitle[6])+CString(csTitle[7])+CString(" ")+CString(csTitle[4])+CString(csTitle[5])+CString(" ")+
                CString(csTitle[2])+CString(csTitle[3])+CString(" ")+CString(csTitle[0])+CString(csTitle[1]);
      m_LC_index.SetItemText(iIdx,2,csTitle); 
    }		        		
    
    csTitle.Format("%d",pPattern->pos_list.GetCount());    
    m_LC_index.SetItemText(iIdx,3,csTitle);    
    
    if (pPattern->file)
    {      
      csTitle.Format("%d",pPattern->file);      
      
      switch (pPattern->file)
      {
        case 1: csTitle = "simcity_1.dat"; break;
        case 2: csTitle = "simcity_2.dat"; break;
        case 3: csTitle = "simcity_3.dat"; break;
        case 4: csTitle = "simcity_4.dat"; break;
        case 5: csTitle = "simcity_5.dat"; break;
        case 6: csTitle = "sound.dat";  break;
        case 7: csTitle = "simcitylocale.dat"; break;
        case 8: csTitle = "loteditor.dat";  break;
        default:
          csTitle = pPattern->filename;      
      } 
      
      m_LC_index.SetItemText(iIdx,4,csTitle);    
    }
    
    iTest += pPattern->pos_list.GetCount();
  }
    
  csTmp.Format(" (%d index found)",iTest);
  SetTitle(csTmp);  
}

void CDlgIdxAnalyser::OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR; 
	_pattern	*pPattern;
	_entry		*pData;
	LVITEM		lvi;
	POSITION    pos,Data;
	CString	    csPreview,csTmp;
	int			iStep;

	if (!m_pDoc->GetSave()) return;

	if (pNMListView->uNewState != 3) return;

	m_LC_found.DeleteAllItems();

	lvi.mask     = LVIF_PARAM;
	lvi.iItem    = pNMListView->iItem;	  
	m_LC_index.GetItem(&lvi);	

	pPattern = &m_aPattern.GetAt((POSITION)lvi.lParam);	
	if (pPattern)
	{
		CDlgProgress Dlg(pPattern->pos_list.GetCount(),this);
		Dlg.OpenWindow();
	
		for (pos = pPattern->pos_list.GetHeadPosition(),iStep = 0; pos;iStep++)
		{			
			Data = pPattern->pos_list.GetNext(pos);
			if (Data)
			{
				pData = &m_pDoc->GetSave()->m_aEntries.GetAt(Data);
			
				if (!ProgressCallBack((long)&Dlg,iStep)) break;

				csPreview = GetPreview(pData->flag);		
		
				lvi.mask     = LVIF_TEXT | LVIF_PARAM;
				lvi.iItem    = m_LC_found.GetItemCount();
				lvi.iSubItem = 0;  
				lvi.pszText  = (LPSTR)(LPCSTR)csPreview;
				lvi.iImage   = 0;      
				lvi.lParam   = (long)pData;
				int iIdx = m_LC_found.InsertItem(&lvi);  	      	 
				
        if (pData->compressed == -1)
          csPreview = "?";
        else
				  csPreview = (pData->compressed==1)?"Y":"N";
				m_LC_found.SetItemText(iIdx,1,csPreview);          
		
				csPreview.Format("%d",pData->filesize);
				m_LC_found.SetItemText(iIdx,2,csPreview);          
				
				csPreview.Format("%d",pData->filelocation);
				m_LC_found.SetItemText(iIdx,3,csPreview);               
				
				csPreview.Format("%d",pData->order);
				m_LC_found.SetItemText(iIdx,4,csPreview); 

        csPreview.Format("0x%08X",pData->GetType());
				m_LC_found.SetItemText(iIdx,5,csPreview); 
        csPreview.Format("0x%08X",pData->GetGroup());
				m_LC_found.SetItemText(iIdx,6,csPreview); 
        csPreview.Format("0x%08X",pData->GetInst());
				m_LC_found.SetItemText(iIdx,7,csPreview); 
			}						       
		}
		Dlg.DestroyWindow();
	}

	*pResult = 0;
}

void CDlgIdxAnalyser::OnColumnclickfound(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
	m_iSortCol = pNMListView->iSubItem;
	m_iSortAsc *= -1;
	m_LC_found.SortItems(&CompareFunc,(DWORD)this);
	POSITION posLC = m_LC_found.GetFirstSelectedItemPosition();
	if(posLC)
		m_LC_found.EnsureVisible(m_LC_found.GetNextSelectedItem(posLC),FALSE);
	
	*pResult = 0;
}

void CDlgIdxAnalyser::OnColumnclickindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
	m_iSortColIdx = pNMListView->iSubItem;
	m_iSortAscIdx *= -1;
	m_LC_index.SortItems(&CompareFuncIdx,(DWORD)this);
	POSITION posLC = m_LC_index.GetFirstSelectedItemPosition();
	if(posLC)
		m_LC_index.EnsureVisible(m_LC_index.GetNextSelectedItem(posLC),FALSE);
	
	*pResult = 0;
}


void CDlgIdxAnalyser::OnRclickfound(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CPoint point;
	GetCursorPos(&point); 
	CMenu Menu;		
	Menu.LoadMenu(IDR_LCFOUND);
	
	CMenu* popup = Menu.GetSubMenu(0);
	popup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this, NULL); 

	*pResult = 0;
}

void CDlgIdxAnalyser::OnMenuSync() 
{	
	POSITION posLC = m_LC_found.GetFirstSelectedItemPosition();
	if (posLC)
	{	   
		LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_found.GetNextSelectedItem(posLC);	
		m_LC_found.GetItem(&lvi);	
		m_pParent->SendMessage(WM_USER_SELENTRY,1,(long)lvi.lParam);
	}		
}


void CDlgIdxAnalyser::OnChangeDisplay() 
{
	Display();	
}

////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////
void CDlgIdxAnalyser::OnDblclkfound(NMHDR* pNMHDR, LRESULT* pResult) 
{
  NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

  if (pNMListView->iItem < 0) return;
	
	 _entry	*pData;
	LVITEM lvi;	
	lvi.mask     = LVIF_PARAM;
	lvi.iItem    = pNMListView->iItem;	  
	m_LC_found.GetItem(&lvi);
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
    else if (pData->flag == FLG_CQZB)
    {
      pAnalyser = ((CMainFrame*)GetParentFrame())->CreateNewChAnalyser();
      bSearch = (pSave->m_aCohort.GetCount());         
    }
    else
    {
      CFrameFastPreview *pPreview = new CFrameFastPreview(m_pDoc,pData,this);
      pPreview->Show();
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

////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////
void CDlgIdxAnalyser::Search(DWORD dwInstance,DWORD dwMode)
{
  CString csTmp;
  csTmp.Format("%08x",dwInstance);
  
  m_ED_where_f_inst.SetWindowText(csTmp);  
  m_CB_type.SetCheck(0);
  m_CB_group.SetCheck(0);
  m_CB_instance.SetCheck(1);
  m_CB_ext_search.SetCheck(0);
  m_CB_ext_search_plugins.SetCheck(0);
  m_RB_disk.SetCheck(0);
  m_RB_mem.SetCheck(1);
  OnSearch();
}

void CDlgIdxAnalyser::OnSysCommand( UINT nID, LPARAM lParam )
{	
  CModDialog::OnSysCommand(nID,lParam);
  if (nID == SC_CLOSE)  
  {
    if (m_bDelete)
      OnDestroy();  
    else
      ShowWindow(SW_HIDE);
  }
}

void CDlgIdxAnalyser::OnDestroy() 
{
  CModDialog::OnDestroy();
  if (m_bDelete)
    delete this;	   
}

void CDlgIdxAnalyser::OnGroup() 
{  
}

void CDlgIdxAnalyser::OnInstance() 
{
}

void CDlgIdxAnalyser::OnType() 
{
}
