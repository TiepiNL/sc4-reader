#if !defined(AFX_DLGCHOOSECOHORT_H__135FF7A5_AD31_4DF0_9600_FB9C8045D6DB__INCLUDED_)
#define AFX_DLGCHOOSECOHORT_H__135FF7A5_AD31_4DF0_9600_FB9C8045D6DB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgChooseCohort.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgChooseCohort dialog

class CDlgChooseCohort : public CDialog
{
// Construction
public:
	CDlgChooseCohort(_examplar *pEx);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgChooseCohort)
	enum { IDD = IDD_EX_PROP_COHORT };
	CEdit	m_ED_type;
	CEdit	m_ED_instance;
	CEdit	m_ED_group;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgChooseCohort)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

public:  

// Implementation
protected:  
  _examplar * m_pEx;

	// Generated message map functions
	//{{AFX_MSG(CDlgChooseCohort)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGCHOOSECOHORT_H__135FF7A5_AD31_4DF0_9600_FB9C8045D6DB__INCLUDED_)
