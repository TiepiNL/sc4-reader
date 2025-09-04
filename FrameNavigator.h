#if !defined(AFX_FRAMENAVIGATOR_H__56D773C0_C6F9_4928_9C33_1805D51FAFF1__INCLUDED_)
#define AFX_FRAMENAVIGATOR_H__56D773C0_C6F9_4928_9C33_1805D51FAFF1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FrameNavigator.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFrameNavigator frame

class CFrameNavigator : public CFrameWnd
{
	DECLARE_DYNCREATE(CFrameNavigator)
public:
	CFrameNavigator();   
  CFrameNavigator(CReaderDoc	* pDoc,CWnd* pParent);   

// Attributes
public:
   CSplitterWnd     m_wndSplitter;
   CStatusBar       m_wndStatusBar;
   CReaderDoc	    * m_pDoc;
   CWnd           * m_pParent;
   CUserScreen    * m_pUserScreen;


// Operations
public:
  void      Show();
  void      OpenWindow();
  BOOL      SwitchToView(UINT lFlag,UINT lGroup,_entry *pEntry);
  BOOL      SwitchToView(CRuntimeClass* pNewViewClass);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFrameNavigator)
	protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFrameNavigator();

	// Generated message map functions
	//{{AFX_MSG(CFrameNavigator)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	//}}AFX_MSG
  LRESULT OnShowProp(WPARAM,LPARAM);
  LRESULT OnShowFileInfo(WPARAM, LPARAM);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FRAMENAVIGATOR_H__56D773C0_C6F9_4928_9C33_1805D51FAFF1__INCLUDED_)
