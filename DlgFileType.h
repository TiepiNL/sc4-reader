#if !defined(AFX_DLGFILETYPE_H__77A133D7_558D_46DD_8326_610B34606545__INCLUDED_)
#define AFX_DLGFILETYPE_H__77A133D7_558D_46DD_8326_610B34606545__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgFileType.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgFileType dialog

class CDlgFileType : public CDialog
{
// Construction
public:
	CDlgFileType(LPCSTR szTitle,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgFileType)
	enum { IDD = IDD_FILETYPE };
	CListBox	m_LB_type;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgFileType)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

public :
		int       m_iSel;
    CString   m_csTitle;

// Implementation
protected:
	void OnOK();

	// Generated message map functions
	//{{AFX_MSG(CDlgFileType)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGFILETYPE_H__77A133D7_558D_46DD_8326_610B34606545__INCLUDED_)
