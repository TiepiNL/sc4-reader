#if !defined(AFX_FRAMEFASTPREVIEW_H__919A2EEC_A498_45C4_985E_C590144E51B0__INCLUDED_)
#define AFX_FRAMEFASTPREVIEW_H__919A2EEC_A498_45C4_985E_C590144E51B0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FrameFastPreview.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFrameFastPreview frame

class CFrameFastPreview : public CFrameWnd
{
	DECLARE_DYNCREATE(CFrameFastPreview)
public:
	CFrameFastPreview();           // protected constructor used by dynamic creation
  CFrameFastPreview(CReaderDoc	* pDoc,_entry *pEntry,CWnd* pParent);

// Attributes
public:
  _entry     *m_pEntry;
  CReaderDoc *m_pDoc;
  CWnd       *m_pParent;
  CUserScreen *m_pUserScreen;

// Operations
public:
  void      Show();
  void      OpenWindow();
  BOOL      SwitchToView(UINT lFlag,UINT lGroup,_entry *pEntry);
  CWnd*     SwitchToView(CRuntimeClass* pNewViewClass);



// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFrameFastPreview)
	protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFrameFastPreview();

	// Generated message map functions
	//{{AFX_MSG(CFrameFastPreview)
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FRAMEFASTPREVIEW_H__919A2EEC_A498_45C4_985E_C590144E51B0__INCLUDED_)
