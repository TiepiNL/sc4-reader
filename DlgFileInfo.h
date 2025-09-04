#if !defined(AFX_DLGFILEINFO_H__63282454_45F2_4E0B_A9F5_8EF1B1A5052F__INCLUDED_)
#define AFX_DLGFILEINFO_H__63282454_45F2_4E0B_A9F5_8EF1B1A5052F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgFileInfo.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgFileInfo dialog

class CDlgFileInfo : public CModDialog
{
   DECLARE_DYNAMIC(CDlgFileInfo);

// Construction
public:
	CDlgFileInfo(CReaderDoc* pDoc,CWnd* pParent);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgFileInfo)
	enum { IDD = IDD_FILE_INFO };
	CEdit	m_ED_entry_id_mem;
	CEdit	m_ED_entry_id;
	CEdit	m_ED_clipboard;
	CEdit	m_ED_size;
	CEdit	m_ED_location_entry;
	CEdit	m_ED_location;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgFileInfo)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

public:		
	void Refresh(_entry *pEntry);	

public:
	long m_lFileLocation,m_lSize,m_lEntryLocation;	
	char  m_cClipEntry[12];

// Implementation
protected:
	_entry *m_pEntry;

	// Generated message map functions
	//{{AFX_MSG(CDlgFileInfo)
	virtual BOOL OnInitDialog();  	
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnEditEntry();	  
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGFILEINFO_H__63282454_45F2_4E0B_A9F5_8EF1B1A5052F__INCLUDED_)
