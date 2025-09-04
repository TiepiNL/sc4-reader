#if !defined(AFX_FORMHEX_H__E8381896_3A46_4E45_8C27_2F226B5B2440__INCLUDED_)
#define AFX_FORMHEX_H__E8381896_3A46_4E45_8C27_2F226B5B2440__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormHex.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormHex form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormHex : public CFormView
{
protected:
	CFormHex();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormHex)

// Form Data
public:
	//{{AFX_DATA(CFormHex)
	enum { IDD = IDD_PREV_HEX };
	CHexEdit	m_ED_decode;
	//}}AFX_DATA

// Attributes
public:
  	_entry   *m_pEntry;
    int			m_iCX,m_iCY;

// Operations
public:
  CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	void  SetData(_entry   *pEntry);
	void  Display();



// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormHex)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormHex();


	// Generated message map functions
	//{{AFX_MSG(CFormHex)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMHEX_H__E8381896_3A46_4E45_8C27_2F226B5B2440__INCLUDED_)
