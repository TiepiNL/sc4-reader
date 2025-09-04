#if !defined(AFX_TAB3DMUV_H__FA08E667_35D2_40D3_A808_71AA4F880780__INCLUDED_)
#define AFX_TAB3DMUV_H__FA08E667_35D2_40D3_A808_71AA4F880780__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Tab3DMUV.h : header file
//

#include "TabPageSSL.h"
#include "BtnST.h"

/////////////////////////////////////////////////////////////////////////////
// CTab3DMUV dialog

class CTab3DMUV : public CTabPageSSL
{
// Construction
public:
	CTab3DMUV(long *pData, CWnd* pParent,CReaderDoc*pDoc);   // standard constructor
  ~CTab3DMUV();

// Dialog Data
	//{{AFX_DATA(CTab3DMUV)
	enum { IDD = IDD_PREV_3DM_UVWRAPPER };
	CEdit	m_ED_v;
	CEdit	m_ED_u;
  CStatic	m_ST_frame;
	CButtonST	m_BT_zoomp;
	CButtonST	m_BT_zoomm;	
  CScrollBar	m_VScroll;
	CScrollBar	m_HScroll;
	//}}AFX_DATA
  CGridCtrl m_Grid;

  virtual void OnActivatePage (int nIndex);

// Overrides          
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTab3DMUV)
  public:
  virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  void	    * m_pCxImage;
  long      * m_pS3D;  
  CReaderDoc* m_pDoc;  
  CBrush      m_brushBlue;
  CPen        m_penBlue,m_penWhite,m_penGreen;    
  CDC         m_dcMem;
  HBITMAP     m_hBmp;
  int         m_iBlock;
  float       m_fZoom;
  int         m_iMoveVertex;
  


  CArray<int,int> m_aSelected;
  BOOL            m_bSelected;
  CPoint          m_ptA,m_ptB;
  int             m_iMovePt;
  int		          m_iCX,m_iCY;
  int             m_iSrcX, m_iSrcY;
  BOOL            m_bErase;
  SCROLLINFO      horz,vert;

  
  _s3d_animation_mesh_frame * m_pFrame;
  _s3d_block_ex   m_BlockEx;  

  void Display();
  void Paint(CDC *pDC);

  void OnGridSelChanged(NMHDR *pNotifyStruct, LRESULT* pResult);

	// Generated message map functions
	//{{AFX_MSG(CTab3DMUV)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();	
	afx_msg void OnMenuAddTexture();	
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
  afx_msg void OnZoomMinus();
  afx_msg void OnZoomPlus();
  afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
  afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TAB3DMUV_H__FA08E667_35D2_40D3_A808_71AA4F880780__INCLUDED_)
