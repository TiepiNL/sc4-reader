#if !defined(AFX_TABEFFS2_H__A71CD3B5_DB13_4553_964B_C6C02E87EAC1__INCLUDED_)
#define AFX_TABEFFS2_H__A71CD3B5_DB13_4553_964B_C6C02E87EAC1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TabEffS2.h : header file
//

#include "TabPageSSL.h"

/////////////////////////////////////////////////////////////////////////////
// CTabEffS2 dialog

class CTabEffS2 : public CTabPageSSL
{
// Construction
public:
	CTabEffS2(CReaderDoc *pDoc,_effdir_s2 *pData,CWnd* pParent = NULL);   // standard constructor
  ~CTabEffS2();

// Dialog Data
	//{{AFX_DATA(CTabEffS2)
	enum { IDD = IDD_PREV_EFF_S2 };
	CStatic	m_ST_frame;
	CEdit	m_ED_resource_key;
	CListBox	m_LB_y_axis;
	CListBox	m_LB_size;
	CListBox	m_LB_rotation;
	CListBox	m_LB_color;
	CListBox	m_LB_alpha;
	float	m_ED_affect_speed;
	float	m_ED_intensity_var;
	UINT	m_ED_inverse_flag;
	UINT	m_ED_repeat_flag;
	float	m_ED_size_var;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTabEffS2)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  _effdir_s2 *m_pData;
  CReaderDoc *m_pDoc;
  void       *m_pCxImage;


	// Generated message map functions
	//{{AFX_MSG(CTabEffS2)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TABEFFS2_H__A71CD3B5_DB13_4553_964B_C6C02E87EAC1__INCLUDED_)
