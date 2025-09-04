#if !defined(AFX_DLGLOTTEXPREVIEW_H__47089DB5_0C7D_4F81_A9C5_7009E688B5DB__INCLUDED_)
#define AFX_DLGLOTTEXPREVIEW_H__47089DB5_0C7D_4F81_A9C5_7009E688B5DB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgLotTexPreview.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgLotTexPreview dialog

class CDlgLotTexPreview : public CModDialog
{
   DECLARE_DYNAMIC(CDlgLotTexPreview);

// Construction
public:
	CDlgLotTexPreview(CReaderDoc *pDoc, _examplar *pEx, CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgLotTexPreview)
	enum { IDD = IDD_LOT_TEX_PREV };
	CListCtrl	m_LC_list;
	//}}AFX_DATA

   void          SetData(_examplar *pEx);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgLotTexPreview)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  CImageList	  m_ImageList;
  CReaderDoc    *m_pDoc;
  _examplar     *m_pEx;
  
  void          DisplayList(DWORD dwInstance);
  void          AddToList(_entry *pEntry,int &iItem);

	// Generated message map functions
	//{{AFX_MSG(CDlgLotTexPreview)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGLOTTEXPREVIEW_H__47089DB5_0C7D_4F81_A9C5_7009E688B5DB__INCLUDED_)
