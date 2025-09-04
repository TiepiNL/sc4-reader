#if !defined(AFX_DLGPROGRESS_H__FF461C02_FF97_41D1_BEEF_9D4F6D167B07__INCLUDED_)
#define AFX_DLGPROGRESS_H__FF461C02_FF97_41D1_BEEF_9D4F6D167B07__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgProgress.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgProgress dialog
#include "resource.h"

extern BOOL ProgressCallBack(long lpData, UINT iStep);

class CDlgProgress : public CDialog
{
// Construction
public:
	CDlgProgress(int iMaxStep, CWnd *pParent, LPCSTR szTitle=NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgProgress)
	enum { IDD = IDD_PROGRESS };
	CProgressCtrl	m_PG_progress;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgProgress)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

public:
	void OpenWindow();
	BOOL IsCancelled() { return m_bCancel; }
	void SetPos(int iStep);

	void OnCancel();


// Implementation
protected:
	int		m_iMaxStep;
	BOOL	m_bCancel;
  CString m_csTitle;

	// Generated message map functions
	//{{AFX_MSG(CDlgProgress)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGPROGRESS_H__FF461C02_FF97_41D1_BEEF_9D4F6D167B07__INCLUDED_)
