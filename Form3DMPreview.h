#if !defined(AFX_FORM3DMPREVIEW_H__2BD50D12_112A_4406_A9B2_927787F43F04__INCLUDED_)
#define AFX_FORM3DMPREVIEW_H__2BD50D12_112A_4406_A9B2_927787F43F04__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Form3DMPreview.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CForm3DMPreview form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "BtnST.h"
#include "GlViewS3D.h"
#include "s3d_ext.h"


class CForm3DMPreview : public CFormView
{
protected:
	CForm3DMPreview();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CForm3DMPreview)

// Form Data
public:
	//{{AFX_DATA(CForm3DMPreview)
	enum { IDD = IDD_PREV_3DM_PREVIEW1 };
	CButtonST	m_BT_stop;
	CButtonST	m_BT_play;
	CButtonST	m_BT_pause;
	CButtonST	m_BT_night;
	CButtonST	m_BT_showfaces;
	CButtonST	m_BT_rotate;
	CButtonST	m_BT_def_pos;
	CListCtrl	m_LC_group;
	CButtonST	m_BT_zoomp;
	CButtonST	m_BT_zoomm;	
  CButtonST	m_BT_grid;	
	CButton	m_RB_wireframe;
  CButton	m_RB_textured;
  CButton m_RB_both;
	CStatic	m_ST_frame;
	//}}AFX_DATA

// Attributes
public:

// Operations
public:
  void SetData(long* pData,CReaderDoc*pDoc,BOOL bOnlyWire);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CForm3DMPreview)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);	
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnDraw(CDC* pDC);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CForm3DMPreview();

  BOOL    m_bTextured,m_bWire,m_Both;
  long   *m_pData;  
  CReaderDoc* m_pDoc;  
  int    m_iSelected;
  BOOL   m_bRotate;
  float  m_rInitY,m_rInitX;
  CPoint m_ptInitPos;  

  CGlViewS3D *m_pclGlView;
  

  void   OnMenuSide(int iSide);
  void   InitTexture();


	// Generated message map functions
	//{{AFX_MSG(CForm3DMPreview)	
	afx_msg void OnSize(UINT nType, int cx, int cy);	
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMenuZoomM();
	afx_msg void OnMenuZoomP();
	afx_msg void OnMenuWireframe();
	afx_msg void OnMenuSmooth();
	afx_msg void OnMenuFlat();
	afx_msg void OnMenuTextured();
	afx_msg void OnMenuColor();	
	afx_msg void OnWireframe();
	afx_msg void OnTextured();
	afx_msg void OnZoomMinus();
	afx_msg void OnZoomPlus();
	afx_msg void OnDestroy();	
	afx_msg void OnBoth();
	afx_msg void OnDefPos();
	afx_msg void OnRotate();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnItemchangedgroup(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnGrid();
	afx_msg void OnShowFaces();
	afx_msg void OnNight();
	afx_msg void OnStop();
	afx_msg void OnPlay();
	afx_msg void OnPause();
	afx_msg void OnTimer(UINT nIDEvent);
	//}}AFX_MSG
  LRESULT OnClicTextured(WPARAM wParam, LPARAM lParam);
  LRESULT On3DMPaint(WPARAM,LPARAM);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORM3DMPREVIEW_H__2BD50D12_112A_4406_A9B2_927787F43F04__INCLUDED_)
