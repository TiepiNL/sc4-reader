#if !defined(AFX_LISTBASE_H__54BDC64E_845B_4CA2_9046_644E4053B80A__INCLUDED_)
#define AFX_LISTBASE_H__54BDC64E_845B_4CA2_9046_644E4053B80A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ListBase.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CListBase window

class CListBase : public CListCtrl
{
// Construction
public:
	CListBase();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListBase)
	protected:
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CListBase();

	// Generated message map functions
protected:
	//{{AFX_MSG(CListBase)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LISTBASE_H__54BDC64E_845B_4CA2_9046_644E4053B80A__INCLUDED_)
