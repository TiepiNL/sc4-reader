#if !defined(AFX_TAB3DMINDX_H__A693219C_A17E_48C1_9E99_DB72F3078D93__INCLUDED_)
#define AFX_TAB3DMINDX_H__A693219C_A17E_48C1_9E99_DB72F3078D93__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Tab3DMIndx.h : header file
//

#include "TabPageSSL.h"


/////////////////////////////////////////////////////////////////////////////
// CTab3DMIndx dialog

class CTab3DMIndx : public CTabPageSSL
{
// Construction
public:
	CTab3DMIndx(long *pData, CWnd* pParent,CReaderDoc*pDoc);   // standard constructor
   ~CTab3DMIndx();

// Dialog Data
	//{{AFX_DATA(CTab3DMIndx)
	enum { IDD = IDD_PREV_3DM_INDX };
	CStatic	m_ST_frame;
	//}}AFX_DATA
   CGridCtrl m_Grid;

   virtual void OnActivatePage (int nIndex);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTab3DMIndx)	
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  long      * m_pS3D;  
  CReaderDoc* m_pDoc;  

  CTreeColumn m_TreeColumn;
  CS3DBlock   m_aBlock;

          
          void OnMenuAddTriangle();
          void OnMenuAddNTriangle();
          void OnMenuDelTriangle();
          void OnMenuAddGroup();
          void OnMenuDelGroup();
          void Display(); 
          void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
          void OnGridRClick(NMHDR *pNotifyStruct, LRESULT* pResult);
          void OnGridSelChanged(NMHDR *pNotifyStruct, LRESULT* pResult);


	// Generated message map functions
	//{{AFX_MSG(CTab3DMIndx)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);	
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TAB3DMINDX_H__A693219C_A17E_48C1_9E99_DB72F3078D93__INCLUDED_)
