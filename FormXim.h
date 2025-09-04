#if !defined(AFX_FORMXIM_H__59EFBFA7_549D_4F17_9C9F_85DBA98A652F__INCLUDED_)
#define AFX_FORMXIM_H__59EFBFA7_549D_4F17_9C9F_85DBA98A652F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormXim.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormXim form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "GridCtrl_src\gridctrl.h"


class CFormXim : public CFormView
{
protected:
	CFormXim();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormXim)

// Form Data
public:
	//{{AFX_DATA(CFormXim)
	enum { IDD = IDD_PREV_HLS };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA
	CGridCtrl m_Grid;


// Attributes
public:
	_entry   *m_pEntry;
	_hls		m_Data;
	int			m_iCX,m_iCY;



// Operations
public:
	CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	void  SetData(_entry   *pEntry);
	void  Display();
	

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormXim)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormXim();

	// Generated message map functions
	//{{AFX_MSG(CFormXim)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMXIM_H__59EFBFA7_549D_4F17_9C9F_85DBA98A652F__INCLUDED_)
