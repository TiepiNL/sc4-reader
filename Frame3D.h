#if !defined(AFX_FRAME3D_H__B826800E_3A25_420F_8ECD_700D7DBBAFDC__INCLUDED_)
#define AFX_FRAME3D_H__B826800E_3A25_420F_8ECD_700D7DBBAFDC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Frame3D.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFrame3D frame

class CFrame3D : public CFrameWnd
{
	DECLARE_DYNCREATE(CFrame3D)
public:
	CFrame3D();           // protected constructor used by dynamic creation
  CFrame3D(_entry *pData);

// Attributes
public:
  CSplitterWnd m_wndSplitter;
  //CSplitterWnd m_wndPreviewSplitter;  
  _entry      *m_pData;


  CUserScreen*      m_pPane2;
  CUserScreen*      m_pHPane;

// Operations
public:
  void SetData(_entry *pData,CDocument *pDoc);
  

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFrame3D)
	protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFrame3D();

  BOOL     m_bModified;

	// Generated message map functions
	//{{AFX_MSG(CFrame3D)
	afx_msg void OnDestroy();
	//}}AFX_MSG
  LRESULT OnCanExit(WPARAM,LPARAM);
  LRESULT OnUserModified(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FRAME3D_H__B826800E_3A25_420F_8ECD_700D7DBBAFDC__INCLUDED_)
