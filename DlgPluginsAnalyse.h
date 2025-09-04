#if !defined(AFX_DLGPLUGINSANALYSE_H__B0C3DD43_4FB7_4A1E_94E3_62228BE97638__INCLUDED_)
#define AFX_DLGPLUGINSANALYSE_H__B0C3DD43_4FB7_4A1E_94E3_62228BE97638__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgPluginsAnalyse.h : header file
//

#include "GridCtrl_src\gridctrl.h"

/////////////////////////////////////////////////////////////////////////////
// CDlgPluginsAnalyse dialog

struct _plugins_analyse
{
  CString csFilename;
  CSaveLight *pSave;

  _plugins_analyse()
  {
    pSave = NULL;
  }
  ~_plugins_analyse()
  {   
  }
};
typedef CList<_plugins_analyse,_plugins_analyse&> CPluginsList;

struct _plug_file_analyse
{
  _entry  *pData;
  CString preview;
  DWORD   type;
  DWORD   group;
  DWORD   instance;
  int     num;
  CStringArray aFilename;

  operator =(const _plug_file_analyse& other)
  {
    num     = other.num;
    pData   = other.pData;
    preview = other.preview;
    type    = other.type;
    group   = other.group;
    instance= other.instance;
    aFilename.RemoveAll();
    for (int iX=0;iX<other.aFilename.GetSize(); iX++)
      aFilename.Add(other.aFilename.GetAt(iX));
  }
};
typedef CList<_plug_file_analyse,_plug_file_analyse&> CPlugFileAnalyseList;



class CDlgPluginsAnalyse : public CDialog
{
// Construction
public:
	CDlgPluginsAnalyse(CReaderDoc	* pDoc,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgPluginsAnalyse)
	enum { IDD = IDD_PLUGINS };
	CButton	m_BT_refresh;
	CButton	m_CB_common;
	CButton	m_BT_ok;
	CListBox	m_LB_list;
	//}}AFX_DATA
  CGridCtrl m_Grid;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgPluginsAnalyse)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
  CPluginsList m_aFilename;
  CReaderDoc	* m_pDoc;

  void Rescan();
  void RecursiveFind(LPCTSTR szFolder, LPCTSTR szPattern);  
  void Analysis(POSITION pos,BOOL bOnlyCommon,CDWordArray& aPos);

	// Generated message map functions
	//{{AFX_MSG(CDlgPluginsAnalyse)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangelist();
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnCommon();
	afx_msg void OnRefresh();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGPLUGINSANALYSE_H__B0C3DD43_4FB7_4A1E_94E3_62228BE97638__INCLUDED_)
