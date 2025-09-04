#if !defined(AFX_DLGXMLGEN_H__D54C7059_FCBD_436B_87AA_26BE296B826F__INCLUDED_)
#define AFX_DLGXMLGEN_H__D54C7059_FCBD_436B_87AA_26BE296B826F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgXmlGen.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgXmlGen dialog

class CDlgXmlGen : public CDialog
{
// Construction
public:
	CDlgXmlGen(CReaderDoc *pDoc,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgXmlGen)
	enum { IDD = IDD_XML_GEN };
	CComboBox	m_CB_type;
	CListCtrl	m_LC_list;
	//}}AFX_DATA
  CReaderDoc *m_pDoc;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgXmlGen)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  DWORD   m_dwType;

  void Display();

	// Generated message map functions
	//{{AFX_MSG(CDlgXmlGen)
	virtual BOOL OnInitDialog();
	afx_msg void OnGenerate();
	afx_msg void OnKillfocustype();
	afx_msg void OnSelchangetype();
	afx_msg void OnDblclklist(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnPreviewFile();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGXMLGEN_H__D54C7059_FCBD_436B_87AA_26BE296B826F__INCLUDED_)
