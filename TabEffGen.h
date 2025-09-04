#if !defined(AFX_TABEFFGEN_H__10ED4E7A_4322_4115_AE72_5DA455CBEF47__INCLUDED_)
#define AFX_TABEFFGEN_H__10ED4E7A_4322_4115_AE72_5DA455CBEF47__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TabEffGen.h : header file
//

#include "TabPageSSL.h"
/////////////////////////////////////////////////////////////////////////////
// CTabEffGen dialog

class CTabEffGen : public CTabPageSSL
{
// Construction
public:
	CTabEffGen(_effdir *pData,int iSection,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTabEffGen)
	enum { IDD = IDD_PREV_EFF_GEN };
	CButton	m_CB_list;
	//}}AFX_DATA
  CGridCtrl m_Grid;

  virtual void OnActivatePage (int nIndex);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTabEffGen)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
   void Display();  
   void DisplaySection1();  
   void DisplaySection2();  
   void DisplaySection3();  
   void DisplaySection4();  
   void DisplaySection5();  
   void DisplaySection6();     
   void DisplaySection7();     
   void DisplaySection8();     
   void DisplaySection9();     
   void DisplaySection10();     
   void DisplaySection11();     
   void DisplaySection12();     
   void DisplaySection13();   
   void DisplaySection14();     
   void DisplaySection15();     


// Implementation
protected:
  _effdir *m_pData;
  int      m_iSection;
  BOOL     m_bShowList;

	// Generated message map functions
	//{{AFX_MSG(CTabEffGen)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnShowList();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TABEFFGEN_H__10ED4E7A_4322_4115_AE72_5DA455CBEF47__INCLUDED_)
