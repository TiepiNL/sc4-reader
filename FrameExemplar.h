#if !defined(AFX_FRAMEEXEMPLAR_H__52D47EEA_20B3_4678_AF3A_3601DAA8E516__INCLUDED_)
#define AFX_FRAMEEXEMPLAR_H__52D47EEA_20B3_4678_AF3A_3601DAA8E516__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FrameExemplar.h : header file
//
#define TOOLBAR_DRAW_BUTTON_WIDTH 24
#include "TrueColorToolBar.h"

/////////////////////////////////////////////////////////////////////////////
// CFrameExemplar frame

class CFrameExemplar : public CFrameWnd
{
	DECLARE_DYNCREATE(CFrameExemplar)
public:

  CFrameExemplar();
	CFrameExemplar(CReaderDoc	* pDoc,CWnd* pParent,int lMessageID, int iTypeScreen, BOOL bStayAlive); 
  ~CFrameExemplar();

// Attributes
public:

// Operations
public:
  CSplitterWnd    m_wndSplitter;
  CStatusBar      m_wndStatusBar;
	CTrueColorToolBar m_wndToolBar;
  CMenu           m_menu;
  CUserScreen    *m_pUserScreen;
  
  CDlgLotTexPreview * m_pLotTexPreview;
  CReaderDoc	* m_pDoc;
	CWnd        *	m_pParent;   
  int           m_lMessageID;
  int           m_iTypeScreen;
  BOOL          m_bStayAlive;
  
  BOOL            m_bSearch;
  BOOL            m_bTree;
  BOOL            m_bRecord;
  BOOL            m_bFind;
  BOOL            m_bFindValue;
  BOOL            m_bFindCohort;
  BOOL	          m_bFilters;  
	CDlgFiltersEx * m_pFilter;	
  CDlgPropFind  * m_pFind;	  
  CDlgPropFindValue  * m_pFindValue;	  
  CDlgPropFindPCohort* m_pFindCohort;	  

  virtual void	  OpenWindow();
	virtual void	  Show();	
  virtual void	  Hide();	
          void	  Reset();
          void    SetTitle();

          void    Search();
          void    Refresh();
          void    Select(_examplar *pEx);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFrameExemplar)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	//}}AFX_VIRTUAL

// Implementation
protected:	

	// Generated message map functions
	//{{AFX_MSG(CFrameExemplar)
	afx_msg void OnSysCommand( UINT nID, LPARAM lParam);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnUpdateExFilter(CCmdUI* pCmdUI);
  afx_msg void OnUpdateExFind(CCmdUI* pCmdUI);
  afx_msg void OnUpdateExFindValue(CCmdUI* pCmdUI);
  afx_msg void OnUpdateExFindCohort(CCmdUI* pCmdUI);
	afx_msg void OnUpdateExSearch(CCmdUI* pCmdUI);
	afx_msg void OnExFilter();
  afx_msg void OnExFind();
  afx_msg void OnExFindValue();
  afx_msg void OnExFindCohort();
  afx_msg void OnExLot();
	afx_msg void OnExSearch();
	afx_msg void OnUpdateExRecord(CCmdUI* pCmdUI);
	afx_msg void OnExRecord();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnExTree();
	afx_msg void OnUpdateExTree(CCmdUI* pCmdUI);
	afx_msg void OnUpdateExProp(CCmdUI* pCmdUI);
  afx_msg void OnUpdateExLot(CCmdUI* pCmdUI);
	afx_msg void OnDestroy();	
	afx_msg void OnUpdateMenu(CCmdUI* pCmdUI);
	afx_msg void OnMexClipboardAll();
	afx_msg void OnMexFileSync();
	afx_msg void OnMexHexeditor();
	afx_msg void OnMexLrkSync();
	afx_msg void OnMexParentcohort();
	afx_msg void OnMexParentcohortSync();
	afx_msg void OnMexRecord();
	afx_msg void OnMexSearch();
	afx_msg void OnMexSearchNext();
	afx_msg void OnPropClipboard();
	afx_msg void OnPropCohort();
	afx_msg void OnPropCopyFolder();
	afx_msg void OnPropEditor();
	afx_msg void OnPropFileSync();
	afx_msg void OnPropPaste();
	afx_msg void OnPropPropAdd();
	afx_msg void OnPropPropDel();
	afx_msg void OnPropReindexLot();
	afx_msg void OnUpdateAnalyserIdx(CCmdUI* pCmdUI);
	afx_msg void OnAnalyserIdx();
	//}}AFX_MSG
  LRESULT OnFilterWnd(WPARAM wParam, LPARAM lParam);
  LRESULT OnSelEntry(WPARAM wParam, LPARAM lParam);
  LRESULT OnShowProp(WPARAM wParam, LPARAM lParam);
  LRESULT OnShowFileInfo(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

typedef CList<CFrameExemplar*,CFrameExemplar*> CFrameExemplarList;
/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FRAMEEXEMPLAR_H__52D47EEA_20B3_4678_AF3A_3601DAA8E516__INCLUDED_)
