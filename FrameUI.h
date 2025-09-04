#if !defined(AFX_FRAMEUI_H__E65FE677_7A95_4072_B2BA_418356E5C454__INCLUDED_)
#define AFX_FRAMEUI_H__E65FE677_7A95_4072_B2BA_418356E5C454__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FrameUI.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFrameUI frame

class CFrameUI : public CFrameWnd
{
	DECLARE_DYNCREATE(CFrameUI)
public:
	CFrameUI();           // protected constructor used by dynamic creation
  CFrameUI(CReaderDoc *pDoc,_entry *pData);

// Attributes
public:
  CSplitterWnd*m_pwndSplitter;
  _entry      *m_pData;
  CReaderDoc  *m_pDoc;
  CToolBar     m_wndToolBar;
  BOOL         m_b2Col,m_bUIBtn,m_bUIFlg,m_bUIGrid,m_bUITxt,m_bUIWnd;

// Operations
public:
   void SetData(_entry *pData,CDocument *pDoc);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFrameUI)
	protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFrameUI();

	// Generated message map functions
	//{{AFX_MSG(CFrameUI)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnUpdate2col(CCmdUI* pCmdUI);
	afx_msg void OnUpdate2row(CCmdUI* pCmdUI);
	afx_msg void On2col();
	afx_msg void On2row();
	afx_msg void OnUpdateUiBtn(CCmdUI* pCmdUI);
	afx_msg void OnUpdateUiFlg(CCmdUI* pCmdUI);
	afx_msg void OnUpdateUiGrid(CCmdUI* pCmdUI);
	afx_msg void OnUpdateUiTxt(CCmdUI* pCmdUI);
	afx_msg void OnUpdateUiWnd(CCmdUI* pCmdUI);
	afx_msg void OnUiBtn();
	afx_msg void OnUiFlg();
	afx_msg void OnUiGrid();
	afx_msg void OnUiTxt();
	afx_msg void OnUiWnd();
	afx_msg void OnUpdateSave(CCmdUI* pCmdUI);
	afx_msg void OnSave();
	//}}AFX_MSG
  LRESULT OnChangeUI(WPARAM wParam, LPARAM lParam);
  LRESULT OnCanExit(WPARAM wParam, LPARAM lParam);


	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FRAMEUI_H__E65FE677_7A95_4072_B2BA_418356E5C454__INCLUDED_)
