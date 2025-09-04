#if !defined(AFX_FORMEXEMPLAR_H__432A87F6_0159_42A3_B656_1B228D64FB8F__INCLUDED_)
#define AFX_FORMEXEMPLAR_H__432A87F6_0159_42A3_B656_1B228D64FB8F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormExemplar.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormExemplar form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormExemplar : public CFormList
{
protected:
	CFormExemplar();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormExemplar)

// Form Data
public:
	//{{AFX_DATA(CFormExemplar)	
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Operations
public:
  void           Reset();
  void           Analyse();
  void           Display();
  CExamplarList *GetExemplarList(CSave* pSave);
  int            GetFlag();  
  void           SetPtr(CReaderDoc* pDoc, int lMessageID,int iTypeScreen,CDlgFiltersEx* pFilter);  
  long           Find(LPCSTR szSearch,long iFind,BOOL bExtend,BOOL bText,BOOL bHex,BOOL bAddress);
  void           SyncFile(DWORD dwType,DWORD dwGroup,DWORD dwInstance);  
  _examplar*     GetSelected();

// Attributes
public:
  HACCEL        m_hAccel;
  CReaderDoc	  * m_pDoc;  
  CDlgFiltersEx * m_pFilter;
  int           m_iSortAsc;
	int           m_iSortCol;	
  int           m_lMessageID;  
  int           m_iTypeScreen; // 0 : exemplar ; 1 : cohort

  CString       m_csFind;
	int	  	      m_iFind;
  BOOL          m_bExtendFind;
  BOOL          m_bText,m_bHex,m_bAddress;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormExemplar)
	public:
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormExemplar();

	// Generated message map functions
	//{{AFX_MSG(CFormExemplar)
  afx_msg void OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult);	
	afx_msg void OnColumnclickindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickindex(NMHDR* pNMHDR, LRESULT* pResult);	
  afx_msg void OnMenuHexeditor();
	afx_msg void OnMenuSearch();
	afx_msg void OnMenuSearchNext();
	afx_msg void OnMenuParentcohort();
  afx_msg void OnMenuParentcohortSync();
	afx_msg void OnMenuClipboardAll();	
	afx_msg void OnMenuRecord();
	afx_msg void OnMenuSync();
	afx_msg void OnMenuLrkSync();
	afx_msg void OnMenuRecordGroup();
	//}}AFX_MSG
  LRESULT OnAnalyse(WPARAM,LPARAM);
  LRESULT OnReset(WPARAM,LPARAM);
  LRESULT OnDisplay(WPARAM,LPARAM);
  LRESULT OnSelEntry(WPARAM,LPARAM);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMEXEMPLAR_H__432A87F6_0159_42A3_B656_1B228D64FB8F__INCLUDED_)
