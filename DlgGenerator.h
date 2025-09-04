#if !defined(AFX_DLGGENERATOR_H__150D58FD_8D59_4718_8C9B_248E48905C61__INCLUDED_)
#define AFX_DLGGENERATOR_H__150D58FD_8D59_4718_8C9B_248E48905C61__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgGenerator.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgGenerator dialog

class CDlgGenerator : public CDialog
{
// Construction
public:
	CDlgGenerator(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgGenerator)
	enum { IDD = IDD_GENERATOR };
	CEdit	m_ED_instance;
	CEdit	m_ED_group;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgGenerator)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgGenerator)
	afx_msg void OnGenerate();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGGENERATOR_H__150D58FD_8D59_4718_8C9B_248E48905C61__INCLUDED_)
