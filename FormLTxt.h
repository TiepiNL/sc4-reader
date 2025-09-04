#if !defined(AFX_FORMLTXT_H__AD878E46_3A4D_4D7C_AC04_19E420C2C361__INCLUDED_)
#define AFX_FORMLTXT_H__AD878E46_3A4D_4D7C_AC04_19E420C2C361__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormLTxt.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormLTxt form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormLTxt : public CFormView
{
protected:
	CFormLTxt();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormLTxt)

// Form Data
public:
	//{{AFX_DATA(CFormLTxt)
	enum { IDD = IDD_PREV_LTXT };
	CEdit	m_ED_decode;
	//}}AFX_DATA

// Attributes
public:		
	_entry   *m_pEntry;
	int			m_iCX,m_iCY;
	

// Operations
public:
	CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	void  SetData(_entry   *pEntry);
	void  Display(_ltext& Data);


	

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormLTxt)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormLTxt();


	// Generated message map functions
	//{{AFX_MSG(CFormLTxt)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnApply();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMLTXT_H__AD878E46_3A4D_4D7C_AC04_19E420C2C361__INCLUDED_)
