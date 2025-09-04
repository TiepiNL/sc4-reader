#if !defined(AFX_HEXEDIT_H__CAAF2545_57C6_4183_AF67_EBFE4FD38959__INCLUDED_)
#define AFX_HEXEDIT_H__CAAF2545_57C6_4183_AF67_EBFE4FD38959__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// HexEdit.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCustomEdit window

class CCustomEdit : public CEdit
{
// Construction
public:
	CCustomEdit();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCustomEdit)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CCustomEdit();

	BOOL	m_bHex, m_bLock;
	

	// Generated message map functions
protected:
	//{{AFX_MSG(CCustomEdit)
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HEXEDIT_H__CAAF2545_57C6_4183_AF67_EBFE4FD38959__INCLUDED_)
