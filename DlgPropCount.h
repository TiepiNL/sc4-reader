#if !defined(AFX_DLGPROPCOUNT_H__D3C03A7F_075A_44DF_B5C2_5DA15962A155__INCLUDED_)
#define AFX_DLGPROPCOUNT_H__D3C03A7F_075A_44DF_B5C2_5DA15962A155__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgPropCount.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgPropCount dialog

class CDlgPropCount : public CDialog
{
// Construction
public:
	CDlgPropCount(CSave *pSave,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgPropCount)
	enum { IDD = IDD_PROP_SCAN };
	CEdit	m_ED_unknown;
	CListCtrl	m_LC_index;
	CEdit	m_ED_total;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgPropCount)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  CSave *m_pSave;

	// Generated message map functions
	//{{AFX_MSG(CDlgPropCount)
	afx_msg void OnGo();
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnDblclkindex(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGPROPCOUNT_H__D3C03A7F_075A_44DF_B5C2_5DA15962A155__INCLUDED_)
