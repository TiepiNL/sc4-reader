#if !defined(AFX_DLGTWEAKEROP_H__6CE88BCA_E112_4317_BB0E_D2EA4DA4622A__INCLUDED_)
#define AFX_DLGTWEAKEROP_H__6CE88BCA_E112_4317_BB0E_D2EA4DA4622A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgTweakerOp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgTweakerOp dialog

class CDlgTweakerOp : public CDialog
{
// Construction
public:
	CDlgTweakerOp(_bld_prop *pProp, CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgTweakerOp)
	enum { IDD = IDD_TWEAKER_OP };
	CEdit	m_ED_op_ctrl;
	CComboBox	m_CB_op;
	UINT	m_ED_field;
	UINT	m_ED_op;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgTweakerOp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  _bld_prop* m_pProp;

	// Generated message map functions
	//{{AFX_MSG(CDlgTweakerOp)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeop();
	afx_msg void OnKillfocusop();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGTWEAKEROP_H__6CE88BCA_E112_4317_BB0E_D2EA4DA4622A__INCLUDED_)
