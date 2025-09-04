#if !defined(AFX_MODDIALOG_H__5837B294_DC7B_4F2E_971E_3E167239160A__INCLUDED_)
#define AFX_MODDIALOG_H__5837B294_DC7B_4F2E_971E_3E167239160A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ModDialog.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CModDialog dialog

class CModDialog : public CDialog
{
   DECLARE_DYNAMIC(CModDialog);

// Construction
public:
	CModDialog(int IDD,int lMessageID,CReaderDoc	* pDoc,CWnd* pParent);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CModDialog)	
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CModDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

 public:
   CReaderDoc	* m_pDoc;
	 CWnd       *	m_pParent;
   int          m_IDD;
   int          m_lMessageID;
   CUserScreen * m_pUserScreen;
   BOOL         m_bNoSize;

   virtual void	  OpenWindow();
	 virtual void	  Show();	
   virtual void	  Hide();	

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CModDialog)
	afx_msg void OnSysCommand( UINT nID, LPARAM lParam);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MODDIALOG_H__5837B294_DC7B_4F2E_971E_3E167239160A__INCLUDED_)
