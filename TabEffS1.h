#if !defined(AFX_TABEFFS1_H__46F569DD_9343_401C_82D3_10F991055BF4__INCLUDED_)
#define AFX_TABEFFS1_H__46F569DD_9343_401C_82D3_10F991055BF4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TabEffS1.h : header file
//

#include "TabPageSSL.h"

/////////////////////////////////////////////////////////////////////////////
// CTabEffS1 dialog

class CTabEffS1 : public CTabPageSSL
{
// Construction
public:
	CTabEffS1(CReaderDoc *pDoc,_effdir_s1 *pData,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTabEffS1)
	enum { IDD = IDD_PREV_EFF_S1 };
	CListBox	m_LB_resource;
	CListBox	m_LB_x_axis;
	CListBox	m_LB_spin;
	CListBox	m_LB_size;
	CListBox	m_LB_color;
	CListBox	m_LB_brightness;
	CEdit	m_ED_resource_key;
	//}}AFX_DATA
   CGridCtrl m_Grid;



// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTabEffS1)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  _effdir_s1 *m_pData;
  CReaderDoc *m_pDoc;


	// Generated message map functions
	//{{AFX_MSG(CTabEffS1)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TABEFFS1_H__46F569DD_9343_401C_82D3_10F991055BF4__INCLUDED_)
