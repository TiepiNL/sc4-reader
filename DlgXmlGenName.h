#if !defined(AFX_DLGXMLGENNAME_H__3E75F36A_1BF7_4AF5_B987_1F26B318D6D0__INCLUDED_)
#define AFX_DLGXMLGENNAME_H__3E75F36A_1BF7_4AF5_B987_1F26B318D6D0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgXmlGenName.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgXmlGenName dialog

class CDlgXmlGenName : public CDialog
{
// Construction
public:
	CDlgXmlGenName(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgXmlGenName)
	enum { IDD = IDD_XML_GEN_NAME };
	CString	m_ED_name;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgXmlGenName)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgXmlGenName)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGXMLGENNAME_H__3E75F36A_1BF7_4AF5_B987_1F26B318D6D0__INCLUDED_)
