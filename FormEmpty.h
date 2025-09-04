#if !defined(AFX_FORMEMPTY_H__D80E8C8D_A2B1_4515_970C_A3A92AE50A66__INCLUDED_)
#define AFX_FORMEMPTY_H__D80E8C8D_A2B1_4515_970C_A3A92AE50A66__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormEmpty.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormEmpty form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormEmpty : public CFormView
{
protected:
	CFormEmpty();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormEmpty)

// Form Data
public:
	//{{AFX_DATA(CFormEmpty)
	enum { IDD = IDD_PREV_EMPTY };
	CStatic	m_ST_4;
	CStatic	m_ST_3;
	CStatic	m_ST_2;
	CStatic	m_ST_1;
	CButton	m_BT_fill;
	//}}AFX_DATA

// Attributes
public:

// Operations
public:
  void Empty()
  {
    m_BT_fill.ShowWindow(SW_HIDE);
    m_ST_1.ShowWindow(SW_HIDE);
    m_ST_2.ShowWindow(SW_HIDE);
    m_ST_3.ShowWindow(SW_HIDE);
    m_ST_4.ShowWindow(SW_HIDE);
  }

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormEmpty)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormEmpty();

	// Generated message map functions
	//{{AFX_MSG(CFormEmpty)
	afx_msg void OnFill();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMEMPTY_H__D80E8C8D_A2B1_4515_970C_A3A92AE50A66__INCLUDED_)
