#if !defined(AFX_FORMTKD_H__F07075AB_93EF_44D0_9697_46F697D2DEAE__INCLUDED_)
#define AFX_FORMTKD_H__F07075AB_93EF_44D0_9697_46F697D2DEAE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormTKD.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormTKD form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

#include "btnst.h"
#include "soundout.h"
#include "soundfile.h"

#include "GridCtrl_src\gridctrl.h"

class CFormTKD : public CFormView
{
protected:
	CFormTKD();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormTKD)

// Form Data
public:
	//{{AFX_DATA(CFormTKD)
	enum { IDD = IDD_PREV_TKD };
	CButtonST	m_BT_stop;
	CButtonST	m_BT_play;
	CEdit	m_ED_decode;
	//}}AFX_DATA
	CGridCtrl m_Grid;

// Attributes
public:
	_entry   *m_pEntry;
	_tkd		m_Data;
	int			m_iCX,m_iCY;

 void ReadSoundDataFromFile(CBuffer* buffer);
	CSoundFile	*m_pSound;
  CSoundOut	  *m_SoundOut;  


// Operations
public:
	CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	void  SetData(_entry   *pEntry);
	void  Display(char *input, int size);
	void  GetData();
	

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormTKD)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormTKD();


	// Generated message map functions
	//{{AFX_MSG(CFormTKD)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnApply();
	afx_msg void OnPlay();
	afx_msg void OnStop();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMTKD_H__F07075AB_93EF_44D0_9697_46F697D2DEAE__INCLUDED_)
