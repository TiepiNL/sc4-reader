#if !defined(AFX_DLGFIND_H__DC4358D7_4C8D_456F_A1E1_51BAC00CED68__INCLUDED_)
#define AFX_DLGFIND_H__DC4358D7_4C8D_456F_A1E1_51BAC00CED68__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgFind.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgFind dialog

class CDlgFind : public CDialog
{
// Construction
public:
	CDlgFind(BOOL bExt,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgFind)
	enum { IDD = IDD_FIND };
	CButton	m_CB_address;
	CButton	m_CB_property;
  CButton m_RB_text;
  CButton m_RB_hex;
	CString	m_ED_find;
	//}}AFX_DATA

  BOOL    m_bExt;
  BOOL    m_bExtendFind;
  BOOL    m_bText,m_bHex ,m_bAddress;



// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgFind)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgFind)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnProperty();
	afx_msg void OnAddress();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGFIND_H__DC4358D7_4C8D_456F_A1E1_51BAC00CED68__INCLUDED_)
