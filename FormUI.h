#if !defined(AFX_FORMUI_H__1EC0409D_2649_4F54_9CC7_627B1353BF02__INCLUDED_)
#define AFX_FORMUI_H__1EC0409D_2649_4F54_9CC7_627B1353BF02__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormUI.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormUI form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif


#include "HexEdit.h"


class CFormUI : public CFormView
{
protected:
	CFormUI();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormUI)

// Form Data
public:
	//{{AFX_DATA(CFormUI)
	enum { IDD = IDD_PREV_UI };
	//}}AFX_DATA
  CGridCtrl m_Grid;
  CBtnDataBase m_BtnDataBase;

// Attributes
public:
  _entry         *m_pEntry;
	int		          m_iCX,m_iCY;
  CUIParse        UIParse;
  void*           m_pUIProp;
  CPreviewUIList  m_aPreview;
  CReaderDoc     *m_pDoc;  
  LPVOID          m_pFormUIPrev;
  BOOL            m_bModified;

// Operations
public:
  CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	void  SetData(CReaderDoc *pDoc,_entry *pEntry,LPVOID pFormUIPrev);
  void  Save();
	void  Display();
  void  OnShowProperty(_ui_legacy *pLine);  
  void  BuildPreviewLegacy(_ui_legacy* pUILegacy,_preview_ui* pParent);
  void  DisplayLine(_ui_legacy* pUILegacy);
  void  FillGrid(_ui_legacy* pUILegacy);  
  void  RefreshColumn();
  LRESULT OnChangedUI(WPARAM wParam, LPARAM lParam);
  LRESULT OnCanExit(WPARAM wParam, LPARAM lParam);



protected:
  CTreeColumn m_TreeColumn;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormUI)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormUI();

	// Generated message map functions
	//{{AFX_MSG(CFormUI)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDestroy();
	afx_msg void OnPreview();	
	//}}AFX_MSG
  void OnGridRButton(NMHDR *pNotifyStruct, LRESULT* pResult);
  void OnGridDblClick(NMHDR *pNotifyStruct, LRESULT* pResult);
  void OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult);
  void OnGridSelchanging(NMHDR *pNotifyStruct, LRESULT* pResult);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMUI_H__1EC0409D_2649_4F54_9CC7_627B1353BF02__INCLUDED_)
