#if !defined(AFX_TAB3DMREGP_H__1C9DF942_995B_40D1_947D_DA06D5D6E09B__INCLUDED_)
#define AFX_TAB3DMREGP_H__1C9DF942_995B_40D1_947D_DA06D5D6E09B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Tab3DMRegp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTab3DMRegp dialog

class CTab3DMRegp : public CDialog
{
// Construction
public:
	CTab3DMRegp(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTab3DMRegp)
	enum { IDD = IDD_PREV_3DM_REGP };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTab3DMRegp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTab3DMRegp)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TAB3DMREGP_H__1C9DF942_995B_40D1_947D_DA06D5D6E09B__INCLUDED_)
