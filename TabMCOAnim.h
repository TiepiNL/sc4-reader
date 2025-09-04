#if !defined(AFX_TABMCOANIM_H__04650BAF_839A_4FB8_BC59_2FC5AB3E0465__INCLUDED_)
#define AFX_TABMCOANIM_H__04650BAF_839A_4FB8_BC59_2FC5AB3E0465__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TabMCOAnim.h : header file
//

#include "TabPageSSL.h"

/////////////////////////////////////////////////////////////////////////////
// CTabMCOAnim dialog

class CTabMCOAnim : public CTabPageSSL
{
// Construction
public:
	CTabMCOAnim(DWORD dwType,DWORD dwGroup,DWORD dwInstance,CReaderDoc *pDoc,CWnd* pParent = NULL);   // standard constructor
  ~CTabMCOAnim();

// Dialog Data
	//{{AFX_DATA(CTabMCOAnim)
	enum { IDD = IDD_PREV_MCO_ANIM };
	CButton	m_BT_zoomout;
	CButton	m_BT_zoomin;
  CComboBox	m_CB_mode;
	CComboBox	m_CB_img;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTabMCOAnim)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
  
public:
  void  SetData();	

// Implementation
protected:
  _entry   *m_pEntry;
  float     m_fZoom;
  HCURSOR   m_hCursor;
  CListFsh  m_FshList;    
  int       m_iMode;  
  int       m_iTimer;  
  CAnimation *m_pAnim;
  DWORD     m_dwType;
  DWORD     m_dwGroup;
  DWORD     m_dwInstance;
  CReaderDoc *m_pDoc;


	// Generated message map functions
	//{{AFX_MSG(CTabMCOAnim)
	virtual BOOL OnInitDialog();
  afx_msg void OnSize(UINT nType, int cx, int cy);	
  afx_msg void OnSelchangeimg();	
	afx_msg void OnTimer(UINT nIDEvent);
  afx_msg void OnSelchangemode();
  afx_msg void OnZoomin();
	afx_msg void OnZoomout();
	afx_msg void OnGif();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TABMCOANIM_H__04650BAF_839A_4FB8_BC59_2FC5AB3E0465__INCLUDED_)
