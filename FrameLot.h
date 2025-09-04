#if !defined(AFX_FRAMELOT_H__C4E4A4E6_3DDA_4E42_9E58_FB98FD3414D5__INCLUDED_)
#define AFX_FRAMELOT_H__C4E4A4E6_3DDA_4E42_9E58_FB98FD3414D5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FrameLot.h : header file
//
/////////////////////////////////////////////////////////////////////////////
// CFrameLot frame
class CFrameLot : public CFrameWnd
{
	DECLARE_DYNCREATE(CFrameLot)
public:
	CFrameLot();           // protected constructor used by dynamic creation
  CFrameLot(CReaderDoc	* pDoc,CWnd* pParent,int lMessageID,_examplar* pEx); 

// Attributes
public:
  CSplitterWnd    m_wndSplitterH;
  CSplitterWnd    m_wndSplitterV;
  CSplitterWnd    m_wndSplitterBL;

  CReaderDoc	* m_pDoc;
	CWnd        *	m_pParent;   
  int           m_lMessageID;  
  _examplar     m_Ex;
  
private:
  _examplar   * m_pEx;


// Operations
public:
  virtual void	  OpenWindow();
	virtual void	  Show();	
  virtual void	  Hide();	          
  

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFrameLot)
	protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CFrameLot();

	// Generated message map functions
	//{{AFX_MSG(CFrameLot)
	afx_msg void OnSysCommand( UINT nID, LPARAM lParam);
	//}}AFX_MSG
  LRESULT OnLotExcl(WPARAM,LPARAM);
  LRESULT OnGetInfo(WPARAM,LPARAM);
  LRESULT OnApply(WPARAM,LPARAM);
  LRESULT OnDisplaySel(WPARAM,LPARAM);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FRAMELOT_H__C4E4A4E6_3DDA_4E42_9E58_FB98FD3414D5__INCLUDED_)
