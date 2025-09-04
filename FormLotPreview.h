#if !defined(AFX_FORMLOTPREVIEW_H__350AD2C2_7878_4F30_81EE_07027A2BCE2D__INCLUDED_)
#define AFX_FORMLOTPREVIEW_H__350AD2C2_7878_4F30_81EE_07027A2BCE2D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormLotPreview.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormLotPreview form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "ximage.h"

struct _img_lot
{
  CxImage *m_pImg;  
  double   m_dPosX,m_dPosY,m_dPosZ;
  DWORD    m_dwDesc;
  BOOL     m_bShow;

  _img_lot()
  {
    m_pImg = NULL;
    m_dPosX = 0.;
    m_dPosY = 0.;
    m_dPosZ = 0.;
    m_dwDesc= 0;
    m_bShow = 1;    
  }  
};

class CFormLotPreview : public CFormView
{
protected:
	CFormLotPreview();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormLotPreview)

// Form Data
public:
	//{{AFX_DATA(CFormLotPreview)
	enum { IDD = IDD_FORM_LOT_PREVIEW };
	CButton	m_RB_zoom1;
  CButton	m_RB_zoom2;
  CButton	m_RB_zoom3;
  CButton	m_RB_zoom4;
  CButton	m_RB_zoom5;
	CStatic	m_ST_frame;
	//}}AFX_DATA

// Attributes
public:
  _examplar      *m_pEx;
  CReaderDoc     *m_pDoc;
  DWORD           m_dwSizeX,m_dwSizeY;
  DWORD           m_dwSize;
  int             m_iCX,m_iCY,m_iZoom;  
  CList<_img_lot,_img_lot&> m_aImgList;


// Operations
public:
    void           SetPtr(CReaderDoc* pDoc,_examplar* pEx);  
    void           Display();
    void           BuildStruct();    
    void           CheckDisplayed(CDWordArray *pExcl);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormLotPreview)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnDraw(CDC* pDC);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormLotPreview();

	// Generated message map functions
	//{{AFX_MSG(CFormLotPreview)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnZoom();
	//}}AFX_MSG
  LRESULT OnLotExcl(WPARAM wParam, LPARAM lParam);
  LRESULT OnDisplaySel(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMLOTPREVIEW_H__350AD2C2_7878_4F30_81EE_07027A2BCE2D__INCLUDED_)
