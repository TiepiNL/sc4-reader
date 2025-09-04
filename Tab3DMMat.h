#if !defined(AFX_TAB3DMMAT_H__875FB20E_35C5_4338_A527_2DF146C8181B__INCLUDED_)
#define AFX_TAB3DMMAT_H__875FB20E_35C5_4338_A527_2DF146C8181B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Tab3DMMat.h : header file
//
#include "TabPageSSL.h"
#include "Dlg3DMMat.h"


/////////////////////////////////////////////////////////////////////////////
// CTab3DMMat dialog

class CTab3DMMat : public CTabPageSSL
{
// Construction
public:
	CTab3DMMat(long *pS3D, CWnd* pParent,CReaderDoc*pDoc,_entry * pEntry);   // standard constructor
	~CTab3DMMat();

// Dialog Data
	//{{AFX_DATA(CTab3DMMat)
	enum { IDD = IDD_PREV_3DM_MAT };
	CStatic	m_ST_placeholder;	
	CStatic	m_ST_frame;
	//}}AFX_DATA

  virtual void OnActivatePage (int nIndex);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTab3DMMat)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	void	  * m_pCxImage;
	CReaderDoc* m_pDoc;
  long      * m_pS3D;
  _entry    * m_pEntry;  
  CS3DBlock   m_aBlock;        
  CDC         m_dcMem;
  HBITMAP     m_hBmp;
  CDlg3DMMat  *m_pdlgScroll;

  
     
  void OnSelchangeFsh();  
  void Paint(CDC *pDC);

	// Generated message map functions
	//{{AFX_MSG(CTab3DMMat)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();	
	afx_msg void OnMenuAddTexture();	
	afx_msg LRESULT OnSelchangeFsh(WPARAM,LPARAM);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TAB3DMMAT_H__875FB20E_35C5_4338_A527_2DF146C8181B__INCLUDED_)
