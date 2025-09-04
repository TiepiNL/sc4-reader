#if !defined(AFX_DLGPATCHINFO_H__ED8AE7F7_AC96_47B3_9916_A163010F5DC8__INCLUDED_)
#define AFX_DLGPATCHINFO_H__ED8AE7F7_AC96_47B3_9916_A163010F5DC8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgPatchInfo.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgPatchInfo dialog

class CDlgPatchInfo : public CDialog
{
// Construction
public:
	CDlgPatchInfo(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgPatchInfo)
	enum { IDD = IDD_RPATCH };
	CString	m_ED_info;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgPatchInfo)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgPatchInfo)
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGPATCHINFO_H__ED8AE7F7_AC96_47B3_9916_A163010F5DC8__INCLUDED_)
