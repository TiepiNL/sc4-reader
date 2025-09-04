#if !defined(AFX_DLGEDIT_H__D56005AC_B00F_4D0F_B9C9_809D98D2D784__INCLUDED_)
#define AFX_DLGEDIT_H__D56005AC_B00F_4D0F_B9C9_809D98D2D784__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgEdit.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgEdit dialog
#include "HexEdit.h"

class CDlgEdit : public CDialog
{
// Construction
public:
	CDlgEdit();   // standard constructor
	

// Dialog Data
	//{{AFX_DATA(CDlgEdit)
	enum { IDD = IDD_FILE_EDIT };
	CButton	m_RB_byte;
  CButton m_RB_addr_mem;
	CCustomEdit	m_ED_type_mem;
	CCustomEdit	m_ED_instance_mem;
	CCustomEdit	m_ED_group_mem;
	CCustomEdit	m_ED_byte1;
	CCustomEdit	m_ED_byte2;
	CCustomEdit	m_ED_byte3;
	CCustomEdit	m_ED_byte4;
	CCustomEdit	m_ED_byte5;
	CCustomEdit	m_ED_byte6;
	CCustomEdit	m_ED_byte7;
	CCustomEdit	m_ED_byte8;
	CCustomEdit	m_ED_byte9;
	CCustomEdit	m_ED_byte10;
	CCustomEdit	m_ED_byte11;
	CCustomEdit	m_ED_byte12;
	CCustomEdit	m_ED_byte13;
	CCustomEdit	m_ED_byte14;
	CCustomEdit	m_ED_byte15;
	CCustomEdit	m_ED_byte16;
	CCustomEdit	m_ED_byte17;
	CCustomEdit	m_ED_byte18;
	CCustomEdit	m_ED_byte19;
	CCustomEdit	m_ED_byte20;
	CString	m_ED_vbyte1;
	CString	m_ED_vbyte2;
	CString	m_ED_vbyte3;
	CString	m_ED_vbyte4;
	CString	m_ED_vbyte5;
	CString	m_ED_vbyte6;
	CString	m_ED_vbyte7;
	CString	m_ED_vbyte8;
	CString	m_ED_vbyte9;
	CString	m_ED_vbyte10;
	CString	m_ED_vbyte11;
	CString	m_ED_vbyte12;
	CString	m_ED_vbyte13;
	CString	m_ED_vbyte14;
	CString	m_ED_vbyte15;
	CString	m_ED_vbyte16;
	CString	m_ED_vbyte17;
	CString	m_ED_vbyte18;
	CString	m_ED_vbyte19;
	CString	m_ED_vbyte20;
	CString	m_ED_vgroup_mem;
	CString	m_ED_vinstance_mem;
	CString	m_ED_vtype_mem;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgEdit)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

public:
  BOOL   m_bAddress;
  HACCEL m_hAccel;

// Implementation
protected:
	void OnOK();

	// Generated message map functions
	//{{AFX_MSG(CDlgEdit)
	virtual BOOL OnInitDialog();
	afx_msg void OnByte();
	afx_msg void OnMem();
	afx_msg void OnEditPaste();
	afx_msg void OnEditCopy();
	afx_msg void OnEditCut();
	afx_msg void OnEditUndo();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGEDIT_H__D56005AC_B00F_4D0F_B9C9_809D98D2D784__INCLUDED_)
