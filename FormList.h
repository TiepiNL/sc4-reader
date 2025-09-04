#if !defined(AFX_FORMLIST_H__0812E220_C274_4994_A117_2BC968D0D8E2__INCLUDED_)
#define AFX_FORMLIST_H__0812E220_C274_4994_A117_2BC968D0D8E2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormList.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormList form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormList : public CFormView
{
protected:
	CFormList();           // protected constructor used by dynamic creation
  CFormList(UINT iDD);  
	DECLARE_DYNCREATE(CFormList)

// Form Data
public:
	//{{AFX_DATA(CFormList)
	enum { IDD = IDD_FORM_LIST };
	CListCtrl	m_LC_index;
	//}}AFX_DATA

// Attributes
public:
  int			m_iCX,m_iCY;
  BOOL    m_bSingle;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormList)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormList();

	// Generated message map functions
	//{{AFX_MSG(CFormList)
	afx_msg void OnRclickindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult);
	virtual afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnBegindragIndex(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMLIST_H__0812E220_C274_4994_A117_2BC968D0D8E2__INCLUDED_)
