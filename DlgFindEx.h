#if !defined(AFX_DLGFINDEX_H__CC1086C6_E698_4090_883D_1E3ACE173825__INCLUDED_)
#define AFX_DLGFINDEX_H__CC1086C6_E698_4090_883D_1E3ACE173825__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgFindEx.h : header file
//
#include "hexedit.h"
#include "BtnST.h"

/////////////////////////////////////////////////////////////////////////////
// CDlgFindEx dialog

class CDlgFindEx : public CModDialog
{
  DECLARE_DYNAMIC(CDlgFindEx);

// Construction
public:
	CDlgFindEx(CReaderDoc	* pDoc,CWnd* pParent = NULL);   // standard constructor

  void Reset();

// Dialog Data
	//{{AFX_DATA(CDlgFindEx)
	enum { IDD = IDD_FIND_EX };
	CButton	m_CB_find_result;
	CButtonST	m_BT_preview;
	CButtonST	m_BT_sync;
	CListCtrl	m_LC_other;
	CStatic	m_ST_found;
	CButton	m_CB_match_case;
	CButton	m_RB_text;
  CButton	m_RB_hexa;
	CButton	m_BT_find;
	CListCtrl	m_LC_result;
	CListCtrl	m_LC_find;
	CEdit	m_ED_find_txt;
	CCustomEdit	m_ED_find_hex;	
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgFindEx)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  BOOL    m_bMod;  
  CReaderDoc	* m_pDoc;
  CList<_entry*,_entry*> m_aEntry;

	// Generated message map functions
	//{{AFX_MSG(CDlgFindEx)
	virtual BOOL OnInitDialog();
	afx_msg void OnFind();	
	afx_msg void OnChangefindhex();
	afx_msg void OnChangefindtxt();
	afx_msg void OnMode();
	afx_msg void OnDblclkresult(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRdblclkresult(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickresult(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnPreview();
	afx_msg void OnSync();
    virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGFINDEX_H__CC1086C6_E698_4090_883D_1E3ACE173825__INCLUDED_)
