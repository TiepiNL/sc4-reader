#if !defined(AFX_FORMLEV_H__C3D5408D_EBBD_42F0_8857_7B602ABCE7CA__INCLUDED_)
#define AFX_FORMLEV_H__C3D5408D_EBBD_42F0_8857_7B602ABCE7CA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormLev.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormLev form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "GridCtrl_src\gridctrl.h"

class CFormLev : public CFormView
{
protected:
	CFormLev();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormLev)

// Form Data
public:
	//{{AFX_DATA(CFormLev)
	enum { IDD = IDD_PREV_LEV };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA
	CGridCtrl m_Grid;

// Attributes
public:
	_entry   *m_pEntry;
	_lev		m_Data;
	int			m_iCX,m_iCY;


// Operations
public:
	CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	void  SetData(_entry   *pEntry);
	void  GetData();		
	void  Display();


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormLev)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormLev();

	// Generated message map functions
	//{{AFX_MSG(CFormLev)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnApply();
	//}}AFX_MSG
	afx_msg void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMLEV_H__C3D5408D_EBBD_42F0_8857_7B602ABCE7CA__INCLUDED_)
