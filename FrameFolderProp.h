#if !defined(AFX_FRAMEFOLDERPROP_H__B548D4A9_5F8C_4AE2_AB1B_0FF57F0A5D24__INCLUDED_)
#define AFX_FRAMEFOLDERPROP_H__B548D4A9_5F8C_4AE2_AB1B_0FF57F0A5D24__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FrameFolderProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFrameFolderProp frame

class CFrameFolderProp : public CFrameWnd
{
	DECLARE_DYNCREATE(CFrameFolderProp)
public:
	CFrameFolderProp();           // protected constructor used by dynamic creation
  
	CFrameFolderProp(CReaderDoc	* pDoc,CWnd* pParent,int lMessageID); 
  ~CFrameFolderProp();


// Attributes
public:
  CSplitterWnd    m_wndSplitter;

  CReaderDoc	* m_pDoc;
	CWnd        *	m_pParent;   
  int           m_lMessageID;
  CUserScreen * m_pUserScreen;

  

// Operations
public:
  virtual void	  OpenWindow();
	virtual void	  Show();	
  virtual void	  Hide();	
          void    OnRefresh();
          void    Refresh(_examplar_file *pFile);
          void    RefreshFiles();
  

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFrameFolderProp)
  protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);	
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CFrameFolderProp)
	afx_msg void OnSysCommand( UINT nID, LPARAM lParam);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);	
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FRAMEFOLDERPROP_H__B548D4A9_5F8C_4AE2_AB1B_0FF57F0A5D24__INCLUDED_)
