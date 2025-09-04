#if !defined(AFX_FORMUIPREV_H__550E3A64_ED11_42DC_A2C7_906435F7AC90__INCLUDED_)
#define AFX_FORMUIPREV_H__550E3A64_ED11_42DC_A2C7_906435F7AC90__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormUIPrev.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormUIPrev form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif


class CFormUIPrev : public CFormView
{
protected:
	CFormUIPrev();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormUIPrev)

// Form Data
public:
	//{{AFX_DATA(CFormUIPrev)
	enum { IDD = IDD_PREV_UI_PREVIEW };
	CStatic	m_ST_frame;
	CScrollBar	m_HScroll;
	CScrollBar	m_VScroll;
	//}}AFX_DATA

// Attributes
public:
  int             m_iSrcX, m_iSrcY;
  int             m_iCX, m_iCY;
  CPreviewUIList *m_pPreview;
  CReaderDoc     *m_pDoc;

// Operations
public:
 	void  SetData(CReaderDoc *pDoc,CPreviewUIList *pPreview);
  void  Preview(CDC* pDC);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormUIPrev)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnDraw(CDC* pDC);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormUIPrev();

	// Generated message map functions
	//{{AFX_MSG(CFormUIPrev)
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMUIPREV_H__550E3A64_ED11_42DC_A2C7_906435F7AC90__INCLUDED_)
