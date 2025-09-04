#if !defined(AFX_FORMEFFMAIN_H__71A1F046_C506_4BF1_98DA_9C44F2F6DE9F__INCLUDED_)
#define AFX_FORMEFFMAIN_H__71A1F046_C506_4BF1_98DA_9C44F2F6DE9F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormEffMain.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormEffMain form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "TabCtrlSSL.h"

class CFormEffMain : public CFormView
{
protected:
	CFormEffMain();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormEffMain)

// Form Data
public:
	//{{AFX_DATA(CFormEffMain)
	enum { IDD = IDD_PREV_EFF_MAIN };
	CListCtrl	m_LC_dir;
	CTabCtrlSSL	m_TC_tab;
	CListCtrl	m_LC_index;
	//}}AFX_DATA

// Attributes
public:
  _entry     *m_pEntry;	
  _effdir     m_Data;
	int		      m_iCX,m_iCY;	
  CReaderDoc *m_pDoc;  
  CList<CTabPageSSL*,CTabPageSSL*> m_aTab;  

  _effdir_s12 *m_pSelected;

// Operations
public:
  CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	  void  SetData(_entry   *pEntry,CDocument *pDoc = NULL);    

    void  Display();
    void  CopyDir(int nItem);



// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormEffMain)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormEffMain();


	// Generated message map functions
	//{{AFX_MSG(CFormEffMain)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnItemchangeddir(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnAlternate();
	afx_msg void OnRclickDir(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickIndex(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMEFFMAIN_H__71A1F046_C506_4BF1_98DA_9C44F2F6DE9F__INCLUDED_)
