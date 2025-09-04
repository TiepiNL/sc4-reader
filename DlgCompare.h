#if !defined(AFX_DLGCOMPARE_H__5E54C93B_F9B9_4A0F_AFB6_AFE0050CD852__INCLUDED_)
#define AFX_DLGCOMPARE_H__5E54C93B_F9B9_4A0F_AFB6_AFE0050CD852__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgCompare.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgCompare dialog
struct _dlg_compare
{
   POSITION pos1;
   POSITION pos2;
   int      result;

   _dlg_compare()
   {
     pos1 = pos2 = NULL; result = -1;
   }
   _dlg_compare(POSITION Pos1,POSITION Pos2)
   {
     pos1 = Pos1; pos2 = Pos2; result = -1;
   }
};


class CDlgCompare : public CDialog
{
// Construction
public:
	CDlgCompare(CWnd* pParent = NULL);   // standard constructor
  ~CDlgCompare();

// Dialog Data
	//{{AFX_DATA(CDlgCompare)
	enum { IDD = IDD_COMPARE };
	CButton	m_FC_text;
	CButton	m_FC_same;
	CButton	m_FC_size;
	CStatic	m_ST_file1;
	CStatic	m_ST_file2;
	//}}AFX_DATA
  CGridCtrl m_Grid;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgCompare)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  CString m_csFile1;
  CString m_csFile2;
  CSave   *m_pFile1, *m_pFile2;

  CList<_dlg_compare,_dlg_compare&> m_aCompare;

	// Generated message map functions
	//{{AFX_MSG(CDlgCompare)
	virtual BOOL OnInitDialog();
	afx_msg void OnFile1();
	afx_msg void OnFile2();
	afx_msg void OnSearch();
	afx_msg void OnRefresh();
	afx_msg void OnViewDiff();
	//}}AFX_MSG
  void OnGridDblClick(NMHDR *pNotifyStruct, LRESULT* pResult);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGCOMPARE_H__5E54C93B_F9B9_4A0F_AFB6_AFE0050CD852__INCLUDED_)
