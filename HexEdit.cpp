// HexEdit.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "HexEdit.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCustomEdit

CCustomEdit::CCustomEdit()
{
	m_bHex = TRUE;
	m_bLock= FALSE;
}

CCustomEdit::~CCustomEdit()
{
}


BEGIN_MESSAGE_MAP(CCustomEdit, CEdit)
	//{{AFX_MSG_MAP(CCustomEdit)
	ON_WM_CHAR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCustomEdit message handlers

void CCustomEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (m_bHex)
	{
		if (nChar>='a' && nChar<='f')	
			nChar = (nChar-'a')+'A';
		if (nChar == 8 || (nChar >= '0' && nChar <= '9') || (nChar >= 'A' && nChar <= 'F') && !m_bLock) 
			CEdit::OnChar(nChar, nRepCnt, nFlags);
	}
	else 
      if (!m_bLock)
		CEdit::OnChar(nChar, nRepCnt, nFlags);
}


