#if !defined(AFX_TABEFFS12_H__E4B01EC6_2D6A_4C56_93BF_3FE1983C6337__INCLUDED_)
#define AFX_TABEFFS12_H__E4B01EC6_2D6A_4C56_93BF_3FE1983C6337__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TabEffS12.h : header file
//

#include "TabPageSSL.h"

/////////////////////////////////////////////////////////////////////////////
// CTabEffS12 dialog

class CTabEffS12 : public CTabPageSSL
{
// Construction
public:
	CTabEffS12(CReaderDoc *pDoc,_effdir_prim_indx *pData,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTabEffS12)
	enum { IDD = IDD_PREV_EFF_S12 };
	float	m_ED_x_shift;
	float	m_ED_y_shift;
	float	m_ED_z_shift;
	CString	m_ED_section;
	UINT	m_ED_random;
	UINT	m_ED_random_chance;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTabEffS12)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  CReaderDoc *m_pDoc;
  _effdir_prim_indx *m_pData;

	// Generated message map functions
	//{{AFX_MSG(CTabEffS12)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TABEFFS12_H__E4B01EC6_2D6A_4C56_93BF_3FE1983C6337__INCLUDED_)
