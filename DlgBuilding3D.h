#if !defined(AFX_DLGBUILDING3D_H__4BBE9BC3_D702_4005_8B1F_14962C022CDB__INCLUDED_)
#define AFX_DLGBUILDING3D_H__4BBE9BC3_D702_4005_8B1F_14962C022CDB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgBuilding3D.h : header file
//

#include "ximage.h"
#include "GlViewS3D.h"


/////////////////////////////////////////////////////////////////////////////
// CDlgBuilding3D window

class CDlgBuilding3D : public CWnd
{
// Construction
public:
	CDlgBuilding3D();

// Attributes
public:
  long   m_iData;  
  CReaderDoc* m_pDoc;  

  CGlViewS3D *m_pclGlView;


// Operations
public:
    void           SetPtr(CReaderDoc* pDoc,_entry *pEntry);             


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgBuilding3D)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CDlgBuilding3D();

	// Generated message map functions
protected:
	//{{AFX_MSG(CDlgBuilding3D)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGBUILDING3D_H__4BBE9BC3_D702_4005_8B1F_14962C022CDB__INCLUDED_)
