// FormUIPrev.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "common.h"
#include "FormUIPrev.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormUIPrev

IMPLEMENT_DYNCREATE(CFormUIPrev, CFormView)

CFormUIPrev::CFormUIPrev()
	: CFormView(CFormUIPrev::IDD)
{
	//{{AFX_DATA_INIT(CFormUIPrev)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pDoc     = NULL;
  m_iSrcX    = 0;
  m_iSrcY    = 0; 
  m_iCX      = m_iCY = 0;
  m_pPreview = NULL;
}

CFormUIPrev::~CFormUIPrev()
{
}

void CFormUIPrev::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormUIPrev)
	DDX_Control(pDX, ST_frame, m_ST_frame);
	DDX_Control(pDX, SC_horz, m_HScroll);
	DDX_Control(pDX, SC_vert, m_VScroll);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormUIPrev, CFormView)
	//{{AFX_MSG_MAP(CFormUIPrev)
	ON_WM_VSCROLL()
	ON_WM_HSCROLL()
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormUIPrev message handlers
void CFormUIPrev::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
  m_VScroll.ShowWindow(TRUE); 
  m_HScroll.ShowWindow(TRUE);

	OnSize(0,m_iCX,m_iCY);

   SCROLLINFO  horz,vert;

   //Horizontal Scroll Info Structure
   horz.cbSize = sizeof(SCROLLINFO);
   horz.fMask = SIF_ALL;
   horz.nMin = 0;
   horz.nMax = (long)768;
   horz.nPage =0;
   horz.nPos = 0;
   horz.nTrackPos=0;
   m_HScroll.SetScrollInfo(&horz);
   
   //Vertical Scroll Info Structure
   vert.cbSize = sizeof(SCROLLINFO);
   vert.fMask = SIF_ALL;
   vert.nMin = 0;
   vert.nMax = (long)1024;
   vert.nPage = 0;
   vert.nTrackPos=0;
   m_VScroll.SetScrollInfo(&vert);  
}

void CFormUIPrev::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;

	if (m_ST_frame.m_hWnd)
  {
		m_ST_frame.SetWindowPos(NULL,0,0,cx-18,cy-18,SWP_NOZORDER);						
    m_VScroll.MoveWindow(cx-18,0,18,cy-18);
    m_HScroll.MoveWindow(0,cy-18,cx-18,18);
  }

}


void CFormUIPrev::SetData(CReaderDoc *pDoc,CPreviewUIList *paPreview)
{
  m_pDoc = pDoc;
  
  m_pPreview = paPreview;

  Invalidate();
}

void CFormUIPrev::OnDraw(CDC* pDC) 
{
  if (m_pPreview)
	  Preview(pDC);	
}


void CFormUIPrev::Preview(CDC* pDC)
{  
  CRect rWnd,rClip;     
  m_ST_frame.GetWindowRect(rWnd);
  ScreenToClient(rWnd);
  rClip = rWnd; 
  
  _preview_ui *pData;
  for (POSITION pos = m_pPreview->GetHeadPosition(); pos;)
  {
    pData = &m_pPreview->GetNext(pos);
    if (!pData->displayed) continue;

    if (pData->iid == "IGZWinGen" && !pData->img)
    {
      CRect rImg = pData->area;
      rImg.OffsetRect(rWnd.left,rWnd.top);
      rImg.OffsetRect(-m_iSrcX,-m_iSrcY);      
      CBrush Brush(pData->color);      
      CBrush *pOldBrush;      
      pOldBrush = pDC->SelectObject(&Brush);            
      pDC->Rectangle(rImg);
      pDC->SelectObject(pOldBrush);       
    }

    if ((pData->img && pData->iid != "IGZWinGen") || (pData->img && pData->clsid != "GZWinGen"))
    {
      if (pData->blttype == "normal" || pData->blttype == "edge" || pData->edgeimage == "yes")
      { 
         pData->img->Draw(pDC->m_hDC,rWnd.left+pData->area.left-m_iSrcX,rWnd.top+pData->area.top-m_iSrcY,-1,-1);
      }
      else
      if (pData->blttype == "tiled")
      {
        CRect rImg = pData->area;
        rImg.OffsetRect(rWnd.left,rWnd.top);
        rImg.OffsetRect(-m_iSrcX,-m_iSrcY);     
        pData->img->Tile(pDC->m_hDC,rImg);      
      }
      else
      //if (pData->blttype  tiled, edge,normal
      //  pData->img->Draw(pDC->m_hDC,rWnd.left+pData->area.left-m_iSrcX,rWnd.top+pData->area.top-m_iSrcY,pData->area.Width(),pData->area.Height(),&rClip);        
      if (pData->iid == "IGZWinBMP")
      {
        for (int iX = pData->area.left; iX < pData->area.right; iX+=pData->img->GetWidth()) 
          for (int iY = pData->area.top; iY < pData->area.bottom; iY+=pData->img->GetHeight())
            pData->img->Draw(pDC->m_hDC,rWnd.left+iX-m_iSrcX,rWnd.top+iY-m_iSrcY,pData->img->GetWidth(),pData->img->GetHeight(),&pData->area);                
      }
      else
          pData->img->Draw(pDC->m_hDC,rWnd.left+pData->area.left-m_iSrcX,rWnd.top+pData->area.top-m_iSrcY,pData->area.Width(),pData->area.Height(),&rClip);  
    }    

    if (!pData->caption.IsEmpty())
    {      
      if (pData->iid == "IGZWinText" || pData->iid == "IGZWinBtn" || pData->iid == "IGZWinTextEdit")
      {        
        CRect rTxt = pData->area;
        rTxt.left += rWnd.left-m_iSrcX;
        rTxt.right += rWnd.left-m_iSrcX;
        rTxt.top += rWnd.top-m_iSrcY;
        rTxt.bottom += rWnd.top-m_iSrcY;      

        CAutoFont * pAutoFont;
        if (pData->font.IsEmpty() && pData->iid == "IGZWinBtn")
          pAutoFont = GetAutoFont("GenButton");
        else
          pAutoFont = GetAutoFont(pData->font);		

        CFont *pOldFont = pDC->SelectObject(pAutoFont);	
        COLORREF oldFgColor = pDC->GetTextColor();              
        pDC->SetTextColor((pData->colorfontnormal)?pData->colorfontnormal:pData->forecolor);
        pDC->SetBkMode(TRANSPARENT);
        pDC->DrawText(pData->caption, rTxt, (pData->align!=0)?pData->align|DT_SINGLELINE :DT_LEFT);      
        pDC->SetTextColor(oldFgColor);
        pDC->SelectObject(pOldFont);	
      }
    }

    if (pData->iid == "IGZWinFlatRect")
    {
      CRect rTxt = pData->area;
      rTxt.left += rWnd.left-m_iSrcX;
      rTxt.right += rWnd.left-m_iSrcX;
      rTxt.top += rWnd.top-m_iSrcY;
      rTxt.bottom += rWnd.top-m_iSrcY;         
      CPen   PenL(PS_SOLID,1,pData->colorleft);      
      CPen   PenR(PS_SOLID,1,pData->colorright);      
      CPen   PenT(PS_SOLID,1,pData->colortop);      
      CPen   PenB(PS_SOLID,1,pData->colorbottom);      
      CPen   *pOldPen;            
      
      // Left
      pOldPen   = pDC->SelectObject(&PenL);      
      if (pData->style & STYLE_LEFT)
      {
        pDC->SelectObject(&PenL);      
        pDC->MoveTo(rTxt.left,rTxt.top);      
        pDC->LineTo(rTxt.left,rTxt.bottom);      
      }

      if (pData->style & STYLE_BOTTOM)
      {      
        pDC->SelectObject(&PenB);      
        pDC->MoveTo(rTxt.left,rTxt.bottom);              
        pDC->LineTo(rTxt.right,rTxt.bottom);      
      }

      if (pData->style & STYLE_RIGHT)
      {
        pDC->SelectObject(&PenB);      
        pDC->MoveTo(rTxt.right,rTxt.bottom); 
        pDC->LineTo(rTxt.right,rTxt.top);      
      }

      if (pData->style & STYLE_TOP)
      {
        pDC->SelectObject(&PenB);            
        pDC->MoveTo(rTxt.right,rTxt.top); 
        pDC->LineTo(rTxt.left,rTxt.top);      
      }

      pDC->SelectObject(pOldPen);
    }
  }  
}




void CFormUIPrev::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
  	switch (nSBCode)
  {
    case SB_TOP:
        m_iSrcY = 0;
        break;
    case SB_BOTTOM:
        m_iSrcY = INT_MAX;
        break;
    case SB_THUMBTRACK:
        m_iSrcY = nPos;
        break;
  }

  m_VScroll.SetScrollPos(m_iSrcY);
  CRect rWnd;
	m_ST_frame.GetWindowRect(rWnd);	  
  ScreenToClient(rWnd);  
  InvalidateRect(rWnd);

	CFormView::OnVScroll(nSBCode, nPos, pScrollBar);
}

void CFormUIPrev::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
		switch (nSBCode)
  {
    case SB_TOP:
        m_iSrcX = 0;
        break;
    case SB_BOTTOM:
        m_iSrcX = INT_MAX;
        break;
    case SB_THUMBTRACK:
        m_iSrcX = nPos;
        break;
  }

  m_HScroll.SetScrollPos(m_iSrcX);
  CRect rWnd;
	m_ST_frame.GetWindowRect(rWnd);	        
  ScreenToClient(rWnd);  
  InvalidateRect(rWnd);

	CFormView::OnHScroll(nSBCode, nPos, pScrollBar);
}

