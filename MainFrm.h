// MainFrm.h : interface of the CMainFrame class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_MAINFRM_H__67E473D7_1E64_42A5_89B8_2B31A79EB63F__INCLUDED_)
#define AFX_MAINFRM_H__67E473D7_1E64_42A5_89B8_2B31A79EB63F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define TOOLBAR_DRAW_BUTTON_WIDTH 24
#include "TrueColorToolBar.h"

#include "GfxOutBarCtrl.h"
#include "GfxSplitterWnd.h"

#include "common.h"

class CMainFrame : public CFrameWnd
{
	
protected: // create from serialization only	
	DECLARE_DYNCREATE(CMainFrame)

// Attributes
public:

// Operations
public:
    CMainFrame();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMainFrame)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual void ActivateFrame(int nCmdShow = -1);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMainFrame();	
	BOOL	SwitchToView(UINT lFlag,UINT lGroup,_entry *pEntry);

	CDlgFilters		  *m_pFilter;
  CDlgFileInfo	  *m_pFileInfo;
  CDlgDatInfo 	  *m_pDatInfo;  
  CFrameExemplarList m_aChAnalyser;
  CFrameExemplarList m_aExAnalyser;
  CFrameFolderProp*m_pFolderProp;
  CDlgIdxAnalyser	*m_pIdxAnalyser;      
  CDlgFindEx      *m_pFindEx;
  CDlgDirectory   *m_pDirInfo;	


  void      ResetIdxanalyser();
  void      ResetChAnalyser();
  void      ResetExAnalyser();
  void      ResetFindEx();
  CFrameExemplar*      CreateNewChAnalyser();
  CFrameExemplar*      CreateNewExAnalyser();

protected:  // control bar embedded members
	CStatusBar        m_wndStatusBar;
	CTrueColorToolBar m_wndToolBar;
 	//CGfxSplitterWnd   m_wndSplitter;
  CSplitterWnd      m_wndSplitter;
  BOOL			        m_bInfoDir,m_bInfoDat,m_bInfoFile,m_bFilters;
  BOOL              m_bIdxAnalyse,m_bExAnalyse,m_bChAnalyse,m_bFolderProp;    
  int               m_iFolder;
  int               m_iOldFolder;

 	CGfxOutBarCtrl	  wndBar;
	CImageList		    imaLarge;	

  CUserScreen*      m_pUserBar;
  CUserScreen*      m_pPane0;  
  CUserScreen*      m_pUserScreen;

  CReaderDoc*       m_pDoc;
  
	BOOL	    SwitchToView(CRuntimeClass* pNewViewClass);  
  void      DisplayLoadedFile();
  void      OnGoto();

// Generated message map functions
protected:
	//{{AFX_MSG(CMainFrame)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnUpdateInfoDat(CCmdUI* pCmdUI);
	afx_msg void OnInfoDat();
	afx_msg void OnUpdateInfoDir(CCmdUI* pCmdUI);
	afx_msg void OnInfoDir();  
	afx_msg void OnUpdateInfoFile(CCmdUI* pCmdUI);
	afx_msg void OnInfoFile();
	afx_msg void OnUpdateFilter(CCmdUI* pCmdUI);
	afx_msg void OnFilter();  
	afx_msg void OnUpdateAnalyserEx(CCmdUI* pCmdUI);  
	afx_msg void OnUpdateAnalyserCh(CCmdUI* pCmdUI);	
	afx_msg void OnUpdateAnalyserIdx(CCmdUI* pCmdUI);		
	afx_msg void OnAnalyserEx();	
  afx_msg void OnAnalyserCh();	
	afx_msg void OnAnalyserIdx();	
	afx_msg void OnUpdateRecorder(CCmdUI* pCmdUI);
	afx_msg void OnRecorder();
	afx_msg void OnOptionDatcompare();
	afx_msg void OnUpdateOptionDatcompare(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFolderProp(CCmdUI* pCmdUI);
	afx_msg void OnFolderProp();
	afx_msg void OnMenuSearch();	
  afx_msg void OnRefresh();
	afx_msg void OnOptionDatmerge();
	afx_msg void OnUpdateOptionDatmerge(CCmdUI* pCmdUI);
	afx_msg void OnOptionDatmergeOpen();
	afx_msg void OnUpdateOptionDatmergeOpen(CCmdUI* pCmdUI);
	afx_msg void OnOptionNavigator();
	afx_msg void OnUpdateOptionNavigator(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFileCloseDoc(CCmdUI* pCmdUI);
	afx_msg void OnFileCloseDoc();
	afx_msg void OnPropScan();
	afx_msg void OnBuildingTweak();
	afx_msg void OnTextureViewer();
	afx_msg void OnUpdateTextureViewer(CCmdUI* pCmdUI);
	afx_msg void OnToolsPluginsanalyser();
	afx_msg void OnFileExport();	
	afx_msg void OnDestroy();
	afx_msg void OnMgrProp();			
	afx_msg void OnClose();
	afx_msg void OnOptionOption();	
	afx_msg void OnXmlGen();
	afx_msg void OnTgiEditor();
	afx_msg void OnTgiGenerate();
	//}}AFX_MSG
	LRESULT OnFilterWnd(WPARAM, LPARAM);
	LRESULT OnFileInfoWnd(WPARAM,LPARAM);	
  LRESULT OnDirInfoWnd(WPARAM,LPARAM);
	LRESULT OnSelEntry(WPARAM,LPARAM);
	LRESULT OnIdxExAnalyserWnd(WPARAM,LPARAM);
  LRESULT OnIdxChAnalyserWnd(WPARAM,LPARAM);	
  LRESULT OnFolderPropWnd(WPARAM,LPARAM);	
  LRESULT OnOpenDocument(WPARAM,LPARAM);
  LRESULT OnRefreshFolderProp(WPARAM,LPARAM);
  LRESULT OnFileInfo(WPARAM,LPARAM);
  LRESULT OnSwitchToView(WPARAM,LPARAM);
  LRESULT OnSearchIdx(WPARAM,LPARAM);
  LRESULT OnFileOpened(WPARAM,LPARAM);
  LRESULT OnOutbarNotify(WPARAM, LPARAM);
	LRESULT OnDatInfoWnd(WPARAM wParam, LPARAM lParam);    
	LRESULT OnIdxAnalyserWnd(WPARAM,LPARAM);
  LRESULT OnModeTweaker(WPARAM,LPARAM);
  LRESULT OnNoIniDetected(WPARAM,LPARAM);
  BOOL OnCopyData(CWnd* pWnd, COPYDATASTRUCT* pCopyDataStruct);
  
  
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MAINFRM_H__67E473D7_1E64_42A5_89B8_2B31A79EB63F__INCLUDED_)
