#if !defined(AFX_DLGTWEAKERSETUP_H__3E802279_81F8_4D17_9BDF_AE5CB4D04883__INCLUDED_)
#define AFX_DLGTWEAKERSETUP_H__3E802279_81F8_4D17_9BDF_AE5CB4D04883__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgTweakerSetup.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgTweakerSetup dialog

class CDlgTweakerSetup : public CDialog
{
// Construction
public:
	CDlgTweakerSetup(LPCSTR szSC4, LPCSTR szLocale, CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgTweakerSetup)
	enum { IDD = IDD_TWEAKER_SETUP };
	CEdit	m_ED_local;
	CEdit	m_ED_sc4;
	//}}AFX_DATA

  CString m_csSC4;
  CString m_csLocal;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgTweakerSetup)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgTweakerSetup)
	virtual BOOL OnInitDialog();
	afx_msg void OnBrowseSC4();
	virtual void OnOK();
	afx_msg void OnBrowse();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGTWEAKERSETUP_H__3E802279_81F8_4D17_9BDF_AE5CB4D04883__INCLUDED_)
