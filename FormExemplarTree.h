#if !defined(AFX_FORMEXEMPLARTREE_H__42390C59_9469_4A6E_AC80_47F290FECB57__INCLUDED_)
#define AFX_FORMEXEMPLARTREE_H__42390C59_9469_4A6E_AC80_47F290FECB57__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormExemplarTree.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormExemplarTree form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormExemplarTree : public CFormView
{
protected:
	CFormExemplarTree();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormExemplarTree)

// Form Data
public:
	//{{AFX_DATA(CFormExemplarTree)
	enum { IDD = IDD_FORM_TREE };
	CTreeCtrl	m_TC_index;
	//}}AFX_DATA

// Attributes
public:
  int			      m_iCX,m_iCY;

  HACCEL        m_hAccel;
  CReaderDoc	  * m_pDoc;  
  CDlgFiltersEx * m_pFilter;
  int           m_iSortAsc;
	int           m_iSortCol;	
  int           m_lMessageID;
  int           m_iTypeScreen; // 0 : exemplar ; 1 : cohort

  CString       m_csFind;
	HTREEITEM     m_hFind;  
  BOOL          m_bText,m_bHex;


// Operations
public:
  void           Reset();
  void           Analyse();
  void           Display();
  CExamplarList *GetExemplarList(CSave* pSave);
  int            GetFlag();  
  void           SetPtr(CReaderDoc* pDoc, int lMessageID,int iTypeScreen,CDlgFiltersEx* pFilter);  
  HTREEITEM      Find(LPCSTR szSearch,HTREEITEM iFind);
  void           SyncFile(DWORD dwType,DWORD dwGroup,DWORD dwInstance);  
  _examplar*     GetSelected();

  virtual HTREEITEM FindItem(CString &sSearch, 
				                      BOOL bCaseSensitive = FALSE, 
				                      BOOL bDownDir = TRUE, 
				                      BOOL bWholeWord = FALSE, 
				                      HTREEITEM hItem = NULL);
  virtual HTREEITEM FindItem(_examplar *pEx, 
				                     BOOL bDownDir =TRUE, 
				                     HTREEITEM hItem = NULL);

  virtual BOOL IsFindValid( HTREEITEM );
          HTREEITEM GetNextItem( HTREEITEM hItem );
          HTREEITEM GetPrevItem( HTREEITEM hItem );
          HTREEITEM GetLastItem( HTREEITEM hItem );

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormExemplarTree)
  public:
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);	
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormExemplarTree();


	// Generated message map functions
	//{{AFX_MSG(CFormExemplarTree)
	afx_msg void OnMenuHexeditor();
	afx_msg void OnMenuSearch();
	afx_msg void OnMenuSearchNext();
	afx_msg void OnMenuParentcohort();
  afx_msg void OnMenuParentcohortSync();
	afx_msg void OnMenuClipboardAll();	
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnRclickindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangedindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnMenuRecord();
	afx_msg void OnMenuSync();
	afx_msg void OnMenuLrkSync();
	afx_msg void OnMenuAssocChild();
	afx_msg void OnUpdateMenuAssocChild(CCmdUI* pCmdUI);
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

#endif // !defined(AFX_FORMEXEMPLARTREE_H__42390C59_9469_4A6E_AC80_47F290FECB57__INCLUDED_)
