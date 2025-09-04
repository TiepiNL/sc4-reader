#if !defined(AFX_HTMLRICHEDITCTRLSSL_H__46148F2F_5109_11D6_A00C_0004768C7143__INCLUDED_)
#define AFX_HTMLRICHEDITCTRLSSL_H__46148F2F_5109_11D6_A00C_0004768C7143__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// HtmlRichEditCtrlSSL.h : header file
//
#include <afxcmn.h>

/////////////////////////////////////////////////////////////////////////////
// CHtmlRichEditCtrlSSL window
/////////////////////////////////////////////////////////////////////////////
// CFormRichEdit form view
class _AFX_RICHEDITEX_STATE
{
public:
    _AFX_RICHEDITEX_STATE();
    virtual ~_AFX_RICHEDITEX_STATE();

    HINSTANCE m_hInstRichEdit20 ;
};

BOOL PASCAL AfxInitRichEditEx();

class CRichEditCtrlEx : public CRichEditCtrl
{
public:
    CRichEditCtrlEx() {}
    virtual ~CRichEditCtrlEx() {}
    
    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL( CRichEditCtrlEx )
    public:
    virtual BOOL Create( DWORD in_dwStyle, const RECT& in_rcRect, 
                         CWnd* in_pParentWnd, UINT in_nID );
    //}}AFX_VIRTUAL
    
    inline BOOL CRichEditCtrlEx::AutoURLDetect( BOOL in_fEnable )
    {
      ASSERT(::IsWindow( m_hWnd ) );
      return ( BOOL )::SendMessage( m_hWnd, EM_AUTOURLDETECT, in_fEnable, 0 );
    }


    // Generated message map functions
protected:
    //{{AFX_MSG( CRichEditCtrlEx )
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP()
};



class CHtmlRichEditCtrlSSL : public CRichEditCtrl
{
// Construction/Destruction
public:
	// Default constructor
	CHtmlRichEditCtrlSSL();
	// Default destructor
	virtual ~CHtmlRichEditCtrlSSL();

public:
// Character format functions
	// Sets the character format to be used for Tags
	void SetTagCharFormat(int nFontHeight = 8, 
		COLORREF clrFontColour = RGB(128, 0, 0), 
		CString strFontFace = _T("Courier New"),
		bool bParse = true);
	// Sets  the character format to be used for Tags
	void SetTagCharFormat(CHARFORMAT& cfTags, bool bParse = true);
	// Sets the character format to be used for Quoted text
	void SetQuoteCharFormat(int nFontHeight = 8, 
		COLORREF clrFontColour = RGB(0, 0, 128), 
		CString strFontFace = _T("Courier New"),
		bool bParse = true);
	// Sets  the character format to be used for Quoted text
	void SetQuoteCharFormat(CHARFORMAT& cfQuoted, bool bParse = true);
	// Sets the character format to be used for Comments
	void SetCommentCharFormat(int nFontHeight = 8, 
		COLORREF clrFontColour = RGB(0, 128, 0), 
		CString strFontFace = _T("Courier New"),
		bool bParse = true);
	// Sets  the character format to be used for Comments
	void SetCommentCharFormat(CHARFORMAT& cfComments, bool bParse = true);
	// Sets the character format to be used for Normal Text
	void SetTextCharFormat(int nFontHeight = 8, 
		COLORREF clrFontColour = RGB(0, 0, 0), 
		CString strFontFace = _T("Courier New"),
		bool bParse = true);
	// Sets  the character format to be used for Normal Text
	void SetTextCharFormat(CHARFORMAT& cfText, bool bParse = true);

// Parsing functions
	// Parses the specified line to colour it accordingly. Defaults to the
	// current line.
	void ParseLine(int nLineIndex = -1);
	// Parses all lines in the control, colouring each line accordingly.
	void ParseAllLines();
	

  void SetCommentFlag(LPCSTR szStart, LPCSTR szEnd);
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHtmlRichEditCtrlSSL)
	protected:
	virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

// Generated message map functions
protected:
	//{{AFX_MSG(CHtmlRichEditCtrlSSL)
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg UINT OnGetDlgCode();
	afx_msg void OnChange();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);	
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()

	CHARFORMAT	m_cfTags;
	CHARFORMAT	m_cfText;
	CHARFORMAT	m_cfQuoted;
	CHARFORMAT	m_cfComment;

	bool		m_bWaitingQuote;
	bool		m_bWaitingTag;
	bool		m_bWaitingComment;
	bool		m_bParseLine;
	CString		m_strComment;


  CString COMMENT_START;
  CString COMMENT_END;

private:
// Helper functions
	// Helper function to colourise a line. Return value indicates if
	// strEnd not found.
	bool ColourLine(CString& strStart, CString& strEnd, CString& strLine,
		long lCharStart, int nOffset, CHARFORMAT& cf);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HTMLRICHEDITCTRLSSL_H__46148F2F_5109_11D6_A00C_0004768C7143__INCLUDED_)
