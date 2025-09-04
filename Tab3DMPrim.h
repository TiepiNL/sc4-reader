#if !defined(AFX_TAB3DMPRIM_H__668B1EFD_EEBD_4CCF_BDE6_E4CA0DB81A98__INCLUDED_)
#define AFX_TAB3DMPRIM_H__668B1EFD_EEBD_4CCF_BDE6_E4CA0DB81A98__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Tab3DMPrim.h : header file
//
#include "TabPageSSL.h"


/////////////////////////////////////////////////////////////////////////////
// CTab3DMPrim dialog

class CTab3DMPrim : public CTabPageSSL
{
// Construction
public:
	CTab3DMPrim(long *pData, CWnd* pParent,CReaderDoc*pDoc);   // standard constructor
  ~CTab3DMPrim();

// Dialog Data
	//{{AFX_DATA(CTab3DMPrim)
	enum { IDD = IDD_PREV_3DM_PRIM };
	//}}AFX_DATA
   CGridCtrl m_Grid;


   virtual void OnActivatePage (int nIndex);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTab3DMPrim)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

   void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
   void OnGridRClick(NMHDR *pNotifyStruct, LRESULT* pResult);
   void OnMenuAddGroup();
   void OnMenuDelGroup();

// Implementation
protected:  
  long      * m_pS3D;
  CReaderDoc* m_pDoc;  
  CBtnDataBase m_BtnDataBase;
  CS3DBlock   m_aBlock;

  void Display(); 

	// Generated message map functions
	//{{AFX_MSG(CTab3DMPrim)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TAB3DMPRIM_H__668B1EFD_EEBD_4CCF_BDE6_E4CA0DB81A98__INCLUDED_)
