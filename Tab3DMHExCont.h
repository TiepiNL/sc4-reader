#if !defined(AFX_TAB3DMHEXCONT_H__E8D5EA9C_09A9_4CDC_B869_B665D129BE3B__INCLUDED_)
#define AFX_TAB3DMHEXCONT_H__E8D5EA9C_09A9_4CDC_B869_B665D129BE3B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Tab3DMHExCont.h : header file
//

#include "TabPageSSL.h"
#include "TabCtrlSSL.h"

/////////////////////////////////////////////////////////////////////////////
// CTab3DMHExCont dialog

class CTab3DMHExCont : public CTabPageSSL
{
// Construction
public:
	CTab3DMHExCont(long *pS3D, CWnd* pParent,CReaderDoc*pDoc,_entry * pEntry);   // standard constructor
  ~CTab3DMHExCont();

// Dialog Data
	//{{AFX_DATA(CTab3DMHExCont)
	enum { IDD = IDD_PREV_3DM2 };
	CTabCtrlSSL	m_TC_tab;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTab3DMHExCont)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  CReaderDoc* m_pDoc;
  long      * m_pS3D;
  _entry    * m_pEntry; 
  
  CList<CTabPageSSL*,CTabPageSSL*> m_aTab3DM;    


  void Display();

	// Generated message map functions
	//{{AFX_MSG(CTab3DMHExCont)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnInitDialog();			
  afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);	
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TAB3DMHEXCONT_H__E8D5EA9C_09A9_4CDC_B869_B665D129BE3B__INCLUDED_)
