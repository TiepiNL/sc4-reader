#if !defined(AFX_DLGOPTION_H__B141798C_A69D_4F6B_A9EB_CF83380BE3DB__INCLUDED_)
#define AFX_DLGOPTION_H__B141798C_A69D_4F6B_A9EB_CF83380BE3DB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgOption.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgOption dialog

class CDlgOption : public CDialog
{
// Construction
public:
	CDlgOption(_option* pOption, CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgOption)
	enum { IDD = IDD_OPTION };
	CEdit	m_ED_hash;
	CListBox	m_LB_xml;
	CButton	m_CB_exit;
	CButton	m_CB_ui_preview;
	CEdit	m_ED_xml_blg;
	CSliderCtrl	m_SL_hex;
	CButton	m_CB_virtual_dat;
	CButton	m_CB_preload_plugins;
	CEdit	m_ED_def_folder;
	CEdit	m_ED_lot;
	CButton	m_CB_sidebar;
	CButton	m_CB_loading_mode;
	CEdit	m_ED_prop;
	CButton	m_CB_autofill;
	CButton	m_CB_save;
	CEdit	m_ED_sc4;
	CButton	m_CB_autoload;
	CButton	m_PB_browse;
	CEdit	m_ED_local;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgOption)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	_option	*m_pOption;

	// Generated message map functions
	//{{AFX_MSG(CDlgOption)
	virtual BOOL OnInitDialog();
	afx_msg void OnBrowse();
	virtual void OnOK();
	afx_msg void OnBrowseSc4();
	afx_msg void OnBrowseProp();
	afx_msg void OnBrowseLot();
	afx_msg void OnBrowseDefFolder();
	afx_msg void OnBrowseXmlBlg();
	afx_msg void OnXmlAdd();
	afx_msg void OnXmlRemove();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGOPTION_H__B141798C_A69D_4F6B_A9EB_CF83380BE3DB__INCLUDED_)
