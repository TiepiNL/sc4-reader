#if !defined(AFX_DLGHEXCMP_H__A428D830_5DD3_42BB_81D9_F5990D850C01__INCLUDED_)
#define AFX_DLGHEXCMP_H__A428D830_5DD3_42BB_81D9_F5990D850C01__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgHexCmp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgHexCmp dialog
#include "HexEditCtrl2.h"

class CDlgHexCmp : public CDialog
{
// Construction
public:
	CDlgHexCmp(char* pData1, int iSize1, char *pData2, int iSize2,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgHexCmp)
	enum { IDD = IDD_HEX_CMP };
	CButton	m_CB_check4;
	CButton	m_CB_check3;
	CButton	m_CB_check2;
	CButton	m_CB_check1;
	CSliderCtrl	m_SL_slider;
	CHexEdit	m_ED_hex2;
	CHexEdit	m_ED_hex1;
  BOOL	m_address;
	BOOL	m_hex;
	BOOL	m_ascii;
	BOOL	m_48;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgHexCmp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  char*  m_pData1;
  int    m_iSize1;
  char*  m_pData2;
  int    m_iSize2;
  BOOL   m_bVScroll;
  POSITION m_posError;

	// Generated message map functions
	//{{AFX_MSG(CDlgHexCmp)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnCheck();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnNext();
	afx_msg void OnPrevious();
	//}}AFX_MSG
  LRESULT OnUserVScroll(WPARAM,LPARAM);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGHEXCMP_H__A428D830_5DD3_42BB_81D9_F5990D850C01__INCLUDED_)
