#if !defined(AFX_DLGCLONE_H__AF7E5050_F7E3_41E6_86FE_790901AC400F__INCLUDED_)
#define AFX_DLGCLONE_H__AF7E5050_F7E3_41E6_86FE_790901AC400F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgClone.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgClone dialog

class CDlgClone : public CDialog
{
// Construction
public:
	CDlgClone(CWnd* pParent = NULL);   // standard constructor

  UINT    m_iCopy;
  DWORD   m_iIncType;
  DWORD   m_iIncGroup;
  DWORD   m_iIncInstance;

// Dialog Data
	//{{AFX_DATA(CDlgClone)
	enum { IDD = IDD_CLONE };
	CEdit	m_ED_copy;
	CEdit	m_ED_type;
	CEdit	m_ED_instance;
	CEdit	m_ED_group;
	CButton	m_CB_type;
	CButton	m_CB_instance;
	CButton	m_CB_group;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgClone)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgClone)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGCLONE_H__AF7E5050_F7E3_41E6_86FE_790901AC400F__INCLUDED_)
