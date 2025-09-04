#if !defined(AFX_DLGDIRECTORY_H__8479CE3D_FCA4_4B0C_9CF5_2721CAC833E8__INCLUDED_)
#define AFX_DLGDIRECTORY_H__8479CE3D_FCA4_4B0C_9CF5_2721CAC833E8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgDirectory.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgDirectory dialog

class CDlgDirectory : public CModDialog
{
  DECLARE_DYNAMIC(CDlgDirectory);

// Construction
public:
	CDlgDirectory(CReaderDoc* pDoc,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgDirectory)
	enum { IDD = IDD_DIRECTORY };
	CListCtrl	m_LC_index;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgDirectory)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

public:
  int   m_iSortAsc;
	int   m_iSortCol;	
	CDirList	m_aDir;
  
  void Reset();

// Implementation
protected:
 

    void Display(_entry* pEntry);
    void Search();
    
	


	// Generated message map functions
	//{{AFX_MSG(CDlgDirectory)
	virtual BOOL OnInitDialog();
	afx_msg void OnRclickindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSize(UINT nType, int cx, int cy);   
	afx_msg void OnSearch();
	afx_msg void OnMenuSync();
	afx_msg void OnColumnclickindex(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDestroy();
  afx_msg void OnSysCommand( UINT nID, LPARAM lParam);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGDIRECTORY_H__8479CE3D_FCA4_4B0C_9CF5_2721CAC833E8__INCLUDED_)
