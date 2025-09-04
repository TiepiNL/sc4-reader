#if !defined(AFX_FORMDBPF_H__BD970FE0_EDC8_486B_B115_C92055340CBF__INCLUDED_)
#define AFX_FORMDBPF_H__BD970FE0_EDC8_486B_B115_C92055340CBF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormDBPF.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormDBPF form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormDBPF : public CFormView
{
protected:
	CFormDBPF();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormDBPF)

// Form Data
public:
	//{{AFX_DATA(CFormDBPF)
	enum { IDD = IDD_PREV_DBPF };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Attributes
public:
  _entry     *m_pEntry;
  CReaderDoc *m_pDoc;

// Operations
public:
  void SetData(_entry *pData,  CReaderDoc *pDoc);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormDBPF)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormDBPF();


	// Generated message map functions
	//{{AFX_MSG(CFormDBPF)
	afx_msg void OnOpen();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMDBPF_H__BD970FE0_EDC8_486B_B115_C92055340CBF__INCLUDED_)
