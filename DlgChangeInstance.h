#if !defined(AFX_DLGCHANGEINSTANCE_H__61B6B316_08BA_4132_BA30_441EDED0997B__INCLUDED_)
#define AFX_DLGCHANGEINSTANCE_H__61B6B316_08BA_4132_BA30_441EDED0997B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgChangeInstance.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgChangeInstance dialog

class CDlgChangeInstance : public CDialog
{
// Construction
public:
	CDlgChangeInstance(DWORD dwInstance,CString csName,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgChangeInstance)
	enum { IDD = IDD_CHANGEINSTANCE };
	CEdit	m_ED_name;
	CEdit	m_ED_instance;
	//}}AFX_DATA

  DWORD     m_dwInstance;
  CString   m_csName;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgChangeInstance)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL  

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgChangeInstance)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGCHANGEINSTANCE_H__61B6B316_08BA_4132_BA30_441EDED0997B__INCLUDED_)
