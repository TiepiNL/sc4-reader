#if !defined(AFX_FORMMCO_H__C11699D6_6A23_42C0_9FCB_8BA14C8A4C14__INCLUDED_)
#define AFX_FORMMCO_H__C11699D6_6A23_42C0_9FCB_8BA14C8A4C14__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormMCO.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormMCO form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "TabCtrlSSL.h"


class CFormMCO : public CFormView
{
protected:
	CFormMCO();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormMCO)

// Form Data
public:
	//{{AFX_DATA(CFormMCO)
	enum { IDD = IDD_PREV_MCO };
	CTabCtrlSSL	m_TC_tab;
	//}}AFX_DATA
	CGridCtrl m_Grid;

// Attributes
public:	  
	_entry   *m_pEntry;
	_mco		m_Data;
	int			m_iCX,m_iCY;
  CList<CTabPageSSL*,CTabPageSSL*> m_aTab;


// Operations
public:
	CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	void  SetData(_entry   *pEntry);
	void  Display();
	

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormMCO)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormMCO();

	// Generated message map functions
	//{{AFX_MSG(CFormMCO)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMMCO_H__C11699D6_6A23_42C0_9FCB_8BA14C8A4C14__INCLUDED_)
