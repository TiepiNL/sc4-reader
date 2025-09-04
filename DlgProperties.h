#if !defined(AFX_DLGPROPERTIES_H__B5C908A3_72BE_4B70_A449_DCFCD50BA65B__INCLUDED_)
#define AFX_DLGPROPERTIES_H__B5C908A3_72BE_4B70_A449_DCFCD50BA65B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgProperties.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgProperties dialog

class CDlgProperties : public CDialog
{
// Construction
public:
	CDlgProperties(LPCSTR szXML = NULL,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgProperties)
	enum { IDD = IDD_PROPERTIES };
	CEdit	m_ED_xml;
	//}}AFX_DATA

  CString m_csXML;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgProperties)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgProperties)
	virtual BOOL OnInitDialog();
	afx_msg void OnBrowseXml();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGPROPERTIES_H__B5C908A3_72BE_4B70_A449_DCFCD50BA65B__INCLUDED_)
