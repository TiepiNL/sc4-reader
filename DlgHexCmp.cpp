// DlgHexCmp.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "DlgHexCmp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgHexCmp dialog


CDlgHexCmp::CDlgHexCmp(char* pData1, int iSize1, char *pData2, int iSize2, CWnd* pParent /*=NULL*/)
	: CDialog(CDlgHexCmp::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgHexCmp)
	m_address = TRUE;
	m_ascii = TRUE;
  m_48 = TRUE;
  m_hex = TRUE;
	//}}AFX_DATA_INIT
  m_pData1 = pData1;
	m_iSize1 = iSize1;	
  m_pData2 = pData2;
	m_iSize2 = iSize2;	
  m_bVScroll = FALSE;
  m_posError = NULL;
}


void CDlgHexCmp::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgHexCmp)
  DDX_Control(pDX, IDC_CHECK4, m_CB_check4);
	DDX_Control(pDX, IDC_CHECK3, m_CB_check3);
  DDX_Control(pDX, IDC_CHECK2, m_CB_check2);
	DDX_Control(pDX, IDC_CHECK1, m_CB_check1);
	DDX_Control(pDX, IDC_SLIDER1, m_SL_slider);
	DDX_Control(pDX, IDC_HEXEDIT2, m_ED_hex2);
	DDX_Control(pDX, IDC_HEXEDIT1, m_ED_hex1);
  DDX_Check(pDX, IDC_CHECK1, m_address);
  DDX_Check(pDX, IDC_CHECK2, m_hex);
	DDX_Check(pDX, IDC_CHECK3, m_ascii);
  DDX_Check(pDX, IDC_CHECK4, m_48);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgHexCmp, CDialog)
	//{{AFX_MSG_MAP(CDlgHexCmp)
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_CHECK4, OnCheck)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_CHECK3, OnCheck)
	ON_BN_CLICKED(IDC_CHECK2, OnCheck)
	ON_BN_CLICKED(IDC_CHECK1, OnCheck)
	ON_BN_CLICKED(BT_next, OnNext)
	ON_BN_CLICKED(BT_previous, OnPrevious)
	//}}AFX_MSG_MAP
  ON_MESSAGE(WM_USER_VSCROLL, OnUserVScroll)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgHexCmp message handlers

BOOL CDlgHexCmp::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_SL_slider.SetRange(1, 16);
	m_SL_slider.SetPos(8); 

  m_ED_hex1.SetData((unsigned char*)m_pData1,m_iSize1);
  m_ED_hex2.SetData((unsigned char*)m_pData2,m_iSize1);  

  DWORD dwSize = min(m_iSize1,m_iSize2);
  for (DWORD iX = 0; iX < dwSize; iX++)
    if (*(unsigned char*)(m_pData1+iX) != *(unsigned char*)(m_pData2+iX))
    {
      m_ED_hex2.m_liHightlight.AddTail(iX);
      m_ED_hex1.m_liHightlight.AddTail(iX);
    }

  if (m_iSize1 != m_iSize2)
  {    
    dwSize = min(m_iSize1,m_iSize2);
    for (DWORD iX = dwSize; iX < max(m_iSize1,m_iSize2); iX++)      
      if (m_iSize1 > m_iSize2)
        m_ED_hex1.m_liHightlight.AddTail(iX);
      else
        m_ED_hex2.m_liHightlight.AddTail(iX);      
  }
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgHexCmp::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	
	if (m_ED_hex1.m_hWnd)
	{		
		m_ED_hex1.SetWindowPos(NULL,0,0,(cx/2)-10,cy-50,SWP_NOMOVE|SWP_NOZORDER);			
    m_ED_hex2.SetWindowPos(NULL,(cx/2)+5,60,(cx/2)-10,cy-50,SWP_NOZORDER);			
	}		
}

void CDlgHexCmp::OnCheck() 
{
	UpdateData(TRUE);
  m_ED_hex1.SetOptions(m_address, m_hex, m_ascii, m_48);
  m_ED_hex1.RedrawWindow();	
  m_ED_hex2.SetOptions(m_address, m_hex, m_ascii, m_48);
  m_ED_hex2.RedrawWindow();	
}

void CDlgHexCmp::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	m_ED_hex1.SetBPR(m_SL_slider.GetPos());
	m_ED_hex1.RedrawWindow();
  m_ED_hex2.SetBPR(m_SL_slider.GetPos());
	m_ED_hex2.RedrawWindow();
	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

LRESULT CDlgHexCmp::OnUserVScroll(WPARAM wParam,LPARAM)
{
  if (m_bVScroll) return 1;
  m_bVScroll = 1;
  if (wParam == (WPARAM)m_ED_hex1.m_hWnd)
  {
    int iPos = m_ED_hex1.GetScrollPos(SB_VERT);
    m_ED_hex2.SetScrollPos(SB_VERT,iPos);    
    m_ED_hex2.VSync();
  }
  if (wParam == (WPARAM)m_ED_hex2.m_hWnd)
  {
    int iPos = m_ED_hex2.GetScrollPos(SB_VERT);
    m_ED_hex1.SetScrollPos(SB_VERT,iPos);
    m_ED_hex1.VSync();
  }
  m_bVScroll = 0;
  return 1;
}

void CDlgHexCmp::OnNext() 
{
	if (!m_posError)  m_posError = m_ED_hex2.m_liHightlight.GetHeadPosition();
  if (m_posError)
  {
    POSITION pos=NULL,oldPos=NULL;
    int iError,iNextError;
    iError = m_ED_hex2.m_liHightlight.GetNext(m_posError);
    pos    = m_posError;
    
    if (pos)
    {
      do
      {      
        oldPos     = pos;
        iNextError = m_ED_hex2.m_liHightlight.GetNext(pos);
      }
      while (pos && iNextError == iError+1);
    }
    m_posError = oldPos;

    m_ED_hex1.ScrollIntoView(iError);
    m_ED_hex2.ScrollIntoView(iError);
    m_ED_hex1.RepositionCaret(iError);
    m_ED_hex2.RepositionCaret(iError);
  }
}

void CDlgHexCmp::OnPrevious() 
{	
  if (!m_posError)  m_posError = m_ED_hex2.m_liHightlight.GetTailPosition();
  if (m_posError)
  {    
    POSITION pos=NULL,oldPos=NULL;
    int iError,iNextError;
    iError = m_ED_hex2.m_liHightlight.GetPrev(m_posError);
    pos    = m_posError;
    
    if (pos)
    {
      do
      {      
        oldPos     = pos;
        iNextError = m_ED_hex2.m_liHightlight.GetPrev(pos);
      }
      while (pos && iNextError == iError-1);
    }
    m_posError = oldPos;

    m_ED_hex1.ScrollIntoView(iError);
    m_ED_hex2.ScrollIntoView(iError);
    m_ED_hex1.RepositionCaret(iError);
    m_ED_hex2.RepositionCaret(iError);
  }
}
