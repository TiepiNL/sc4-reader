#if !defined(AFX_DLGGROUPPATCH_H__0D4802AA_8EBE_434C_A931_09A471ED03E7__INCLUDED_)
#define AFX_DLGGROUPPATCH_H__0D4802AA_8EBE_434C_A931_09A471ED03E7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgGroupPatch.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgGroupPatch dialog

class CDlgGroupPatch : public CDialog
{
// Construction
public:
	CDlgGroupPatch(CReaderDoc *pDoc, _entry *pEntry,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgGroupPatch)
	enum { IDD = IDD_GROUPPATCH };
	CTreeCtrl	m_TC_group;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgGroupPatch)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  CReaderDoc *m_pDoc;
  _entry     *m_pEntry;

  BOOL  AddGroupPatch(CSave *pSave, _entry* pEntry,HTREEITEM hParent);
  void  ParseTree(CSave	* pSave,HTREEITEM htiBranch);


	// Generated message map functions
	//{{AFX_MSG(CDlgGroupPatch)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnRemove();
	afx_msg void OnPreview();
	afx_msg void OnDblclkgroup(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnParent();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGGROUPPATCH_H__0D4802AA_8EBE_434C_A931_09A471ED03E7__INCLUDED_)
