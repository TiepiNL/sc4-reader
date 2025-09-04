// HoverButton.cpp : implementation file
//

#include "stdafx.h"
#include "HoverButton.h"
#include "reader.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHoverButton

CHoverButton::CHoverButton()
{
	m_bHover    = FALSE;
	m_bTracking = FALSE;
  m_nCheck    = FALSE;
  m_bIsCheckBox= FALSE;
  m_pBrush    = NULL;
  m_pPen      = NULL;
}

CHoverButton::~CHoverButton()
{
  if (m_pBrush) delete m_pBrush;
  if (m_pPen)   delete m_pPen;
}

IMPLEMENT_DYNAMIC(CHoverButton, CBitmapButton)

BEGIN_MESSAGE_MAP(CHoverButton, CBitmapButton)
	//{{AFX_MSG_MAP(CHoverButton)
	ON_WM_MOUSEMOVE()  	
  ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)    
  ON_MESSAGE(WM_USER+1, OnNewSize)
  ON_CONTROL_REFLECT_EX(BN_CLICKED, OnClicked)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


void CHoverButton::PreSubclassWindow() 
{
	UINT nBS;

	nBS = GetButtonStyle();
	
	// Check if this is a checkbox
	//m_bIsCheckBox = ((nBS & BS_CHECKBOX)==BS_CHECKBOX);
	
	SetButtonStyle(nBS | BS_OWNERDRAW);

	CButton::PreSubclassWindow();
} 

/////////////////////////////////////////////////////////////////////////
//	CHoverButton message handlers
		
void CHoverButton::OnMouseMove(UINT nFlags, CPoint point) 
{
	CBitmapButton::OnMouseMove(nFlags, point);
  CWnd*				wndActive = this; 
  CWnd*				wndUnderMouse = NULL;

  ClientToScreen(&point);
	wndUnderMouse = WindowFromPoint(point);

  if (wndUnderMouse && wndUnderMouse->m_hWnd == m_hWnd && wndActive)
  {
  	if (!m_bTracking)
  	{    
      m_bTracking = TRUE;  
      m_bHover    = TRUE;
      Invalidate();
      TRACKMOUSEEVENT		csTME;
      csTME.cbSize = sizeof(csTME);
  		csTME.dwFlags = TME_LEAVE | TME_HOVER;
  		csTME.hwndTrack = m_hWnd;
  		::_TrackMouseEvent(&csTME);      
  	}
  }
  else
  {                           
    OnMouseLeave(0,0);    
  }	
}

BOOL CHoverButton::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class  
	InitToolTip();
	m_ToolTip.RelayEvent(pMsg);		
	return CButton::PreTranslateMessage(pMsg);
}

// Set the tooltip with a string resource
void CHoverButton::SetToolTipText(int nId, BOOL bActivate)
{
	CString sText;

	// load string resource
	sText.LoadString(nId);
	// If string resource is not empty
	if (sText.IsEmpty() == FALSE) SetToolTipText(sText, bActivate);

}

// Set the tooltip with a CString
void CHoverButton::SetToolTipText(LPCSTR szText, BOOL bActivate)
{	
  CString sText = szText; 

	// Initialize ToolTip
	InitToolTip();

	// If there is no tooltip defined then add it
	if (m_ToolTip.GetToolCount() == 0)
	{
		CRect rectBtn; 
		GetClientRect(rectBtn);
		m_ToolTip.AddTool(this, (LPCTSTR)szText, rectBtn, 1);
	}

	// Set text for tooltip
	m_ToolTip.UpdateTipText((LPCTSTR)szText, this, 1);
	m_ToolTip.Activate(bActivate);
}

void CHoverButton::InitToolTip()
{
	if (m_ToolTip.m_hWnd == NULL)
	{
		// Create ToolTip control
		m_ToolTip.Create(this);
		// Create inactive
		m_ToolTip.Activate(FALSE);
	}
} // End of InitToolTip

// Activate the tooltip
void CHoverButton::ActivateTooltip(BOOL bActivate)
{
	// If there is no tooltip then do nothing
	if (m_ToolTip.GetToolCount() == 0) return;

	// Activate tooltip
	m_ToolTip.Activate(bActivate);
} // End of EnableTooltip


void CHoverButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{


	CDC *pDC=CDC::FromHandle(lpDrawItemStruct->hDC);

	CDC * pMemDC = new CDC;
	pMemDC -> CreateCompatibleDC(pDC);
                                            

	CBitmap * pOldBitmap;
	pOldBitmap = pMemDC -> SelectObject(&mybitmap);
			  
  if (m_pBrush)
  {
	  CRect rect;
	  rect.CopyRect(&lpDrawItemStruct->rcItem);
    pDC->SelectObject(m_pBrush);    
    pDC->SelectObject(m_pPen);
    pDC->Rectangle(rect);
  }
 
  CPoint point(0,0);	
	if(lpDrawItemStruct->itemState & ODS_SELECTED || m_nCheck != 0)
	{
		pDC->BitBlt(0,0,m_ButtonSize.cx,m_ButtonSize.cy,pMemDC,m_ButtonSize.cx,0,SRCCOPY);
	}
	else
	{    
		if (m_bHover)
		{      
			pDC->BitBlt(0,0,m_ButtonSize.cx,m_ButtonSize.cy,pMemDC,m_ButtonSize.cx*2,0,SRCCOPY);
		}
    else
		{
			pDC->BitBlt(0,0,m_ButtonSize.cx,m_ButtonSize.cy,pMemDC,0,0,SRCCOPY);
		}	
	}

	// clean up
	pMemDC -> SelectObject(pOldBitmap);
	delete pMemDC;
}

// Load a bitmap from the resources in the button, the bitmap has to have 3 buttonsstates next to each other: Up/Down/Hover
BOOL CHoverButton::LoadBitmap(UINT bitmapid,UINT fuLoad)
{ 
  if ((HBITMAP)mybitmap)
    mybitmap.Detach();
	mybitmap.Attach(::LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(bitmapid), IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS|fuLoad));
	BITMAP	bitmapbits;
	mybitmap.GetBitmap(&bitmapbits);
	m_ButtonSize.cy=bitmapbits.bmHeight;
	m_ButtonSize.cx=bitmapbits.bmWidth/3;
	PostMessage(WM_USER+1,0,0);
	return TRUE;
}

LRESULT CHoverButton::OnNewSize(WPARAM,LPARAM)
{
  SetWindowPos( NULL, 0,0, m_ButtonSize.cx,m_ButtonSize.cy,SWP_NOMOVE   |SWP_NOOWNERZORDER  );
  return 1;
}


LRESULT CHoverButton::OnMouseLeave(WPARAM wparam, LPARAM lparam)
{
	m_bTracking = FALSE;
	m_bHover=FALSE;
	Invalidate();    
	return 0;
}

BOOL CHoverButton::OnClicked() 
{
  if (m_bIsCheckBox == TRUE)
	{
		m_nCheck = TRUE;
		Invalidate();  
  }

  SendMessage(WM_MOUSELEAVE,0,0);  

  return FALSE;
}

void CHoverButton::SetCheck(int nCheck, BOOL bRepaint)
{
	if (m_bIsCheckBox == TRUE)
	{
		if (nCheck == 0) m_nCheck = 0;
		else m_nCheck = 1;

		if (bRepaint == TRUE) 
      Invalidate();
	}
} 

int CHoverButton::GetCheck()
{
	return m_nCheck;
} 

void CHoverButton::SetData(long lData)
{
  m_lData = lData;
}

long CHoverButton::GetData()
{
  return m_lData;
}

void CHoverButton::SetColor(long lColor)
{
  if (!m_pBrush) m_pBrush = new CBrush();
  if (!m_pPen)   m_pPen   = new CPen();
  m_pBrush->CreateSolidBrush(lColor);
  m_pPen->CreatePen(PS_SOLID,1,lColor);
}

