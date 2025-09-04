// Tab3DMHex.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "s3d_ext.h"
#include "ReaderDoc.h"
#include "Tab3DMHex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNAMIC(CTab3DMHex,CTabPageSSL)
/////////////////////////////////////////////////////////////////////////////
// CTab3DMHex dialog


CTab3DMHex::CTab3DMHex(long *pData,long iScreen, CWnd* pParent, int iDD)
	: CTabPageSSL(iDD, pParent)
{
	//{{AFX_DATA_INIT(CTab3DMHex)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_pData = pData;
  m_iScreen = iScreen;
}


void CTab3DMHex::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTab3DMHex)
	DDX_Control(pDX, ED_hex, m_ED_hex);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTab3DMHex, CTabPageSSL)
	//{{AFX_MSG_MAP(CTab3DMHex)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTab3DMHex message handlers

BOOL CTab3DMHex::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();
	
  Display();	
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CTab3DMHex::OnSize(UINT nType, int cx, int cy) 
{
	CTabPageSSL::OnSize(nType, cx, cy);
	
	if (m_ED_hex.m_hWnd)
		m_ED_hex.SetWindowPos(NULL,0,0,cx,cy,SWP_NOZORDER);	
}

void CTab3DMHex::Display()
{
  char *pBuffer;
  int   iSize;
  if (GetBufferS3D(*m_pData,m_iScreen,&pBuffer,&iSize))
    m_ED_hex.SetData((unsigned char*)pBuffer,iSize);
}
