#if !defined(AFX_TREEPROPERTIESFRAME_H__87AB4776_DD55_4693_AA32_92132B176F56__INCLUDED_)
#define AFX_TREEPROPERTIESFRAME_H__87AB4776_DD55_4693_AA32_92132B176F56__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TreePropertiesFrame.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTreePropertiesFrame frame

class CTreePropertiesFrame : public CFrameWnd
{
	DECLARE_DYNCREATE(CTreePropertiesFrame)
public:
  CTreePropertiesFrame();
	CTreePropertiesFrame(CWnd* pParent);           // protected constructor used by dynamic creation

// Attributes
public:
  CWnd           * m_pParent;
  CUserScreen    * m_pUserScreen;
  BOOL             m_bModal;
  CMenu            m_Menu;
  DWORD            m_dwID;

// Operations
public:
  void      Show();
  void      OpenWindow();
  DWORD     DoModal(CWnd *pParent);
  void      Select(DWORD dwID);
  void      SetSelectMenu();  

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTreePropertiesFrame)
	protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CTreePropertiesFrame();

	// Generated message map functions
	//{{AFX_MSG(CTreePropertiesFrame)
	afx_msg void OnDestroy();
	afx_msg void OnClose();
	afx_msg void OnSelectit();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TREEPROPERTIESFRAME_H__87AB4776_DD55_4693_AA32_92132B176F56__INCLUDED_)
