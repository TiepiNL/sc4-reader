// FormHex.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"  
#include "sim015.h"
#include "ReaderDoc.h"
#include "FormHex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormHex

IMPLEMENT_DYNCREATE(CFormHex, CFormView)

CFormHex::CFormHex()
	: CFormView(CFormHex::IDD)
{
	//{{AFX_DATA_INIT(CFormHex)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CFormHex::~CFormHex()
{
}

void CFormHex::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormHex)
	DDX_Control(pDX, ED_decode, m_ED_decode);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormHex, CFormView)
	//{{AFX_MSG_MAP(CFormHex)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
// CFormHex message handlers

void CFormHex::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
	  OnSize(0,m_iCX,m_iCY);

}

void CFormHex::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;

  if (m_ED_decode.m_hWnd)
  {
    m_ED_decode.SetWindowPos(NULL,0,0,cx,cy,SWP_NOZORDER);		    
  }
}

/////////////////////////////////////////////////////////////////////////////
void  CFormHex::SetData(_entry* pData)
{
	m_pEntry = pData;
	if (!pData) return;

  Display();
}


void  CFormHex::Display()
{
  if (m_pEntry)	
  {
    char *pBuffer;
	  ULONG  iSize;
    m_pEntry->GetRawFile(&pBuffer,&iSize);		
 		m_ED_decode.SetData((unsigned char*)pBuffer,iSize);	
  } 
}
