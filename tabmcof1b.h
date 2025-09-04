#if !defined(AFX_TABMCOF1B_H__3D7C617D_2430_4A86_A652_4BF91CD20A00__INCLUDED_)
#define AFX_TABMCOF1B_H__3D7C617D_2430_4A86_A652_4BF91CD20A00__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// tabmcof1b.h : header file
//
 
#include "TabPageSSL.h"

/////////////////////////////////////////////////////////////////////////////
// CTabMCOF1b dialog

class CTabMCOF1b : public CTabPageSSL
{
// Construction
public:
	CTabMCOF1b(DWORD dwInstance,CReaderDoc *pDoc,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTabMCOF1b)
	enum { IDD = IDD_PREV_MCO_F1B };
	CEdit	m_ED_type;
	CEdit	m_ED_u3;
	CEdit	m_ED_u2;
	CEdit	m_ED_u1;
	CButton	m_BT_sync_f1b;
	//}}AFX_DATA
  CGridCtrl m_Grid;

  DWORD       m_dwInstance;
  CReaderDoc *m_pDoc;

  _entry   *m_pEntry;
	_f1b	 	 m_Data;	


  void  Display();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTabMCOF1b)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTabMCOF1b)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSyncF1B();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TABMCOF1B_H__3D7C617D_2430_4A86_A652_4BF91CD20A00__INCLUDED_)
