// ListBase.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "ListBase.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CListBase

CListBase::CListBase()
{
}

CListBase::~CListBase()
{
}


BEGIN_MESSAGE_MAP(CListBase, CListCtrl)
	//{{AFX_MSG_MAP(CListBase)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CListBase message handlers

BOOL CListBase::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult) 
{
    if( wParam==0 && ((NMHDR*)lParam)->code == NM_RCLICK)
    {
        POINT Point;
        GetCursorPos (&Point);
        ScreenToClient(&Point);
        
        HDHITTESTINFO HitTest;
       
        //Offset of right scrolling  
        HitTest.pt.x = Point.x+ GetScrollPos(SB_HORZ); //Offset of right scrolling
        HitTest.pt.y = Point.y;
        
        //Send the Hit Test Message
        GetHeaderCtrl()->SendMessage(HDM_HITTEST,0,(LPARAM)&HitTest);
        CWnd *pParent = GetParent();
        if (pParent)
          pParent->SendMessage(WM_USER_RCLICK,HitTest.iItem,0);
    }
	
	return CListCtrl::OnNotify(wParam, lParam, pResult);
}
