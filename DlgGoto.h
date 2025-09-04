#if !defined(AFX_DLGGOTO_H__9B3AC1E7_00CE_4E09_A5D0_D72867DF4973__INCLUDED_)
#define AFX_DLGGOTO_H__9B3AC1E7_00CE_4E09_A5D0_D72867DF4973__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgGoto.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgGoto dialog

class CDlgGoto : public CDialog
{
// Construction
public:
	CDlgGoto(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgGoto)
	enum { IDD = IDD_GOTO };
	CButton	m_RB_num;
  CButton	m_RB_instance;
	CEdit	m_ED_num;
	CEdit	m_ED_instance;
	//}}AFX_DATA

  CString m_csTxt;
  int     m_iMode;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgGoto)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgGoto)
	afx_msg void OnNum();
	afx_msg void OnInstance();
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGGOTO_H__9B3AC1E7_00CE_4E09_A5D0_D72867DF4973__INCLUDED_)
