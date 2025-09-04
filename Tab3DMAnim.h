#if !defined(AFX_TAB3DMANIM_H__BF3E2E0C_B517_48F6_8052_176CA4AC98C9__INCLUDED_)
#define AFX_TAB3DMANIM_H__BF3E2E0C_B517_48F6_8052_176CA4AC98C9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Tab3DMAnim.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTab3DMAnim dialog
#include "TabPageSSL.h"


class CTab3DMAnim : public CTabPageSSL
{
// Construction
public:
	CTab3DMAnim(long *pS3D, CWnd* pParent,CReaderDoc*pDoc,_entry * pEntry);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTab3DMAnim)
	enum { IDD = IDD_PREV_3DM_ANIM };
	CEdit	m_ED_rate;
	CEdit	m_ED_displacement;
	CComboBox	m_CB_mode;
	CEdit	m_ED_frame;	
	//}}AFX_DATA
  CGridCtrl m_Grid;

  virtual void OnActivatePage (int nIndex);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTab3DMAnim)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
  void Display();  
  void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
  void DeleteAnim();
  void AddAnim();
  void OnMenuAddGroup();
  void OnMenuDelGroup();

// Implementation
protected:
  CReaderDoc* m_pDoc;
  long      * m_pS3D;
  _entry    * m_pEntry;  
  _s3d_animation Info;  
  int         m_iCX,m_iCY;
  CTreeColumn m_TreeColumn;
  

	// Generated message map functions
	//{{AFX_MSG(CTab3DMAnim)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnInitDialog();			
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnChanged();
	afx_msg void OnKillfocusframe();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TAB3DMANIM_H__BF3E2E0C_B517_48F6_8052_176CA4AC98C9__INCLUDED_)
