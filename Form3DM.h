#if !defined(AFX_FORM3DM_H__914440D5_E0FB_4A38_BCB2_A7886775435E__INCLUDED_)
#define AFX_FORM3DM_H__914440D5_E0FB_4A38_BCB2_A7886775435E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Form3DM.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CForm3DM form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "TabCtrlSSL.h"

class CForm3DM : public CFormView
{
protected:
	CForm3DM();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CForm3DM)

// Form Data
public:
	//{{AFX_DATA(CForm3DM)
	enum { IDD = IDD_PREV_3DM };
	CTabCtrlSSL	m_TC_tab;
	//}}AFX_DATA

// Attributes
public:
  _entry   *m_pEntry;	
  long     m_Data;
	int		   m_iCX,m_iCY;
	CList<CTabPageSSL*,CTabPageSSL*> m_aTab3DM;  
  BOOL     m_bWithPreview;
  CReaderDoc *m_pDoc;

// Operations
public:
    CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	  void  SetData(_entry   *pEntry,CDocument *pDoc = NULL);    

    void  Display();
	  void  GotoPreview();
    void  On3dsI();
    void  On3dsE();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CForm3DM)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CForm3DM();
 
	// Generated message map functions
	//{{AFX_MSG(CForm3DM)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void On3ds();	
	afx_msg void OnApply();
	afx_msg void OnMerge();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORM3DM_H__914440D5_E0FB_4A38_BCB2_A7886775435E__INCLUDED_)
