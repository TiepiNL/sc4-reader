#if !defined(AFX_FORMIMG_H__0F2995A0_7470_46EA_9DF5_CAD87A842D46__INCLUDED_)
#define AFX_FORMIMG_H__0F2995A0_7470_46EA_9DF5_CAD87A842D46__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormImg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormImg form view
#include "common.h"


#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormImg : public CFormView
{
protected:
	CFormImg();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormImg)

// Form Data
public:	
	//{{AFX_DATA(CFormImg)
	enum { IDD = IDD_PREV_IMG };
	CScrollBar	m_VScroll;
	CScrollBar	m_HScroll;
	CStatic	m_ST_frame;
	CButton	m_BT_zoomout;
	CButton	m_BT_zoomin;
	CComboBox	m_CB_mode;
	CComboBox	m_CB_img;
	//}}AFX_DATA

// Attributes
public:
	void		*m_pCxImage;	
  float     m_fZoom;
  HCURSOR   m_hCursor;
  CListFsh  m_FshList;
  int       m_iMode;
  _entry   *m_pEntry;

// Operations
public:
	CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }		
	void  SetData(_entry   *pEntry);	
	

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormImg)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnDraw(CDC* pDC);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormImg();


 
  SCROLLINFO  horz,vert;
  int         m_iSrcX, m_iSrcY;
  BOOL        m_bErase;
  int		      m_iCX,m_iCY;

	// Generated message map functions
	//{{AFX_MSG(CFormImg)	
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSelchangeimg();
	afx_msg void OnSelchangemode();
	afx_msg void OnAnim();
	afx_msg void OnZoomin();
	afx_msg void OnZoomout();
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
  afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMIMG_H__0F2995A0_7470_46EA_9DF5_CAD87A842D46__INCLUDED_)
