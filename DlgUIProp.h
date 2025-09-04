#if !defined(AFX_DLGUIPROP_H__A4EE15A2_62DE_46EC_9C60_7073CA61538F__INCLUDED_)
#define AFX_DLGUIPROP_H__A4EE15A2_62DE_46EC_9C60_7073CA61538F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgUIProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgUIProp dialog

class CDlgUIProp : public CModDialog
{
  DECLARE_DYNAMIC(CDlgUIProp);

// Construction
public:
	CDlgUIProp(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgUIProp)
	enum { IDD = IDD_UI_PROP };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA
   CGridCtrl    m_Grid;
   _ui_legacy  *m_pLine;
   CWnd        *m_pParent;

   void Refresh(_ui_legacy *pLine); 
   void Display();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgUIProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:  

	// Generated message map functions
	//{{AFX_MSG(CDlgUIProp)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnRemove();
	afx_msg void OnAdd();
	afx_msg void OnInsertBefore();
	//}}AFX_MSG
    afx_msg void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGUIPROP_H__A4EE15A2_62DE_46EC_9C60_7073CA61538F__INCLUDED_)
