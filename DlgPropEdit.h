#if !defined(AFX_DLGPROPEDIT_H__6E17A328_E9CA_4E0A_A6E4_88A4CE6DDE2E__INCLUDED_)
#define AFX_DLGPROPEDIT_H__6E17A328_E9CA_4E0A_A6E4_88A4CE6DDE2E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgPropEdit.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgPropEdit dialog

class CDlgPropEdit : public CDialog
{
// Construction
public:
	CDlgPropEdit(LPCSTR szExemplar,_examplar_prop *pProp, BOOL bAdd, CWnd* pParent = NULL,BOOL bLock=0);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgPropEdit)
	enum { IDD = IDD_EX_PROP_EDIT };
	CStatic	m_ST_default_rep;
	CButton	m_BT_help;
	CButton	m_PB_apply;
	CEdit	m_ED_values;
	CStatic	m_ST_default_type;
	CButton	m_PB_add;
	CButton	m_PB_del;
	CComboBox	m_CB_name;
	CComboBox	m_CB_type;
	CEdit	m_ED_rep;
	CEdit	m_ED_name_value;
	UINT	m_ED_rep_val;
	//}}AFX_DATA
  CGridCtrl m_Grid;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgPropEdit)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

protected:
	_examplar_prop  m_Prop;

// Implementation
protected:	
  _property_name *m_pPropSel;
	_examplar_prop *m_pProp;
	CString         m_csExemplar;
	BOOL		        m_bAdd;
  BOOL            m_bLock;

	void	DisplayRep();
  void  SetEditValues();
	void	SetRep();
  void  GridEndEdit(int iRow);

	// Generated message map functions
	//{{AFX_MSG(CDlgPropEdit)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnEndlabeleditvalue(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEditchangename();
	afx_msg void OnAdd();
	afx_msg void OnDel();
	afx_msg void OnSelchangetype();
	afx_msg void OnSelchangename();
	afx_msg void OnApply();
	afx_msg void OnHelp();
	//}}AFX_MSG
  afx_msg void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGPROPEDIT_H__6E17A328_E9CA_4E0A_A6E4_88A4CE6DDE2E__INCLUDED_)
