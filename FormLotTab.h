#if !defined(AFX_FORMLOTTAB_H__29AFC1FD_AB5B_4EE1_8A8B_CE9668F9BA88__INCLUDED_)
#define AFX_FORMLOTTAB_H__29AFC1FD_AB5B_4EE1_8A8B_CE9668F9BA88__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormLotTab.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormLotTab form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif


#include "TabCtrlSSL.h"


class CFormLotTab : public CFormView
{
protected:
	CFormLotTab();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormLotTab)

// Form Data
public:
	//{{AFX_DATA(CFormLotTab)
	enum { IDD = IDD_FORM_LOT };
	CEdit	m_ED_u10;
	CEdit	m_ED_u11;
	CEdit	m_ED_ref16;
	CEdit	m_ED_ref15;
	CEdit	m_ED_ref14;
	CEdit	m_ED_ref13;
	CEdit	m_ED_ref12;
	CEdit	m_ED_size_y2;
	CEdit	m_ED_size_y1;
	CEdit	m_ED_size_x2;
	CEdit	m_ED_size_x1;
	CEdit	m_ED_location_z;
	CEdit	m_ED_location_y;
	CEdit	m_ED_location_x;
	CTabCtrlSSL	m_TC_tab;
	//}}AFX_DATA

// Attributes
public:
   _examplar      *m_pEx;
   POSITION        m_Pos;

// Operations
public:  
  void           Display();
  void           SetPtr(_examplar* pEx);    


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormLotTab)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormLotTab();

  LRESULT OnGetData(WPARAM,LPARAM);
  LRESULT OnDisplaySel(WPARAM,LPARAM);
  LRESULT OnActivatePage(WPARAM,LPARAM);

	// Generated message map functions
	//{{AFX_MSG(CFormLotTab)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDestroy();
	afx_msg void OnChangedData();
	afx_msg void OnApply();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMLOTTAB_H__29AFC1FD_AB5B_4EE1_8A8B_CE9668F9BA88__INCLUDED_)
