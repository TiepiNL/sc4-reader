#if !defined(AFX_DLGPROPFIND_H__BCB1F226_90C9_4A9F_BEDF_8737DEFA103A__INCLUDED_)
#define AFX_DLGPROPFIND_H__BCB1F226_90C9_4A9F_BEDF_8737DEFA103A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgPropFind.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgPropFind dialog

class CDlgPropFind : public CModDialog
{
  DECLARE_DYNAMIC(CDlgPropFind);

// Construction
public:
	CDlgPropFind(CReaderDoc *pDoc,CWnd* pParent = NULL,int iTypeScreen = 0);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgPropFind)
	enum { IDD = IDD_EX_PROP_SEARCH };
	CButton	m_BT_help;
	CStatic	m_ST_found;
	CListCtrl	m_LC_value;
	CEdit	m_ED_name_value;
	CComboBox	m_CB_name;
	//}}AFX_DATA

  int           m_iSortAsc;
	int           m_iSortCol;	
  DWORD         m_dwValue;
  int           m_iTypeScreen;

  virtual void	  Show();	


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgPropFind)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL    

// Implementation
protected:
  CExamplarList * m_pExemplar;
  CSave         * m_pSave; 
  CReaderDoc    * m_pDoc;

  

	// Generated message map functions
	//{{AFX_MSG(CDlgPropFind)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnFind();
	afx_msg void OnSelchangename();
	afx_msg void OnRclickvalue(NMHDR* pNMHDR, LRESULT* pResult);
  afx_msg void OnMenuSync();
	afx_msg void OnColumnclickvalue(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnUpdateMenuSync(CCmdUI* pCmdUI);
	afx_msg void OnMenuEdit();
	afx_msg void OnDblclkvalue(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnMenuDelete();
	afx_msg void OnDel();
	afx_msg void OnEdit();
	afx_msg void OnSync();
	afx_msg void OnHelp();
	afx_msg void OnMenuRecord();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGPROPFIND_H__BCB1F226_90C9_4A9F_BEDF_8737DEFA103A__INCLUDED_)
