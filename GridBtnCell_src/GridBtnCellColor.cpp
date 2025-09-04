#include "stdafx.h"
#include "GridBtnCellColor.h"
#include "..\colourpopup.h"


#include "InPlaceList.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNCREATE(CGridBtnCellColor, CGridBtnCell)

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CGridBtnCellColor::CGridBtnCellColor()
    : CGridBtnCell()
{

}

CGridBtnCellColor::~CGridBtnCellColor()
{

}

void CGridBtnCellColor::Reset()
{
    CGridBtnCell::Reset();    
}

void CGridBtnCellColor::OnClick( CPoint PointCellRelative)
{    
    CGridBtnCell::OnClick( PointCellRelative);

	  CRect rect = m_Rect;
    CPoint pt(rect.left,rect.bottom);
    CGridCtrl *pGrid = GetGrid();   
    ClientToScreen(pGrid->m_hWnd,&pt);
    new CColourPopup(pt,    // Point to display popup
                     GetBackClr(),                       // Selected colour
                     pGrid,                              // parent
                     _T("Automatic"),                  // "Default" text area
                     _T("More Colours..."));                  // Custom Text

}


BOOL CGridBtnCellColor::Draw(CDC* pDC, int nRow, int nCol, CRect rect, BOOL bEraseBkgnd /*=TRUE*/)
{   
  m_Rect = rect;
  return CGridBtnCell::Draw(pDC,nRow,nCol,rect,bEraseBkgnd);
}
