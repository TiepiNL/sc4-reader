#if !defined(AFX_DLGCOHORT_H__B65856F6_4397_4D8E_B95E_EF964D9FE7A6__INCLUDED_)
#define AFX_DLGCOHORT_H__B65856F6_4397_4D8E_B95E_EF964D9FE7A6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgCohort.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgCohort dialog

class CDlgCohort : public CModDialog
{
   DECLARE_DYNAMIC(CDlgCohort);

// Construction
public:
	CDlgCohort(CReaderDoc	* pDoc,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgCohort)
	enum { IDD = IDD_COHORT };
	CListCtrl	m_LC_index;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgCohort)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

public:
	int   m_iSortAsc;
	int   m_iSortCol;	
	

// Implementation
protected:
	

	// Generated message map functions
	//{{AFX_MSG(CDlgCohort)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnColumnclickindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnMenuParentcohortSync();	
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGCOHORT_H__B65856F6_4397_4D8E_B95E_EF964D9FE7A6__INCLUDED_)
