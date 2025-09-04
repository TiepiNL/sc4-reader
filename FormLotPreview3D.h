#if !defined(AFX_FORMLOTPREVIEW3D_H__A13C3A10_95EC_4489_90FC_7961C646022E__INCLUDED_)
#define AFX_FORMLOTPREVIEW3D_H__A13C3A10_95EC_4489_90FC_7961C646022E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormLotPreview3D.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormLotPreview3D form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "ximage.h"
#include "GlView.h"
#include "lotdoc.h"




class CFormLotPreview3D : public CFormView
{
protected:
	CFormLotPreview3D();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormLotPreview3D)

// Form Data
public:
	//{{AFX_DATA(CFormLotPreview3D)
	enum { IDD = IDD_FORM_LOT_PREVIEW_3D };
	//}}AFX_DATA

// Attributes
public:
  _examplar      *m_pEx,m_Ex;
  CReaderDoc     *m_pDoc;
  CLotDoc        *m_pLotDoc;    
  int             m_iCX,m_iCY;  
  float           m_ry,m_rx,m_rz;  
  float           m_gen_zoom;
  float           m_posx,m_posy;
  DWORD           m_dwSelected;    
  CLotDoc         m_LotDoc;
  
  CGlView *m_pclGlView;      
  

// Operations
public:
    void           SetPtr(CReaderDoc* pDoc,_examplar* pEx);      
    void           SetData(CReaderDoc* pDoc,_entry *pEntry);    
    void           CheckDisplayed(CDWordArray *pExcl);
    
    int            DrawGLScene(GLvoid);    
    void           DrawGround();
    void           DrawBuilding(CLot3DList *pLot);    


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormLotPreview3D)
	public:
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
  virtual void OnDraw(CDC* pDC);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormLotPreview3D();

	// Generated message map functions
	//{{AFX_MSG(CFormLotPreview3D)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);	
	//}}AFX_MSG
  LRESULT OnLotExcl(WPARAM wParam, LPARAM lParam);
  LRESULT OnGetInfo(WPARAM wParam, LPARAM lParam);
  LRESULT OnDisplaySel(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMLOTPREVIEW3D_H__A13C3A10_95EC_4489_90FC_7961C646022E__INCLUDED_)
