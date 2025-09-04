// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "sim019.h"
#include "ReaderDoc.h"
#include "saveprofile.h"
#include "ModDialog.h"
#include "DlgIdxAnalyser.h"
#include "DlgFiltersEx.h"
#include "DlgFindEx.h"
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
#include "readerview.h"
#include "FrameNavigator.h"

#include "formempty.h"
#include "formimg.h"
#include "common.h"
#include "anim.h"
#include "formanim.h"
#include "formsound.h"
#include "formtext.h"
#include "tab3dmhex.h"
#include "frame3d.h"
#include "formLev.h"
#include "formTKD.h"
#include "formXim.h"
#include "FormLTxt.h"
#include "formMCO.h"
#include "formDir.h"
#include "FrameUI.h"
#include "FormRichedit.h"
#include "FormList.h"
#include "FormProperty.h"
#include "FormEx.h"
#include "formhex.h"
#include "FormDBPF.h"
#include "FormAVP.h"
#include "formld.h"  
#include "formeff.h"
#include "FormEffMain.h"

#include "MainFrm.h"
#include "DlgPatchInfo.h"
#include "DlgRecorder.h"
#include "DlgCompare.h"
#include "DlgMerge.h"

#include "dlgfind.h"
#include "DlgPropCount.h"
#include "DlgBuilding.h"
#include "DlgLotTexture.h"
#include "DlgPluginsAnalyse.h"
#include "TreePropertiesFrame.h"
#include "dlgoption.h"
#include "DlgXmlGen.h"
#include "dlgtgieditor.h"
#include "DlgGenerator.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMainFrame

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
//{{AFX_MSG_MAP(CMainFrame)
  ON_WM_CREATE()
  ON_UPDATE_COMMAND_UI(ID_INFO_DAT, OnUpdateInfoDat)
  ON_COMMAND(ID_INFO_DAT, OnInfoDat)  
  ON_UPDATE_COMMAND_UI(ID_INFO_DIR, OnUpdateInfoDir)
  ON_COMMAND(ID_INFO_DIR, OnInfoDir)
  ON_UPDATE_COMMAND_UI(ID_INFO_FILE, OnUpdateInfoFile)
  ON_COMMAND(ID_INFO_FILE, OnInfoFile)
  ON_UPDATE_COMMAND_UI(ID_FILTER, OnUpdateFilter)
  ON_COMMAND(ID_FILTER, OnFilter)
  ON_UPDATE_COMMAND_UI(ID_ANALYSER_EX, OnUpdateAnalyserEx)
  ON_UPDATE_COMMAND_UI(ID_ANALYSER_CH, OnUpdateAnalyserCh)
  ON_UPDATE_COMMAND_UI(ID_ANALYSER_IDX, OnUpdateAnalyserIdx)
  ON_COMMAND(ID_ANALYSER_EX, OnAnalyserEx)  
  ON_COMMAND(ID_ANALYSER_CH, OnAnalyserCh)  
  ON_COMMAND(ID_ANALYSER_IDX, OnAnalyserIdx)
	ON_UPDATE_COMMAND_UI(ID_RECORDER, OnUpdateRecorder)
  ON_COMMAND(ID_FILE_SAVE_RECORD, OnRecorder)
	ON_COMMAND(ID_OPTION_DATCOMPARE, OnOptionDatcompare)
	ON_UPDATE_COMMAND_UI(ID_OPTION_DATCOMPARE, OnUpdateOptionDatcompare)
	ON_UPDATE_COMMAND_UI(ID_FOLDER_PROP, OnUpdateFolderProp)
	ON_COMMAND(ID_FOLDER_PROP, OnFolderProp)
	ON_COMMAND(ID_MENU_SEARCH, OnMenuSearch)  	
	ON_COMMAND(ID_REFRESH, OnRefresh)
	ON_COMMAND(ID_OPTION_DATMERGE, OnOptionDatmerge)
	ON_UPDATE_COMMAND_UI(ID_OPTION_DATMERGE, OnUpdateOptionDatmerge)
	ON_COMMAND(ID_OPTION_DATMERGE_OPEN, OnOptionDatmergeOpen)
	ON_UPDATE_COMMAND_UI(ID_OPTION_DATMERGE_OPEN, OnUpdateOptionDatmergeOpen)
	ON_COMMAND(ID_OPTION_NAVIGATOR, OnOptionNavigator)
	ON_UPDATE_COMMAND_UI(ID_OPTION_NAVIGATOR, OnUpdateOptionNavigator)
	ON_UPDATE_COMMAND_UI(ID_FILE_CLOSE_DOC, OnUpdateFileCloseDoc)
	ON_COMMAND(ID_FILE_CLOSE_DOC, OnFileCloseDoc)
	ON_COMMAND(ID_PROP_SCAN, OnPropScan)
	ON_COMMAND(ID_BUILDING_TWEAK, OnBuildingTweak)
	ON_COMMAND(ID_TEXTURE_VIEWER, OnTextureViewer)
	ON_UPDATE_COMMAND_UI(ID_TEXTURE_VIEWER, OnUpdateTextureViewer)	
	ON_COMMAND(ID_TOOLS_PLUGINSANALYSER, OnToolsPluginsanalyser)
	ON_COMMAND(ID_FILE_EXPORT, OnFileExport)		
	ON_WM_DESTROY()
	ON_COMMAND(ID_MGR_PROP, OnMgrProp)
	ON_WM_CLOSE()
	ON_COMMAND(ID_OPTION_OPTION, OnOptionOption)
	ON_COMMAND(ID_XML_GEN, OnXmlGen)
	ON_COMMAND(ID_TGI_EDITOR, OnTgiEditor)
	ON_COMMAND(ID_RECORDER, OnRecorder)		
	ON_COMMAND(ID_TGI_GENERATE, OnTgiGenerate)
	//}}AFX_MSG_MAP
  ON_MESSAGE(WM_USER_FILTER,   OnFilterWnd)
  ON_MESSAGE(WM_USER_FILEINFO, OnFileInfoWnd)
  ON_MESSAGE(WM_USER_DATINFO,  OnDatInfoWnd)  
  ON_MESSAGE(WM_USER_DIRINFO,  OnDirInfoWnd)	
  ON_MESSAGE(WM_USER_SELENTRY,   OnSelEntry)
  ON_MESSAGE(WM_USER_IDXEXANALYSER, OnIdxExAnalyserWnd)
  ON_MESSAGE(WM_USER_IDXCHANALYSER, OnIdxChAnalyserWnd)
  ON_MESSAGE(WM_USER_FOLDERPROP, OnFolderPropWnd)
  ON_MESSAGE(WM_USER_OPEN,     OnOpenDocument)
  ON_MESSAGE(WM_USER_ADD_PROP, OnRefreshFolderProp)
  ON_MESSAGE(WM_USER_FILE_INFO, OnFileInfo)
  ON_MESSAGE(WM_USER_SWITCH_VIEW, OnSwitchToView)
  ON_MESSAGE(WM_USER_SEARCH_IDX,OnSearchIdx)
  ON_MESSAGE(WM_USER_FILE_OPENED, OnFileOpened)
  ON_MESSAGE(WM_OUTBAR_NOTIFY, OnOutbarNotify)
  ON_MESSAGE(WM_USER_IDXEXANALYSER, OnIdxExAnalyserWnd)
  ON_MESSAGE(WM_USER_IDXCHANALYSER, OnIdxChAnalyserWnd)
  ON_MESSAGE(WM_USER_IDXANALYSER, OnIdxAnalyserWnd)	   
  ON_MESSAGE(WM_USER_MODETWKEAKER, OnModeTweaker)
  ON_MESSAGE(WM_USER_NOINIDETECTED, OnNoIniDetected)
  ON_WM_COPYDATA()
END_MESSAGE_MAP()

static UINT indicators[] =
{
  ID_SEPARATOR,           // status line indicator
    ID_INDICATOR_CAPS,
    ID_INDICATOR_NUM,
    ID_INDICATOR_SCRL,
};

/////////////////////////////////////////////////////////////////////////////
// CMainFrame construction/destruction

CMainFrame::CMainFrame()
{
  m_bInfoDat	= FALSE;
  m_bInfoFile = FALSE;  
  m_bInfoDir	= FALSE;
  m_bFilters  = FALSE;    
  m_bFolderProp= FALSE;
  m_bExAnalyse= FALSE;
  m_bIdxAnalyse=FALSE;
  m_bChAnalyse = FALSE;
  m_pIdxAnalyser  = NULL;
  m_pFindEx       = NULL;
  m_pUserBar      = NULL;
  m_pPane0        = NULL;
  
  
  m_pFilter	      = NULL;
  m_pFileInfo	    = NULL;
  m_pDatInfo      = NULL;  
  m_pDirInfo      = NULL;	
  m_pFolderProp   = NULL;

  m_iFolder       = 0;
  m_iOldFolder    = 0;
  m_pUserScreen   = NULL;
}

CMainFrame::~CMainFrame()
{
  if (m_pFilter)	    delete m_pFilter;
  if (m_pFileInfo)		delete m_pFileInfo;
  //if (m_pDatInfo)     delete m_pDatInfo;      
  if (m_pDirInfo)		  delete m_pDirInfo;  
  if (m_pIdxAnalyser) delete m_pIdxAnalyser;  
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
  if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
    return -1;
  
  m_pUserScreen = new CUserScreen("MainFrame",m_hWnd);
  m_pUserScreen->Resize();

  m_wndToolBar.SetBorders(1, 1, 1, 1); //Fix for WinXP
  
  
  if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
    | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
    !m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
  {
    TRACE0("Failed to create toolbar\n");
    return -1;      // fail to create
  }				   
  
	 m_wndToolBar.ModifyStyle(0,TBSTYLE_FLAT);//Fix 	 
   m_wndToolBar.LoadTrueColorToolBar(
     TOOLBAR_DRAW_BUTTON_WIDTH,
     IDB_TOOLBAR,
     IDB_TOOLBAR,
     IDB_TOOLBAR);
   
   
   if (!m_wndStatusBar.Create(this) ||
     !m_wndStatusBar.SetIndicators(indicators,
     sizeof(indicators)/sizeof(UINT)))
   {
     TRACE0("Failed to create status bar\n");
     return -1;      // fail to create
   }
   
   // TODO: Delete these three lines if you don't want the toolbar to
   //  be dockable
   // m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_FILE_NEW),_T("New"));    
   m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_FILE_OPEN),_T("Open"));    
   m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_FILE_SAVE),_T("Save"));    		
   m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_INFO_DAT),_T("Dat Info"));    		
   m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_INFO_DIR),_T("Dir Info"));    		
   m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_INFO_FILE),_T("File Info"));    		   
   m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_FILTER),_T("Filters"));    		    
   m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_ANALYSER_EX),_T("Analyser"));    		    
   m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_ANALYSER_CH),_T("Cohort"));    		    
   m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_ANALYSER_IDX),_T("Index"));    		    
   m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_RECORDER),_T("Patch"));    		    
   m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_FOLDER_PROP),_T("Prop."));    		    
   m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_OPTION_NAVIGATOR),_T("Navig."));    		    
   m_wndToolBar.SetButtonText(m_wndToolBar.CommandToIndex(ID_BUILDING_TWEAK),_T("Tweaker"));    		    
   m_wndToolBar.SetSizes(CSize(60,38),CSize(16,15));
   
   m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
   EnableDocking(CBRS_ALIGN_ANY);
   DockControlBar(&m_wndToolBar);
   
  CFile file;
  m_pDoc = (CReaderDoc*)((CView*)m_wndSplitter.GetPane(0,1))->GetDocument();
  if (!file.Open(m_pDoc->m_csPath+"READER.INI",CFile::modeRead))
    PostMessage(WM_USER_NOINIDETECTED,0,0);

   
   return 0;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
   cs.cx = 900;
   cs.cy = 600;
   cs.x = 50;
   cs.y = 50;

  if( !CFrameWnd::PreCreateWindow(cs) )
    return FALSE;
  // TODO: Modify the Window class or styles here by modifying
  //  the CREATESTRUCT cs
  
  return TRUE;
}

void CMainFrame::ActivateFrame(int nCmdShow) 
{  	 
  DisplayLoadedFile();
  CFrameWnd::ActivateFrame(nCmdShow);
}

/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers


BOOL CMainFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
  char drive[_MAX_DRIVE];
  char dir[_MAX_DIR];
  char fname[_MAX_FNAME];
  char ext[_MAX_EXT];


  if (!m_wndSplitter.CreateStatic(this, 1, 3))
    return FALSE;
  
  if (!m_wndSplitter.CreateView(0, 1, RUNTIME_CLASS(CReaderView), CSize(350, 100), pContext) ||
    !m_wndSplitter.CreateView(0, 2, RUNTIME_CLASS(CFormEmpty), CSize(100, 100), pContext))
  {
    m_wndSplitter.DestroyWindow();
    return FALSE;
  }
  m_pDoc = (CReaderDoc*)((CView*)m_wndSplitter.GetPane(0,1))->GetDocument();
  
  DWORD dwf = CGfxOutBarCtrl::fDragItems|CGfxOutBarCtrl::fRemoveGroups|
				CGfxOutBarCtrl::fRemoveItems|CGfxOutBarCtrl::fAddGroups|CGfxOutBarCtrl::fAnimation;
  wndBar.Create(WS_CHILD|WS_VISIBLE, CRect(0,0,0,0), &m_wndSplitter, m_wndSplitter.IdFromRowCol(0, 0), dwf);
	wndBar.SetOwner(this);

  imaLarge.Create(32, 32, ILC_COLOR32, 6,2);
  HBITMAP hBitmap;
  hBitmap = (HBITMAP)LoadImage(AfxGetResourceHandle(),MAKEINTRESOURCE(IDB_SIDE_APP),IMAGE_BITMAP,32,32,LR_LOADTRANSPARENT);	    
  imaLarge.Add(CBitmap::FromHandle(hBitmap),RGB(66,97,132));
  hBitmap = (HBITMAP)LoadImage(AfxGetResourceHandle(),MAKEINTRESOURCE(IDB_SIDE_BLANK),IMAGE_BITMAP,32,32,LR_LOADTRANSPARENT);	    
  imaLarge.Add(CBitmap::FromHandle(hBitmap),RGB(66,97,132));
  hBitmap = (HBITMAP)LoadImage(AfxGetResourceHandle(),MAKEINTRESOURCE(IDB_SIDE_BMP),IMAGE_BITMAP,32,32,LR_LOADTRANSPARENT);	    
  imaLarge.Add(CBitmap::FromHandle(hBitmap),RGB(66,97,132));
  hBitmap = (HBITMAP)LoadImage(AfxGetResourceHandle(),MAKEINTRESOURCE(IDB_SIDE_LOC),IMAGE_BITMAP,32,32,LR_LOADTRANSPARENT);	    
  imaLarge.Add(CBitmap::FromHandle(hBitmap),RGB(66,97,132));
  hBitmap = (HBITMAP)LoadImage(AfxGetResourceHandle(),MAKEINTRESOURCE(IDB_SIDE_MOV),IMAGE_BITMAP,32,32,LR_LOADTRANSPARENT);	    
  imaLarge.Add(CBitmap::FromHandle(hBitmap),RGB(66,97,132));
  hBitmap = (HBITMAP)LoadImage(AfxGetResourceHandle(),MAKEINTRESOURCE(IDB_SIDE_SND),IMAGE_BITMAP,32,32,LR_LOADTRANSPARENT);	    
  imaLarge.Add(CBitmap::FromHandle(hBitmap),RGB(66,97,132));
  hBitmap = (HBITMAP)LoadImage(AfxGetResourceHandle(),MAKEINTRESOURCE(IDB_SIDE_USER),IMAGE_BITMAP,32,32,LR_LOADTRANSPARENT);	    
  imaLarge.Add(CBitmap::FromHandle(hBitmap),RGB(66,97,132));
      
	wndBar.SetImageList(&imaLarge, CGfxOutBarCtrl::fLargeIcon);	
 

  wndBar.AddFolder("Loaded DAT", 0);
	wndBar.AddFolder("Simcity DAT", 0);
  wndBar.AddFolder("Lot Editor DAT", 0); 
  wndBar.AddFolder("Plugins", 0); 
  
	wndBar.SetSelFolder(0);

	CRect r;
	GetClientRect(&r);
  
  m_pUserBar = new CUserScreen("OutBarCtrl",wndBar.m_hWnd);
  if (m_pDoc->m_Option.sidebar)      
  {
    m_wndSplitter.SetColumnInfo( 0, 100, 0 );	
    
    if (m_pUserBar->m_iWidth != -1)
      m_wndSplitter.SetColumnInfo( 0, m_pUserBar->m_iWidth, 0 );	
  }

	m_wndSplitter.RecalcLayout();
      
  int iX = 0;
  if (m_pDoc->m_Option.virtual_dat)
  {    
    if (m_pDoc->m_VirtualDat.GetSave())
      wndBar.InsertItem(1, iX++, "Virtual DAT", 0, (long)&m_pDoc->m_VirtualDat);
  }
  
  CSaveProfile * pLight;
  for (POSITION pos = m_pDoc->m_aSaveLight.GetHeadPosition(); pos;)
  {
    pLight = &m_pDoc->m_aSaveLight.GetNext(pos); 
    switch (((CSaveLight *)pLight->GetSave())->m_bFile)
    {
      case 1: wndBar.InsertItem(1, iX++, "simcity_1.dat", 0, (long)pLight); break;
      case 2: wndBar.InsertItem(1, iX++, "simcity_2.dat", 2, (long)pLight); break;
      case 3: wndBar.InsertItem(1, iX++, "simcity_3.dat", 2, (long)pLight); break;
      case 4: wndBar.InsertItem(1, iX++, "simcity_4.dat", 2, (long)pLight); break;
      case 5: wndBar.InsertItem(1, iX++, "simcity_5.dat", 2, (long)pLight); break;
      case 6: wndBar.InsertItem(1, iX++, "sound.dat", 5, (long)pLight); break;
      case 7: wndBar.InsertItem(1, iX++, "ep1.dat", 0, (long)pLight); break;
      case 8: wndBar.InsertItem(1, iX++, "ep2.dat", 0, (long)pLight); break;
      case 9: wndBar.InsertItem(1, iX++, "ep3.dat", 0, (long)pLight); break;
      case 10: wndBar.InsertItem(1, iX++, "ep4.dat", 0, (long)pLight); break;
      case 11: wndBar.InsertItem(1, iX++, "ep5.dat", 0, (long)pLight); break;
      case 20: wndBar.InsertItem(1, iX++, "simcitylocal.dat", 3, (long)pLight); break;
      case 21: wndBar.InsertItem(2, 0, "loteditor.dat", 0, (long)pLight); break;
      
    }
  } 

  CString csTmp;
  for (pos = m_pDoc->m_aPlugins.GetHeadPosition(),iX=0; pos;iX++)
  {
    pLight = &m_pDoc->m_aPlugins.GetNext(pos);    
    csTmp  = pLight->GetSave()->m_csFilename;
    _splitpath(csTmp, drive, dir, fname, ext);
    csTmp = CString(fname)+"."+CString(ext);
    wndBar.InsertItem(3, iX,csTmp, 0, (long)pLight);   
  }   

  CFrameExemplar *pChAnalyser;
  CFrameExemplar *pExAnalyser; 
  
  m_pFilter	      = new CDlgFilters(this);
  m_pFileInfo	    = new CDlgFileInfo(m_pDoc,this);		  
  m_pDatInfo      = new CDlgDatInfo(m_pDoc,this);		    
  m_pDirInfo	    = new CDlgDirectory(m_pDoc,this);		    
  pExAnalyser     = new CFrameExemplar(m_pDoc,this,WM_USER_IDXEXANALYSER,0,1);
  m_aExAnalyser.AddTail(pExAnalyser);  
  pChAnalyser     = new CFrameExemplar(m_pDoc,this,WM_USER_IDXCHANALYSER,1,1);
  m_aChAnalyser.AddTail(pChAnalyser);
  m_pFolderProp   = new CFrameFolderProp(m_pDoc,this,WM_USER_FOLDERPROP);  
  m_pIdxAnalyser  = new CDlgIdxAnalyser(m_pDoc,this);
  m_pFindEx       = new CDlgFindEx(m_pDoc,this);  
  
  SetActiveView((CView*)m_wndSplitter.GetPane(0,1));

  m_pPane0 = new CUserScreen("Pane0",m_wndSplitter.GetPane(0,1)->m_hWnd);  

  if (m_pPane0->m_iWidth != -1)   m_wndSplitter.SetColumnInfo( 1, m_pPane0->m_iWidth, 0 );	
  
  if (m_pDoc->m_Option.autoload && !m_pDoc->m_bTweakerMode)	      	 	
     PostMessage(WM_USER_OPEN,0,0);     
  
  DisplayLoadedFile();

  PostMessage(WM_USER_MODETWKEAKER,0,0);

  return TRUE;
}

LRESULT CMainFrame::OnModeTweaker(WPARAM,LPARAM)
{  
  if (m_pDoc && m_pDoc->m_bTweakerMode)
  {
    ShowWindow(SW_HIDE);
    CDlgBuilding dlg(m_pDoc);
    dlg.DoModal();    
    SendMessage(WM_CLOSE,0,0);
    return 1;
  }
  return 0;
}

LRESULT CMainFrame::OnNoIniDetected(WPARAM,LPARAM)
{
   AfxMessageBox(_T("No Reader.ini detected. You need to setup the Reader for optimal performance."));   
        
  DWORD reserved=0,type(REG_SZ);      
  LONG  lRet;
  char  szData[255];
  DWORD dwBufLen=254;    
  HKEY  keyHandle;
  if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, "Software\\Maxis\\SimCity 4", reserved,
                   KEY_QUERY_VALUE | KEY_ENUMERATE_SUB_KEYS, &keyHandle) == ERROR_SUCCESS) 
  {
      lRet = RegQueryValueEx(keyHandle,_T("Install Dir"),NULL,NULL,(LPBYTE)szData,&dwBufLen);
      if (lRet ==ERROR_SUCCESS && (szData[0])) 
        m_pDoc->m_Option.sc4 = szData; 

      lRet = RegQueryValueEx(keyHandle,_T("Language"),NULL,NULL,(LPBYTE)szData,&dwBufLen);
      if (lRet ==ERROR_SUCCESS && (szData[0])) 
        m_pDoc->m_Option.local =  m_pDoc->m_Option.sc4+_T("\\")+CString(szData)+CString(_T("\\SimCityLocale.DAT"));       
  }
  
   OnOptionOption();
   return 1;
}


LRESULT CMainFrame::OnOpenDocument(WPARAM,LPARAM)
{ 
  CWinApp *pApp = AfxGetApp();
  pApp->OpenDocumentFile(m_pDoc->m_Option.lastfile); 

  return 1;
}

LRESULT CMainFrame::OnFileOpened(WPARAM, LPARAM)
{  
  DisplayLoadedFile();
  return 1;
}

void CMainFrame::DisplayLoadedFile()
{  
  POSITION      pos;
  CString       csTmp;
  CSaveProfile *pProfile;
  int iItem = wndBar.GetItemCount(0);
  for (int iX = iItem; iX >= 0; iX--)
  {
    if (wndBar.IsValidItem(0,iX))
      wndBar.RemoveItem(0,iX);
  }
  for (pos = m_pDoc->m_aLoadedSave.GetHeadPosition(), iX = 0; pos; iX++)  
  {
    pProfile = &m_pDoc->m_aLoadedSave.GetNext(pos);
    csTmp = pProfile->GetSave()->m_csFilename;
    if (csTmp.IsEmpty()) csTmp = "blank dat";
    wndBar.InsertItem(0, iX, csTmp, 6,(long) pProfile);    
  }
  if (iX>0)
    wndBar.iLastSel = iX-1;
  wndBar.Invalidate();
}


BOOL CMainFrame::SwitchToView(CRuntimeClass* pNewViewClass)
{   
  try
  {    
    CRect rView;    
    CWnd * pOldPane = NULL;
    CString csTmp;


    pOldPane = (CWnd*)m_wndSplitter.GetPane(0,2);
    
    if (!pOldPane)
    {      
      pOldPane = m_wndSplitter.GetDlgItem(m_wndSplitter.IdFromRowCol(0, 2));            
    }

    if (pOldPane)
    {
      if (pOldPane->SendMessage(WM_USER_CANEXIT,0,0)==2)
      {
        if (AfxMessageBox("Data has been modified. You will loose your modification if you switch view.\nDo you want to switch view ?",MB_YESNO)==IDNO)
          return FALSE;
      }
      try
      {
        // If we're already displaying this kind of view, no need to go further.
        if (pOldPane->IsKindOf(pNewViewClass))
           return TRUE;          
        
        pOldPane->GetWindowRect(&rView);                    
      }
      catch (...)
      {        
        pOldPane = NULL;
      }
    }

    try
    {
      if (!m_pDoc)
      {        
        rView = CRect(0,0,300,200);
      }
    }
    catch (...)
    {
       AfxMessageBox("No Document");       
       return 0;
    }   
    
     m_pDoc->m_bAutoDelete = FALSE;       
   
    if (pOldPane)  // Delete existing view      
    {
      pOldPane->DestroyWindow();        
    }
       
    // set flag back to default 
    m_pDoc->m_bAutoDelete = TRUE;
    
    // Create new view                      
    CCreateContext context;
    context.m_pNewViewClass		= pNewViewClass;
    context.m_pCurrentDoc		= m_pDoc;
    context.m_pNewDocTemplate	= NULL;
    context.m_pLastView			= NULL;
    context.m_pCurrentFrame		= NULL;
    if (!m_wndSplitter.CreateView(0, 2, pNewViewClass, rView.Size(), &context))
    {
      AfxMessageBox("CreateView Failed");
      return FALSE;
    }    
    
    // Set active    
   CWnd *pWnd = m_wndSplitter.GetPane(0, 2);   
   if (pWnd->IsKindOf(RUNTIME_CLASS(CView)))
   {   
      CView* pNewView;
      pNewView = (CView*)pWnd;
      SetActiveView(pNewView);          
      pNewView->OnInitialUpdate();
      pNewView->SendMessage(WM_PAINT);    
   }

   m_wndSplitter.RecalcLayout(); 
   
   return TRUE;
  }
  catch (...)
  {
    AfxMessageBox("SwitchToView failed");
  }
  return FALSE;
}

LRESULT CMainFrame::OnSwitchToView(WPARAM wParam, LPARAM lParam)
{
  return SwitchToView((UINT)wParam,0,(_entry*)lParam);
}

BOOL CMainFrame::SwitchToView(UINT lFlag,UINT lGroup,_entry *pEntry)
{
  BOOL bRet = FALSE;
  BOOL bForced = FALSE;  
  
  if (lFlag == -5 && pEntry)
  {
    lFlag  = pEntry->flag;
    bForced= TRUE;
  }

  
  if (lFlag == -1)
  {
    SwitchToView(RUNTIME_CLASS(CFormEmpty));
  }
  else if (lFlag == -2)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormAnim));
    if (bRet)
    {
      CFormAnim* pView = (CFormAnim*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }
  } 
  else if ((lFlag == -3) || (lFlag == FLG_PNG) || (lFlag == FLG_JFIF) || (lFlag == FLG_BMP) || (lFlag == FLG_FSH) || lFlag == FLG_PRE_BMP || lFlag == FLG_U1)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormImg));
    if (bRet)
    {
      CFormImg* pView = (CFormImg*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == -4)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormHex));
    if (bRet)
    {
      CFormHex* pView = (CFormHex*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == -6)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormEff));
    if (bRet)
    {
      CFormEff* pView = (CFormEff*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }              
  }

  else if ((lFlag == FLG_WAVE) || (lFlag == FLG_XA))
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormSound));
    if (bRet)
    {
      CFormSound* pView = (CFormSound*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_3DM)
  {    
    bRet = SwitchToView(RUNTIME_CLASS(CFrame3D));
    if (bRet)
    {
      CFrame3D* pView = (CFrame3D*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry,m_pDoc);
    } 
  }
  else if (lFlag == FLG_LEV)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormLev));
    if (bRet)
    {
      CFormLev* pView = (CFormLev*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_TRK)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormTKD));
    if (bRet)
    {
      CFormTKD* pView = (CFormTKD*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_HLS)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormXim));
    if (bRet)
    {
      CFormXim* pView = (CFormXim*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_F1B)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormAVP));
    if (bRet)
    {
      CFormAVP* pView = (CFormAVP*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_MCO)
  {   
    bRet = SwitchToView(RUNTIME_CLASS(CFormMCO));
    if (bRet)
    {
      CFormMCO* pView = (CFormMCO*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_LTEXT)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormLTxt));
    if (bRet)
    {
      CFormLTxt* pView = (CFormLTxt*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_DBPF)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormDBPF));
    if (bRet)
    {
      CFormDBPF* pView = (CFormDBPF*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry,m_pDoc);
    }
  }

  else if (lFlag == FLG_MAD)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormEmpty));
  }
  else if (lGroup == ENT_DIR)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormDir));
    if (bRet)
    {
      CFormDir* pView = (CFormDir*)m_wndSplitter.GetPane(0,2);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_UI && (bForced || m_pDoc->m_Option.ui_preview))
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFrameUI));
    if (bRet)
    {
      CFrameUI* pView = (CFrameUI*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry,m_pDoc);
    }     
  }     
  else if (lFlag == FLG_EFF_DIR)                                    
  {    
   /* bRet = SwitchToView(RUNTIME_CLASS(CFormEffMain));
    if (bRet)
    {
      CFormEffMain* pView = (CFormEffMain*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }*/    
    bRet = SwitchToView(RUNTIME_CLASS(CFormEff));
    if (bRet)
    {
      CFormEff* pView = (CFormEff*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }
  }
  else if ((lFlag == FLG_EQZB) || (lFlag == FLG_CQZB))
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormEx));
    if (bRet)
    {
      CFormEx* pView = (CFormEx*)m_wndSplitter.GetPane(0,2);
      pView->SetData(pEntry);
    }
  } 
  else if (lFlag == FLG_LD)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormLD));
    if (bRet)
    {
      CFormLD* pView = (CFormLD*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }
  }
  else 
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormRichEdit));
    if (bRet)
    {
      CFormRichEdit* pView = (CFormRichEdit*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }
    
    /*bRet = SwitchToView(RUNTIME_CLASS(CFormText));
    if (bRet)
    {
      CFormText* pView = (CFormText*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    } */
    
  }
  
  return bRet;
}

/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
void CMainFrame::OnUpdateInfoDat(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(TRUE);  
  pCmdUI->SetCheck(m_bInfoDat);	
}

void CMainFrame::OnInfoDat() 
{
  m_bInfoDat = !m_bInfoDat;
  if (m_bInfoDat)
    m_pDatInfo->Show();
  else
    m_pDatInfo->Hide();	
}

LRESULT CMainFrame::OnDatInfoWnd(WPARAM wParam, LPARAM lParam)
{
  switch (wParam)
  {
		case 0:
      m_bInfoDat = FALSE;			
      break;	
  }
  
  return 1;
}
/////////////////////////////////////////////////
void CMainFrame::ResetExAnalyser()
{
   for (POSITION pos = m_aExAnalyser.GetHeadPosition(); pos;)   
     m_aExAnalyser.GetNext(pos)->Reset();   
}

void CMainFrame::ResetChAnalyser()
{
   for (POSITION pos = m_aChAnalyser.GetHeadPosition(); pos;)   
     m_aChAnalyser.GetNext(pos)->Reset();   
}

void CMainFrame::ResetIdxanalyser()
{
  if (m_pIdxAnalyser)
    m_pIdxAnalyser->Reset();
}

void CMainFrame::ResetFindEx()
{
  if (m_pFindEx)
    m_pFindEx->Reset();
}
/////////////////////////////////////////////////
void CMainFrame::OnRefresh() 
{
  m_pDoc->UpdateAllViews(NULL,1,0);	
}


/////////////////////////////////////////////////

void CMainFrame::OnUpdateInfoDir(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(TRUE);  
  pCmdUI->SetCheck(m_bInfoDir);		
}

void CMainFrame::OnInfoDir() 
{
  m_bInfoDir = !m_bInfoDir;
  if (m_bInfoDir)
    m_pDirInfo->Show();
  else
    m_pDirInfo->Hide();

  //CReaderDoc* pDoc = (CReaderDoc*)((CView*)m_wndSplitter.GetPane(0,1))->GetDocument();  
  //CDlgDirectory *pDirInfo = new CDlgDirectory(pDoc,this);		      
  //pDirInfo->Show();  
}
     
LRESULT CMainFrame::OnDirInfoWnd(WPARAM wParam, LPARAM lParam)
{
  switch (wParam)
  {
		case 0:
      m_bInfoDir = FALSE;
      break;	
  }
  
  return 1;
}

/////////////////////////////////////////////////

void CMainFrame::OnUpdateInfoFile(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(TRUE);  
  pCmdUI->SetCheck(m_bInfoFile);
  
}

void CMainFrame::OnInfoFile() 
{
  m_bInfoFile = !m_bInfoFile;
  if (m_bInfoFile)
    m_pFileInfo->Show();
  else
    m_pFileInfo->Hide();	
}

LRESULT CMainFrame::OnFileInfoWnd(WPARAM wParam, LPARAM lParam)
{
  switch (wParam)
  {
		case 0:
      m_bInfoFile = FALSE;
      break;	
  }
  
  return 1;
}
/////////////////////////////////////////////////


void CMainFrame::OnUpdateFilter(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(TRUE);  
  pCmdUI->SetCheck(m_bFilters);		
}

void CMainFrame::OnFilter() 
{
  m_bFilters = !m_bFilters;
  if (m_bFilters)
    m_pFilter->Show();
  else
    m_pFilter->Hide();
}


LRESULT CMainFrame::OnFilterWnd(WPARAM wParam, LPARAM lParam)
{
  switch (wParam)
  {
		case 0:
      m_bFilters = FALSE;
      break;
    case 1:
      m_pDoc->UpdateAllViews(NULL,1,0);
      break;
  }
  
  return 1;
}

/////////////////////////////////////////////////

void CMainFrame::OnAnalyserEx() 
{      
  if (IsCTRLpressed())
  {
    CreateNewExAnalyser();
  }
  else
  {
    m_bExAnalyse = !m_bExAnalyse;

    if (m_aExAnalyser.GetCount())
    {
      if (m_bExAnalyse)    
        m_aExAnalyser.GetHead()->Show();  
      else      
        m_aExAnalyser.GetHead()->Hide();  
    }
    else
    {
       if (m_bExAnalyse)           
         CreateNewExAnalyser();
    }
  }
}


void CMainFrame::OnUpdateAnalyserEx(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(TRUE);  
  pCmdUI->SetCheck(m_bExAnalyse);		
}


LRESULT CMainFrame::OnIdxExAnalyserWnd(WPARAM wParam, LPARAM lParam)
{     
  POSITION        pos,oldPos;
  CFrameExemplar  *pFrame;

  switch (wParam)
  {
		case 0: 
      m_bExAnalyse = FALSE;
      break;
    case 1:
      for (pos = m_aExAnalyser.GetHeadPosition(); pos;)
      {
         pFrame = m_aExAnalyser.GetNext(pos);
         if (pFrame) pFrame->Refresh();
      } 
      break;
    case 2:
      for (pos = m_aExAnalyser.GetHeadPosition(); pos;)
      {
         oldPos = pos;
         pFrame = m_aExAnalyser.GetNext(pos);
         if ((DWORD)pFrame==(DWORD)lParam) m_aExAnalyser.RemoveAt(oldPos);
      } 
      break;
  }
  
  return 1;
}
/////////////////////////////////////////////////

void CMainFrame::OnAnalyserCh() 
{  
  if (IsCTRLpressed())
  {
    CreateNewChAnalyser();
  }
  else
  {
    m_bChAnalyse = !m_bChAnalyse;

     if (m_aChAnalyser.GetCount())
     {  
       if (m_bChAnalyse)
         m_aChAnalyser.GetHead()->Show();
       else
         m_aChAnalyser.GetHead()->Hide();
     }
     else
     {
        if (m_bExAnalyse)           
          CreateNewChAnalyser();
     }
  }
}

void CMainFrame::OnUpdateAnalyserCh(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(TRUE);  
  pCmdUI->SetCheck(m_bChAnalyse);		
}



LRESULT CMainFrame::OnIdxChAnalyserWnd(WPARAM wParam, LPARAM lParam)
{
  POSITION        pos,oldPos;
  CFrameExemplar  *pFrame;

  switch (wParam)
  {
		case 0:      
      m_bChAnalyse = FALSE;
      break;		
    case 1:
      for (pos = m_aChAnalyser.GetHeadPosition(); pos;)
      {
         pFrame = m_aChAnalyser.GetNext(pos);
         if (pFrame) pFrame->Refresh();
      }
      break;
    case 2:
      for (pos = m_aChAnalyser.GetHeadPosition(); pos;)
      {
         oldPos = pos;
         pFrame = m_aChAnalyser.GetNext(pos);
         if ((DWORD)pFrame==(DWORD)lParam) m_aChAnalyser.RemoveAt(oldPos);
      } 
      break;
  }
  
  return 1;
}

/////////////////////////////////////////////////
void CMainFrame::OnUpdateFolderProp(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(TRUE);			
  pCmdUI->SetCheck(m_bFolderProp);		

}

void CMainFrame::OnFolderProp() 
{
	m_bFolderProp = !m_bFolderProp;
  if (m_bFolderProp)
    m_pFolderProp->Show();
  else
    m_pFolderProp->Hide();
}

LRESULT CMainFrame::OnFolderPropWnd(WPARAM wParam, LPARAM lParam)
{
  switch (wParam)
  {
		case 0:
      m_bFolderProp = FALSE;
      break;	
      
  }
  
  return 1;
}

LRESULT CMainFrame::OnRefreshFolderProp(WPARAM wParam, LPARAM lParam)
{
  m_pFolderProp->OnRefresh();
  return 1;
}

/////////////////////////////////////////////////
void CMainFrame::OnAnalyserIdx() 
{
  if (IsCTRLpressed())
  {   
   CDlgIdxAnalyser * pIdxAnalyser  = new CDlgIdxAnalyser(m_pDoc,this,1);
   pIdxAnalyser->Show();  
  }
  else
  {
    m_bIdxAnalyse = !m_bIdxAnalyse;
    if (m_bIdxAnalyse)
      m_pIdxAnalyser->Show();
    else
      m_pIdxAnalyser->Hide();
  }  
}
       

void CMainFrame::OnUpdateAnalyserIdx(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(TRUE);  
  pCmdUI->SetCheck(m_bIdxAnalyse);	
}

LRESULT CMainFrame::OnIdxAnalyserWnd(WPARAM wParam, LPARAM lParam)
{
  switch (wParam)
  {
		case 0:
      m_bIdxAnalyse = FALSE;
      break;	
      
  }
  
  return 1;
}


/////////////////////////////////////////////////
void CMainFrame::OnUpdateRecorder(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(TRUE); 
	
}

void CMainFrame::OnRecorder() 
{  
  
	CDlgRecorder dlg(m_pDoc->GetSave(),NULL);
  dlg.DoModal();  
}

/////////////////////////////////////////////////

LRESULT CMainFrame::OnSelEntry(WPARAM wParam, LPARAM lParam)
{
  return m_wndSplitter.GetPane(0,1)->SendMessage(WM_USER_SELENTRY,wParam,lParam);
}

LRESULT CMainFrame::OnFileInfo(WPARAM wParam, LPARAM lParam)
{
  return m_wndSplitter.GetPane(0,1)->SendMessage(WM_USER_FILE_INFO,wParam,lParam);
}



/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
void CMainFrame::OnOptionDatcompare() 
{
  CDlgCompare dlg;
  dlg.DoModal();
	
}

void CMainFrame::OnUpdateOptionDatcompare(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(TRUE);		
}

/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
void CMainFrame::OnOptionDatmerge() 
{
	CDlgMerge dlg;
  dlg.DoModal();	
}

void CMainFrame::OnUpdateOptionDatmerge(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(TRUE);		
}


void CMainFrame::OnOptionDatmergeOpen() 
{  
	CDlgMerge dlg(1,m_pDoc);
  dlg.DoModal();	
  if (dlg.m_bModif)
    OnRefresh();
}

void CMainFrame::OnUpdateOptionDatmergeOpen(CCmdUI* pCmdUI) 
{  
	pCmdUI->Enable(m_pDoc->GetSave()!=NULL);			
}

/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
CFrameExemplar* CMainFrame::CreateNewExAnalyser()
{
  CFrameExemplar *pExAnalyser;  

  pExAnalyser     = new CFrameExemplar(m_pDoc,this,WM_USER_IDXEXANALYSER,0,0);  
  m_aExAnalyser.AddTail(pExAnalyser);
  pExAnalyser->Show();   
  return pExAnalyser;
}

CFrameExemplar* CMainFrame::CreateNewChAnalyser()
{
  CFrameExemplar *pChAnalyser;  

  pChAnalyser     = new CFrameExemplar(m_pDoc,this,WM_USER_IDXCHANALYSER,1,0);
  m_aChAnalyser.AddTail(pChAnalyser);
  pChAnalyser->Show();   
  return pChAnalyser;
}

/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
void CMainFrame::OnGoto()
{
  CReaderView *pView = (CReaderView*)m_wndSplitter.GetPane(0,1);
  if (pView)
    pView->Goto();
}                                      

/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////



void CMainFrame::OnMenuSearch() 
{
  if (m_pFindEx)
    m_pFindEx->Show(); 	 
}


/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
LRESULT CMainFrame::OnSearchIdx(WPARAM wParam,LPARAM lParam)
{  
  CDlgIdxAnalyser * pIdxAnalyser  = new CDlgIdxAnalyser(m_pDoc,this);
  pIdxAnalyser->Show();  
  if (lParam)
    pIdxAnalyser->Search((DWORD)wParam,(DWORD)lParam);
  return 1;
}


/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
void CMainFrame::OnOptionNavigator() 
{  
	CFrameNavigator * pNavigator = new CFrameNavigator(m_pDoc,this);
  pNavigator->Show();
}

void CMainFrame::OnUpdateOptionNavigator(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(TRUE);	
}



/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
long CMainFrame::OnOutbarNotify(WPARAM wParam, LPARAM lParam)
{
	switch (wParam)
	{
		case NM_FOLDERCHANGE:
		// cast the lParam to an integer to get the clicked folder
      if ((int)lParam==0)      
        DisplayLoadedFile(); 
      m_iOldFolder  = m_iFolder;
      m_iFolder     = lParam;
		return 0;

    case NM_OB_LASTITEM:
      { 
        CReaderView *pView = (CReaderView*)m_wndSplitter.GetPane(0,1);        
        int iSelIndex  = (int)lParam;
        CSaveProfile *pProfile = (CSaveProfile*)wndBar.GetItemData(m_iOldFolder,iSelIndex);
        if (pProfile)
        {
          _profile_info ProfileInfo;
          //pProfileInfo = pProfile->GetProfileInfo();          
          //pProfileInfo->list_filled = pView->m_LC_file.GetItemCount()!=0;
          
          int iSize = pView->m_LC_file.GetItemCount();
          LVITEM lvi;
          lvi.mask = LVIF_PARAM;
          ProfileInfo.filled.RemoveAll();
          for (int iX = 0; iX < iSize; iX++)
          {
            lvi.iItem = iX;
            pView->m_LC_file.GetItem(&lvi);
            ProfileInfo.filled.AddTail(lvi.lParam);
          }

          POSITION pos = pView->m_LC_file.GetFirstSelectedItemPosition();          
          ProfileInfo.item_selected = (pos)?pView->m_LC_file.GetNextSelectedItem(pos):-1;                              

          if (m_pFilter)  
          {
            m_pFilter->GetFilter(&ProfileInfo);            
            pProfile->SetProfileInfo(&ProfileInfo);
          }
        }
      }
      return 0;
		case NM_OB_ITEMCLICK:
      {
		  // cast the lParam to an integer to get the clicked item        
        _profile_info* pProfileInfo = NULL;
        CReaderView *pView = (CReaderView*)m_wndSplitter.GetPane(0,1);        
        int iSelIndex  = (int)lParam;
        m_iOldFolder  = m_iFolder;
        CSaveProfile *pProfile = (CSaveProfile*)wndBar.GetItemData(iSelIndex);
        m_pDoc->SetProfile(pProfile);        
        if (pProfile)
        {                    
          pProfileInfo = pProfile->GetProfileInfo();                              
          if (m_pFilter)          
            m_pFilter->SetFilter(pProfileInfo);                                
        }
        if (pProfileInfo && pProfileInfo->filled.GetCount())
          m_pDoc->UpdateAllViews(NULL,4,0);
        else if (m_pDoc->m_Option.autofill)
          m_pDoc->UpdateAllViews(NULL,1,0);
        else 
          m_pDoc->UpdateAllViews(NULL,3,0);

        if (pProfile && pProfileInfo)
        {
          if (pProfileInfo->item_selected != -1)
            pView->m_LC_file.SetItemState(pProfileInfo->item_selected, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
        }
      }
		return 0;


		case NM_OB_DRAGITEM:
		// cast the lParam to an OUTBAR_INFO * struct; it will contain info about the dragged items
		// return 1 to do the change and 0 to cancel it
		return 1;
	}
	return 0;
}


/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
/////////////////////////////////////////////////
void CMainFrame::OnUpdateFileCloseDoc(CCmdUI* pCmdUI) 
{  
  pCmdUI->Enable(m_pDoc->IsUserSave());
}

void CMainFrame::OnFileCloseDoc() 
{	
  m_pDoc->CloseSave();
  m_pDoc->UpdateAllViews(NULL,3,0);  
  DisplayLoadedFile();
  m_pDoc->SetPathName("<none>",FALSE);        
  SetWindowText("Reader");  
}

void CMainFrame::OnPropScan() 
{  
  
  CDlgPropCount* pDlg = new CDlgPropCount(m_pDoc->GetSave());
  pDlg->Create(CDlgPropCount::IDD);
  pDlg->ShowWindow(SW_SHOW);
}

void CMainFrame::OnBuildingTweak() 
{  

  CDlgBuilding dlg(m_pDoc);
  dlg.DoModal();
}


void CMainFrame::OnTextureViewer() 
{  


  CDlgLotTexture *pWnd = new CDlgLotTexture(m_pDoc,0,this);
  pWnd->Show();
	//CDlgLotTexture dlg(m_pDoc,0,this);
  //dlg.DoModal();
}

void CMainFrame::OnUpdateTextureViewer(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(TRUE);	
}

BOOL CMainFrame::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN && IsCTRLpressed())
  {
    switch (pMsg->wParam)
    { 
      case 'G':
        OnGoto();
        return 1;
      case 'I':
        OnSearchIdx(0,0);
        break;
      case 'O':
        OnAnalyserCh();
        break;
      case 'E':
        OnAnalyserEx();
        break;
      case 'F':
        OnFilter();
        break;
      case '1':
        wndBar.SetSelFolder(1);
        wndBar.HighlightItem(0,TRUE);
        break;
      case '2':
        wndBar.SetSelFolder(1);
        wndBar.HighlightItem(1,TRUE);
        break;
      case '3':
        wndBar.SetSelFolder(1);
        wndBar.HighlightItem(2,TRUE);
        break;
      case '4':
        wndBar.SetSelFolder(1);
        wndBar.HighlightItem(3,TRUE);
        break;
      case '5':
        wndBar.SetSelFolder(1);
        wndBar.HighlightItem(4,TRUE);
        break;
      case VK_TAB:
        {
          int iCount = wndBar.GetItemCount();
          if (wndBar.iLastSel+1 < iCount)
            wndBar.HighlightItem(wndBar.iLastSel+1,TRUE);
          else
            wndBar.HighlightItem(0,TRUE);
        }
        break;
    }
  }  
	return CFrameWnd::PreTranslateMessage(pMsg);
}

void CMainFrame::OnToolsPluginsanalyser() 
{  
 
	CDlgPluginsAnalyse dlg(m_pDoc);
  dlg.DoModal();	
}


void CMainFrame::OnMgrProp() 
{
  CTreePropertiesFrame * pFrame = new CTreePropertiesFrame(this);
  pFrame->Show();	
	
}                                                       

void CMainFrame::OnFileExport() 
{

 
  CSave *pSave = m_pDoc->GetSave();
  if (!pSave) return;
 
  CString csPath;
	TCHAR path[MAX_PATH];
	BROWSEINFO bi = { 0 }; 	
	LPITEMIDLIST pidl = SHBrowseForFolder ( &bi ); 
	if ( pidl != 0 ) 
	{ 
		SHGetPathFromIDList ( pidl, path ); 
	  IMalloc * imalloc = 0; 
		if ( SUCCEEDED( SHGetMalloc ( &imalloc )) ) 
		{ 
			imalloc->Free ( pidl ); 
			imalloc->Release ( ); 
		} 				
	}
  else 
    return;

  csPath = path+CString("\\");
  CDlgProgress Dlg(pSave->m_aEntries.GetCount(),this);
	Dlg.OpenWindow();	

  CString csFile,csExt;
  _entry *pEntry;
  POSITION pos;
  int iX;
  char *pBuffer;
  ULONG iSize;  

  for (pos = pSave->m_aEntries.GetHeadPosition(),iX=0; pos; iX++)
  {
    pEntry = &pSave->m_aEntries.GetNext(pos);
    if (!pEntry) continue;
    
    if (!ProgressCallBack((long)&Dlg,iX)) break;

    pEntry->GetFile(&pBuffer,&iSize);   

    csExt = GetExt(pEntry->flag);
    if (csExt.IsEmpty()) csExt +=".bin";
    csFile.Format("%08X-%08X-%08X",*(DWORD*)(pEntry->buffer+0),*(DWORD*)(pEntry->buffer+4),*(DWORD*)(pEntry->buffer+8));

    CFile File;	
  	File.Open(csPath+csFile+csExt,CFile::modeCreate|CFile::modeWrite);
  	File.Write(pBuffer,iSize);
  	File.Close();

    CString csFileTGI,csType,csGroup,csInstance;
    csFileTGI = csPath+csFile + ".TGI";
    csType.Format("%08X\r\n",*(DWORD*)(pEntry->buffer+0));
    csGroup.Format("%08X\r\n",*(DWORD*)(pEntry->buffer+4));
    csInstance.Format("%08X\r\n",*(DWORD*)(pEntry->buffer+8));
    CStdioFile FileTGI;	
  	FileTGI.Open(csFileTGI,CFile::modeCreate|CFile::modeWrite);
  	FileTGI.WriteString(csType);
    FileTGI.WriteString(csGroup);
    FileTGI.WriteString(csInstance);
  	FileTGI.Close();
  }
}

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
void CMainFrame::OnDestroy() 
{  
  if (m_pUserScreen)
    delete m_pUserScreen;
  if (m_pUserBar)
    delete m_pUserBar;
  if (m_pPane0)
    delete m_pPane0;  
	CFrameWnd::OnDestroy();	
}

BOOL CMainFrame::OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct) 
{
  _profile_info* pProfileInfo = NULL;
  CReaderView *pView = (CReaderView*)m_wndSplitter.GetPane(0,1);
  if (!pView) return 0;    
  CSaveProfile *pProfile = (CSaveProfile*)wndBar.GetItemData(0);
  if (!pProfile) return 0;  
  CSave * pSave = pProfile->GetSave();
  if (!pSave) return 0;

  ULONG lSize = pCopyDataStruct->cbData;
  char * input = (char*)pCopyDataStruct->lpData;    
  pSave->ReadFromMemory(input,lSize);

  m_pDoc->UpdateAllViews(NULL,1,0);
  
  pView->m_LC_file.SetItemState(0, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);  

  return 1;
}




void CMainFrame::OnClose() 
{
 

  if (m_pDoc && m_pDoc->m_Option.prompt_exit && AfxMessageBox("Do you want to exit ?",MB_YESNO) == IDNO)	
    return;

	CFrameWnd::OnClose();
}

void CMainFrame::OnOptionOption() 
{
  CDlgOption dlg(&m_pDoc->m_Option);
	if (dlg.DoModal()==IDOK)
	{    
		m_pDoc->WriteINI();			
    AfxMessageBox("You need to restart the program.");
	}
	
}

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
void CMainFrame::OnXmlGen() 
{
	CDlgXmlGen dlg(m_pDoc);
  dlg.DoModal();
}

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
void CMainFrame::OnTgiEditor() 
{
	CDlgTGIEditor dlg(m_pDoc);
  dlg.DoModal();
  if (dlg.m_bMod)
    OnRefresh();
}

void CMainFrame::OnTgiGenerate() 
{
	CDlgGenerator dlg;
  dlg.DoModal();
} 
