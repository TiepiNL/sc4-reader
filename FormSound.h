#if !defined(AFX_FORMSOUND_H__AF8E0435_7C95_42DA_80D3_7A7ADABE8DE1__INCLUDED_)
#define AFX_FORMSOUND_H__AF8E0435_7C95_42DA_80D3_7A7ADABE8DE1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FormSound.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFormSound form view
#include "soundout.h"
#include "soundfile.h"


#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CFormSound : public CFormView
{
protected:
	CFormSound();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CFormSound)

// Form Data
public:
	//{{AFX_DATA(CFormSound)
	enum { IDD = IDD_PREV_SOUND };
	CButton	m_BT_stop;
	CButton	m_BT_reward;
	CButton	m_BT_play;
	CProgressCtrl	m_PG_bar;
	CStatic	m_ST_msg;
	int		m_ED_channel;
	int		m_ED_bits;
	int		m_ED_sample;
	double	m_ED_length;
	//}}AFX_DATA

// Attributes
public:

// Operations
public:
	CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }	
	void ReadSoundDataFromFile(CBuffer* buffer);
	void  SetData(_entry   *pEntry);

	CSoundFile	*m_pSound;
  CSoundOut	  *m_SoundOut;   
	_entry      *m_pEntry;  
  

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFormSound)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFormSound();

  BOOL        m_bPlay;
  HICON       m_hPlay,m_hPause,m_hRewind,m_hStop;
  void        OnListen();

	// Generated message map functions
	//{{AFX_MSG(CFormSound)
	afx_msg void OnWav();
	afx_msg void OnPlay();
	afx_msg void OnReward();
	afx_msg void OnStop();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FORMSOUND_H__AF8E0435_7C95_42DA_80D3_7A7ADABE8DE1__INCLUDED_)
