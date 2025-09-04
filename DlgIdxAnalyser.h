#if !defined(AFX_DLGIDXANALYSER_H__43A1F99B_7254_4B50_9955_5B6283BCE06F__INCLUDED_)
#define AFX_DLGIDXANALYSER_H__43A1F99B_7254_4B50_9955_5B6283BCE06F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgIdxAnalyser.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgIdxAnalyser dialog
#include "HexEdit.h"

class CDlgIdxAnalyser : public CModDialog
{
  DECLARE_DYNAMIC(CDlgIdxAnalyser);

// Construction
public:
	CDlgIdxAnalyser(CReaderDoc* pDoc,CWnd* pParent,BOOL bDelete=0);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgIdxAnalyser)
	enum { IDD = IDD_IDX_ANALYSE };
	CEdit	m_ED_where_t_type;
	CEdit	m_ED_where_t_inst;
	CEdit	m_ED_where_t_group;
	CEdit	m_ED_where_f_type;
	CEdit	m_ED_where_f_inst;
	CEdit	m_ED_where_f_group;
	CButton	m_CB_ext_search_plugins;	
	CButton	m_RB_mem;
  CButton m_RB_disk;
	CButton	m_CB_ext_search;
	CButton	m_CB_type;
	CButton	m_CB_instance;
	CButton	m_CB_group;
	CListCtrl	m_LC_index;
	CListCtrl	m_LC_found;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgIdxAnalyser)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

public:
   int			m_iSortAsc;
   int			m_iSortCol;
   int			m_iSortAscIdx;
   int			m_iSortColIdx;
   

   void			Display();
   void			OnOK();
   void			Reset();
   void     SetTitle(LPCSTR szTitle);
   void     Search(DWORD dwInstance,DWORD dwMode);


   CPatternList	m_aPattern;

// Implementation
protected:		
    int             m_iLength;
    BOOL            m_bDelete;

	

	// Generated message map functions
	//{{AFX_MSG(CDlgIdxAnalyser)
	virtual BOOL OnInitDialog();
	afx_msg void OnSearch();
	afx_msg void OnColumnclickfound(NMHDR* pNMHDR, LRESULT* pResult);	
    afx_msg void OnColumnclickindex(NMHDR* pNMHDR, LRESULT* pResult);	
	afx_msg void OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickfound(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnMenuSync();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnChangeDisplay();
	afx_msg void OnDblclkfound(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDestroy();
  afx_msg void OnSysCommand( UINT nID, LPARAM lParam);
	afx_msg void OnGroup();
	afx_msg void OnInstance();
	afx_msg void OnType();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGIDXANALYSER_H__43A1F99B_7254_4B50_9955_5B6283BCE06F__INCLUDED_)
