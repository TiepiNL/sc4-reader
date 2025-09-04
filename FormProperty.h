#if !defined(AFX_FORMPROPERTY_H__BFC50E94_B153_4F41_A6FB_EB58C099265E__INCLUDED_)
#define AFX_FORMPROPERTY_H__BFC50E94_B153_4F41_A6FB_EB58C099265E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormProperty.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormProperty form view


#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "AutoRichEditCtrl.h"

class CFormProperty : public CFormList
{
protected:
	CFormProperty();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormProperty)

// Form Data
public:
	//{{AFX_DATA(CFormProperty)	
	//CEdit	m_ED_desc;
	//}}AFX_DATA
  CAutoRichEditCtrl	m_ED_desc;

// Attributes
public:
  CReaderDoc	  * m_pDoc;  
  int           m_lMessageID;
  _examplar	    *m_pEx;
  BOOL          m_bRecord;
  CString       m_csRE;
  

// Operations
public:
  void      SetPtr(CReaderDoc* pDoc, int lMessageID);
  void      DisplayProperties(_examplar	*pEx);
  void      Reset();
  void      SyncFile(DWORD dwType,DWORD dwGroup,DWORD dwInstance);
  void      PropAdd(_examplar_prop* pProp);
  void      Copy();
  void      Paste();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormProperty)
	public:
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormProperty();


	// Generated message map functions
	//{{AFX_MSG(CFormProperty)
	afx_msg void OnDblclkfound(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickfound(NMHDR* pNMHDR, LRESULT* pResult);
  afx_msg void OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult);
  afx_msg void OnMenuEditor();
	afx_msg void OnMenuPropDel();
	afx_msg void OnMenuPropAdd();	
  afx_msg void OnMenuFileSync();
  afx_msg void OnMenuClipboard();
	afx_msg void OnMenuCopyFolder();
	afx_msg void OnMenuCohort();
	afx_msg void OnMenuReindexLot();
	afx_msg void OnEditPaste();
	afx_msg void OnMenuIdxAnalyse();  
	afx_msg void OnEditCopy();
	//}}AFX_MSG
  LRESULT OnShowProp(WPARAM wParam, LPARAM lParam);
  LRESULT OnAddProp(WPARAM wParam, LPARAM lParam);
  LRESULT OnSelectProp(WPARAM wParam, LPARAM lParam);
  virtual afx_msg void OnSize(UINT nType, int cx, int cy);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMPROPERTY_H__BFC50E94_B153_4F41_A6FB_EB58C099265E__INCLUDED_)
