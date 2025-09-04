#if !defined(AFX_DLGRECORDER_H__3908DD55_628D_4B03_AA65_D74BFF15727C__INCLUDED_)
#define AFX_DLGRECORDER_H__3908DD55_628D_4B03_AA65_D74BFF15727C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgRecorder.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgRecorder dialog

class CDlgRecorder : public CDialog
{
// Construction
public:
	CDlgRecorder(CSave* pSave, CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgRecorder)
	enum { IDD = IDD_RECORDER };
	CButton	m_PB_create;
	CButton	m_PB_remove;
	CListCtrl	m_LC_list;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgRecorder)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  CSave *m_pSave;

  void Display();

	// Generated message map functions
	//{{AFX_MSG(CDlgRecorder)
	virtual BOOL OnInitDialog();
	afx_msg void OnRemove();
	afx_msg void OnCreate();
	afx_msg void OnConvert();
	afx_msg void OnMerge();
	afx_msg void OnCreateDat();
	afx_msg void OnConvertDat();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGRECORDER_H__3908DD55_628D_4B03_AA65_D74BFF15727C__INCLUDED_)
