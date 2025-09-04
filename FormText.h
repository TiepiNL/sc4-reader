#if !defined(AFX_FORMTEXT_H__CB314496_721F_4D6B_878B_8626E198548E__INCLUDED_)
#define AFX_FORMTEXT_H__CB314496_721F_4D6B_878B_8626E198548E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormText.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormText form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "HexEdit.h"


class CFormText : public CFormView
{
protected:
	CFormText();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormText)

// Form Data
public:
	//{{AFX_DATA(CFormText)
	enum { IDD = IDD_PREV_TXT };
	CButton	m_PB_edit;
	CButton	m_PB_apply;
	CButton	m_PB_raw;
	CButton	m_PB_decode;
	CCustomEdit	m_ED_decode;
	//}}AFX_DATA

// Attributes
public:
	_entry   *m_pEntry;
	int		 m_iCX,m_iCY;

// Operations
public:
	CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	void  SetData(_entry   *pEntry); 
	void  Display(char *pBuffer, int iSize);

protected:
	void SetModified(BOOL bModified);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormText)
	public:
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormText();

	// Generated message map functions
	//{{AFX_MSG(CFormText)
	afx_msg void OnRaw();
	afx_msg void OnDecode();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnApply();
	afx_msg void OnEdit();
	//}}AFX_MSG
  LRESULT OnAddProp(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMTEXT_H__CB314496_721F_4D6B_878B_8626E198548E__INCLUDED_)
