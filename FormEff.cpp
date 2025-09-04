// FormEff.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "FormEff.h"
#include "TabEffGen.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormEff

IMPLEMENT_DYNCREATE(CFormEff, CFormView)

CFormEff::CFormEff()
	: CFormView(CFormEff::IDD)
{
	//{{AFX_DATA_INIT(CFormEff)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_iCX = m_iCY = 0;    
  m_pDoc = NULL; 
}

CFormEff::~CFormEff()
{
  for (POSITION pos = m_aTab.GetHeadPosition(); pos;)
	  delete m_aTab.GetNext(pos);
  m_aTab.RemoveAll();
}

void CFormEff::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormEff)
	DDX_Control(pDX, TC_tab, m_TC_tab);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormEff, CFormView)
	//{{AFX_MSG_MAP(CFormEff)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormEff message handlers

void CFormEff::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
  OnSize(0,m_iCX,m_iCY);	
}

void CFormEff::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;

	if (m_TC_tab.m_hWnd)	
		m_TC_tab.SetWindowPos(NULL,0,0,cx,cy-37,SWP_NOZORDER|SWP_NOMOVE);					
}
         
void  CFormEff::SetData(_entry *pData,CDocument *pDoc)
{		
	m_pEntry = pData;
	
	if (!pData) return;

  m_pDoc = (pDoc)?(CReaderDoc*)pDoc:GetDocument();
  
  m_Data.DecodeEFFD(m_pEntry);

  Display();

}
           

/////////////////////////////////////////////////////////////////////////////
void CFormEff::Display()
{
  CTabPageSSL * pTab;
  int iPage = 0;
  _entry* pData = m_pEntry;
  CString csTmp;
  if (!pData) return;      
  
  int iActive = m_TC_tab.GetSSLActivePage();
  for (int iX = m_TC_tab.GetSSLPageCount()-1; iX >=0 ; iX--)	
    m_TC_tab.RemoveSSLPage(iX);
  
  m_aTab.RemoveAll();  

  for (iX = 1; iX <= 15; iX++)
  {
    pTab = new CTabEffGen(&m_Data,iX);
    pTab->Create(IDD_PREV_EFF_GEN,this);
    csTmp.Format("Section %d",iX);
    m_TC_tab.AddSSLPage(csTmp,iPage++,pTab);
    m_aTab.AddTail(pTab);   
  }

  if (iActive!= -1 && iActive<m_TC_tab.GetSSLPageCount())
    m_TC_tab.ActivateSSLPage(iActive);
}
