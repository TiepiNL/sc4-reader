// Reader.h : main header file for the READER application
//

#if !defined(AFX_READER_H__962F63F6_755E_4155_BDC9_06186CE60447__INCLUDED_)
#define AFX_READER_H__962F63F6_755E_4155_BDC9_06186CE60447__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
// CReaderApp:
// See Reader.cpp for the implementation of this class
//

typedef struct _FINDWINDOWHANDLESTRUCT {
  LPPROCESS_INFORMATION ProcessInfo;
  HWND hWndFound;
} FINDWINDOWHANDLESTRUCT; 
 
 
class CReaderApp : public CWinApp
{
public:
	CReaderApp();

  HINSTANCE m_hBlackBox;
  CArray<_font,_font&> m_FontArray;

protected:
  static BOOL CALLBACK EnumWindowCallBack(HWND hwnd, LPARAM lParam);

public:
  void SendMessageToProcess(LPPROCESS_INFORMATION lpProcessInformation,UINT Msg, WPARAM wParam, LPARAM lParam);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CReaderApp)
	public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();
	virtual BOOL ProcessMessageFilter(int code, LPMSG lpMsg);
	//}}AFX_VIRTUAL

// Implementation
	//{{AFX_MSG(CReaderApp)
	afx_msg void OnAppAbout();
	afx_msg void OnFileOpenDocPlug();
	afx_msg void OnFileOpenScPlug();
	afx_msg void OnFileOpen();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_READER_H__962F63F6_755E_4155_BDC9_06186CE60447__INCLUDED_)
