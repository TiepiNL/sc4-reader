#if !defined(AFX_DLGINSERTBATCH_H__28F4C8D7_211F_4A8A_BF9D_09DBFF13D398__INCLUDED_)
#define AFX_DLGINSERTBATCH_H__28F4C8D7_211F_4A8A_BF9D_09DBFF13D398__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgInsertBatch.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgInsertBatch dialog

class CDlgInsertBatch : public CDialog
{
// Construction
public:
	CDlgInsertBatch(CSave	* pSave, POSITION pos,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgInsertBatch)
	enum { IDD = IDD_INSERT_BATCH };
	CEdit	m_ED_filename;
	CString	m_ED_exemple;
	//}}AFX_DATA

  BOOL m_bInsert;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgInsertBatch)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

  

// Implementation
protected:
  POSITION m_pos;
  CSave	  *m_pSave;

	// Generated message map functions
	//{{AFX_MSG(CDlgInsertBatch)
	virtual BOOL OnInitDialog();
	afx_msg void OnProcess();
	afx_msg void OnBrowse();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGINSERTBATCH_H__28F4C8D7_211F_4A8A_BF9D_09DBFF13D398__INCLUDED_)
