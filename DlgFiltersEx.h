#if !defined(AFX_DLGFILTERSEX_H__E468D9D4_3E9D_48A3_AD24_504A693AD2A3__INCLUDED_)
#define AFX_DLGFILTERSEX_H__E468D9D4_3E9D_48A3_AD24_504A693AD2A3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgFiltersEx.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgFiltersEx dialog

class CDlgFiltersEx : public CModDialog
{
  DECLARE_DYNAMIC(CDlgFiltersEx);

// Construction
public:
	CDlgFiltersEx(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgFiltersEx)
	enum { IDD = IDD_FILTERS_EX };
	CButton	m_CB_2a;
	CButton	m_CB_0B;
	CButton	m_PB_uncheck2;
	CButton	m_CB_2b;
	CButton	m_CB_28;
	CButton	m_CB_27;
	CButton	m_CB_25;
	CButton	m_CB_24;
	CButton	m_CB_23;
	CButton	m_CB_22;
	CButton	m_CB_21;
	CButton	m_CB_20;
	CButton	m_CB_1F;
	CButton	m_CB_1E;
	CButton	m_CB_18;
	CButton	m_CB_17;
	CButton	m_CB_16;
	CButton	m_CB_15;
	CButton	m_CB_13;
	CButton	m_CB_11;
	CButton	m_CB_10;
	CButton	m_CB_0F;
	CButton	m_CB_0E;
	CButton	m_CB_0D;
	CButton	m_CB_0C;
	CButton	m_CB_0A;
	CButton	m_CB_08;
	CButton	m_CB_07;
	CButton	m_CB_06;
	CButton	m_CB_05;
	CButton	m_CB_04;
	CButton	m_CB_03;
	CButton	m_CB_02;
	CButton	m_CB_01;
	CButton	m_CB_00;
	CButton	m_CB_udriveit;
	CButton	m_CB_ui;
	CButton	m_CB_simulator;
	CButton	m_CB_object;
	CButton	m_CB_crime;
	CButton	m_CB_general;
	CButton	m_CB_terraform;
	CButton	m_CB_disasters;
	CButton	m_CB_civic;
	CButton	m_CB_flora;
	CButton	m_CB_effect;
	CButton	m_CB_datav;
	CButton	m_CB_other;
	CButton	m_CB_veh;
	CButton	m_CB_street;
	CButton	m_CB_ord;
	CButton	m_CB_rw;
	CButton	m_CB_uw;
	CButton	m_CB_ut;
	CButton	m_CB_up;
	CButton	m_CB_pz;
	CButton	m_CB_lm;
	CButton	m_CB_cs;
	CButton	m_CB_ccs;
	CButton	m_CB_cccs;
	CButton	m_CB_all;
	CButton	m_PB_uncheck;
	CButton	m_CB_rrr;
	CButton	m_CB_rr;
	CButton	m_CB_r;
	CButton	m_CB_iii;
	CButton	m_CB_ii;
	CButton	m_CB_i;
	CButton	m_CB_ccc;
	CButton	m_CB_cc;
	CButton	m_CB_c;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgFiltersEx)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

public:
	_int64 GetFilter();
  BOOL   IsType(int iType);
	void OnFilter();

// Implementation
protected:
	_int64 m_lFilter;
  int    m_lType[255];
	BOOL m_bUncheck,m_bUncheck2;

	// Generated message map functions
	//{{AFX_MSG(CDlgFiltersEx)
	virtual BOOL OnInitDialog();
	afx_msg void OnUncheck();
	afx_msg void OnRefresh();
	afx_msg void OnUncheck2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGFILTERSEX_H__E468D9D4_3E9D_48A3_AD24_504A693AD2A3__INCLUDED_)
