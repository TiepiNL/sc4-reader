#if !defined(AFX_FORMLOTELEM_H__3FF62555_EFBB_4809_983D_9364FEB30182__INCLUDED_)
#define AFX_FORMLOTELEM_H__3FF62555_EFBB_4809_983D_9364FEB30182__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormLotElem.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormLotElem form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "lotdoc.h"
#include "glviews3d.h"


class CFormLotElem : public CFormView
{
protected:
	CFormLotElem();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormLotElem)

// Form Data
public:
	//{{AFX_DATA(CFormLotElem)
	enum { IDD = IDD_FORM_LOT_ELEM };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Attributes
public:

// Operations
public:
  void SetPtr(CReaderDoc* pDoc,CLotDoc *pLotDoc, _examplar *pEx);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormLotElem)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormLotElem();

   CReaderDoc *m_pDoc;
   _examplar *m_pEx;
   CLotDoc   *m_pLotDoc;   
   _img_lot_3d *m_p3D;


   CGlViewS3D *m_pclGlView;

	// Generated message map functions
	//{{AFX_MSG(CFormLotElem)
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
  LRESULT OnDisplaySel(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMLOTELEM_H__3FF62555_EFBB_4809_983D_9364FEB30182__INCLUDED_)
