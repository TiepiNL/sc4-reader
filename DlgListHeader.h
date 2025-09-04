#if !defined(AFX_DLGLISTHEADER_H__5CF8621B_41F5_4F16_9AFA_5DE99C16A8AA__INCLUDED_)
#define AFX_DLGLISTHEADER_H__5CF8621B_41F5_4F16_9AFA_5DE99C16A8AA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgListHeader.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgListHeader dialog

class CDlgListHeader : public CDialog
{
// Construction
public:
	CDlgListHeader(CReaderDoc *pDoc,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgListHeader)
	enum { IDD = IDD_LIST_HEADER };
	CButton	m_PB_up;
	CButton	m_PB_down;
	CListCtrl	m_LC_index;
	//}}AFX_DATA

  CReaderDoc        *m_pDoc;
  CColHeaderList     m_aColHeader;
  BOOL               m_bInit;



// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgListHeader)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  void SetLVCheck (WPARAM ItemIndex, BOOL bCheck);  
  void Display();

	// Generated message map functions
	//{{AFX_MSG(CDlgListHeader)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDown();
	afx_msg void OnUp();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGLISTHEADER_H__5CF8621B_41F5_4F16_9AFA_5DE99C16A8AA__INCLUDED_)
