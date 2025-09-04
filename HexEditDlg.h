#if !defined(AFX_HEXEDITDLG_H__64FADACE_597C_4D23_A3A4_8BB9540CD136__INCLUDED_)
#define AFX_HEXEDITDLG_H__64FADACE_597C_4D23_A3A4_8BB9540CD136__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// HexEditDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CHexEditDlg dialog

class CHexEditDlg : public CDialog
{
// Construction
public:
	CHexEditDlg(unsigned char* pData, UINT iSize, CWnd * pParent);   // standard constructor
	~CHexEditDlg();

// Dialog Data
	//{{AFX_DATA(CHexEditDlg)
	enum { IDD = IDD_HEXEDIT_DIALOG };
	CButton	m_PB_ok;
	CButton	m_PB_cancel;
	CButton	m_FC_48;
	CButton	m_FC_ascii;
	CButton	m_FC_hex;
	CButton	m_FC_address;
	CSliderCtrl	m_slider;
	CHexEdit	m_Edit;
	BOOL	m_address;
	BOOL	m_hex;
	BOOL	m_ascii;
	BOOL	m_48;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHexEditDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

public:
	unsigned char* m_pData;
	UINT   m_iSize;

// Implementation
protected:
	CRect m_rRefEdit;
	

	// Generated message map functions
	//{{AFX_MSG(CHexEditDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnCheck1();
	afx_msg void OnCheck2();
	afx_msg void OnCheck3();
	afx_msg void OnCheck4();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual void OnOK();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HEXEDITDLG_H__64FADACE_597C_4D23_A3A4_8BB9540CD136__INCLUDED_)
