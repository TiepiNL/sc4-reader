#if !defined(AFX_DLGTEMPLATE_H__780BF772_65FF_44F6_912A_6845580EC981__INCLUDED_)
#define AFX_DLGTEMPLATE_H__780BF772_65FF_44F6_912A_6845580EC981__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgTemplate.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgTemplate dialog
struct _template
{
  CString name;
  CString filename;
};

typedef CList<_template,_template&> CTemplateList;

class CDlgTemplate : public CDialog
{
// Construction
public:
	CDlgTemplate(CReaderDoc *pDoc,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgTemplate)
	enum { IDD = IDD_TEMPLATE };
	CListCtrl	m_LC_index;
	//}}AFX_DATA
  
  CReaderDoc *m_pDoc;
  _template   m_Template;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgTemplate)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

public:
  void  ReadTemplate();
  void  DisplayTemplate();

// Implementation
protected:
  CTemplateList m_aTemplate;

	// Generated message map functions
	//{{AFX_MSG(CDlgTemplate)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnDblclkindex(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGTEMPLATE_H__780BF772_65FF_44F6_912A_6845580EC981__INCLUDED_)
