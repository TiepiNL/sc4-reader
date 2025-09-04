#if !defined(AFX_TAB3DMHEX_H__32E56D01_BEDE_4E99_9AEF_665E993251B2__INCLUDED_)
#define AFX_TAB3DMHEX_H__32E56D01_BEDE_4E99_9AEF_665E993251B2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Tab3DMHex.h : header file
//
#include "TabPageSSL.h"


/////////////////////////////////////////////////////////////////////////////
// CTab3DMHex dialog


class CTab3DMHex : public CTabPageSSL
{
  DECLARE_DYNAMIC(CTab3DMHex)
// Construction
public:
	CTab3DMHex(long *pData,long iScreen, CWnd* pParent, int iDD = IDD_PREV_3DM_HEX);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTab3DMHex)
	enum { IDD = IDD_PREV_3DM_HEX };
	CHexEdit	m_ED_hex;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTab3DMHex)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	long * m_pData;
  long   m_iScreen;

  void  Display();

	// Generated message map functions
	//{{AFX_MSG(CTab3DMHex)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TAB3DMHEX_H__32E56D01_BEDE_4E99_9AEF_665E993251B2__INCLUDED_)
