#if !defined(AFX_FORMRICHEDIT_H__3BD5DC91_EFDC_4D06_9F0C_A845645E5507__INCLUDED_)
#define AFX_FORMRICHEDIT_H__3BD5DC91_EFDC_4D06_9F0C_A845645E5507__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormRichEdit.h : header file
//
#include "HtmlRichEditCtrlSSL.h"





#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormRichEdit : public CFormView
{
protected:
	CFormRichEdit();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormRichEdit)

// Form Data
public:
	//{{AFX_DATA(CFormRichEdit)
	enum { IDD = IDD_PREV_RICHEDIT };
	CHtmlRichEditCtrlSSL	m_RE_edit;    
	CButton	m_PB_raw;
	CButton	m_PB_edit;
	CButton	m_PB_decode;
	CButton	m_PB_apply;
	//}}AFX_DATA

// Attributes
public:
  _entry   *m_pEntry;
	int		   m_iCX,m_iCY;
  BOOL     m_bLock;


// Operations
public:
 	CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	void  SetData(_entry   *pEntry);
	void  Display(char *pBuffer, int iSize);


protected:
	void SetModified(BOOL bModified);




// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormRichEdit)
	public:
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormRichEdit();

	// Generated message map functions
	//{{AFX_MSG(CFormRichEdit)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnRaw();
	afx_msg void OnDecode();
	afx_msg void OnApply();
	afx_msg void OnEdit();
	afx_msg void OnEditCopy();
	afx_msg void OnEditCut();
	afx_msg void OnEditPaste();
	afx_msg void OnEditUndo();
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	//}}AFX_MSG
   LRESULT OnAddProp(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMRICHEDIT_H__3BD5DC91_EFDC_4D06_9F0C_A845645E5507__INCLUDED_)
