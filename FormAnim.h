#if !defined(AFX_FORMANIM_H__E52DAEAB_8493_4341_8FD0_DE5A3CA9046B__INCLUDED_)
#define AFX_FORMANIM_H__E52DAEAB_8493_4341_8FD0_DE5A3CA9046B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormAnim.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormAnim form view
#include "common.h"


#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormAnim : public CFormView
{
protected:
	CFormAnim();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormAnim)

// Form Data
public:	
	//{{AFX_DATA(CFormAnim)
	enum { IDD = IDD_PREV_ANIM };	
  CButton	m_BT_zoomout;
	CButton	m_BT_zoomin;
  CComboBox	m_CB_mode;
	CComboBox	m_CB_img;
	//}}AFX_DATA

// Attributes
public:	
	_entry   *m_pEntry;
  float     m_fZoom;
  HCURSOR   m_hCursor;
  CListFsh  m_FshList;    
  int       m_iMode;  
  int       m_iTimer;  
  CAnimation *m_pAnim;
  
// Operations
public:
	CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	void  SetData(_entry   *pEntry);	
	

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormAnim)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnDraw(CDC* pDC);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormAnim();


	// Generated message map functions
	//{{AFX_MSG(CFormAnim)	
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSelchangeimg();	
	afx_msg void OnTimer(UINT nIDEvent);
  afx_msg void OnSelchangemode();
	afx_msg void OnImg();
  afx_msg void OnZoomin();
	afx_msg void OnZoomout();
	afx_msg void OnGif();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMANIM_H__E52DAEAB_8493_4341_8FD0_DE5A3CA9046B__INCLUDED_)
