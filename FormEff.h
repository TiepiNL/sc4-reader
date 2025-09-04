#if !defined(AFX_FORMEFF_H__93CB0C54_12FB_401D_AA68_938DB3F25A38__INCLUDED_)
#define AFX_FORMEFF_H__93CB0C54_12FB_401D_AA68_938DB3F25A38__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormEff.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormEff form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "TabCtrlSSL.h"

class CFormEff : public CFormView
{
protected:
	CFormEff();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormEff)

// Form Data
public:
	//{{AFX_DATA(CFormEff)
	enum { IDD = IDD_PREV_EFFDIR };
	CTabCtrlSSL	m_TC_tab;
	//}}AFX_DATA

// Attributes
public:
  _entry   *m_pEntry;	
  _effdir  m_Data;
	int		   m_iCX,m_iCY;
	CList<CTabPageSSL*,CTabPageSSL*> m_aTab;    
  CReaderDoc *m_pDoc;


// Operations
public:
    CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	  void  SetData(_entry   *pEntry,CDocument *pDoc = NULL);    

    void  Display();


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormEff)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormEff();


	// Generated message map functions
	//{{AFX_MSG(CFormEff)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMEFF_H__93CB0C54_12FB_401D_AA68_938DB3F25A38__INCLUDED_)
