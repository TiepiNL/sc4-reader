#if !defined(AFX_TABEFFS5_H__90199181_5AB0_48A0_B230_672B42DBA1C1__INCLUDED_)
#define AFX_TABEFFS5_H__90199181_5AB0_48A0_B230_672B42DBA1C1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TabEffS5.h : header file
//

#include "TabPageSSL.h"
/////////////////////////////////////////////////////////////////////////////
// CTabEffS5 dialog

class CTabEffS5 : public CTabPageSSL
{
// Construction
public:
	CTabEffS5(CReaderDoc *pDoc,_effdir_s5 *pData,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTabEffS5)
	enum { IDD = IDD_PREV_EFF_S5 };
	CEdit	m_ED_resource_key;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTabEffS5)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  _effdir_s5 *m_pData;
  CReaderDoc *m_pDoc;


	// Generated message map functions
	//{{AFX_MSG(CTabEffS5)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TABEFFS5_H__90199181_5AB0_48A0_B230_672B42DBA1C1__INCLUDED_)
