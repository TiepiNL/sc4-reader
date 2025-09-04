#if !defined(AFX_FORMDIR_H__61C58B11_4369_4EAB_9B61_E1BAFFB361C1__INCLUDED_)
#define AFX_FORMDIR_H__61C58B11_4369_4EAB_9B61_E1BAFFB361C1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormDir.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormDir form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "GridCtrl_src\gridctrl.h"

class CFormDir : public CFormView
{
protected:
	CFormDir();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormDir)

// Form Data
public:
	//{{AFX_DATA(CFormDir)
	enum { IDD = IDD_PREV_DIR };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA
  CGridCtrl m_Grid;

// Attributes
public:
  _entry   *m_pEntry;	
  CDirList	m_aDir;
	int			m_iCX,m_iCY;

// Operations
public:
  CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	void  SetData(_entry   *pEntry);
	void  Display(char *input, int size);	
	

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormDir)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormDir();

	// Generated message map functions
	//{{AFX_MSG(CFormDir)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMDIR_H__61C58B11_4369_4EAB_9B61_E1BAFFB361C1__INCLUDED_)
