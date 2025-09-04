#if !defined(AFX_DLGFILTERS_H__126700B8_92E7_4481_9F71_702807121FD7__INCLUDED_)
#define AFX_DLGFILTERS_H__126700B8_92E7_4481_9F71_702807121FD7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgFilters.h : header file
//

#include "saveprofile.h"
/////////////////////////////////////////////////////////////////////////////
// CDlgFilters dialog

class CDlgFilters : public CModDialog
{
  DECLARE_DYNAMIC(CDlgFilters);

// Construction
public:
	CDlgFilters(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgFilters)
	enum { IDD = IDD_FILTERS };
	CButton	m_PB_uncheck;
	BOOL	m_CB_ltext;
	BOOL	m_CB_s1b;
	BOOL	m_CB_s1a;
	BOOL	m_CB_lua;
	BOOL	m_CB_dbpf;
	BOOL	m_CB_wad;
	BOOL	m_CB_ui;
	BOOL	m_CB_tdk;	
	BOOL	m_CB_rul;
	BOOL	m_CB_lev;
	BOOL	m_CB_f1b;
	BOOL	m_CB_mco;
	BOOL	m_CB_bmp;	
	BOOL	m_CB_hit;
	BOOL	m_CB_unknown;	
	BOOL	m_CB_na;
	BOOL	m_CB_xa;
	BOOL	m_CB_wav;
	BOOL	m_CB_fsh;
	BOOL	m_CB_png;
	BOOL	m_CB_path;
	BOOL	m_CB_jpg;
	BOOL	m_CB_eqzb;
	BOOL	m_CB_cqzb;
	BOOL	m_CB_3dm;
	BOOL	m_CB_deloc;
	BOOL	m_CB_effect;
	BOOL	m_CB_keycfg;
	BOOL	m_CB_save_adv;
	BOOL	m_CB_save_mysim;
	BOOL	m_CB_save_ord;
	BOOL	m_CB_save_png;
	BOOL	m_CB_save_req;
	BOOL	m_CB_save_taxes;
	BOOL	m_CB_save_wild;
	BOOL	m_CB_u1;
	BOOL	m_CB_u2;
	BOOL	m_CB_u3;
	BOOL	m_CB_dir;
	BOOL	m_CB_ini;
	BOOL	m_CB_ab;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgFilters)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

public:
	BOOL IsChecked(long lFlag);
  void GetFilter(_profile_info* pProfile);
  void SetFilter(_profile_info* pProfile);
	
// Implementation
protected:		
	BOOL  m_bUncheck;

	// Generated message map functions
	//{{AFX_MSG(CDlgFilters)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand( UINT nID, LPARAM lParam);
	afx_msg void OnRefreshEntries();	
	afx_msg void OnUncheck();
	afx_msg void OnCBClic();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGFILTERS_H__126700B8_92E7_4481_9F71_702807121FD7__INCLUDED_)
