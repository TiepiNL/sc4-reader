#if !defined(AFX_TREEPROPERTIESVIEW_H__8CFCC7AD_AE8B_46DE_92CE_36B9F91CF05E__INCLUDED_)
#define AFX_TREEPROPERTIESVIEW_H__8CFCC7AD_AE8B_46DE_92CE_36B9F91CF05E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TreePropertiesView.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTreePropertiesView view
#include <afxcview.h>
#include "TreeListView.h"

class CTreePropertiesView : public CTreeListView
{
protected:
	CTreePropertiesView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CTreePropertiesView)

// Attributes
public:

// Operations
public:
  void  Select(DWORD dwID);
  DWORD OnSelectit();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTreePropertiesView)
	public:
	virtual void OnInitialUpdate();
	protected:
  virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	virtual void OnDraw(CDC* pDC);      // overridden to draw this view
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CTreePropertiesView();

  HTREEITEM GetPrevItem(CTreeCtrl& ctrl, HTREEITEM hItem);
  HTREEITEM GetNextItem(CTreeCtrl& ctrl, HTREEITEM hItem);
  HTREEITEM GetLastItem(CTreeCtrl& ctrl, HTREEITEM hItem);
  HTREEITEM FindItem(DWORD dwID, BOOL bDownDir /*= TRUE*/, HTREEITEM hItem /*= NULL*/);

	// Generated message map functions
protected:
	//{{AFX_MSG(CTreePropertiesView)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TREEPROPERTIESVIEW_H__8CFCC7AD_AE8B_46DE_92CE_36B9F91CF05E__INCLUDED_)
