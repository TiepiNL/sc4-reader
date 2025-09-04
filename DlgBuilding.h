#if !defined(AFX_DLGBUILDING_H__A4A62E4F_7EB8_4D1C_BE1E_41E1852DE492__INCLUDED_)
#define AFX_DLGBUILDING_H__A4A62E4F_7EB8_4D1C_BE1E_41E1852DE492__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgBuilding.h : header file
//

#include "DlgBuilding3D.h"
/////////////////////////////////////////////////////////////////////////////
// CDlgBuilding dialog

class CDlgBuilding : public CDialog
{
// Construction
public:
	CDlgBuilding(CReaderDoc *pDoc,CWnd* pParent = NULL);   // standard constructor
  ~CDlgBuilding();

// Dialog Data
	//{{AFX_DATA(CDlgBuilding)
	enum { IDD = IDD_BUILDING };
	CEdit	m_ED_desc;
	CStatic	m_ST_icon;
	CButton	m_BT_save;
	CButton	m_BT_reinit;
	CButton	m_CB_preview;
	CStatic	m_ST_frame;
	CListCtrl	m_LC_index;
	CComboBox	m_CB_type;
	//}}AFX_DATA
  	CGridCtrl m_Grid;



// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgBuilding)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  CReaderDoc      *  m_pDoc;
  CDlgBuilding3D  *  m_p3D;
  
  void		        *  m_pCxIcon;
  _entry          *  m_pEntry;  
  _examplar          m_ExData;      
  CSave              m_Save;
  CSave           *  m_pReadSave;
  CUserScreen     *  m_pUserScreen;
  CString            m_csDesc;


  void DisplayList();
  void InsertList(long lData,LPCSTR szName);
  void DisplayProperties(_entry *pEntry);
  void Reinit();
  void DisplayList(CSave *pSave, long lData);
  void WriteXML();

	// Generated message map functions
	//{{AFX_MSG(CDlgBuilding)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangetype();
	afx_msg void OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSave();
	afx_msg void OnReinit();
	afx_msg void OnProp();
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnImportIcon();
	afx_msg void OnSaveIcon();
	afx_msg void OnKillfocusdesc();
	//}}AFX_MSG
  afx_msg void OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGBUILDING_H__A4A62E4F_7EB8_4D1C_BE1E_41E1852DE492__INCLUDED_)
