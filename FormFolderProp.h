#if !defined(AFX_FORMFOLDERPROP_H__F7DA254A_1005_4169_9788_4BD89FE2C656__INCLUDED_)
#define AFX_FORMFOLDERPROP_H__F7DA254A_1005_4169_9788_4BD89FE2C656__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormFolderProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormFolderProp form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormFolderProp : public CFormList
{
protected:
	CFormFolderProp();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormFolderProp)

// Form Data
public:
	//{{AFX_DATA(CFormFolderProp)	
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Attributes
public:
  CReaderDoc	  * m_pDoc;  
  BOOL            m_bDrag;
  _examplar_file* m_pProp;

// Operations
public:
  void      SetPtr(CReaderDoc* pDoc,_examplar_file* pProp);
  void      DisplayProperties();
  void      OnRemove();
  void      OnModify();
  void      OnSave();
  void      OnLoad();
  void      DisplayProperty(_examplar_prop *pProp,POSITION pos);
  void      Copy();
  void      Paste();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormFolderProp)
	public:
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormFolderProp();

	// Generated message map functions
	//{{AFX_MSG(CFormFolderProp)
  afx_msg void OnDblclkfound(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickfound(NMHDR* pNMHDR, LRESULT* pResult);  
	afx_msg void OnSize(UINT nType, int cx, int cy);
  afx_msg void OnBegindragIndex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnEditSelectAll();
	afx_msg void OnEditCopy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMFOLDERPROP_H__F7DA254A_1005_4169_9788_4BD89FE2C656__INCLUDED_)
