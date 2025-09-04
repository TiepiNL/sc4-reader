// FormMCO.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "FormMCO.h"
#include "anim.h"
#include "tabmcof1b.h" 
#include "TabMCOAnim.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormMCO

IMPLEMENT_DYNCREATE(CFormMCO, CFormView)

CFormMCO::CFormMCO()
	: CFormView(CFormMCO::IDD)
{
	//{{AFX_DATA_INIT(CFormMCO)
	//}}AFX_DATA_INIT
}

CFormMCO::~CFormMCO()
{
}

void CFormMCO::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormMCO)
	DDX_Control(pDX, TC_tab, m_TC_tab);
	DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormMCO, CFormView)
	//{{AFX_MSG_MAP(CFormMCO)
	ON_WM_SIZE()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFormMCO message handlers

void CFormMCO::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
	OnSize(0,m_iCX,m_iCY);	
}

void CFormMCO::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;
	
	if (m_Grid.m_hWnd)
	{
		m_Grid.SetWindowPos(NULL,10,30,cx-20,260,SWP_NOZORDER);	
    if (m_TC_tab.m_hWnd)	
		 m_TC_tab.SetWindowPos(NULL,0,0,cx-20,cy-315,SWP_NOZORDER|SWP_NOMOVE);					    
	}
	
}

/////////////////////////////////////////////////////////////////////////////
void  CFormMCO::SetData(_entry *pData)
{
  char *pBuffer;
	ULONG  iSize;

	m_pEntry = pData;
	if (!pData) return;
	
  pData->GetRawFile(&pBuffer,&iSize);		
	m_Data.DecodeMCO(pBuffer,iSize);  
	Display();
}

/////////////////////////////////////////////////////////////////////////////
void CFormMCO::Display() 
{
	CSave	* pSave = GetDocument()->GetSave();	 
	if (!pSave) return;


	CString csTmp;

	m_Grid.DeleteAllItems();  
	m_Grid.SetColumnCount(2);
	m_Grid.SetRowCount(13);
	
	m_Grid.SetItemText(0,1,"Values");
	m_Grid.SetItemBkColour(0,0,RGB(31,102,182));
	m_Grid.SetItemBkColour(0,1,RGB(31,102,182));

	m_Grid.SetItemText(1,0,"Type");
	csTmp.Format("0x%08X",m_Data.mco_type);
    m_Grid.SetItemText(1,1,csTmp);
	m_Grid.SetItemBkColour(1,0,RGB(31,102,182));

	m_Grid.SetItemText(2,0,"Animation file Type");
	csTmp.Format("0x%08X",m_Data.fsh_type);
    m_Grid.SetItemText(2,1,csTmp);
	m_Grid.SetItemBkColour(2,0,RGB(31,102,182));

	m_Grid.SetItemText(3,0,"Animation file Group ");
	csTmp.Format("0x%08X",m_Data.fsh_group);
    m_Grid.SetItemText(3,1,csTmp);
	m_Grid.SetItemBkColour(3,0,RGB(31,102,182));

	m_Grid.SetItemText(4,0,"Animation file Instance");
	csTmp.Format("0x%08X",m_Data.fsh_instance);
    m_Grid.SetItemText(4,1,csTmp);
	m_Grid.SetItemBkColour(4,0,RGB(31,102,182));

	m_Grid.SetItemText(5,0,"AVP type");
	csTmp.Format("0x%08X",m_Data.f1b_type);
    m_Grid.SetItemText(5,1,csTmp);
	m_Grid.SetItemBkColour(5,0,RGB(31,102,182));

	m_Grid.SetItemText(6,0,"AVP group");
	csTmp.Format("0x%08X",m_Data.f1b_group);
    m_Grid.SetItemText(6,1,csTmp);
	m_Grid.SetItemBkColour(6,0,RGB(31,102,182));

	m_Grid.SetItemText(7,0,"AVP instance zoom1");
	csTmp.Format("0x%08X",m_Data.f1b_instance_zoom1);
    m_Grid.SetItemText(7,1,csTmp);
	m_Grid.SetItemBkColour(7,0,RGB(31,102,182));

	m_Grid.SetItemText(8,0,"AVP instance zoom2");
	csTmp.Format("0x%08X",m_Data.f1b_instance_zoom2);
    m_Grid.SetItemText(8,1,csTmp);
	m_Grid.SetItemBkColour(8,0,RGB(31,102,182));

	m_Grid.SetItemText(9,0,"AVP instance zoom3");
	csTmp.Format("0x%08X",m_Data.f1b_instance_zoom3);
    m_Grid.SetItemText(9,1,csTmp);
	m_Grid.SetItemBkColour(9,0,RGB(31,102,182));

	m_Grid.SetItemText(10,0,"AVP instance zoom4");
	csTmp.Format("0x%08X",m_Data.f1b_instance_zoom4);
    m_Grid.SetItemText(10,1,csTmp);	  
	m_Grid.SetItemBkColour(10,0,RGB(31,102,182));

	m_Grid.SetItemText(11,0,"AVP instance zoom5");
	csTmp.Format("0x%08X",m_Data.f1b_instance_zoom5);
    m_Grid.SetItemText(11,1,csTmp);
	m_Grid.SetItemBkColour(11,0,RGB(31,102,182));
                                                        
	m_Grid.SetItemText(12,0,"Number of frame");
	csTmp.Format("%d",m_Data.frame_nb);
    m_Grid.SetItemText(12,1,csTmp);                     
	m_Grid.SetItemBkColour(12,0,RGB(31,102,182));
	  
	m_Grid.AutoSize();

  CTabPageSSL * pTab;
  int iPage = 0;  
  for (int iX = m_TC_tab.GetSSLPageCount()-1; iX >=0 ; iX--)	
    m_TC_tab.RemoveSSLPage(iX);
  
   pTab = new CTabMCOAnim(m_Data.fsh_type,m_Data.fsh_group,m_Data.fsh_instance,GetDocument(),NULL);  
  pTab->Create(IDD_PREV_MCO_ANIM,this);
  m_TC_tab.AddSSLPage("Animation",iPage++,pTab);
  m_aTab.AddTail(pTab);

 
  if (m_Data.f1b_instance_zoom1)
  {
    pTab = new CTabMCOF1b(m_Data.f1b_instance_zoom1,GetDocument(),NULL);
    pTab->Create(IDD_PREV_MCO_F1B,this);
    m_TC_tab.AddSSLPage("AVP zoom 1",iPage++,pTab);
    m_aTab.AddTail(pTab);
  }
  
  if (m_Data.f1b_instance_zoom2)
  {
    pTab = new CTabMCOF1b(m_Data.f1b_instance_zoom2,GetDocument(),NULL);
    pTab->Create(IDD_PREV_MCO_F1B,this);
    m_TC_tab.AddSSLPage("AVP zoom 2",iPage++,pTab);
    m_aTab.AddTail(pTab);
  }

  if (m_Data.f1b_instance_zoom3)
  {
    pTab = new CTabMCOF1b(m_Data.f1b_instance_zoom3,GetDocument(),NULL);
    pTab->Create(IDD_PREV_MCO_F1B,this);
    m_TC_tab.AddSSLPage("AVP zoom 3",iPage++,pTab);
    m_aTab.AddTail(pTab);
  }  

  if (m_Data.f1b_instance_zoom4)
  {
    pTab = new CTabMCOF1b(m_Data.f1b_instance_zoom4,GetDocument(),NULL);
    pTab->Create(IDD_PREV_MCO_F1B,this);
    m_TC_tab.AddSSLPage("AVP zoom 4",iPage++,pTab);
    m_aTab.AddTail(pTab);
  }  

  if (m_Data.f1b_instance_zoom5)
  {
    pTab = new CTabMCOF1b(m_Data.f1b_instance_zoom5,GetDocument(),NULL);
    pTab->Create(IDD_PREV_MCO_F1B,this);
    m_TC_tab.AddSSLPage("AVP zoom 5",iPage++,pTab);
    m_aTab.AddTail(pTab);
  }	

 
}

void CFormMCO::OnDestroy() 
{
  for (int iX = m_TC_tab.GetSSLPageCount()-1; iX >=0 ; iX--)	
    m_TC_tab.RemoveSSLPage(iX);

	CFormView::OnDestroy();		
}
