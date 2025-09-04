#if !defined(AFX_DLG3DMMAT_H__CAFF0F62_693B_47E3_B58A_67A6C28A297E__INCLUDED_)
#define AFX_DLG3DMMAT_H__CAFF0F62_693B_47E3_B58A_67A6C28A297E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Dlg3DMMat.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlg3DMMat dialog
#include "DlgScrollable.h"


class CDlg3DMMat : public CDlgScrollable
{
// Construction
public:
	CDlg3DMMat(long *pS3D, CWnd* pParent,CReaderDoc*pDoc,_entry * pEntry);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlg3DMMat)
	enum { IDD = IDD_PREV_3DM_MAT_DLG };	
	CButton	m_CB_texturing;
	CButton	m_CB_framebuffer;
	CButton	m_CB_depth_test;
	CButton	m_CB_backface;
	CButton	m_CB_alpha_test;
	CComboBox	m_CB_wrap_mode_t;
	CComboBox	m_CB_wrap_mode_s;
	CComboBox	m_CB_min_filter;
	CComboBox	m_CB_mag_filter;
	CComboBox	m_CB_src_blend;
	CComboBox	m_CB_dest_blend;
	CComboBox	m_CB_depth_func;
	CComboBox	m_CB_alpha_func;
	CStatic	m_ST_t;
	CStatic	m_ST_i;
	CStatic	m_ST_g;
	CEdit	m_ED_type;
	CEdit	m_ED_instance;
	CEdit	m_ED_group;	
	//}}AFX_DATA

  _s3d_block* m_pSel;
  int         m_iBlock;
  int         m_iID;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlg3DMMat)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CReaderDoc* m_pDoc;
  long      * m_pS3D;
  _entry    * m_pEntry;  
  CS3DBlock   m_aBlock;
  CGridCtrl   m_Grid;         

  
  void  SaveTexture();
  void  Display();
  void  DelTexture();
  void  EnableControl();
  
  void OnGridSelChanged(NMHDR *pNotifyStruct, LRESULT* pResult);
  void OnSelchangeFsh();
  void OnChangeTGI();
  virtual void OnActivatePage (int nIndex);
  


	// Generated message map functions
	//{{AFX_MSG(CDlg3DMMat)
	virtual BOOL OnInitDialog();
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnMenuReplaceTexture();
	afx_msg void OnMenuAddTextureExtFile();
  afx_msg void OnMenuAddTexture();
	afx_msg void OnChanged();	
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLG3DMMAT_H__CAFF0F62_693B_47E3_B58A_67A6C28A297E__INCLUDED_)
