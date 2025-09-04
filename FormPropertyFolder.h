#if !defined(AFX_FORMPROPERTYFOLDER_H__044DE824_DC34_46A6_9F31_FB3FA1BE4C31__INCLUDED_)
#define AFX_FORMPROPERTYFOLDER_H__044DE824_DC34_46A6_9F31_FB3FA1BE4C31__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormPropertyFolder.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormPropertyFolder form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormPropertyFolder : public CFormView
{
protected:
	CFormPropertyFolder();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormPropertyFolder)

// Form Data
public:
	//{{AFX_DATA(CFormPropertyFolder)
	enum { IDD = IDD_FORM_LIST_ICON };
	CListCtrl	m_LC_index;
	//}}AFX_DATA

// Attributes
public:
  CReaderDoc	  * m_pDoc;  
  CImageList      m_cImageList;
    

// Operations
public:
  void  SetPtr(CReaderDoc* pDoc);
  void  Refresh();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormPropertyFolder)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormPropertyFolder();

	// Generated message map functions
	//{{AFX_MSG(CFormPropertyFolder)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnRclickindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMPROPERTYFOLDER_H__044DE824_DC34_46A6_9F31_FB3FA1BE4C31__INCLUDED_)
