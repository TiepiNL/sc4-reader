#if !defined(AFX_FORMAVP_H__19809A9C_1BB6_4E97_8FE6_1A7C58AFD9BE__INCLUDED_)
#define AFX_FORMAVP_H__19809A9C_1BB6_4E97_8FE6_1A7C58AFD9BE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormAVP.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormAVP form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormAVP : public CFormView
{
protected:
	CFormAVP();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormAVP)

// Form Data
public:
	//{{AFX_DATA(CFormAVP)
	enum { IDD = IDD_PREV_AVP };
	CEdit	m_ED_u3;
	CEdit	m_ED_u2;
	CEdit	m_ED_u1;
	CEdit	m_ED_type;
	//}}AFX_DATA
  CGridCtrl m_Grid;

// Attributes
public:
	_entry   *m_pEntry;
	_f1b	 	 m_Data;
	int			 m_iCX,m_iCY;


// Operations
public:
  CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	void  SetData(_entry   *pEntry);
	void  Display();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormAVP)
  public:
  virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormAVP();


	// Generated message map functions
	//{{AFX_MSG(CFormAVP)
		afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMAVP_H__19809A9C_1BB6_4E97_8FE6_1A7C58AFD9BE__INCLUDED_)
