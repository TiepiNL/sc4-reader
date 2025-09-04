#if !defined(AFX_DLGTWEAKERPROP_H__46AA2664_390C_4A17_81E2_8D1D6028515C__INCLUDED_)
#define AFX_DLGTWEAKERPROP_H__46AA2664_390C_4A17_81E2_8D1D6028515C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgTweakerProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgTweakerProp dialog

class CDlgTweakerProp : public CDialog
{
// Construction
public:
	CDlgTweakerProp(CBldPropList& aProp,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgTweakerProp)
	enum { IDD = IDD_TWEAKER_PROP };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA
  CGridCtrl m_Grid;
  CBtnDataBase m_BtnDataBase;

  CBldPropList *m_paProp;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgTweakerProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:   
  void DisplayRow(int iRow,_bld_prop *pProp,POSITION pos);

	// Generated message map functions
	//{{AFX_MSG(CDlgTweakerProp)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnAdd();
	afx_msg void OnRemove();
	//}}AFX_MSG
  afx_msg void OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGTWEAKERPROP_H__46AA2664_390C_4A17_81E2_8D1D6028515C__INCLUDED_)
