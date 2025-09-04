#if !defined(AFX_HOVERBUTTON_H__16C6D980_BD45_11D3_BDA3_00104B133581__INCLUDED_)
#define AFX_HOVERBUTTON_H__16C6D980_BD45_11D3_BDA3_00104B133581__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// HoverButton.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CHoverButton by Niek Albers
// Thanks to some people for the tooltip.
// A cool CBitmapButton derived class with 3 states,
// Up/Down/Hover.
class CHoverButton : public CBitmapButton
{
	DECLARE_DYNAMIC(CHoverButton);
  
	// Construction
public:
	CHoverButton();
  virtual ~CHoverButton();
	
  void SetToolTipText(LPCSTR szText, BOOL bActivate = TRUE);
	void SetToolTipText(int nId, BOOL bActivate = TRUE);
  void SetData(long lData);
  long GetData();
  void SetCheckBox(BOOL bIsCheckBox = TRUE) { m_bIsCheckBox = TRUE; }
  void SetColor(long lColor);
  BOOL LoadBitmap(UINT bitmapid, UINT fuLoad = 0);
  int  GetCheck();
	void SetCheck(int nCheck, BOOL bRepaint = TRUE);


  
// Attributes
protected:
	BOOL    m_bHover;						// indicates if mouse is over the button
	CSize   m_ButtonSize;					// width and height of the button
	CBitmap mybitmap;
	BOOL    m_bTracking;
  CToolTipCtrl m_ToolTip;

  CString m_csToolTip;
  long    m_lData;
  long    m_nCheck;
  BOOL    m_bIsCheckBox;
  CBrush  *m_pBrush;
  CPen    *m_pPen;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHoverButton)
	protected:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);  
  virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

	// Generated message map functions
protected:
  void         ActivateTooltip(BOOL bActivate = TRUE);
	void         InitToolTip();  
	//{{AFX_MSG(CHoverButton)
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wparam, LPARAM lparam);	
  afx_msg LRESULT OnNewSize(WPARAM wparam, LPARAM lparam) ;
  afx_msg BOOL OnClicked();  
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HOVERBUTTON_H__16C6D980_BD45_11D3_BDA3_00104B133581__INCLUDED_)
