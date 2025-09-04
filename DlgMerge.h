#if !defined(AFX_DLGMERGE_H__CA2ECCEE_DABF_40AE_A277_1C171A58DA38__INCLUDED_)
#define AFX_DLGMERGE_H__CA2ECCEE_DABF_40AE_A277_1C171A58DA38__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgMerge.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgMerge dialog

class CDlgMerge : public CDialog
{
// Construction
public:
	CDlgMerge(int iMode = 0, CReaderDoc *pDoc = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgMerge)
	enum { IDD = IDD_MERGE };
	CListBox	m_LB_list;
	CEdit	m_ED_output;
	//}}AFX_DATA

  int         m_iMode;
  CReaderDoc *m_pDoc;
  BOOL        m_bModif;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgMerge)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgMerge)
	virtual BOOL OnInitDialog();
	afx_msg void OnMerge();
	afx_msg void OnFile1();
	afx_msg void OnOutput();
	afx_msg void OnRemove();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGMERGE_H__CA2ECCEE_DABF_40AE_A277_1C171A58DA38__INCLUDED_)
