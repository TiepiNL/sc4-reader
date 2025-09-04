#if !defined(AFX_DLGCHANGETRIANGLE_H__0031F013_C598_4999_8B5B_DB3346701A61__INCLUDED_)
#define AFX_DLGCHANGETRIANGLE_H__0031F013_C598_4999_8B5B_DB3346701A61__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgChangeTriangle.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgChangeTriangle dialog

class CDlgChangeTriangle : public CDialog
{
// Construction
public:
	CDlgChangeTriangle(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgChangeTriangle)
	enum { IDD = IDD_CHANGETRIANGLE };
	DWORD	m_ED_t1;
	DWORD	m_ED_t2;
	DWORD	m_ED_t3;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgChangeTriangle)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgChangeTriangle)
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGCHANGETRIANGLE_H__0031F013_C598_4999_8B5B_DB3346701A61__INCLUDED_)
