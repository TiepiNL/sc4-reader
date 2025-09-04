// TabEffS12.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "TabEffS12.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTabEffS12 dialog


CTabEffS12::CTabEffS12(CReaderDoc *pDoc,_effdir_prim_indx *pData,CWnd* pParent /*=NULL*/)
	: CTabPageSSL(CTabEffS12::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTabEffS12)
	m_ED_x_shift = 0.0f;
	m_ED_y_shift = 0.0f;
	m_ED_z_shift = 0.0f;
	m_ED_section = _T("");
	m_ED_random = 0;
	m_ED_random_chance = 0;
	//}}AFX_DATA_INIT
  m_pData    = pData;
  m_pDoc     = pDoc;

}


void CTabEffS12::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTabEffS12)
	DDX_Text(pDX, ED_x_shift, m_ED_x_shift);
	DDX_Text(pDX, ED_y_shift, m_ED_y_shift);
	DDX_Text(pDX, ED_z_shift, m_ED_z_shift);
	DDX_Text(pDX, ED_section, m_ED_section);
	DDX_Text(pDX, ED_random, m_ED_random);
	DDX_Text(pDX, ED_random_chance, m_ED_random_chance);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTabEffS12, CTabPageSSL)
	//{{AFX_MSG_MAP(CTabEffS12)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTabEffS12 message handlers

BOOL CTabEffS12::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();  
  
  m_ED_x_shift = m_pData->x_shift;
  m_ED_y_shift = m_pData->y_shift;
  m_ED_z_shift = m_pData->z_shift;
  switch (m_pData->indx_flg)
  {
    case 0: m_ED_section = "#1"; break;
    case 1: m_ED_section = "#2"; break;
    case 2: m_ED_section = "#13"; break;
    case 3: m_ED_section = "#4"; break;
    case 4: m_ED_section = "#6"; break;
    case 5: m_ED_section = "#7"; break;
    case 6: m_ED_section = "#8"; break;
    case 7: m_ED_section = "#9"; break;
    case 8: m_ED_section = "#10"; break;
    case 10: m_ED_section = "#11"; break;
  }  
  m_ED_random = m_pData->random;
  m_ED_random_chance= m_pData->random_chance;  

  UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
