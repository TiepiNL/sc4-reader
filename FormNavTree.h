#if !defined(AFX_FORMNAVTREE_H__4FC34AA4_1F12_4EE4_A61A_7F06D7FB089D__INCLUDED_)
#define AFX_FORMNAVTREE_H__4FC34AA4_1F12_4EE4_A61A_7F06D7FB089D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormNavTree.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormNavTree form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormNavTree : public CFormView
{
protected:
	CFormNavTree();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormNavTree)

// Form Data
public:
	//{{AFX_DATA(CFormNavTree)
	enum { IDD = IDD_FORM_TREE_NAV };
	CTreeCtrl	m_TC_index;
	//}}AFX_DATA

// Attributes
public:
  CReaderDoc  * m_pDoc;

// Operations
public:
  void  SetPtr(CReaderDoc* pDoc);
  void  Display();
  void  Expand(HTREEITEM hItem);
  void  ExpandExemplar0x10(_examplar *pEx, HTREEITEM hItem);
  void  ExpandLotInfo(_examplar *pEx, HTREEITEM hItem);
  void  ExpandParentCohort(_examplar *pEx, HTREEITEM hItem);
  //void  Expand3DM(_3dm *p3DM, HTREEITEM hItem);
  void  ExpandS3D(long iS3D, HTREEITEM hItem);
  void  ExpandExemplar(_examplar *pEx, HTREEITEM hItem);
  void  ExpandTKD(_tkd *pTrk, HTREEITEM hItem);  

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormNavTree)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormNavTree();

  int m_iCX;
	int m_iCY;  

	// Generated message map functions
	//{{AFX_MSG(CFormNavTree)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSelchangedindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnMenuSync();
	afx_msg void OnMenuRecord();
	afx_msg void OnMenuRecordGroup();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMNAVTREE_H__4FC34AA4_1F12_4EE4_A61A_7F06D7FB089D__INCLUDED_)
