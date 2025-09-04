#if !defined(AFX_DLGDATINFO_H__710FC5B6_2E62_4EB8_BCE2_08410BD1EFD2__INCLUDED_)
#define AFX_DLGDATINFO_H__710FC5B6_2E62_4EB8_BCE2_08410BD1EFD2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgDatInfo.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgDatInfo dialog

class CDlgDatInfo : public CModDialog
{
   DECLARE_DYNAMIC(CDlgDatInfo);


// Construction
public:
	CDlgDatInfo(CReaderDoc* pDoc,CWnd* pParent);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgDatInfo)
	enum { IDD = IDD_DAT_INFO };
	CEdit	m_ED_modified;
	CEdit	m_ED_created;
	CEdit	m_ED_entries;
	CEdit	m_ED_location_idx;
	CEdit	m_ED_filename;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgDatInfo)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

public:
    void Display();
    virtual void	  Show();	

// Implementation
protected:
  

	// Generated message map functions
	//{{AFX_MSG(CDlgDatInfo)
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
  afx_msg void OnSysCommand( UINT nID, LPARAM lParam);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGDATINFO_H__710FC5B6_2E62_4EB8_BCE2_08410BD1EFD2__INCLUDED_)
