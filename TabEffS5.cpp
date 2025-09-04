// TabEffS5.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "TabEffS5.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTabEffS5 dialog


CTabEffS5::CTabEffS5(CReaderDoc *pDoc,_effdir_s5 *pData,CWnd* pParent /*=NULL*/)
	: CTabPageSSL(CTabEffS5::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTabEffS5)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pData    = pData;
  m_pDoc     = pDoc;
}


void CTabEffS5::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTabEffS5)
	DDX_Control(pDX, ED_resource_key, m_ED_resource_key);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTabEffS5, CTabPageSSL)
	//{{AFX_MSG_MAP(CTabEffS5)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTabEffS5 message handlers

BOOL CTabEffS5::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();
		 
  CString csTmp;
  long    lFormat; 

  lFormat = MakeFloatFormat(0,0,1,0,5);

  csTmp.Format("0x%08x",m_pData->resource_key);
	m_ED_resource_key.SetWindowText(csTmp);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
