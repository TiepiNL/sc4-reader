#if !defined(AFX_TAB3DMPROP_H__DA57B6F2_06D2_4D28_9371_5AFE750D9AD7__INCLUDED_)
#define AFX_TAB3DMPROP_H__DA57B6F2_06D2_4D28_9371_5AFE750D9AD7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Tab3DMProp.h : header file
//

#include "TabPageSSL.h"

/////////////////////////////////////////////////////////////////////////////
// CTab3DMProp dialog

class CTab3DMProp : public CTabPageSSL
{
// Construction
public:
	CTab3DMProp(long *pData, CWnd* pParent,CReaderDoc*pDoc);   // standard constructor
  ~CTab3DMProp();

// Dialog Data
	//{{AFX_DATA(CTab3DMProp)
	enum { IDD = IDD_PREV_3DM_PROP };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA
  CGridCtrl m_Grid;

   virtual void OnActivatePage (int nIndex);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTab3DMProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  long      * m_pS3D;  
  CReaderDoc* m_pDoc; 
  CS3DProperties   m_aBlock;
          
          void Display(); 
          void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
         

	// Generated message map functions
	//{{AFX_MSG(CTab3DMProp)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);	
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TAB3DMPROP_H__DA57B6F2_06D2_4D28_9371_5AFE750D9AD7__INCLUDED_)
