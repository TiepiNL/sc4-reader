#include "stdafx.h"
#include "reader.h"
#include "HexEditCtrl2.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


enum EDIT_MODE			// m_editMode flags
{
	EDIT_BYTES = 1,
	EDIT_INSERT = 2,
};

const ID_TIMER = 1;


IMPLEMENT_DYNCREATE(CHexEditCtrl2, CWnd)


#define RGB_BLACK RGB(0,0,0)
/////////////////////////////////////////////////////////////////////////////
// Message map

BEGIN_MESSAGE_MAP(CHexEditCtrl2, CWnd)
	ON_WM_CONTEXTMENU()
	//{{AFX_MSG_MAP(CHexEditCtrl)
	ON_WM_KILLFOCUS()
	ON_WM_SETFOCUS()
	ON_WM_KEYDOWN()
	ON_WM_CHAR()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_GETDLGCODE()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_VSCROLL()
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_EDIT_CUT, OnEditCut)
	ON_COMMAND(ID_EDIT_PASTE, OnEditPaste)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, OnUpdateEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, OnUpdateEditPaste)
	ON_WM_HSCROLL()
	ON_WM_TIMER()
	ON_WM_SIZE()
  ON_WM_PAINT()
	//}}AFX_MSG_MAP
	ON_COMMAND(ID_EDIT_SELECT_ALL, OnEditSelectAll)
	ON_UPDATE_COMMAND_UI(ID_EDIT_SELECT_ALL, OnUpdateEditSelectAll)	
END_MESSAGE_MAP()

CString CHexEditCtrl2::m_strWindowClass;
CCriticalSection CHexEditCtrl2::_critSect;

CHexEditCtrl2::CHexEditCtrl2()
{	
	_critSect.Lock();
	if ( m_strWindowClass.IsEmpty())
		m_strWindowClass = AfxRegisterWndClass ( CS_DBLCLKS, ::LoadCursor(0, IDC_IBEAM) );
	_critSect.Unlock();

	m_selStart = m_selEnd = -1;
	m_editPos = m_viewPos = 0;
	m_editMode = EDIT_BYTES | EDIT_INSERT;
	m_bMouseDown = m_bMouseMove = false;
	m_bTimer = false;
	m_dataModified = false;
	m_dwStartAddr = 0;

  m_digitsInData = 2;
  m_digitsInAddress = 4;
  m_showAddress = 1;
  m_showAscii   = 1;
  m_columns     = 8;
  m_fontHeight  = 14;
  m_allowChangeSize = FALSE;
}


/////////////////////////////////////////////////////////////////////////////
// CHexEditCtrl2::~CHexEditCtrl - Destructor

CHexEditCtrl2::~CHexEditCtrl2()
{
	if ( LPCVARIANT(m_data)->vt == (VT_ARRAY | VT_UI1))
		m_data.Detach();
}


/////////////////////////////////////////////////////////////////////////////
// CHexEditCtrl2::OnDraw - Drawing function

void CHexEditCtrl2::OnPaint() 
{
	CPaintDC pdc(this); // device context for painting

	CRect rc;
	GetClientRect(rc);
  OnDraw(&pdc,rc,rc);
}

void CHexEditCtrl2::OnDraw(
			CDC* pdc, const CRect& /*rcBounds*/, const CRect& rcInvalid)
{
	if ( rcInvalid.IsRectEmpty() )
		return;

	if ( LPCVARIANT(m_data)->vt != (VT_ARRAY | VT_UI1))
	{
	    // Paint the background using the BackColor property when no data set
		CBrush bkBrush(GetSysColor(COLOR_WINDOW));
	    pdc->FillRect(rcInvalid, &bkBrush);
		return;
	}

	CRect rc;
	GetClientRect(rc);

	CDC	dc;
	dc.CreateCompatibleDC(pdc);

	CBitmap bm;
	bm.CreateCompatibleBitmap(pdc, rc.Width(), rc.Height());
	dc.SelectObject(bm);

	// paint half-letter-wide rect at the left of the text
	CRect rc1 ( 0, rcInvalid.top, m_cellSize.cx/2, rcInvalid.bottom );
	CBrush bkBrush(GetSysColor(COLOR_WINDOW));
    dc.FillRect(rc1, &bkBrush);

	CFont font;
	font.CreateFont ( m_fontHeight, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN, 0 );
	CFont* oldFont = dc.SelectObject ( &font );

	dc.SetBoundsRect(&rc, DCB_DISABLE);

	CString strText;
	int nAddr = m_viewPos*(m_digitsInData/2);
	BYTE* buf;
	m_data.AccessData((void**)&buf);

	for ( int i = 0; i < m_charCountWindow.cy; i++ )
		// draw line
	{
		if ( m_showAddress )
		{
			// draw address field
			if (DWORD(nAddr) <= m_data.GetOneDimSize() /*+ m_columns*(m_digitsInData/2)*/)
				strText.Format ( _T("%0*X  "), m_digitsInAddress, nAddr+m_dwStartAddr );
			else
				strText.Format ( _T("%*c  "), m_digitsInAddress, ' ' );
			dc.SetTextColor(RGB_BLACK);
			dc.SetBkColor(GetSysColor(COLOR_WINDOW));
			TextOutWithCheck ( &dc, rcInvalid, -m_nHorzScroll*m_cellSize.cx+m_cellSize.cx/2, i*m_cellSize.cy, strText );
		}
		for ( int j = 0; j < m_columns; j++ )
		{
			// draw hex data
			int dwPos = j+i*m_columns+m_viewPos;
			if ( dwPos >= m_selStart && dwPos <= m_selEnd)
			{
				// selected text colors
				dc.SetBkColor(::GetSysColor ( COLOR_HIGHLIGHT ));
				dc.SetTextColor(::GetSysColor ( COLOR_HIGHLIGHTTEXT ));
			}
			else
			{
				// normal text colors
				dc.SetTextColor(RGB_BLACK);
				dc.SetBkColor(GetSysColor(COLOR_WINDOW));
			}
			
			if ( DWORD(dwPos) < m_data.GetOneDimSize()/(m_digitsInData/2))
			{
				switch (m_digitsInData)
				{
				case 2:
					strText.Format ( _T("%02X "), buf[dwPos]);
					break;
				case 4:
					strText.Format ( _T("%04X "), *(WORD*)(buf+dwPos*2));
					break;
				case 8:
					strText.Format ( _T("%08X "), *(DWORD*)(buf+dwPos*4));
					break;
				default:
					ASSERT(0);
				}

				TextOutWithCheck ( &dc, rcInvalid, (m_addrMargin+j*(m_digitsInData+1)-m_nHorzScroll)*m_cellSize.cx+m_cellSize.cx/2, 
					i*m_cellSize.cy, strText );
				if ( m_bRealShowAscii )
				{
					// draw ascii data
					ASSERT ( m_digitsInData == 2 );
					strText = isprint ( buf[dwPos] ) ? buf[dwPos] : '.';
					TextOutWithCheck ( &dc, rcInvalid, (m_asciiMargin+j-m_nHorzScroll)*m_cellSize.cx+m_cellSize.cx/2, i*m_cellSize.cy, strText );
				}
			}
			else // if ( DWORD(dwPos)
			{
				// if the last line has less than m_columns numbers, fill it with spaces
				dc.SetTextColor(RGB_BLACK);
				dc.SetBkColor(GetSysColor(COLOR_WINDOW));
				strText.Format ( _T("%*c "), m_digitsInData, ' ' );
				TextOutWithCheck ( &dc, rcInvalid, (m_addrMargin+j*(m_digitsInData+1)-m_nHorzScroll)*m_cellSize.cx+m_cellSize.cx/2, i*m_cellSize.cy, strText );
				if ( m_bRealShowAscii )
				{
					ASSERT ( m_digitsInData == 2 );
					strText = ' ';
					TextOutWithCheck ( &dc, rcInvalid, (m_asciiMargin+j-m_nHorzScroll)*m_cellSize.cx+m_cellSize.cx/2, i*m_cellSize.cy, strText );
				}
			}
		}

		dc.SetTextColor(RGB_BLACK);
		dc.SetBkColor(GetSysColor(COLOR_WINDOW));

		if ( m_bRealShowAscii )
		{
			// draw space between hex and ascii
			strText = ' ';
			TextOutWithCheck ( &dc, rcInvalid, (m_asciiMargin-m_nHorzScroll-1)*m_cellSize.cx+m_cellSize.cx/2, i*m_cellSize.cy, strText );
		}		

		// draw extra spaces at the end of line
		dc.SetTextColor(RGB_BLACK);
		dc.SetBkColor(GetSysColor(COLOR_WINDOW));
		if ( m_charCountView.cx < m_charCountWindow.cx )
			strText.Format(_T("%*c  "), m_charCountWindow.cx-m_charCountView.cx+1, ' ' );
		else
			strText = _T("  ");
		TextOutWithCheck ( &dc, rcInvalid, (m_asciiMargin + (m_bRealShowAscii?m_columns:0) -m_nHorzScroll)*m_cellSize.cx+m_cellSize.cx/2, i*m_cellSize.cy, strText );
		nAddr += m_columns*(m_digitsInData/2);
/*		if ( DWORD(nAddr) >= m_data.GetOneDimSize() )
			break;*/
	}
	m_data.UnaccessData();

	// fill the rest of the window with spaces
	strText.Format ( _T("%*c "), m_charCountWindow.cx, ' ' );
	TextOutWithCheck ( &dc, rcInvalid, m_cellSize.cx/2, m_charCountWindow.cy*m_cellSize.cy, strText );
	dc.SelectObject ( oldFont );

	pdc->BitBlt(0, 0, rc.Width(), rc.Height(), &dc, 0, 0, SRCCOPY);
}


/////////////////////////////////////////////////////////////////////////////
// CHexEditCtrl properties and methods

void CHexEditCtrl2::ShowAddress(BOOL showAddress) 
{
  m_showAddress = showAddress;
	if ( LPCVARIANT(m_data)->vt == (VT_ARRAY | VT_UI1) )
	{
		// do following only if m_data has been set 
		m_nHorzScroll = 0;
    RecalcLayout();
		Invalidate();
	}	
}

void CHexEditCtrl2::ShowAscii(BOOL showAscii) 
{
  m_showAscii = showAscii;
	if ( m_digitsInData == 2 )
	{
		m_nEditDigit = 0;
		if ( !m_showAscii )
			m_editMode |= EDIT_BYTES;
		if ( LPCVARIANT(m_data)->vt == (VT_ARRAY | VT_UI1) )
		{
			// do following only if m_data has been set 
			m_nHorzScroll = 0;
			RecalcLayout();
			ChangeEditPos(0,0);
			Invalidate();
		}	
	}
}

short CHexEditCtrl2::GetColumns() 
{
	return m_columns;
}

void CHexEditCtrl2::SetColumns(short nNewValue) 
{
	if ( nNewValue < 0 )
	{
		TRACE ("Value must be non-negative");
		return;
	}
	m_columns = nNewValue;
	if ( LPCVARIANT(m_data)->vt == (VT_ARRAY | VT_UI1) )
	{
		// do following only if m_data has been set 
		m_nHorzScroll = 0;
		RecalcLayout();
		Invalidate();
	}	
}

SCODE CHexEditCtrl2::SetData(char* pszData, long iSize, long dwStartAddr) 
{
  COleSafeArray Data;
  VARIANT FAR * pData = &Data;
  SAFEARRAYBOUND rgsabound;
	rgsabound.cElements = iSize;
	rgsabound.lLbound = 0;
	Data.Create(VT_UI1, 1, &rgsabound);		// Create doesn't assert on zero length

	void* buf;
	Data.AccessData(&buf);
  memcpy(buf,pszData,iSize);	
	Data.UnaccessData();

	if ( pData->vt != (VT_ARRAY | VT_UI1) || ::SafeArrayGetDim(pData->parray) != 1)
	{
		// only 1-dimension array of bytes can be set
		return E_INVALIDARG;
	}
	m_data.Attach ( *pData );

	if ( m_data.GetOneDimSize() >= 0x80000000 )
	{
		m_data.Detach();
		return E_OUTOFMEMORY;
	}

	m_dwStartAddr = dwStartAddr;
	m_nEditDigit = 0;
	m_selStart = m_selEnd = -1;
	m_editPos = m_viewPos = m_nHorzScroll = 0;
	m_editMode |= EDIT_BYTES;
	m_dataModified = false;
	
  RecalcLayout();
	Invalidate();
	return S_OK;
}

short CHexEditCtrl2::GetFontHeight() 
{
	return m_fontHeight;
}

void CHexEditCtrl2::SetFontHeight(short nNewValue) 
{
	if ( nNewValue < 8 )
	{
		TRACE ("Value must be greater than 7");
		return;
	}

	m_fontHeight = nNewValue;
	if ( LPCVARIANT(m_data)->vt == (VT_ARRAY | VT_UI1) )
	{
		// do following only if m_data has been set 
		m_nHorzScroll = 0;		
    RecalcLayout();
		Invalidate();
	}	
}

short CHexEditCtrl2::GetDigitsInAddress() 
{
	return m_digitsInAddress;
}

void CHexEditCtrl2::SetDigitsInAddress(short nNewValue) 
{
	if ( nNewValue != 4 && nNewValue != 8 )
	{
		TRACE ("Value must be 4 or 8");
		return;
	}

	m_digitsInAddress = nNewValue;
	if ( LPCVARIANT(m_data)->vt == (VT_ARRAY | VT_UI1) )
	{
		// do following only if m_data has been set 
		m_nHorzScroll = 0;
    RecalcLayout();
		Invalidate();
	}	
}

short CHexEditCtrl2::GetDigitsInData() 
{
	return m_digitsInData;
}

void CHexEditCtrl2::SetDigitsInData(short nNewValue) 
{
	if ( nNewValue != 2 && nNewValue != 4 && nNewValue != 8 )
	{
		TRACE ("Value must be 2, 4 or 8");
		return;
	}
	m_digitsInData = nNewValue;
	m_nEditDigit = 0;
	m_selStart = m_selEnd = -1;
	m_editPos = m_viewPos = m_nHorzScroll = 0;
	m_editMode |= EDIT_BYTES;
	if ( LPCVARIANT(m_data)->vt == (VT_ARRAY | VT_UI1) )
	{
		// do following only if m_data has been set 
    RecalcLayout();
		Invalidate();
	}	
}

void CHexEditCtrl2::AllowChangeSize(BOOL allowChangeSize) 
{	
  m_allowChangeSize = allowChangeSize;
}

void CHexEditCtrl2::DataModified(BOOL dataModified) 
{
  m_dataModified = dataModified;
}


/////////////////////////////////////////////////////////////////////////////
// CHexEditCtrl message handlers

BOOL CHexEditCtrl2::PreCreateWindow(CREATESTRUCT& cs) 
{
	cs.lpszClass = m_strWindowClass;
	return CWnd::PreCreateWindow(cs);
}

void CHexEditCtrl2::OnKillFocus(CWnd* pNewWnd) 
{
	CWnd::OnKillFocus(pNewWnd);

	if ( LPCVARIANT(m_data)->vt != (VT_ARRAY | VT_UI1) )
		return;
	DestroyCaret ();
}

void CHexEditCtrl2::OnSetFocus(CWnd* pOldWnd) 
{
	CWnd::OnSetFocus(pOldWnd);
	
	if ( LPCVARIANT(m_data)->vt != (VT_ARRAY | VT_UI1) )
		return;
	CreateSolidCaret ( (m_editMode & EDIT_INSERT) ? 0:m_cellSize.cx, 
		m_cellSize.cy );
	PlaceCaret();
	if ( !m_bMouseDown )
		ShowCaret();
}

void CHexEditCtrl2::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	BOOL bShift = ::GetKeyState(VK_SHIFT) & 0x80000000;
	BOOL bControl = ::GetKeyState(VK_CONTROL) & 0x80000000;

	if ( nChar == VK_TAB )
	{
		CWnd* pParent = GetParentOwner();
		if ( !pParent ) return;
		if ( bShift && !bControl )
		{
			::SendMessage(pParent->m_hWnd, WM_NEXTDLGCTL, 1, 0);
			return;
		}
		else if ( !bControl && !bShift )
		{
			::SendMessage(pParent->m_hWnd, WM_NEXTDLGCTL, 0, 0);
			return;
		}
	}

	if ( LPCVARIANT(m_data)->vt != (VT_ARRAY | VT_UI1) )
		return;
	
	if ( bShift && !bControl )
	{
		int prevEditPos = m_editPos;
		switch ( nChar )
			// SHIFT+arrows - modify selection
		{
		case VK_LEFT:
			ChangeEditPos ( -1,  0 );
			break;
		case VK_RIGHT:
			ChangeEditPos ( 1, 0 );
			break;
		case VK_UP:
			ChangeEditPos ( 0, -1 );
			break;
		case VK_DOWN:
			ChangeEditPos ( 0, 1 );
			break;
		case VK_PRIOR:
			ChangeEditPos ( 0, -m_charCountWindow.cy );
			break;
		case VK_NEXT:
			ChangeEditPos ( 0, m_charCountWindow.cy );
			break;
		case VK_HOME:
			if ( m_editMode & EDIT_BYTES )
				m_nHorzScroll = 0;
			if ( bControl )
				// select to the start of data
			{
				m_editPos = 0;
				ChangeEditPos ( 0, 0 );
			}
			else	// select to the beginning of the line
				ChangeEditPos ( -(m_editPos % m_columns),  0 );
			break;
		case VK_END:
			if ( bControl )
				// select to the end of data
			{
				m_editPos = m_data.GetOneDimSize()/(m_digitsInData/2);
				ChangeEditPos ( 0, 0 );
			}
			else	// select to the end of the line
				ChangeEditPos ( m_columns-(m_editPos % m_columns),  0 );
			break;
		case VK_INSERT:
			OnEditPaste();
			return;
		case VK_DELETE:
			OnEditCut();
			return;
		default:
			CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
			return;
		}
		// recalc selection margins
		if ( IsSelectionEmpty() )
		{
			if ( m_editPos < prevEditPos )
			{
				m_selStart = m_editPos;
				m_selEnd = prevEditPos-1;
			}
			else if ( m_editPos > prevEditPos )
			{
				m_selStart = prevEditPos;
				m_selEnd = m_editPos-1;
			}
		}
		else
		{
			if ( prevEditPos-1 == m_selEnd )
				m_selEnd = m_editPos-1;
			else
				m_selStart = m_editPos;
			if ( m_selStart == m_selEnd+1 )
				ClearSelection();
		}
		Invalidate();
	}
	else
	{
		if ( bControl && !bShift)
		{
			switch ( nChar )
			{
			case VK_HOME:
				m_editPos = 0;
				ChangeEditPos ( 0, 0 );
				break;
			case VK_END:
				m_editPos = m_data.GetOneDimSize();
				ChangeEditPos ( 0, 0 );
				break;
			case VK_INSERT:
				OnEditCopy();
				break;
			case 'A':
				OnEditSelectAll();
				break;
			case VK_TAB:	
				if ( m_digitsInData == 2 && m_bRealShowAscii )
				{	// switch hex/ascii
					m_editMode ^= EDIT_BYTES;
					ChangeEditPos(0,0);		// update scrollbars and caret pos
				}
				break;
			default:
				CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
				break;
			}
		}
		else if ( !bControl && !bShift )
		{
			switch ( nChar )
			{
			case VK_LEFT:
				ChangeEditPos ( -1,  0 );
				break;
			case VK_RIGHT:
				ChangeEditPos ( 1, 0 );
				break;
			case VK_UP:
				ChangeEditPos ( 0, -1 );
				break;
			case VK_DOWN:
				ChangeEditPos ( 0, 1 );
				break;
			case VK_PRIOR:
				ChangeEditPos ( 0, -m_charCountWindow.cy );
				break;
			case VK_NEXT:
				ChangeEditPos ( 0, m_charCountWindow.cy );
				break;
			case VK_HOME:
				if ( m_editMode & EDIT_BYTES )
					m_nHorzScroll = 0;
				ChangeEditPos ( -(m_editPos % m_columns),  0 );
				break;
			case VK_END:	// todo???: place caret at the end
				ChangeEditPos ( m_columns-(m_editPos % m_columns)-1,  0 );
				break;
			case VK_BACK:
				if ( (m_editMode & EDIT_INSERT) || m_allowChangeSize )
				{
					if ( IsSelectionEmpty() )
					{
						if ( m_editPos > 0 )
						{
							ChangeEditPos ( -1,  0, true );
							DeleteData ( m_editPos );
							m_dataModified = true;
						}
					}
					else
						DeleteSelection();
					Invalidate();
					PlaceCaret();
				}
				break;
			case VK_DELETE:
				if ( (m_editMode & EDIT_INSERT) || m_allowChangeSize )
				{
					if ( IsSelectionEmpty() )
					{
						if ( (DWORD)m_editPos < m_data.GetOneDimSize() )
						{
							DeleteData ( m_editPos );
							ChangeEditPos ( 0,  0, true );
							m_dataModified = true;
						}
					}
					else
					{
						DeleteSelection();
						Invalidate();
						PlaceCaret();
					}
				}
				else // if !EDIT_INSERT
				{
					if ( !IsSelectionEmpty() )
					{
						// zero selected bytes
						BYTE* buf;
						m_data.AccessData((void**)&buf);
						memset ( buf+m_selStart*(m_digitsInData/2), 0, (m_selEnd-m_selStart+1)*(m_digitsInData/2));
						m_data.UnaccessData();
						ClearSelection();
					}
				}
				break;
			case VK_INSERT:
				m_editMode ^= EDIT_INSERT;
				CreateSolidCaret ( (m_editMode & EDIT_INSERT) ? 0:m_cellSize.cx, 
					m_cellSize.cy );
				ShowCaret();
				PlaceCaret();
				break;
			default:
				CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
				return;
			}

			if ( !IsSelectionEmpty() )
			{
				ClearSelection();
				Invalidate();
			}
		}
	}
}

void CHexEditCtrl2::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if ( LPCVARIANT(m_data)->vt != (VT_ARRAY | VT_UI1) )
		return;
	if ( m_editMode & EDIT_BYTES )
	{
		if((nChar >= '0' && nChar <= '9') || (nChar >= 'a' && nChar <= 'f') || (nChar >= 'A' && nChar <= 'F'))
		{
			UINT b = nChar - '0';
			if(b > 9)
			{
				if (b <= 'F' - '0')
					b = 10 + nChar - 'A';
				else
					b = 10 + nChar - 'a';
			}
			UINT mask = 0xFUL << (( m_digitsInData - m_nEditDigit - 1 )*4);

			if ( !EnterNumber())
				return;

			BYTE* buf;
			DWORD bufAddr = m_editPos*(m_digitsInData/2);
			m_data.AccessData((void**)&buf);
			*(DWORD*)(buf+bufAddr) = *(DWORD*)(buf+bufAddr) & ~mask | (b << (( m_digitsInData - m_nEditDigit - 1 )*4));
			m_data.UnaccessData();
			
			m_nEditDigit++;
			if (NormalizeEditPos())		
				Invalidate();			// cursor was outside visible area
			InvalidateEditRect ( m_editPos );
			if ( m_nEditDigit == m_digitsInData )
				ChangeEditPos(1, 0, false);
			else
			{
//				NormalizeEditPos();
//				Invalidate();
				UpdateScrollBars();
				PlaceCaret();
			}
		}	
		else
			CWnd::OnChar(nChar, nRepCnt, nFlags);
	}
	else	// EDIT_ASCII
	{
		if ( nChar >= ' ' )
		{
			if ( !EnterNumber())
				return;

			BYTE* buf;
			m_data.AccessData((void**)&buf);
			buf[m_editPos] = BYTE(nChar);
			m_data.UnaccessData();
			if (NormalizeEditPos())		
				Invalidate();			// cursor was outside visible area
			else
				InvalidateEditRect ( m_editPos );
			ChangeEditPos(1, 0, false);
		}
	}
}

UINT CHexEditCtrl2::OnGetDlgCode() 
{
//	if ( LPCVARIANT(m_data)->vt == (VT_ARRAY | VT_UI1) )
	return CWnd::OnGetDlgCode() | DLGC_WANTARROWS | DLGC_WANTCHARS | DLGC_WANTTAB;
//	else
//	return CWnd::OnGetDlgCode() | DLGC_WANTARROWS | DLGC_WANTCHARS;
}

void CHexEditCtrl2::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if ( LPCVARIANT(m_data)->vt != (VT_ARRAY | VT_UI1) )
		return;

	m_bMouseDown = true;

	if ( !IsSelectionEmpty() )
		ClearSelection();

	if ( nFlags & MK_SHIFT )
	{
		if ( DWORD(m_editPos*(m_digitsInData/2)) == m_data.GetOneDimSize())
			m_posMouseDown = m_editPos - 1;
		else
			m_posMouseDown = m_editPos;
		RecalcSelection(point);
		m_bMouseMove = true;
	}
	else
	{
		ChangeEditPos ( point );
		if ( DWORD(m_editPos*(m_digitsInData/2)) == m_data.GetOneDimSize())
			m_posMouseDown = m_editPos - 1;
		else
			m_posMouseDown = m_editPos;
	}
	SetCapture();
	HideCaret();
	CWnd::OnLButtonDown(nFlags, point);
}

void CHexEditCtrl2::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	if ( LPCVARIANT(m_data)->vt != (VT_ARRAY | VT_UI1) )
		return;

	ChangeEditPos ( point );
	
	// select the number under cursor if it isn't at the end of data
	if ( DWORD(m_editPos*(m_digitsInData/2)) != m_data.GetOneDimSize())
	{
		m_selStart = m_selEnd = m_editPos;
		m_nEditDigit = 0;
		InvalidateEditRect(m_editPos);
		m_editPos++;
	}

	PlaceCaret();
	m_bMouseDown = false;
	ReleaseCapture();

	CWnd::OnLButtonDblClk(nFlags, point);
}

void CHexEditCtrl2::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if ( LPCVARIANT(m_data)->vt != (VT_ARRAY | VT_UI1) )
		return;
	if ( m_bMouseDown )
	{
		if ( m_bMouseMove )
			RecalcSelection(point);
		ReleaseCapture();
		m_bMouseDown = false;
		m_bMouseMove = false;
		if ( m_bTimer )
		{
			KillTimer(ID_TIMER);
			m_bTimer = false;
		}

		// place caret just after the selection
		if ( !IsSelectionEmpty() )
		{
			if ( m_editPos == m_selEnd )
				m_editPos++;
			m_nEditDigit = 0;
		}
	}
	PlaceCaret();
	ShowCaret();
	CWnd::OnLButtonUp(nFlags, point);
}

void CHexEditCtrl2::OnMouseMove(UINT nFlags, CPoint point) 
{
	if ( LPCVARIANT(m_data)->vt != (VT_ARRAY | VT_UI1) )
		return;
	if ( m_bMouseDown )
	{
		m_bMouseMove = true;
		if ( !m_bTimer && !m_rcClient.PtInRect(point))
		{
			// mouse went outside the window, so we need to scroll even if mouse doesn't 
			// moving
			SetTimer ( ID_TIMER, 200, 0 );
			m_bTimer = true;
		}
		else if ( m_bTimer && m_rcClient.PtInRect(point))
		{
			// mouse is inside window, so we don't need the timer
			KillTimer ( ID_TIMER );
			m_bTimer = false;
		}
		m_prevMousePoint = point;
		RecalcSelection(point);
	}
	CWnd::OnMouseMove(nFlags, point);
}

void CHexEditCtrl2::OnVScroll(UINT nSBCode, UINT /*nPos*/, CScrollBar* /*pScrollBar*/) 
{
	int nPrevViewPos = m_viewPos;

	switch(nSBCode)
	{
	case SB_LINEDOWN:
		m_viewPos += m_columns;
		break;
	case SB_LINEUP:
		m_viewPos -= m_columns;
		break;
	case SB_PAGEDOWN:
		m_viewPos += m_columns*m_charCountWindow.cy;
		break;
	case SB_PAGEUP:
		m_viewPos -= m_columns*m_charCountWindow.cy;
		break;
	case SB_THUMBTRACK:
		SCROLLINFO si;

		si.cbSize = sizeof(si);
		GetScrollInfo ( SB_VERT, &si, SIF_TRACKPOS );
		m_viewPos = si.nTrackPos*m_columns;
		break;
	}

	if ( m_viewPos < 0 )
		m_viewPos = 0;
	DWORD dwDataLen = m_data.GetOneDimSize()/(m_digitsInData/2)/m_columns * m_columns;
	if ( DWORD(m_viewPos) > dwDataLen - m_columns*(m_charCountWindow.cy-1) )
		m_viewPos = dwDataLen - m_columns*(m_charCountWindow.cy-1);

	if ( m_viewPos != nPrevViewPos )
	{
		Invalidate();
		SetScrollPos ( SB_VERT, m_viewPos / m_columns );
		PlaceCaret();
	}
}

void CHexEditCtrl2::OnEditCut()
{
	if ( (m_editMode & EDIT_INSERT) || m_allowChangeSize )
	{
		if ( !IsSelectionEmpty() ) 
		{
			OnEditCopy();
			DeleteSelection();
			Invalidate();
		}
	}
}

void CHexEditCtrl2::OnEditCopy()
{
	if ( IsSelectionEmpty() ) return;

	if ( !OpenClipboard() )
		return;
	VERIFY(::EmptyClipboard());

		// size of selection in bytes
	int	dwLen = (m_selEnd-m_selStart+1)*(m_digitsInData/2);

		// alloc memory for "BinaryData" clipboard format
	HGLOBAL	hMemb = ::GlobalAlloc(GMEM_MOVEABLE|GMEM_DDESHARE|GMEM_ZEROINIT, dwLen+sizeof(DWORD));
		// alloc memory for CF_TEXT clipboard format
	HGLOBAL	hMema = ::GlobalAlloc(GMEM_MOVEABLE|GMEM_DDESHARE|GMEM_ZEROINIT, dwLen+1);
	
	ASSERT ( hMemb );
	ASSERT ( hMema );
	
	// copy binary
	BYTE* buf;
	LPBYTE	p = (BYTE*)::GlobalLock(hMemb);

		// first DWORD in BinaryData contains the length of data in bytes
	*(DWORD*) p = dwLen;
	p += sizeof(DWORD);

	m_data.AccessData ( (void**)&buf );
	memcpy(p, buf+m_selStart*(m_digitsInData/2), dwLen);

	::GlobalUnlock(hMemb);
	
	// copy text
	p = (BYTE*)::GlobalLock(hMema);
	memcpy(p, buf+m_selStart*(m_digitsInData/2), dwLen);
	p[dwLen] = 0;

	::GlobalUnlock(hMema);

	m_data.UnaccessData();

	VERIFY(::SetClipboardData((USHORT)RegisterClipboardFormat(_T("BinaryData")), hMemb));
	VERIFY(::SetClipboardData(CF_TEXT, hMema));
	::CloseClipboard();
}

void CHexEditCtrl2::OnEditPaste()
{
	BOOL bIsBinaryData = FALSE;
	HGLOBAL hmem = NULL;
	UINT hFormat = RegisterClipboardFormat(_T("BinaryData"));
	// we can paste CF_TEXT or BinaryData
	if (!::IsClipboardFormatAvailable((USHORT)hFormat) && !::IsClipboardFormatAvailable(CF_TEXT))
		return;
	
	VERIFY ( OpenClipboard() );
	if (::IsClipboardFormatAvailable((USHORT)hFormat))
	{
		hmem = ::GetClipboardData((USHORT)hFormat);
		bIsBinaryData = TRUE;
	}
	else if (::IsClipboardFormatAvailable(CF_TEXT))
	{
		hmem = ::GetClipboardData(CF_TEXT);
	}
	
	if(hmem)
	{
		LPBYTE	p = (BYTE*)::GlobalLock(hmem);
		DWORD	dwLen;
		if ( bIsBinaryData )
		{
			// first DWORD in BinaryData contains the length of data in bytes
			dwLen = *(DWORD*)p;
			p += sizeof(DWORD);
		}
		else
			dwLen = ::GlobalSize(hmem)-1;
		
		if ( dwLen > 0 )
		{
			if ( m_editMode & EDIT_INSERT )
			{
				DeleteSelection();
				InsertData ( m_editPos, (dwLen+m_digitsInData/2-1)/(m_digitsInData/2) );
			}
			else 
			{
				if ( !IsSelectionEmpty() )
				{
					m_editPos = m_selStart;
					if ( dwLen > ULONG(m_selEnd - m_selStart + 1) )
						dwLen = m_selEnd - m_selStart + 1;
					ClearSelection();
				}
				
				DWORD dwDataLen = m_data.GetOneDimSize();
				if ( m_editPos*(m_digitsInData/2)+dwLen > dwDataLen )
				{
					// need to add bytes at the end
					if (m_allowChangeSize)
						InsertData ( dwDataLen/(m_digitsInData/2), (dwLen - (dwDataLen-m_editPos*(m_digitsInData/2))+(m_digitsInData/2)-1)/(m_digitsInData/2) );
					else
						dwLen = dwDataLen - m_editPos*(m_digitsInData/2);
				}
			}
			
			if ( dwLen > 0 )
			{
				BYTE* buf;
				m_data.AccessData ( (void**)&buf );
				memcpy ( buf+m_editPos*(m_digitsInData/2), p, dwLen );
				m_data.UnaccessData();
				
				m_dataModified = true;
				Invalidate();
			}
		}
		::GlobalUnlock(hmem);
	}
	::CloseClipboard();
}

void CHexEditCtrl2::OnTimer(UINT nIDEvent) 
{
	// called when mouse went outside window during selection
	ASSERT ( m_bTimer );

	if ( nIDEvent == ID_TIMER )
	{
		RecalcSelection ( m_prevMousePoint );
	}
	else
		CWnd::OnTimer(nIDEvent);
}

void CHexEditCtrl2::OnContextMenu(CWnd*, CPoint point)
{
/*	if ( LPCVARIANT(m_data)->vt != (VT_ARRAY | VT_UI1) )
		return;
	{
		if (point.x == -1 && point.y == -1){
			//keystroke invocation
			CRect rect;
			GetClientRect(rect);
			ClientToScreen(rect);
			
			point = rect.TopLeft();
			point.Offset(5, 5);
		}
		
		CMenu menu;
		VERIFY(menu.LoadMenu(IDR_POPUP_HEX_EDIT_CTRL));
		
		CMenu* pPopup = menu.GetSubMenu(0);
		ASSERT(pPopup != NULL);
		CWnd* pWndPopupOwner = this;

		pPopup->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y,
			pWndPopupOwner);
	}*/
}


void CHexEditCtrl2::OnEditSelectAll()
{
	if ( m_data.GetOneDimSize() == 0 ) 
		return;
	m_editPos = m_selStart = 0;
	m_selEnd = m_data.GetOneDimSize()/(m_digitsInData/2)-1;
	ChangeEditPos (0, 0, true );	// place caret & repaint
}

void CHexEditCtrl2::OnUpdateEditSelectAll(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(m_data.GetOneDimSize() != 0);
}

void CHexEditCtrl2::OnUpdateEditCopy(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(!IsSelectionEmpty());
}

void CHexEditCtrl2::OnUpdateEditCut(CCmdUI* pCmdUI) 
{
	pCmdUI->Enable(!IsSelectionEmpty() && ((m_editMode & EDIT_INSERT) || m_allowChangeSize));
}

void CHexEditCtrl2::OnUpdateEditPaste(CCmdUI* pCmdUI) 
{
	COleDataObject	obj;
	if (obj.AttachClipboard())
		pCmdUI->Enable(obj.IsDataAvailable(CF_TEXT) || obj.IsDataAvailable((USHORT)RegisterClipboardFormat(_T("BinaryData"))));
	else
		pCmdUI->Enable(false);
}

void CHexEditCtrl2::OnHScroll(UINT nSBCode, UINT /*nPos*/, CScrollBar* /*pScrollBar*/) 
{
	int nPrevHorzScroll = m_nHorzScroll;
	switch(nSBCode)
	{
	case SB_LINELEFT:
		m_nHorzScroll--;
		break;
	case SB_PAGELEFT:
		m_nHorzScroll -= m_charCountWindow.cx;
		break;
	case SB_LINERIGHT:
		m_nHorzScroll++;
		break;
	case SB_PAGERIGHT:
		m_nHorzScroll += m_charCountWindow.cx;
		break;
	case SB_THUMBTRACK:
		SCROLLINFO si;

		si.cbSize = sizeof(si);
		GetScrollInfo ( SB_HORZ, &si, SIF_TRACKPOS );
		m_nHorzScroll = si.nTrackPos;
		break;
	}
	if ( m_nHorzScroll < 0 )
		m_nHorzScroll = 0;
	else if ( m_nHorzScroll > m_charCountView.cx - m_charCountWindow.cx )
		m_nHorzScroll = m_charCountView.cx - m_charCountWindow.cx;

	if ( nPrevHorzScroll != m_nHorzScroll )
	{
		Invalidate();
		SetScrollPos ( SB_HORZ, m_nHorzScroll );
		PlaceCaret();
	}
}


void CHexEditCtrl2::OnSize(UINT nType, int cx, int cy) 
{
	CWnd::OnSize(nType, cx, cy);
	
	if ( LPCVARIANT(m_data)->vt == (VT_ARRAY | VT_UI1) )
	{
		// do following only if m_data has been set 
		RecalcLayout();
		Invalidate();
	}
}

void CHexEditCtrl2::InvalidateEditRect(long nEditPos)
{
	CRect rcInvalid;
	long nPos = nEditPos - m_viewPos;
	ASSERT ( nPos >= 0 && nPos < m_columns*m_charCountWindow.cy );

	// invalidate rect of the number
	rcInvalid.left = (nPos % m_columns * (m_digitsInData+1) + m_addrMargin - m_nHorzScroll)*m_cellSize.cx+m_cellSize.cx/2;
	rcInvalid.top = nPos / m_columns * m_cellSize.cy;
	rcInvalid.right = rcInvalid.left + (m_digitsInData+1)*m_cellSize.cx;
	rcInvalid.bottom = rcInvalid.top + m_cellSize.cy;
	InvalidateRect(rcInvalid);

	if ( m_bRealShowAscii )
	{
		// invalidate rect of corresponding ASCII char
		rcInvalid.left = (nPos % m_columns + m_asciiMargin - m_nHorzScroll)*m_cellSize.cx+m_cellSize.cx/2;
		rcInvalid.top = nPos / m_columns * m_cellSize.cy;
		rcInvalid.right = rcInvalid.left + m_cellSize.cx;
		rcInvalid.bottom = rcInvalid.top + m_cellSize.cy;
		InvalidateRect(rcInvalid);
	}
}

void CHexEditCtrl2::DeleteSelection()
{
	if ( !IsSelectionEmpty())
	{
		DeleteData ( m_selStart, m_selEnd-m_selStart+1 );
		m_editPos = m_selStart;
		m_dataModified = true;
//		m_viewPos = m_editPos/m_columns * m_columns;
		ClearSelection();
		NormalizeEditPos();
		PlaceCaret();
	}
}

void CHexEditCtrl2::RecalcLayout()
{
	if ( m_hWnd == 0 ) return;		// invisible window

	if ( m_data.GetOneDimSize()+m_dwStartAddr > 0x10000 )
		m_digitsInAddress = 8;

	int nColumns = m_columns;
	CFont font;
	font.CreateFont ( m_fontHeight, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN, 0 );

	CDC* pdc = GetDC();
	ASSERT ( pdc );

	CFont* oldFont = pdc->SelectObject ( &font );

	// determine char size
	m_cellSize = pdc->GetTextExtent(_T("0"));
	pdc->LPtoDP ( &m_cellSize );
	pdc->SelectObject ( oldFont );
	ReleaseDC ( pdc );

	GetClientRect ( m_rcClient );

	// compute entire rect of the control, including scroll bars
	if (GetStyle() & WS_VSCROLL)
		m_rcClient.right += ::GetSystemMetrics(SM_CXVSCROLL);
	if (GetStyle() & WS_HSCROLL)
		m_rcClient.bottom += ::GetSystemMetrics(SM_CYHSCROLL);

	// before calculations
	bool bShowSbVert = false;	// need to show vertical scroll bar?
	bool bShowSbHorz = false;	// need to show horizontal scroll bar?

	// after calculations
	bool bShowSbVert2 = false;	
	bool bShowSbHorz2 = false;	

	m_bRealShowAscii = (m_digitsInData == 2 && m_showAscii);

	do
	{
		bShowSbVert = bShowSbVert2;
		bShowSbHorz = bShowSbHorz2;

		// first pass - compute params when scrollbars are hidden
		// next passes (0, 1, or 2) - recalulate params if client rect was shrunk after showing scrollbars
		m_charCountWindow.cx = (m_rcClient.Width() - m_cellSize.cx/2) / m_cellSize.cx;
		m_charCountWindow.cy = m_rcClient.Height() / m_cellSize.cy;
		
//		if ( m_digitsInData != 2 )
//			m_bRealShowAscii = false;
		if ( m_showAddress )
			m_addrMargin = m_digitsInAddress+2;
		else
			m_addrMargin = 0;
		
		if ( nColumns == 0 )
		{
			// auto columns
			if ( m_bRealShowAscii )
				m_columns = short((m_charCountWindow.cx - m_addrMargin - 1)/(m_digitsInData+2));
			else
				m_columns = short((m_charCountWindow.cx - m_addrMargin+1)/(m_digitsInData+1));
			if ( m_columns <= 0 )
				m_columns = 1;
		}
		m_asciiMargin = m_charCountView.cx = m_columns * (m_digitsInData+1) + m_addrMargin;
		if ( m_bRealShowAscii )
		{
			m_charCountView.cx += m_columns * (m_digitsInData/2) + 1;
			m_asciiMargin++;
		}
		else
			m_charCountView.cx--;
		m_charCountView.cy = m_data.GetOneDimSize() / (m_columns*(m_digitsInData/2)) + 1;

		if ( m_charCountView.cx > m_charCountWindow.cx && !bShowSbHorz )
		{
			m_rcClient.bottom -= ::GetSystemMetrics(SM_CYHSCROLL);
			bShowSbHorz2 = true;
		}
		if ( m_charCountView.cy > m_charCountWindow.cy && !bShowSbVert )
		{
			m_rcClient.right -= ::GetSystemMetrics(SM_CXVSCROLL);
			bShowSbVert2 = true;
		}
	} while ( bShowSbHorz != bShowSbHorz2 || bShowSbVert != bShowSbVert2 );

	if ( m_digitsInData != 2 )
		// rounding data length on (m_digitsInData/2)
		m_data.ResizeOneDim ( (m_data.GetOneDimSize()+(m_digitsInData/2)-1)/(m_digitsInData/2)*(m_digitsInData/2));

//	m_nHorzScroll = 0;
	m_viewPos = m_viewPos / m_columns * m_columns;
	NormalizeEditPos();
	UpdateScrollBars();

	if (!(GetStyle() & WS_VSCROLL))
		m_viewPos = 0;
}

void CHexEditCtrl2::PlaceCaret()
{
	if ( GetFocus()->m_hWnd == m_hWnd )	// does this window have focus?
	{
		POINT pt;
		
		if ( !IsSelectionEmpty() && m_editPos == m_selEnd+1 )
		{
			// place caret just after the selection
			if ( m_editMode & EDIT_BYTES )
			{
				pt.x = m_selEnd % m_columns * (m_digitsInData+1) + m_digitsInData + 1;
				if ( m_showAddress )
					pt.x += m_addrMargin;
			}
			else
				pt.x = m_asciiMargin + m_selEnd % m_columns + 1;
			
			pt.y = (m_selEnd - m_viewPos)/m_columns;
		}
		else
		{
			if ( m_editMode & EDIT_BYTES )
			{
				pt.x = m_editPos % m_columns * (m_digitsInData+1) + m_nEditDigit;
				if ( m_showAddress )
					pt.x += m_addrMargin;
			}
			else
				pt.x = m_asciiMargin + m_editPos % m_columns;
			
			pt.y = (m_editPos - m_viewPos)/m_columns;
		}
		pt.x = (pt.x - m_nHorzScroll)*m_cellSize.cx+m_cellSize.cx/2-1;

		pt.y *= m_cellSize.cy;
		SetCaretPos ( pt );
	}
}

void CHexEditCtrl2::ChangeEditPos(long dx, long dy, bool bRepaint /* = false */)
{
	m_nEditDigit = 0;
	m_editPos += dy*m_columns + dx;
	if ( NormalizeEditPos())
		bRepaint = true;

	if ( UpdateScrollBars ())
		bRepaint = true;

	if ( bRepaint )
		Invalidate();
	PlaceCaret();
}

void CHexEditCtrl2::ChangeEditPos(CPoint pt)
{
	pt.x = (pt.x - m_cellSize.cx/2) / m_cellSize.cx;
	pt.y /= m_cellSize.cy;

	pt.x += m_nHorzScroll;

	if ( pt.x >= m_asciiMargin && m_bRealShowAscii && !m_bMouseMove || 
		m_bMouseMove && !(m_editMode & EDIT_BYTES))	
		// click in the ascii field or extending selection in ascii field
		
		/* if selection was started in ascii, we never shouldn't switch 
		   to hex field until selection is finished
		   The same, when selection started in hex field
		 */
	{
		if ( pt.x < m_asciiMargin )
			pt.x = m_asciiMargin;
		else
		if ( pt.x >= m_asciiMargin + m_columns*m_digitsInData/2 )
			pt.x = m_asciiMargin + m_columns*m_digitsInData/2 - 1;
		m_editPos = m_viewPos + (pt.x-m_asciiMargin) + pt.y * m_columns;
		m_editMode &= ~EDIT_BYTES;
	}
	else
	{
		m_editMode |= EDIT_BYTES;
		if ( pt.x >= m_asciiMargin )
			pt.x = m_asciiMargin - 1;
		pt.x -= m_addrMargin;
		if ( pt.x < 0 )	// clicked in address area
			pt.x = 0;
		if ( pt.x >= m_columns*(m_digitsInData+1))
			pt.x = (m_columns-1)*(m_digitsInData+1);
		
		m_nEditDigit = pt.x % (m_digitsInData+1);
		if ( m_nEditDigit == m_digitsInData )
		{
			m_nEditDigit = m_digitsInData-1;
		}
		m_editPos = m_viewPos + pt.x / (m_digitsInData+1) + pt.y * m_columns;
	}

	NormalizeEditPos();
	UpdateScrollBars();
}

bool CHexEditCtrl2::NormalizeEditPos()
{
	bool bRepaint = false;
	DWORD dwDataSize = m_data.GetOneDimSize()/(m_digitsInData/2);

	if ( m_editPos < 0 )
		m_editPos = 0;
	else if ( DWORD(m_editPos) >= dwDataSize )
	{
		m_editPos = dwDataSize;
		m_nEditDigit = 0;
	}

	// change m_viewPos if m_editPos is moved out of the visible area
	if ( m_viewPos > m_editPos )
	{
		m_viewPos = m_editPos / m_columns * m_columns;
		bRepaint = true;
	}
	else if ( m_viewPos+m_columns*m_charCountWindow.cy <= m_editPos )
	{
		m_viewPos = (m_editPos / m_columns - m_charCountWindow.cy + 1) * m_columns;
		bRepaint = true;
	}

	// if m_viewPos is too near to the end of data, decrease m_viewPos so entire page is displayed
	// (this may happen after deleting large selection or changing properties)
	if ( DWORD(m_viewPos) > m_data.GetOneDimSize() / (m_digitsInData/2) - m_columns*(m_charCountWindow.cy-1))
	{
		m_viewPos = m_data.GetOneDimSize() / (m_digitsInData/2) / m_columns * m_columns - m_columns*(m_charCountWindow.cy-1);
		if ( m_viewPos < 0 ) m_viewPos = 0;
	}

	int nPosX;		// x coordinate of caret in view
	if ( m_editMode & EDIT_BYTES )
		nPosX = m_addrMargin + m_editPos % m_columns * (m_digitsInData+1);
	else	// EDIT_ASCII
		nPosX = m_asciiMargin + m_editPos % m_columns;
	
	if ( nPosX < m_nHorzScroll )
	{
		m_nHorzScroll = nPosX;
		bRepaint = true;
	}
	else
	{
		if ( m_editMode & EDIT_BYTES ) 
			nPosX += m_digitsInData;	// to make entire number visible
		else
			nPosX++;
		if ( nPosX-m_nHorzScroll >= m_charCountWindow.cx )
		{
			m_nHorzScroll = nPosX - m_charCountWindow.cx;
			bRepaint = true;
		}
	}
	return bRepaint;
}

void CHexEditCtrl2::InsertData(DWORD dwPos, DWORD dwCount/*=1*/)
{
	// convert to bytes
	dwPos *= (m_digitsInData/2);
	dwCount *= (m_digitsInData/2);

	DWORD dwArrSize = m_data.GetOneDimSize();
	ASSERT ( dwCount > 0 );
	ASSERT ( dwPos <= dwArrSize );

	if ( dwArrSize+dwCount <= dwArrSize || dwArrSize+dwCount >= 0x80000000 )
	{
		// overflow		
		return;
	}

	m_data.ResizeOneDim ( dwArrSize + dwCount );

	if ( dwPos != dwArrSize )
	{
		BYTE* buf;
		m_data.AccessData((void**)&buf);

		memmove ( buf+dwPos+dwCount, buf+dwPos, dwArrSize-dwPos );
		memset ( buf+dwPos, 0, dwCount );

		m_data.UnaccessData();
	}
	RecalcLayout();
}

void CHexEditCtrl2::DeleteData(DWORD dwPos, DWORD dwCount /*=1*/)
{
	// convert to bytes
	dwPos *= (m_digitsInData/2);
	dwCount *= (m_digitsInData/2);

	DWORD dwArrSize = m_data.GetOneDimSize();
	ASSERT ( dwCount > 0 );
	ASSERT ( dwPos < dwArrSize );

	if ( dwPos != dwArrSize-1 )
	{
		BYTE* buf;
		m_data.AccessData((void**)&buf);

		memmove ( buf+dwPos, buf+dwPos+dwCount, dwArrSize-dwPos-dwCount );

		m_data.UnaccessData();
	}

	m_data.ResizeOneDim ( dwArrSize - dwCount );
	RecalcLayout();
}

bool CHexEditCtrl2::UpdateScrollBars()
{
	bool bRepaint = false;
	SCROLLINFO si, prevSI;

	si.cbSize = prevSI.cbSize = sizeof(SCROLLINFO);
	si.fMask = SIF_ALL;
	si.nMin = 0;
	si.nMax = m_charCountView.cy - 1;
	si.nPage = m_charCountWindow.cy;
	si.nPos = (m_viewPos+m_columns-1) / m_columns;

	if ( !bRepaint && ( !GetScrollInfo(SB_VERT, &prevSI, SIF_POS ) || si.nPos != prevSI.nPos ))
		// if scrollbar is about to show or its position changed, the control needs repainting
		bRepaint = true;

	if(si.nMax >= int(si.nPage))
	{
		ShowScrollBar(SB_VERT);
	}
	else
	{
		ShowScrollBar(SB_VERT, FALSE);
	}
	VERIFY(SetScrollInfo(SB_VERT, &si, TRUE));

	si.fMask = SIF_ALL;
	si.nMin = 0;
	si.nMax = m_charCountView.cx-1;
	si.nPage = m_charCountWindow.cx;
	si.nPos = m_nHorzScroll;

	if ( si.nMax > (int)si.nPage && si.nPos+int(si.nPage) > si.nMax )
		si.nPos = m_nHorzScroll = si.nMax - si.nPage + 1;
	if ( !bRepaint && ( !GetScrollInfo(SB_HORZ, &prevSI, SIF_POS ) || si.nPos != prevSI.nPos ))
		// if scrollbar is about to show or its position changed, the control needs repainting
		bRepaint = true;

	if(si.nMax >= (int)si.nPage )
	{
		ShowScrollBar(SB_HORZ);
	}
	else
	{
		ShowScrollBar(SB_HORZ, FALSE);
	}

	VERIFY(SetScrollInfo(SB_HORZ, &si, TRUE));
	return bRepaint;
}

inline void CHexEditCtrl2::ClearSelection()
{
	m_selStart = m_selEnd = -1;
	Invalidate();
}

inline bool CHexEditCtrl2::IsSelectionEmpty()
{
	return ( m_selStart == -1 );
}

void CHexEditCtrl2::RecalcSelection(CPoint point)
{
	if ( m_data.GetOneDimSize() == 0 )
		return;
	if ( m_bMouseDown )
	{
		int nPrevSelStart = m_selStart, nPrevSelEnd = m_selEnd;

		ChangeEditPos ( point );
		if ( m_posMouseDown < m_editPos )
		{
			if ( DWORD(m_editPos*(m_digitsInData/2)) == m_data.GetOneDimSize())
				m_editPos--;
			m_selStart = m_posMouseDown; 
			m_selEnd = m_editPos;
			m_editPos = m_selEnd;
			m_nEditDigit = 0;
		}
		else
		{
			m_selStart = m_editPos;
			m_selEnd = m_posMouseDown; 
			m_editPos = m_selStart;
			m_nEditDigit = 0;
		}
		if ( nPrevSelStart != m_selStart || nPrevSelEnd != m_selEnd )
			Invalidate();
	}
}


void CHexEditCtrl2::TextOutWithCheck(CDC *pdc, const CRect &rcInvalid, int x, int y, CString &strText)
{
	CRect rcText ( x, y, x+strText.GetLength()*m_cellSize.cx, y+m_cellSize.cy );

	if ( !((rcInvalid & rcText).IsRectEmpty()) )
		pdc->TextOut ( x, y, strText );
}

bool CHexEditCtrl2::EnterNumber()
{
	if ( !IsSelectionEmpty())
	{
		if ( (m_editMode & EDIT_INSERT) || m_allowChangeSize )
		{
			// delete current selection and insert 1 number
			m_editPos = m_selStart;
			DeleteSelection();
			InsertData ( m_editPos );
			Invalidate();
		}
		else
		{
			ClearSelection();
		}
	}
	else	// is m_editPos at the end?
		if ( DWORD(m_editPos)*(m_digitsInData/2) == m_data.GetOneDimSize())
		{
			if ( (m_editMode & EDIT_INSERT) || m_allowChangeSize )
			{
				InsertData ( m_editPos );
				if ( m_editPos % m_columns != m_columns-1)
					InvalidateEditRect (m_editPos);
				else
					Invalidate();	// we need to add new line
			}
			else
				return false;
		}
		else if	((m_editMode & EDIT_INSERT) && m_nEditDigit == 0 )
			// insert 1 number
		{
			InsertData ( m_editPos );
			Invalidate();
		}
	m_dataModified = true;
	return true;
}




	  