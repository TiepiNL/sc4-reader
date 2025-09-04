// DlgPropCount.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgPropCount.h"
#include "dlgprogress.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
                              
#include <afxadv.h>
#include <afxcmn.h>
#include <afxconv.h>  



/////////////////////////////////////////////////////////////////////////////
// CDlgPropCount dialog


CDlgPropCount::CDlgPropCount(CSave *pSave,CWnd* pParent /*=NULL*/)
	: CDialog(CDlgPropCount::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgPropCount)
	//}}AFX_DATA_INIT
  m_pSave = pSave;
}


void CDlgPropCount::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgPropCount)
	DDX_Control(pDX, ED_unknown, m_ED_unknown);
	DDX_Control(pDX, LC_index, m_LC_index);
	DDX_Control(pDX, ED_total, m_ED_total);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgPropCount, CDialog)
	//{{AFX_MSG_MAP(CDlgPropCount)
	ON_BN_CLICKED(BT_go, OnGo)
	ON_WM_DESTROY()
	ON_NOTIFY(NM_DBLCLK, LC_index, OnDblclkindex)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgPropCount message handlers
BOOL CDlgPropCount::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
  CRect rect;
	m_LC_index.GetClientRect(&rect);
	int nColIntervalI = rect.Width()/5; 

	m_LC_index.InsertColumn(0, _T("Property"));
  m_LC_index.InsertColumn(1, _T("Desc."));
  m_LC_index.SetColumnWidth(0, nColIntervalI);
  m_LC_index.SetColumnWidth(1, nColIntervalI*4);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgPropCount::OnGo() 
{
  if (!m_pSave) return;
  
    if (!m_pSave->m_aExemplar.GetCount())    
      m_pSave->BuildExemplarList(FLG_EQZB,m_pSave->m_aExemplar,FALSE,m_pSave->m_aExemplarType);
    if (!m_pSave->m_aCohort.GetCount())    
      m_pSave->BuildExemplarList(FLG_CQZB,m_pSave->m_aCohort,FALSE);
   
    
    CMap<DWORD,DWORD,DWORD,DWORD>  Map(2000);
    _examplar      *pEx;
    _examplar_prop *pProp;
    POSITION        pos,pos2;
    int             iX(0);

    CDlgProgress Dlg(m_pSave->m_aExemplar.GetCount()+m_pSave->m_aCohort.GetCount(),this,"Analysis");
    Dlg.OpenWindow();

    for (pos = m_pSave->m_aExemplar.GetHeadPosition(); pos; iX++)
    {
      if (!ProgressCallBack((long)&Dlg,iX)) break;
      pEx = &m_pSave->m_aExemplar.GetNext(pos);
      for (pos2 = pEx->aExamplar.GetHeadPosition(); pos2;)
      {
        pProp = &pEx->aExamplar.GetNext(pos2);
        Map.SetAt(pProp->dwDesc,pProp->dwDesc);
      }
    }
    for (pos = m_pSave->m_aCohort.GetHeadPosition(); pos; iX++)
    {
      if (!ProgressCallBack((long)&Dlg,iX)) break;
      pEx = &m_pSave->m_aCohort.GetNext(pos);
      for (pos2 = pEx->aExamplar.GetHeadPosition(); pos2;)
      {
        pProp = &pEx->aExamplar.GetNext(pos2);
        Map.SetAt(pProp->dwDesc,pProp->dwDesc);
      }
    }

  CString     csTmp;
  LVITEM      lvi;
  int         iIdx,iUnknown(0);
  BOOL        bUnknown;
  DWORD        wDesc,wDesc2;
  lvi.mask     = LVIF_TEXT | LVIF_PARAM;
	lvi.iItem    = m_LC_index.GetItemCount();
	lvi.iSubItem = 0;
  lvi.iImage   = 0;      
  
  m_LC_index.DeleteAllItems();
  pos = Map.GetStartPosition();
  iX = 0;  
  while (pos)
  {
    Map.GetNextAssoc(pos,wDesc,wDesc2);
    csTmp.Format("0x%08X",wDesc);
	  lvi.pszText  = (LPSTR)(LPCSTR)csTmp;	
    lvi.lParam   = (long)wDesc; 
	  iIdx = m_LC_index.InsertItem(&lvi); 

    m_LC_index.SetItemText(iIdx,1,GetNameFromDesc(wDesc,&bUnknown)); 
    if (bUnknown)
       iUnknown++;
    
    iX++;
  }

  csTmp.Format("%d",iX);
  m_ED_total.SetWindowText(csTmp);  
  csTmp.Format("%d",iUnknown);
  m_ED_unknown.SetWindowText(csTmp);
}


void CDlgPropCount::OnDestroy() 
{
	CDialog::OnDestroy();
	
  delete this;	
}

void CDlgPropCount::OnDblclkindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	 NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
  if (pNMListView->iItem < 0) return;
	
  CString csClipboard;	
	LVITEM lvi;	
	lvi.mask     = LVIF_PARAM;
	lvi.iItem    = pNMListView->iItem;	  
	m_LC_index.GetItem(&lvi);
  csClipboard.Format("0x%08X",lvi.lParam);
  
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
      }
 }


	*pResult = 0;
}
