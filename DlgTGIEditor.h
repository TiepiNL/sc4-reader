#if !defined(AFX_DLGTGIEDITOR_H__5FDFD58E_AE31_43D3_969B_9B3F73EDC499__INCLUDED_)
#define AFX_DLGTGIEDITOR_H__5FDFD58E_AE31_43D3_969B_9B3F73EDC499__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgTGIEditor.h : header file
//

#include "autoedit\AutoEdit.h"
/////////////////////////////////////////////////////////////////////////////
// CDlgTGIEditor dialog

class CDlgTGIEditor : public CDialog
{
// Construction
public:
	CDlgTGIEditor(CReaderDoc	* pDoc,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgTGIEditor)
	enum { IDD = IDD_TGI_CHANGE };
	CListCtrl	m_LC_index;
	CAutoEdit	m_ED_type;
	CAutoEdit	m_ED_instance;
	CAutoEdit	m_ED_group;
	//}}AFX_DATA

  CReaderDoc	* m_pDoc;
  BOOL  m_bMod;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgTGIEditor)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  void Display();

	// Generated message map functions
	//{{AFX_MSG(CDlgTGIEditor)
	virtual BOOL OnInitDialog();
	afx_msg void OnApply();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGTGIEDITOR_H__5FDFD58E_AE31_43D3_969B_9B3F73EDC499__INCLUDED_)
