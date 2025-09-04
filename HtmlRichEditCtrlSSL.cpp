// HtmlRichEditCtrlSSL.cpp : implementation file
//

#include "stdafx.h"
#include "HtmlRichEditCtrlSSL.h"

#define KEY_TAG_START	'<'
#define KEY_TAG_END		'>'
#define KEY_DBL_QUOTE	'"'
#define KEY_QUOTE	    '\''
//#define COMMENT_START	"--"
//#define COMMENT_END	  0x0D



BEGIN_MESSAGE_MAP( CRichEditCtrlEx, CRichEditCtrl )

	//{{AFX_MSG_MAP( CRichEditCtrlEx )
	//}}AFX_MSG_MAP

END_MESSAGE_MAP()

BOOL CRichEditCtrlEx::Create(DWORD in_dwStyle,  const RECT& in_rcRect,
                             CWnd* in_pParentWnd, UINT in_nID)
{
    if( ! ::AfxInitRichEditEx() )
    {
        return FALSE ;
    }
    
    CWnd* l_pWnd = this ;
    return l_pWnd->Create( _T( "RichEdit20A" ), NULL, in_dwStyle, 
                           in_rcRect, in_pParentWnd, in_nID );
}

_AFX_RICHEDITEX_STATE::_AFX_RICHEDITEX_STATE()
{
    m_hInstRichEdit20 = NULL ;
}

_AFX_RICHEDITEX_STATE::~_AFX_RICHEDITEX_STATE()
{
    if( m_hInstRichEdit20 != NULL )
    {
        ::FreeLibrary( m_hInstRichEdit20 ) ;
    }
}

_AFX_RICHEDITEX_STATE _afxRichEditStateEx ;

BOOL PASCAL AfxInitRichEditEx()
{
    if( ! ::AfxInitRichEdit() )
    {
        return FALSE ;
    }
    
    _AFX_RICHEDITEX_STATE* l_pState = &_afxRichEditStateEx ;
    
    if( l_pState->m_hInstRichEdit20 == NULL )
    {
        l_pState->m_hInstRichEdit20 = LoadLibraryA("RICHED20.DLL") ;
    }
    
    return l_pState->m_hInstRichEdit20 != NULL ;
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
// CHtmlRichEditCtrlSSL
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Construction/Destruction
/////////////////////////////////////////////////////////////////////////////

// Default constructor
CHtmlRichEditCtrlSSL::CHtmlRichEditCtrlSSL()
{

  COMMENT_START =	"--";
  COMMENT_END	 = 0x0D;

	m_bWaitingQuote			= false;
	m_bWaitingTag			= false;
	m_bWaitingComment		= false;
	m_bParseLine			= false;
	m_strComment			= _T("    ");
	// Common values
	UINT	uiSize			= sizeof(CHARFORMAT);
	DWORD	dwMask			= CFM_COLOR | CFM_FACE | CFM_SIZE;
	LONG	lHeight			= 160;	// 8 point => 160 * (1/20)

	// Initialise the Tags CHARFORMAT
	m_cfTags.cbSize			= uiSize;
	m_cfTags.dwMask			= dwMask;
	m_cfTags.dwEffects		= 0;
	m_cfTags.yHeight		= lHeight;
	m_cfTags.crTextColor	= RGB(128, 0, 0);
	strcpy(m_cfTags.szFaceName,	_T("Courier New"));

	// Initialise the Text CHARFORMAT
	m_cfText.cbSize			= uiSize;
	m_cfText.dwMask			= dwMask;
	m_cfText.dwEffects		= 0;
	m_cfText.yHeight		= lHeight;
	m_cfText.crTextColor	= RGB(0, 0, 0);
	strcpy(m_cfText.szFaceName,	_T("Courier New"));

	// Initialise the Quoted Text CHARFORMAT
	m_cfQuoted.cbSize		= uiSize;
	m_cfQuoted.dwMask		= dwMask;
	m_cfQuoted.dwEffects	= 0;
	m_cfQuoted.yHeight		= lHeight;
	m_cfQuoted.crTextColor	= RGB(0, 0, 255);
	strcpy(m_cfQuoted.szFaceName, _T("Courier New"));

	// Initialise the Comment CHARFORMAT
	m_cfComment.cbSize		= uiSize;
	m_cfComment.dwMask		= dwMask;
	m_cfComment.dwEffects	= 0;
	m_cfComment.yHeight		= lHeight;
	m_cfComment.crTextColor	= RGB(0, 128, 0);
	strcpy(m_cfComment.szFaceName, _T("Courier New"));
}

// Default destructor
CHtmlRichEditCtrlSSL::~CHtmlRichEditCtrlSSL()
{
	// Nothing to do
}

/////////////////////////////////////////////////////////////////////////////
void CHtmlRichEditCtrlSSL::SetCommentFlag(LPCSTR szStart, LPCSTR szEnd)
{
  if (szStart)
    COMMENT_START = szStart;
  if (szEnd)
    COMMENT_END = szEnd;
}
/////////////////////////////////////////////////////////////////////////////
// Character format functions
/////////////////////////////////////////////////////////////////////////////

// Sets the character format to be used for Tags
void CHtmlRichEditCtrlSSL::SetTagCharFormat(int nFontHeight, 
											COLORREF clrFontColour, 
											CString strFontFace, bool bParse)
{
	m_cfTags.yHeight		= 20 * nFontHeight;
	m_cfTags.crTextColor	= clrFontColour;
	strcpy(m_cfTags.szFaceName, strFontFace);

	if(true == bParse)
	{
		ParseAllLines();
	}
}

// Sets  the character format to be used for Tags
void CHtmlRichEditCtrlSSL::SetTagCharFormat(CHARFORMAT& cfTags, bool bParse)
{
	m_cfTags = cfTags;

	if(true == bParse)
	{
		ParseAllLines();
	}
}

// Sets the character format to be used for Quoted text
void CHtmlRichEditCtrlSSL::SetQuoteCharFormat(int nFontHeight, 
											  COLORREF clrFontColour, 
											  CString strFontFace, bool bParse)
{
	m_cfQuoted.yHeight		= 20 * nFontHeight;
	m_cfQuoted.crTextColor	= clrFontColour;
	strcpy(m_cfQuoted.szFaceName, strFontFace);

	if(true == bParse)
	{
		ParseAllLines();
	}
}

// Sets  the character format to be used for Quoted text
void CHtmlRichEditCtrlSSL::SetQuoteCharFormat(CHARFORMAT& cfQuoted, bool bParse)
{
	m_cfQuoted = cfQuoted;

	if(true == bParse)
	{
		ParseAllLines();
	}
}

// Sets the character format to be used for Comments
void CHtmlRichEditCtrlSSL::SetCommentCharFormat(int nFontHeight,
												COLORREF clrFontColour, 
												CString strFontFace, 
												bool bParse)
{
	m_cfComment.yHeight		= 20 * nFontHeight;
	m_cfComment.crTextColor	= clrFontColour;
	strcpy(m_cfComment.szFaceName, strFontFace);

	if(true == bParse)
	{
		ParseAllLines();
	}
}

// Sets  the character format to be used for Comments
void CHtmlRichEditCtrlSSL::SetCommentCharFormat(CHARFORMAT& cfComments, 
												bool bParse)
{
	m_cfComment = cfComments;

	if(true == bParse)
	{
		ParseAllLines();
	}
}

// Sets the character format to be used for Normal Text
void CHtmlRichEditCtrlSSL::SetTextCharFormat(int nFontHeight, 
											 COLORREF clrFontColour, 
											 CString strFontFace, bool bParse)
{
	m_cfText.yHeight		= 20 * nFontHeight;
	m_cfText.crTextColor	= clrFontColour;
	strcpy(m_cfText.szFaceName, strFontFace);

	if(true == bParse)
	{
		ParseAllLines();
	}
}

// Sets  the character format to be used for Normal Text
void CHtmlRichEditCtrlSSL::SetTextCharFormat(CHARFORMAT& cfText, bool bParse)
{
	m_cfText = cfText;

	if(true == bParse)
	{
		ParseAllLines();
	}
}

/////////////////////////////////////////////////////////////////////////////
// Parsing functions
/////////////////////////////////////////////////////////////////////////////


// Parses the specified line to colour it accordingly. Defaults to the
// current line.
void CHtmlRichEditCtrlSSL::ParseLine(int nLineIndex)
{
	// Get the line index for the current line (if -1 specified)
	if(-1 == nLineIndex)
	{
		nLineIndex = LineFromChar(LineIndex(nLineIndex));
	}

	// Get the text for the specified line
	CString strLineText;
	int nLineLength = LineLength(LineIndex(nLineIndex));
	int nRead = GetLine(nLineIndex, strLineText.GetBuffer(nLineLength + 3), 
		nLineLength + 1);
	strLineText.ReleaseBuffer(nRead);
	strLineText.SpanExcluding(_T("\r\n"));

	// Don't need to do anything on an empty line
	if(strLineText.GetLength() > 0)
	{
		// Find the starting position of Tags and Quoted Text
		int nCommentStart	= strLineText.Find(COMMENT_START);
		int nQuoteStart		= strLineText.Find(KEY_DBL_QUOTE);
    int nSQuoteStart  = strLineText.Find(KEY_QUOTE);
		int nTagStart		  = strLineText.Find(KEY_TAG_START);

		// Store the current selection position
		CHARRANGE crCurrent;
		GetSel(crCurrent);
		// Get the start and end point of the specified line
		long lSelStart	= LineIndex(nLineIndex);
		long lSelEnd	= lSelStart + strLineText.GetLength();

		// Colour as Text if there are no Tags or Quoted Text
		if((-1 == nCommentStart) && (-1 == nQuoteStart) && (-1 == nTagStart))
		{	
			// No quotes or tags, just plain text
			SetSel(lSelStart, lSelEnd);
			SetWordCharFormat(m_cfText);
		}
		else
		{
			// Colour the whole line as Text first
			SetSel(lSelStart, lSelEnd);
			SetWordCharFormat(m_cfText);

			// Then colour any Tags
			ColourLine(CString(KEY_TAG_START), CString(KEY_TAG_END),  strLineText, lSelStart, 0, m_cfTags);
			// Then colour any Quoted text
			ColourLine(CString(KEY_DBL_QUOTE), CString(KEY_DBL_QUOTE),strLineText, lSelStart, 0, m_cfQuoted);
      // Then colour any single Quoted text
			ColourLine(CString(KEY_QUOTE), CString(KEY_QUOTE),    		strLineText, lSelStart, 0, m_cfQuoted);
			// Then colour any Comments
			ColourLine(CString(COMMENT_START), CString(COMMENT_END),  strLineText, lSelStart, 0, m_cfComment);
		}

		// Restore the original selection
		SetSel(crCurrent);
	}
}

// Parses all lines in the control, colouring each line accordingly.
void CHtmlRichEditCtrlSSL::ParseAllLines()
{
	bool	bComment		= false;
	bool	bQuote			= false;
  bool  bSQuote     = false;
	bool	bTag			  = false;
	bool	bLineComplete	= false;
	int		nCommentStart	= -1;
	int		nCommentEnd		= -1;
	int		nQuoteStart		= -1;
	int		nQuoteEnd		= -1;
  int		nSQuoteStart= -1;
	int		nSQuoteEnd	= -1;
	int		nTagStart		= -1;
	int		nTagEnd			= -1;

	// Store the current first visible line
	int nFirstLine = GetFirstVisibleLine();

	// Disable redraw to prevent flickering
	SetRedraw(FALSE);

	// Store the current selection and the first visible line
	CHARRANGE crCurrent;
	GetSel(crCurrent);

	// Colour the all the text as Text initially
	SetSel(0, -1);
	SetWordCharFormat(m_cfText);

	for(int i = 0; i < GetLineCount(); i++)
	{
		int nLineLength = LineLength(LineIndex(i));
		CString strLine;
		int nRead = GetLine(i, strLine.GetBuffer(nLineLength + 3), nLineLength + 1);
		strLine.ReleaseBuffer(nRead);

		if(nRead > 0)
		{
			long lCharStart	= LineIndex(i);			

			if (bLineComplete == false)
			{
				// Colourise the line
				bTag = ColourLine(CString(KEY_TAG_START), 	  CString(KEY_TAG_END), strLine, lCharStart, 0, m_cfTags);
				bQuote = ColourLine(CString(KEY_DBL_QUOTE),   CString(KEY_DBL_QUOTE), strLine, lCharStart, 0, m_cfQuoted);
        bSQuote = ColourLine(CString(KEY_QUOTE),       CString(KEY_QUOTE), strLine, lCharStart, 0, m_cfQuoted);
				bComment = ColourLine(CString(COMMENT_START), CString(COMMENT_END), strLine, lCharStart, 0, m_cfComment);
			}

			// If we're waiting for a Comment, we can't be waiting for a tag
			// or a quote block
			if(true == bComment)
			{
				bTag	= false;
				bQuote	= false;
			}

			// Reset the Line Complete flag
			bLineComplete = false;
		}
	}

	// Restore the original selection
	SetSel(crCurrent);

	// Restore the original view position
	LineScroll(-nFirstLine, 0);

	SetRedraw(TRUE);
	Invalidate(FALSE);
}

/////////////////////////////////////////////////////////////////////////////
// Overrides
/////////////////////////////////////////////////////////////////////////////

// PreSubclassWindow override. Ensures that the control is registered to 
// receive ENM_CHANGE notifications.
void CHtmlRichEditCtrlSSL::PreSubclassWindow() 
{
	CRichEditCtrl::PreSubclassWindow();

	// Set the event mask to include ENM_CHANGE
	long lMask = GetEventMask();
	lMask |= ENM_CHANGE;
	SetEventMask(lMask);

	// Set the default character format to be m_cfText
	SetDefaultCharFormat(m_cfText);
	
}

/////////////////////////////////////////////////////////////////////////////
// CHtmlRichEditCtrlSSL message handlers
/////////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CHtmlRichEditCtrlSSL, CRichEditCtrl)
	//{{AFX_MSG_MAP(CHtmlRichEditCtrlSSL)
	ON_WM_CHAR()
	ON_WM_GETDLGCODE()
	ON_CONTROL_REFLECT(EN_CHANGE, OnChange)
	ON_WM_CREATE()	
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// WM_CHAR message handler. Updates the colour of the current text
void CHtmlRichEditCtrlSSL::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	m_strComment.SetAt(0, m_strComment[1]);
	m_strComment.SetAt(1, m_strComment[2]);
	m_strComment.SetAt(2, m_strComment[3]);
	m_strComment.SetAt(3, nChar);
	// Check for delimitting characters
	long lStart = 0;
	long lEnd	= 0;
	GetSel(lStart, lEnd);
	long lTextLength = GetTextLength();
	switch(nChar)
	{
	case KEY_TAG_START :
	case KEY_TAG_END :
		// Only colourise when not part of a comment or quoted text
		if((lEnd >= lTextLength) && (false == m_bWaitingQuote) && 
			(false == m_bWaitingComment))
		{
			SetWordCharFormat(m_cfTags);
			m_bWaitingTag = !m_bWaitingTag;
		}
		else if(lEnd < lTextLength)
		{
			// Need to parse the line for edits
			m_bParseLine = true;
		}
		break;
  case KEY_QUOTE :
	case KEY_DBL_QUOTE :
		if((lEnd >= lTextLength) && (false == m_bWaitingComment))
		{
			SetWordCharFormat(m_cfQuoted);
			m_bWaitingQuote = !m_bWaitingQuote;
		}
		else if(lEnd < lTextLength)
		{
			// Need to parse the line for edits
			m_bParseLine = true;
		}
		break;
	case VK_DELETE :
	case VK_BACK :
		m_bParseLine = true;
		break;
	case VK_RETURN :
		// Ignore
		break;
	default :
		m_bParseLine = false;
		// Check for character insertion
		if(lEnd < lTextLength)
		{
			m_bParseLine = true;
		}
		else if(false == m_bWaitingQuote)
		{
			if(false == m_bWaitingTag)
			{
				SetWordCharFormat(m_cfText);
			}
			else
			{
				SetWordCharFormat(m_cfTags);
			}
		}
		else
		{
			SetWordCharFormat(m_cfQuoted);
		}
		break;
	}

	// Check for comment characters
	if((COMMENT_END == m_strComment.Right(3)) && (true == m_bWaitingComment))
	{
		m_bWaitingComment = false;
		m_bWaitingTag = false;
	}
	if(COMMENT_START == m_strComment)
	{
		m_bWaitingComment = true;
	}
	if(true == m_bWaitingComment)
	{
		SetWordCharFormat(m_cfComment);

		if(COMMENT_START == m_strComment)
		{
			long lStart = 0;
			long lEnd = 0;
			GetSel(lStart, lEnd);
			SetSel(lStart - 3, lEnd);
			SetWordCharFormat(m_cfComment);
			SetSel(lStart, lEnd);
		}
	}

	CRichEditCtrl::OnChar(nChar, nRepCnt, nFlags);
}


// WM_GETDLGCODE mesasge handler. Ensures that the edit control
// handles the TAB key.
UINT CHtmlRichEditCtrlSSL::OnGetDlgCode() 
{
	return DLGC_WANTALLKEYS;
}

void CHtmlRichEditCtrlSSL::OnChange() 
{
	// Parse the current line if necessary
	if(true == m_bParseLine)
	{
		SetRedraw(FALSE);
		ParseLine();
		m_bParseLine = false;
		SetRedraw(TRUE);
		Invalidate(FALSE);
	}
}

// WM_CREATE message handler. Ensures that the control is registered to
// receive ENM_CHANGE messages.
int CHtmlRichEditCtrlSSL::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CRichEditCtrl::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	// Set the event mask to include ENM_CHANGE
	long lMask = GetEventMask();
	lMask |= ENM_CHANGE;
	SetEventMask(lMask);
	
	// Set the default character format to be m_cfText
	SetDefaultCharFormat(m_cfText);

	
	return 0;
}

/////////////////////////////////////////////////////////////////////////////
// Helper functions
/////////////////////////////////////////////////////////////////////////////

// Helper function to colourise a line. Return value indicates if
// strEnd not found.
bool CHtmlRichEditCtrlSSL::ColourLine(CString& strStart, CString& strEnd, 
									  CString& strLine, long lCharStart, 
									  int nOffset, CHARFORMAT& cf)
{
	// Look for the start marker
	int nStart	= -1;
	int nEnd	= -1;
	nStart = strLine.Find(strStart, nOffset);
	if (nStart != -1)
	{
		// Start marker found. Loop through each start marker
		while (nStart !=-1)
		{
			// Look for corresponding end marker
			nEnd = strLine.Find(strEnd, nStart + strStart.GetLength());
			if (nEnd !=-1)
			{
				// End marker found. Colour this section.
				SetSel(lCharStart + nStart, lCharStart + nEnd + strEnd.GetLength());
				SetWordCharFormat(cf);
				
				// Look for next start marker
				nStart = strLine.Find(strStart, nEnd + strStart.GetLength());
			}
			else
			{
				// End marker not found. Colour to end and return true.
				SetSel(lCharStart + nStart, lCharStart + strLine.GetLength());
				SetWordCharFormat(cf);
				return true;	// Waiting for end marker
			}
		}
	}
	return false;	// Not waiting for end marker
}
