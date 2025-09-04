// FormLotTab.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "FormList.h"
#include "FormLotTab.h"
#include "TabLotList.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormLotTab

IMPLEMENT_DYNCREATE(CFormLotTab, CFormView)

CFormLotTab::CFormLotTab()
	: CFormView(CFormLotTab::IDD)
{
	//{{AFX_DATA_INIT(CFormLotTab)
	//}}AFX_DATA_INIT
   m_pEx = NULL;
   m_Pos = NULL;
}

CFormLotTab::~CFormLotTab()
{
}

void CFormLotTab::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormLotTab)
	DDX_Control(pDX, ED_u10, m_ED_u10);
	DDX_Control(pDX, ED_u11, m_ED_u11);
	DDX_Control(pDX, ED_ref16, m_ED_ref16);
	DDX_Control(pDX, ED_ref15, m_ED_ref15);
	DDX_Control(pDX, ED_ref14, m_ED_ref14);
	DDX_Control(pDX, ED_ref13, m_ED_ref13);
	DDX_Control(pDX, ED_ref12, m_ED_ref12);
	DDX_Control(pDX, ED_size_y2, m_ED_size_y2);
	DDX_Control(pDX, ED_size_y1, m_ED_size_y1);
	DDX_Control(pDX, ED_size_x2, m_ED_size_x2);
	DDX_Control(pDX, ED_size_x1, m_ED_size_x1);
	DDX_Control(pDX, ED_location_z, m_ED_location_z);
	DDX_Control(pDX, ED_location_y, m_ED_location_y);
	DDX_Control(pDX, ED_location_x, m_ED_location_x);
	DDX_Control(pDX, TC_tab, m_TC_tab);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormLotTab, CFormView)
	//{{AFX_MSG_MAP(CFormLotTab)
	ON_WM_SIZE()
	ON_WM_DESTROY()
	ON_EN_KILLFOCUS(ED_location_x, OnChangedData)
	ON_EN_KILLFOCUS(ED_location_y, OnChangedData)
	ON_EN_KILLFOCUS(ED_location_z, OnChangedData)
	ON_EN_KILLFOCUS(ED_ref12, OnChangedData)
	ON_EN_KILLFOCUS(ED_ref13, OnChangedData)
	ON_EN_KILLFOCUS(ED_ref14, OnChangedData)
	ON_EN_KILLFOCUS(ED_ref15, OnChangedData)
	ON_EN_KILLFOCUS(ED_ref16, OnChangedData)
	ON_EN_KILLFOCUS(ED_size_x1, OnChangedData)
	ON_EN_KILLFOCUS(ED_size_x2, OnChangedData)
	ON_EN_KILLFOCUS(ED_size_y1, OnChangedData)
	ON_EN_KILLFOCUS(ED_size_y2, OnChangedData)
	ON_EN_KILLFOCUS(ED_u10, OnChangedData)
	ON_EN_KILLFOCUS(ED_u11, OnChangedData)
	ON_BN_CLICKED(BT_apply, OnApply)
	//}}AFX_MSG_MAP
  ON_MESSAGE(WM_USER_GET_DATA, OnGetData)
  ON_MESSAGE(WM_USER_DISPLAY, OnDisplaySel)
  ON_MESSAGE(WM_USER_ACTIVATE, OnActivatePage)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormLotTab message handlers

void CFormLotTab::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
		
	CTabPageSSL * pTab;
	pTab = new CTabLotList(0,NULL);
  pTab->Create(IDD_FORM_LOT_LIST,this);
  m_TC_tab.AddSSLPage("Building",0,pTab);  
  
  pTab = new CTabLotList(1,NULL);
  pTab->Create(IDD_FORM_LOT_LIST,this);
  m_TC_tab.AddSSLPage("Base texture",0,pTab);  

	pTab = new CTabLotList(2,NULL);
  pTab->Create(IDD_FORM_LOT_LIST,this);
  m_TC_tab.AddSSLPage("Overlay texture",0,pTab);  

  pTab = new CTabLotList(3,NULL);
  pTab->Create(IDD_FORM_LOT_LIST,this);
  m_TC_tab.AddSSLPage("Props",0,pTab);  
  
  pTab = new CTabLotList(4,NULL);
  pTab->Create(IDD_FORM_LOT_LIST,this);
  m_TC_tab.AddSSLPage("Other",0,pTab);  
}

/////////////////////////////////////////////////////////////////////////////
void CFormLotTab::OnDestroy() 
{
  for (int iX = m_TC_tab.GetSSLPageCount()-1; iX >=0 ; iX--)	
      m_TC_tab.RemoveSSLPage(iX);
 
	CFormView::OnDestroy();	
}

/////////////////////////////////////////////////////////////////////////////
void CFormLotTab::SetPtr(_examplar *pEx)
{
  m_pEx = pEx; 

  for (int iX = m_TC_tab.GetSSLPageCount()-1; iX >=0 ; iX--)	
  {
    CTabLotList *pTab = (CTabLotList*)m_TC_tab.GetSSLPage(iX);
    pTab->SetPtr(pEx);
  }
  
  Display();
}

/////////////////////////////////////////////////////////////////////////////
void CFormLotTab::Display()
{
  for (int iX = m_TC_tab.GetSSLPageCount()-1; iX >=0 ; iX--)	
  {
    CTabLotList *pTab = (CTabLotList*)m_TC_tab.GetSSLPage(iX);
    pTab->Display();
  }
}

/////////////////////////////////////////////////////////////////////////////
LRESULT CFormLotTab::OnGetData(WPARAM,LPARAM)
{
  CDWordArray     aExcl;

  for (int iX = m_TC_tab.GetSSLPageCount()-1; iX >=0 ; iX--)	
  {
    CTabLotList *pTab = (CTabLotList*)m_TC_tab.GetSSLPage(iX);
    pTab->GetData(aExcl);
  }
  GetParentFrame()->SendMessage(WM_USER_LOTEXCL,(long)&aExcl,0);
  return 1;
}

LRESULT CFormLotTab::OnActivatePage(WPARAM wParam, LPARAM lParam)
{
  CTabLotList *pTab = (CTabLotList*)m_TC_tab.GetSSLPage(wParam);
  if (pTab)
  {
    POSITION pos = pTab->GetSel();
    OnDisplaySel((long)pos,0);
  }
  return 1;
}

/////////////////////////////////////////////////////////////////////////////
LRESULT CFormLotTab::OnDisplaySel(WPARAM wParam, LPARAM lParam)
{
  m_Pos = (POSITION)wParam;
  if (!m_Pos) return 0;
  if (!m_pEx) return 0;

  POSITION pos = m_Pos;
  _examplar_prop *pProp;
  CString csTmp;
  long lFormat = MakeFloatFormat(0,0,1,0,6);

  pProp = &m_pEx->aExamplar.GetAt(pos);
  
  int iSize = pProp->dwValue.GetSize();

  DWORD dwX = pProp->dwValue.GetAt(3);
  DWORD dwZ = pProp->dwValue.GetAt(4);
  DWORD dwY = pProp->dwValue.GetAt(5);              
  
  double dPosX = ((dwX & 0xFFF00000)>>20);       
  double dPosY = (dwY & 0xFFF00000)>>20;       
  double dPosZ = (dwZ & 0xFFF00000)>>20;  

  dPosX += float((dwX & 0x000FFFFF))/0x00100000;       
  dPosY += float((dwY & 0x000FFFFF))/0x00100000;       
  dPosZ += float((dwZ & 0x000FFFFF))/0x00100000;  

  csTmp = ConvertFloatToString(dPosX,lFormat);
  m_ED_location_x.SetWindowText(csTmp);
  csTmp = ConvertFloatToString(dPosY,lFormat);
  m_ED_location_y.SetWindowText(csTmp);
  csTmp = ConvertFloatToString(dPosZ,lFormat);
  m_ED_location_z.SetWindowText(csTmp);

  dwX = pProp->dwValue.GetAt(6);
  dwY = pProp->dwValue.GetAt(7); 
  dPosX = ((dwX & 0xFFF00000)>>20); 
  dPosY = ((dwY & 0xFFF00000)>>20); 
  dPosX += float((dwX & 0x000FFFFF))/0x00100000;  
  dPosY += float((dwY & 0x000FFFFF))/0x00100000;       
  csTmp = ConvertFloatToString(dPosX,lFormat);
  m_ED_size_x1.SetWindowText(csTmp);
  csTmp = ConvertFloatToString(dPosX,lFormat);
  m_ED_size_y1.SetWindowText(csTmp);

  dwX = pProp->dwValue.GetAt(8);
  dwY = pProp->dwValue.GetAt(9);  
  dPosX = ((dwX & 0xFFF00000)>>20); 
  dPosY = ((dwY & 0xFFF00000)>>20); 
  dPosX += float((dwX & 0x000FFFFF))/0x00100000;  
  dPosY += float((dwY & 0x000FFFFF))/0x00100000;       
  csTmp = ConvertFloatToString(dPosX,lFormat);
  m_ED_size_x2.SetWindowText(csTmp);
  csTmp = ConvertFloatToString(dPosX,lFormat);
  m_ED_size_y2.SetWindowText(csTmp);  

  m_ED_u10.EnableWindow((iSize >= 11)?TRUE:FALSE);
  m_ED_u11.EnableWindow((iSize >= 12)?TRUE:FALSE);
  m_ED_ref12.EnableWindow((iSize >= 13)?TRUE:FALSE);
  m_ED_ref13.EnableWindow((iSize >= 14)?TRUE:FALSE);
  m_ED_ref14.EnableWindow((iSize >= 15)?TRUE:FALSE);
  m_ED_ref15.EnableWindow((iSize >= 16)?TRUE:FALSE);
  m_ED_ref16.EnableWindow((iSize >= 17)?TRUE:FALSE);

  m_ED_u10.SetWindowText("");
  m_ED_u11.SetWindowText("");
  if (iSize >= 11)
  {
    csTmp.Format("0x%08X",pProp->dwValue.GetAt(10));
    m_ED_u10.SetWindowText(csTmp);
  }
  if (iSize >= 12)
  {
    csTmp.Format("0x%08X",pProp->dwValue.GetAt(11));
    m_ED_u11.SetWindowText(csTmp);
  }

  m_ED_ref12.SetWindowText("");
  m_ED_ref13.SetWindowText("");
  m_ED_ref14.SetWindowText("");
  m_ED_ref15.SetWindowText("");
  m_ED_ref16.SetWindowText("");
  if (iSize >= 13)
  {
    csTmp.Format("0x%08X",pProp->dwValue.GetAt(12));
    m_ED_ref12.SetWindowText(csTmp);
  }
  if (iSize >= 14)
  {
    csTmp.Format("0x%08X",pProp->dwValue.GetAt(13));
    m_ED_ref13.SetWindowText(csTmp);
  }
  if (iSize >= 15)
  {
    csTmp.Format("0x%08X",pProp->dwValue.GetAt(14));
    m_ED_ref14.SetWindowText(csTmp);
  }
  if (iSize >= 16)
  {
    csTmp.Format("0x%08X",pProp->dwValue.GetAt(15));
    m_ED_ref15.SetWindowText(csTmp);
  }
  if (iSize >= 17)
  {
    csTmp.Format("0x%08X",pProp->dwValue.GetAt(16));
    m_ED_ref16.SetWindowText(csTmp);
  }

  GetParentFrame()->SendMessage(WM_USER_DISPLAY,wParam,lParam);

  return 1;
}

void CFormLotTab::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);

}


void CFormLotTab::OnChangedData() 
{
  CString csTmp;
  DWORD dwValue;

  if (!m_Pos) return;
  _examplar_prop *pProp = &m_pEx->aExamplar.GetAt(m_Pos);

	m_ED_location_x.GetWindowText(csTmp);
  dwValue = TextToLotDWORD(csTmp);
  pProp->dwValue.SetAtGrow(3,dwValue);

  m_ED_location_y.GetWindowText(csTmp);
  dwValue = TextToLotDWORD(csTmp);
  pProp->dwValue.SetAtGrow(5,dwValue);

	m_ED_location_z.GetWindowText(csTmp);
  dwValue = TextToLotDWORD(csTmp);
  pProp->dwValue.SetAtGrow(4,dwValue);

  m_ED_size_x1.GetWindowText(csTmp);
  dwValue = TextToLotDWORD(csTmp);
  pProp->dwValue.SetAtGrow(6,dwValue);  

  m_ED_size_y1.GetWindowText(csTmp);
  dwValue = TextToLotDWORD(csTmp);
  pProp->dwValue.SetAtGrow(7,dwValue);

  m_ED_size_x2.GetWindowText(csTmp);
  dwValue = TextToLotDWORD(csTmp);
  pProp->dwValue.SetAtGrow(8,dwValue);

  m_ED_size_y2.GetWindowText(csTmp);
  dwValue = TextToLotDWORD(csTmp);
  pProp->dwValue.SetAtGrow(9,dwValue);

  m_ED_u10.GetWindowText(csTmp);
  dwValue = TextToDWORD(csTmp);
  if (m_ED_u10.IsWindowEnabled())
    pProp->dwValue.SetAtGrow(10,dwValue);

  m_ED_u11.GetWindowText(csTmp);
  dwValue = TextToDWORD(csTmp);
  if (m_ED_u11.IsWindowEnabled())
    pProp->dwValue.SetAtGrow(11,dwValue);

  m_ED_ref12.GetWindowText(csTmp);
  dwValue = TextToDWORD(csTmp);
  if (m_ED_ref12.IsWindowEnabled())
    pProp->dwValue.SetAtGrow(12,dwValue);

  m_ED_ref13.GetWindowText(csTmp);
  dwValue = TextToDWORD(csTmp);
  if (m_ED_ref13.IsWindowEnabled())
    pProp->dwValue.SetAtGrow(13,dwValue);

  m_ED_ref14.GetWindowText(csTmp);
  dwValue = TextToDWORD(csTmp);
  if (m_ED_ref14.IsWindowEnabled())
    pProp->dwValue.SetAtGrow(14,dwValue);

  m_ED_ref15.GetWindowText(csTmp);
  dwValue = TextToDWORD(csTmp);
  if (m_ED_ref15.IsWindowEnabled())
    pProp->dwValue.SetAtGrow(15,dwValue);

  m_ED_ref16.GetWindowText(csTmp);
  dwValue = TextToDWORD(csTmp);
  if (m_ED_ref16.IsWindowEnabled())
    pProp->dwValue.SetAtGrow(16,dwValue);

  for (int iX = m_TC_tab.GetSSLPageCount()-1; iX >=0 ; iX--)	
  {
    CTabLotList *pTab = (CTabLotList*)m_TC_tab.GetSSLPage(iX);
    pTab->UpdateDisplay(m_Pos);
  }
    
  
  OnGetData(0,0);
}

void CFormLotTab::OnApply() 
{
	GetParentFrame()->SendMessage(WM_USER_APPLY,0,0);
	
}
