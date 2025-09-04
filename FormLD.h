#if !defined(AFX_FORMLD_H__1F573130_1BF7_4D61_8ECD_8B9EE6450705__INCLUDED_)
#define AFX_FORMLD_H__1F573130_1BF7_4D61_8ECD_8B9EE6450705__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormLD.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormLD form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormLD : public CFormView
{
protected:
	CFormLD();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormLD)

// Form Data
public:
	//{{AFX_DATA(CFormLD)
	enum { IDD = IDD_PREV_LD };
	CListBox	m_LB_plugins;
	CEdit	m_ED_compat;
	CEdit	m_ED_type;
	CEdit	m_ED_subtype;
	CComboBox	m_CB_zone;
	CEdit	m_ED_width;
	CEdit	m_ED_version;
	CEdit	m_ED_depth;
	CEdit	m_ED_name;
	CComboBox	m_CB_wealth;
	CComboBox	m_CB_stage_lot;
	//}}AFX_DATA

// Attributes
public:
  _entry   *m_pEntry;
  _ld       m_Data;


// Operations
public:
  CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	void  SetData(_entry   *pEntry);
	void  Display(_ld& Data);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormLD)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormLD();

	// Generated message map functions
	//{{AFX_MSG(CFormLD)
	afx_msg void OnApply();
	afx_msg void OnSelchangezone();
	afx_msg void OnClipboard();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMLD_H__1F573130_1BF7_4D61_8ECD_8B9EE6450705__INCLUDED_)
