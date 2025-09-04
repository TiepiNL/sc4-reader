#if !defined(AFX_TABLOTLIST_H__C72DC7F3_0751_4BD0_B78C_54C44C4FB98C__INCLUDED_)
#define AFX_TABLOTLIST_H__C72DC7F3_0751_4BD0_B78C_54C44C4FB98C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TabLotList.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTabLotList dialog

#include "TabCtrlSSL.h"

class CTabLotList : public CTabPageSSL
{
// Construction
public:
	CTabLotList(int iForm,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTabLotList)
	enum { IDD = IDD_FORM_LOT_LIST };
	CListCtrl	m_LC_index;
	//}}AFX_DATA  

  _examplar      *m_pEx;
  int             m_iForm;

  void           Reset();
  void           Display();
  void           SetPtr(_examplar* pEx);  
  void           GetData(CDWordArray & aExcl);
  POSITION       GetSel();
  void           UpdateDisplay(POSITION pos);



// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTabLotList)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:


	// Generated message map functions
	//{{AFX_MSG(CTabLotList)
	afx_msg void OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TABLOTLIST_H__C72DC7F3_0751_4BD0_B78C_54C44C4FB98C__INCLUDED_)
