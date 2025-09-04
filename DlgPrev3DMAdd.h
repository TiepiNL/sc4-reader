#if !defined(AFX_DLGPREV3DMADD_H__96719337_641A_427B_9C0E_06BA5D63A29D__INCLUDED_)
#define AFX_DLGPREV3DMADD_H__96719337_641A_427B_9C0E_06BA5D63A29D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgPrev3DMAdd.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgPrev3DMAdd dialog

class CDlgPrev3DMAdd : public CDialog
{
// Construction
public:
	CDlgPrev3DMAdd(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgPrev3DMAdd)
	enum { IDD = IDD_PREV_3DM_ADD };
	UINT	m_ED_number;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgPrev3DMAdd)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgPrev3DMAdd)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGPREV3DMADD_H__96719337_641A_427B_9C0E_06BA5D63A29D__INCLUDED_)
