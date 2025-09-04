#if !defined(AFX_DLGPROPFINDVALUE_H__4D4D5E3C_5ABD_4B2A_87EB_C6FA7EFAAAB7__INCLUDED_)
#define AFX_DLGPROPFINDVALUE_H__4D4D5E3C_5ABD_4B2A_87EB_C6FA7EFAAAB7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgPropFindValue.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgPropFindValue dialog
struct _find_value
{
  _examplar      *pEx;
  _examplar_prop *pProp;
};

class CDlgPropFindValue : public CModDialog
{
   DECLARE_DYNAMIC(CDlgPropFindValue);
// Construction
public:
	CDlgPropFindValue(CReaderDoc *pDoc,CWnd* pParent = NULL,int iTypeScreen = 0);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgPropFindValue)
	enum { IDD = IDD_EX_PROP_SEARCH_VALUE };
	CStatic	m_ST_found;
	CListCtrl	m_LC_value;
	CEdit	m_ED_name_value;
	CButton	m_CB_uint8;
	CButton	m_CB_uint32;
	CButton	m_CB_str;
	CButton	m_CB_sint64;
	CButton	m_CB_float32;
	CButton	m_CB_sint32;
	CButton	m_CB_bool;
	//}}AFX_DATA

  int           m_iSortAsc;
	int           m_iSortCol;	
  int           m_iTypeScreen;
  CList<_find_value,_find_value&> m_aValue;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgPropFindValue)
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
	//{{AFX_MSG(CDlgPropFindValue)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnFind();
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
	afx_msg void OnMenuRecord();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGPROPFINDVALUE_H__4D4D5E3C_5ABD_4B2A_87EB_C6FA7EFAAAB7__INCLUDED_)
