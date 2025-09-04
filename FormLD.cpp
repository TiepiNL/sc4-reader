// FormLD.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgProgress.h"
#include "FormLD.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormLD

IMPLEMENT_DYNCREATE(CFormLD, CFormView)

CFormLD::CFormLD()
	: CFormView(CFormLD::IDD)
{
	//{{AFX_DATA_INIT(CFormLD)
	//}}AFX_DATA_INIT
  

}

CFormLD::~CFormLD()
{
}

void CFormLD::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormLD)
	DDX_Control(pDX, LB_plugins, m_LB_plugins);
	DDX_Control(pDX, ED_compat, m_ED_compat);
	DDX_Control(pDX, ED_type, m_ED_type);
	DDX_Control(pDX, ED_subtype, m_ED_subtype);
	DDX_Control(pDX, CB_zone, m_CB_zone);
	DDX_Control(pDX, ED_width, m_ED_width);
	DDX_Control(pDX, ED_version, m_ED_version);
	DDX_Control(pDX, ED_depth, m_ED_depth);
	DDX_Control(pDX, ED_name, m_ED_name);
	DDX_Control(pDX, CB_wealth, m_CB_wealth);
	DDX_Control(pDX, CB_stage_lot, m_CB_stage_lot);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormLD, CFormView)
	//{{AFX_MSG_MAP(CFormLD)
	ON_BN_CLICKED(PB_apply, OnApply)
	ON_CBN_SELCHANGE(CB_zone, OnSelchangezone)
	ON_BN_CLICKED(BT_clipboard, OnClipboard)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormLD message handlers

void CFormLD::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	

  m_CB_wealth.SetItemData(m_CB_wealth.AddString("N/A"),0);
  m_CB_wealth.SetItemData(m_CB_wealth.AddString("$"),2);
  m_CB_wealth.SetItemData(m_CB_wealth.AddString("$$"),4);
  m_CB_wealth.SetItemData(m_CB_wealth.AddString("$$$"),8);

  CString csTmp;
  for (int iX = 1; iX < 9;iX++)
  {
    csTmp.Format("%d",iX);
    m_CB_stage_lot.SetItemData(m_CB_stage_lot.AddString(csTmp),iX);
  }

  m_CB_wealth.SetItemData(m_CB_wealth.AddString("$$$"),8);

  m_CB_zone.SetItemData(m_CB_zone.AddString("Other"),   0x000);
  m_CB_zone.SetItemData(m_CB_zone.AddString("R"),       0x02001000);
  m_CB_zone.SetItemData(m_CB_zone.AddString("CS"),      0x04001001);
  m_CB_zone.SetItemData(m_CB_zone.AddString("CO"),      0x08001001);
  m_CB_zone.SetItemData(m_CB_zone.AddString("I-R"),     0x20001002);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Farm"),    0x20001002);
  m_CB_zone.SetItemData(m_CB_zone.AddString("I-D"),     0x40001002);
  m_CB_zone.SetItemData(m_CB_zone.AddString("I-M"),     0x80001002);
  m_CB_zone.SetItemData(m_CB_zone.AddString("I-HT"),    0x00011002);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Trash"),   0x00001004);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Park"),    0x00001006);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Rail"),    0x00001300);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Bus"),     0x00001301);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Subway"),  0x00001302);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Power"),   0x00001400);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Water"),   0x00001401);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Police"),  0x00001500);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Jail"),    0x00001501);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Fire"),    0x00001502);
  m_CB_zone.SetItemData(m_CB_zone.AddString("School"),  0x00001503);
  m_CB_zone.SetItemData(m_CB_zone.AddString("College"), 0x00001504);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Library"), 0x00001505);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Museum"),  0x00001506);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Hospital"),0x00001507);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Airport"), 0x00001508);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Seaport"), 0x00001509);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Landmark"),0x0000150a);
  m_CB_zone.SetItemData(m_CB_zone.AddString("Reward"),  0x0000150b);

}

void  CFormLD::SetData(_entry *pData)
{
	m_pEntry = pData;
		
	if (!pData) return;
	  
  m_Data.DecodeLD(m_pEntry);    

	Display(m_Data);
}

/////////////////////////////////////////////////////////////////////////////
void CFormLD::Display(_ld& Data) 
{	
	CString csTmp;
  
  csTmp.Format("%d",Data.version);
  m_ED_version.SetWindowText(csTmp);
  switch (Data.wealth)
  {
    case 0: m_CB_wealth.SetCurSel(0); break;
    case 2: m_CB_wealth.SetCurSel(1); break;
    case 4: m_CB_wealth.SetCurSel(2); break;
    case 8: m_CB_wealth.SetCurSel(3); break;    
  }
  m_CB_stage_lot.SetCurSel(Data.stage_lot);
  m_ED_name.SetWindowText(Data.lot_name);
  csTmp.Format("%d",Data.lot_width);
  m_ED_width.SetWindowText(csTmp);
  csTmp.Format("%d",Data.lot_depth);
  m_ED_depth.SetWindowText(csTmp);

  csTmp.Format("0x%08x",Data.type);
  m_ED_type.SetWindowText(csTmp);
  csTmp.Format("0x%08x",Data.subtype);
  m_ED_subtype.SetWindowText(csTmp);

  csTmp.Format("0x%08x",Data.compatibility);
  m_ED_compat.SetWindowText(csTmp);

  DWORD dwData;
  DWORD dwZone = ((Data.subtype & 0x0000FFFF)<<16)+(Data.type & 0x0000FFFF);
  for (int iX = 0; iX < m_CB_zone.GetCount(); iX++)
  {
    dwData = m_CB_zone.GetItemData(iX);
    if (dwData == dwZone)
    {
      m_CB_zone.SetCurSel(iX);
      break;
    }
  }

  _ld_item *pItem;
  m_LB_plugins.ResetContent();
  for (POSITION pos = Data.list.GetHeadPosition(); pos;)
  {
    pItem = &Data.list.GetNext(pos);
    m_LB_plugins.AddString(pItem->plugin_name);
  }
}

void CFormLD::OnApply() 
{
 	CSave	* pSave = GetDocument()->GetSave();	 
	if (!pSave) return;
	

 	_entry* pData = m_pEntry;
	if (!pData) return;

  char *pInput;
	int  iSize,lSel,iData;
  _ld Data;   
  
  CString csTmp;
  m_ED_compat.GetWindowText(csTmp);         Data.compatibility = TextToDWORD(csTmp);
  m_ED_version.GetWindowText(csTmp);        Data.version = TextToDWORD(csTmp);
  m_ED_width.GetWindowText(csTmp);          Data.lot_width = TextToDWORD(csTmp);
  m_ED_depth.GetWindowText(csTmp);          Data.lot_depth = TextToDWORD(csTmp);
  m_ED_compat.GetWindowText(csTmp);         Data.compatibility = TextToDWORD(csTmp);
  lSel = m_CB_wealth.GetCurSel(); iData = 0;
  if (lSel!=CB_ERR) iData = m_CB_wealth.GetItemData(lSel);  
  Data.wealth = iData;                            
  Data.stage_lot = m_CB_stage_lot.GetCurSel();
  m_ED_name.GetWindowText(csTmp);
  strcpy(Data.lot_name,csTmp);
  Data.length = csTmp.GetLength();

  iData = 0;
  lSel = m_CB_zone.GetCurSel();
  if (lSel != LB_ERR)
  {
    iData = m_CB_zone.GetItemData(lSel);
    m_ED_subtype.GetWindowText(csTmp);         Data.subtype = TextToDWORD(csTmp);
    m_ED_type.GetWindowText(csTmp);            Data.type = TextToDWORD(csTmp);
  }
  
  for (POSITION pos = m_Data.list.GetHeadPosition(); pos;)
    Data.list.AddTail(m_Data.list.GetNext(pos));

  if (Data.EncodeLD(&pInput,&iSize))  
    pSave->UpdateInput((unsigned char*)pInput,iSize,pData);       
}

void CFormLD::OnSelchangezone() 
{
  long lSelected = m_CB_zone.GetCurSel();
  BOOL bEnable = FALSE;
  long lData;
  if (lSelected != LB_ERR)  
  {
    lData = m_CB_zone.GetItemData(lSelected);
    bEnable = lData == 0;
  }
    
	m_ED_type.EnableWindow(bEnable);
  m_ED_subtype.EnableWindow(bEnable);

  CString csTmp;
  csTmp.Format("0x%08x",lData & 0x0000FFFF);
  m_ED_type.SetWindowText(csTmp);
  csTmp.Format("0x%08x",(lData & 0xFFFF0000)>>16);
  m_ED_subtype.SetWindowText(csTmp);
}

#include <afxconv.h>  
void CFormLD::OnClipboard() 
{
  CString csClipboard;		

  _ld_item *pItem;  
  for (POSITION pos = m_Data.list.GetHeadPosition(); pos;)
  {
    pItem = &m_Data.list.GetNext(pos);
    csClipboard += pItem->plugin_name+CString("\r\n");
  }
  
  DWORD cchBuf(1024);
  USES_CONVERSION;    
  CSharedFile sf(GMEM_MOVEABLE | GMEM_DDESHARE | GMEM_ZEROINIT);
	
  sf.Write(T2A(csClipboard.GetBuffer(1)), csClipboard.GetLength());
  csClipboard.ReleaseBuffer();

  char c = '\0';                                     
  sf.Write(&c, 1);                                         

  DWORD dwLen = sf.GetLength();
  HGLOBAL hMem = sf.Detach();
  if (hMem)
  {   
      hMem = ::GlobalReAlloc(hMem, dwLen, GMEM_MOVEABLE | GMEM_DDESHARE | GMEM_ZEROINIT);
      if (hMem)
      {     
          // Cache data
        COleDataSource* pSource = new COleDataSource();      
        pSource->CacheGlobalData(CF_TEXT, hMem); 
  	    pSource->SetClipboard();
        COleDataSource::FlushClipboard();
      }
 }
	
}
