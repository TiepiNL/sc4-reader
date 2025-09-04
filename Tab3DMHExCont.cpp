// Tab3DMHExCont.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "tab3dmhex.h"
#include "s3d_ext.h"
#include "Tab3DMHExCont.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTab3DMHExCont dialog


CTab3DMHExCont::CTab3DMHExCont(long *pS3D, CWnd* pParent,CReaderDoc*pDoc,_entry * pEntry)
	: CTabPageSSL(CTab3DMHExCont::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTab3DMHExCont)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  	m_pDoc     = pDoc;
    m_pS3D     = pS3D;
    m_pEntry   = pEntry;  
}

CTab3DMHExCont::~CTab3DMHExCont()
{
	for (POSITION pos = m_aTab3DM.GetHeadPosition(); pos;)
	  delete m_aTab3DM.GetNext(pos);
	m_aTab3DM.RemoveAll();  
}



void CTab3DMHExCont::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTab3DMHExCont)
	DDX_Control(pDX, TC_tab, m_TC_tab);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTab3DMHExCont, CTabPageSSL)
	//{{AFX_MSG_MAP(CTab3DMHExCont)
	ON_WM_SIZE()
	ON_WM_HSCROLL()		
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTab3DMHExCont message handlers
BOOL CTab3DMHExCont::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();  
  
  Display();

  return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CTab3DMHExCont::OnSize(UINT nType, int cx, int cy) 
{
	CTabPageSSL::OnSize(nType, cx, cy);	
  if (m_TC_tab.m_hWnd)	
		  m_TC_tab.SetWindowPos(NULL,0,0,cx,cy,SWP_NOZORDER|SWP_NOMOVE);			
}

void CTab3DMHExCont::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
  int iSliderPos = 8;
  CSave	* pSave = m_pDoc->GetSave();
  if (pSave && pSave->m_pOption)
    iSliderPos = pSave->m_pOption->hex_editor;
  
  CTabPageSSL * pTab;
  for (POSITION pos = m_aTab3DM.GetHeadPosition(); pos;)
  {
    pTab =  m_aTab3DM.GetNext(pos);
    if (pTab->IsKindOf(RUNTIME_CLASS(CTab3DMHex)))
    {
      ((CTab3DMHex*)pTab)->m_ED_hex.SetBPR(iSliderPos);
      ((CTab3DMHex*)pTab)->m_ED_hex.RedrawWindow();
    }
    pTab->RedrawWindow();
  }

	CTabPageSSL::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CTab3DMHExCont::Display()
{
  CTabPageSSL * pTab;
  int iPage = 0;
  _entry* pData = m_pEntry;
  if (!pData) return;
  
  CString csTmp;
    
  int iActive = m_TC_tab.GetSSLActivePage();
  for (int iX = m_TC_tab.GetSSLPageCount()-1; iX >=0 ; iX--)	
    m_TC_tab.RemoveSSLPage(iX);
  
  m_aTab3DM.RemoveAll();
 
  
  pTab = new CTab3DMHex(m_pS3D,0,NULL);
  pTab->Create(IDD_PREV_3DM_HEX,this);
  m_TC_tab.AddSSLPage("Head",iPage++,pTab);
  m_aTab3DM.AddTail(pTab);
  
  
  pTab = new CTab3DMHex(m_pS3D,1,NULL);
  pTab->Create(IDD_PREV_3DM_HEX,this);
  m_TC_tab.AddSSLPage("Vert",iPage++,pTab);
  m_aTab3DM.AddTail(pTab);  
  
  pTab = new CTab3DMHex(m_pS3D,2,NULL);
  pTab->Create(IDD_PREV_3DM_HEX,this);
  m_TC_tab.AddSSLPage("Indx",iPage++,pTab);
  m_aTab3DM.AddTail(pTab);  
 
  pTab = new CTab3DMHex(m_pS3D,3,NULL);
  pTab->Create(IDD_PREV_3DM_HEX,this);
  m_TC_tab.AddSSLPage("Prim",iPage++,pTab);
  m_aTab3DM.AddTail(pTab);
  
  pTab = new CTab3DMHex(m_pS3D,4,NULL);
  pTab->Create(IDD_PREV_3DM_HEX,this);
  m_TC_tab.AddSSLPage("Mats",iPage++,pTab);
  m_aTab3DM.AddTail(pTab);
  
  pTab = new CTab3DMHex(m_pS3D,5,NULL);
  pTab->Create(IDD_PREV_3DM_HEX,this);
  m_TC_tab.AddSSLPage("Anim",iPage++,pTab);
  m_aTab3DM.AddTail(pTab);
  
  pTab = new CTab3DMHex(m_pS3D,6,NULL);
  pTab->Create(IDD_PREV_3DM_HEX,this);
  m_TC_tab.AddSSLPage("Prop",iPage++,pTab);
  m_aTab3DM.AddTail(pTab);
  
  pTab = new CTab3DMHex(m_pS3D,7,NULL);
  pTab->Create(IDD_PREV_3DM_HEX,this);
  m_TC_tab.AddSSLPage("Regp",iPage++,pTab);
  m_aTab3DM.AddTail(pTab);
  
  if (iActive!= -1 && iActive<m_TC_tab.GetSSLPageCount())
    m_TC_tab.ActivateSSLPage(iActive);
}



