#if !defined(AFX_TAB3DMVERT_H__C73F4132_2A69_4F70_B1C7_C0C373990F0A__INCLUDED_)
#define AFX_TAB3DMVERT_H__C73F4132_2A69_4F70_B1C7_C0C373990F0A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Tab3DMVert.h : header file
//
#include "TabPageSSL.h"
#include "s3d_ext.h"
/////////////////////////////////////////////////////////////////////////////
// CTab3DMVert dialog

class CTab3DMVert : public CTabPageSSL
{
// Construction
public:
	CTab3DMVert(long *pS3D, CWnd* pParent,CReaderDoc*pDoc,_entry * pEntry);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTab3DMVert)
	enum { IDD = IDD_PREV_3DM_VERT };		
	//}}AFX_DATA
 	CGridCtrl m_Grid;

  virtual void OnActivatePage (int nIndex);



// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTab3DMVert)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

  void Display();
  void Display(long lLine,_s3d_vertex *pVert,DWORD lFormat);  
  void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
  void OnGridRClick(NMHDR *pNotifyStruct, LRESULT* pResult);

// Implementation
protected:
	CReaderDoc* m_pDoc;
  long      * m_pS3D;
  _entry    * m_pEntry;  

   CTreeColumn m_TreeColumn;
   CS3DBlock   m_aBlock;


     void OnMenuAddPoint();
     void OnMenuAddNPoint();
     void OnMenuDelPoint();
     void OnMenuAddGroup();
     void OnMenuDelGroup();        

  

	// Generated message map functions
	//{{AFX_MSG(CTab3DMVert)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnInitDialog();			
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TAB3DMVERT_H__C73F4132_2A69_4F70_B1C7_C0C373990F0A__INCLUDED_)
