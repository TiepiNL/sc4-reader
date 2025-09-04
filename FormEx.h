#if !defined(AFX_FORMEX_H__19776409_12B9_43A2_B72B_F3601E590F84__INCLUDED_)
#define AFX_FORMEX_H__19776409_12B9_43A2_B72B_F3601E590F84__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormEx.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormEx form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormEx : public CFormProperty
{
protected:
	CFormEx();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormEx)

// Form Data
public:
	//{{AFX_DATA(CFormEx)		
	//}}AFX_DATA

// Attributes
public:
  int         m_iCX,m_iCY;
  _examplar   m_Data;
  _entry   *m_pEntry;

// Operations
public:
  CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	void  SetData(_entry   *pEntry);	


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormEx)
	public:
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormEx();

	// Generated message map functions
	//{{AFX_MSG(CFormEx)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
}; 

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMEX_H__19776409_12B9_43A2_B72B_F3601E590F84__INCLUDED_)
