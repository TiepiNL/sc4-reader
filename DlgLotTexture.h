#if !defined(AFX_DLGLOTTEXTURE_H__8AD5B6B1_778E_4C2C_9F50_E83DB09D0C2B__INCLUDED_)
#define AFX_DLGLOTTEXTURE_H__8AD5B6B1_778E_4C2C_9F50_E83DB09D0C2B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgLotTexture.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgLotTexture dialog
#include "ximage.h"

class CDlgLotTexture : public CModDialog
{
   DECLARE_DYNAMIC(CDlgLotTexture);

// Construction
public:
	CDlgLotTexture(CReaderDoc *pDoc,int iMode,CWnd *pParent);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgLotTexture)
	enum { IDD = IDD_LOT_TEXTURE };
	CEdit	m_ED_type;
	CEdit	m_ED_instance;
	CEdit	m_ED_group;
	CEdit	m_ED_file;
	CTreeCtrl	m_TC_index;
	CListCtrl	m_LC_list;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgLotTexture)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  CImageList	  m_ImageList;
  CReaderDoc    *m_pDoc;
  int           m_iMode,m_iZoom;
  CDWordArray   *m_pArray;

  void          DisplayList(int iZoom);
    
	// Generated message map functions
	//{{AFX_MSG(CDlgLotTexture)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangedindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclicklist(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnMenuSavetexture();
	afx_msg void OnMenuReplacetexture();
	afx_msg void OnMenuRefresh();
	afx_msg void OnItemchangedlist(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGLOTTEXTURE_H__8AD5B6B1_778E_4C2C_9F50_E83DB09D0C2B__INCLUDED_)
