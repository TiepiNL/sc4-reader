// DlgFindEx.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "ModDialog.h"
#include "common.h"
#include "DlgFindEx.h"
#include "DlgProgress.h"
#include "FrameFastPreview.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNAMIC(CDlgFindEx, CModDialog)


/////////////////////////////////////////////////////////////////////////////
// CDlgFindEx dialog


CDlgFindEx::CDlgFindEx(CReaderDoc	* pDoc,CWnd* pParent /*=NULL*/)
	: CModDialog(CDlgFindEx::IDD,0,pDoc, pParent)
{
	//{{AFX_DATA_INIT(CDlgFindEx)
	//}}AFX_DATA_INIT
  m_bMod = FALSE;
  m_pDoc = pDoc;  
}


void CDlgFindEx::DoDataExchange(CDataExchange* pDX)
{
	CModDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgFindEx)
	DDX_Control(pDX, CB_find_result, m_CB_find_result);
	DDX_Control(pDX, BT_fast_preview, m_BT_preview);
	DDX_Control(pDX, BT_synchronise, m_BT_sync);
	DDX_Control(pDX, LC_other, m_LC_other);
	DDX_Control(pDX, ST_found, m_ST_found);
	DDX_Control(pDX, CB_match_case, m_CB_match_case);
	DDX_Control(pDX, RB_text, m_RB_text);
  DDX_Control(pDX, RB_hexa, m_RB_hexa);
	DDX_Control(pDX, BT_find, m_BT_find);
	DDX_Control(pDX, LC_result, m_LC_result);
	DDX_Control(pDX, LC_find, m_LC_find);
	DDX_Control(pDX, ED_find_txt, m_ED_find_txt);
	DDX_Control(pDX, ED_find_hex, m_ED_find_hex);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgFindEx, CModDialog)
	//{{AFX_MSG_MAP(CDlgFindEx)
	ON_BN_CLICKED(BT_find, OnFind)	
	ON_EN_CHANGE(ED_find_hex, OnChangefindhex)
	ON_EN_CHANGE(ED_find_txt, OnChangefindtxt)
	ON_BN_CLICKED(RB_hexa, OnMode)
	ON_NOTIFY(NM_DBLCLK, LC_result, OnDblclkresult)
	ON_NOTIFY(NM_RDBLCLK, LC_result, OnRdblclkresult)
	ON_NOTIFY(NM_RCLICK, LC_result, OnRclickresult)
	ON_BN_CLICKED(RB_text, OnMode)
	ON_BN_CLICKED(BT_fast_preview, OnPreview)
	ON_BN_CLICKED(BT_synchronise, OnSync)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgFindEx message handlers



BOOL CDlgFindEx::OnInitDialog() 
{
	CModDialog::OnInitDialog();  
	
  int iIndex = 0;
	m_LC_find.SetItemData(m_LC_find.InsertItem(iIndex++,"LText"),FLG_LTEXT);
  m_LC_find.SetItemData(m_LC_find.InsertItem(iIndex++,"LUA"),FLG_LUA);
  m_LC_find.SetItemData(m_LC_find.InsertItem(iIndex++,"UI"),FLG_UI);
  m_LC_find.SetItemData(m_LC_find.InsertItem(iIndex++,"RUL"),FLG_RUL);
  m_LC_find.SetItemData(m_LC_find.InsertItem(iIndex++,"XML"),FLG_XML);
  m_LC_find.SetItemData(m_LC_find.InsertItem(iIndex++,"INI"),FLG_INI);
  m_LC_find.SetItemData(m_LC_find.InsertItem(iIndex++,"Exemplar"),FLG_EQZB);
  m_LC_find.SetItemData(m_LC_find.InsertItem(iIndex++,"Cohort"),FLG_CQZB);  
  
  iIndex = 0;
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"S3D"),FLG_3DM);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"ANI"),FLG_ANIM);    
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"ATC"),FLG_MCO);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"AVP"),FLG_F1B);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"HIT"),FLG_HIT);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"BMP"),FLG_BMP);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"JPG"),FLG_JFIF);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"PNG"),FLG_PNG);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"FSH"),FLG_FSH);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"LEV"),FLG_LEV);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"RUL"),FLG_RUL);  
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"SC4Path"),FLG_SC4PATH);  
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"TRK"),FLG_TRK);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"MAD"),FLG_MAD);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"WAV"),FLG_WAVE);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"XA"),FLG_XA);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"HLS"),FLG_HLS);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"TLO"),FLG_TLO);  
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"KEY"),FLG_KEYCFG);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"LD"),FLG_LD);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"EFF"),FLG_EFF_DIR);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"AB"),FLG_AB);
  m_LC_other.SetItemData(m_LC_other.InsertItem(iIndex++,"AE"),FLG_AE);
  
  ListView_SetExtendedListViewStyle(m_LC_find.m_hWnd,LVS_EX_CHECKBOXES);
  ListView_SetExtendedListViewStyle(m_LC_other.m_hWnd,LVS_EX_CHECKBOXES);

  CRect rect;
  m_LC_result.GetClientRect(&rect);
  int nColIntervalI = rect.Width()/8; 

  m_LC_result.InsertColumn(0,"Entry");
  m_LC_result.InsertColumn(1,"Filesize");
  m_LC_result.InsertColumn(2,"Location");
  m_LC_result.InsertColumn(3,"Type");
  m_LC_result.InsertColumn(4,"Group");
  m_LC_result.InsertColumn(5,"Instance");
  m_LC_result.SetColumnWidth(0,nColIntervalI*4);
  m_LC_result.SetColumnWidth(1,nColIntervalI*2);
  m_LC_result.SetColumnWidth(2,nColIntervalI*2);
  m_LC_result.SetColumnWidth(3,nColIntervalI);
  m_LC_result.SetColumnWidth(4,nColIntervalI);
  m_LC_result.SetColumnWidth(5,nColIntervalI);
  ListView_SetExtendedListViewStyle(m_LC_result.m_hWnd,LVS_EX_FULLROWSELECT);

  m_RB_hexa.SetCheck(0);
  m_RB_text.SetCheck(1);
  OnMode();
  
  m_BT_sync.DrawTransparent();
	m_BT_sync.SetTooltipText("Synchronise");
	m_BT_sync.SetIcon(IDI_SYNC,NULL);   

  m_BT_preview.DrawTransparent();
	m_BT_preview.SetTooltipText("Preview");
	m_BT_preview.SetIcon(IDI_preview,NULL);   
  
  m_BT_find.EnableWindow(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgFindEx::OnOK()
{
}
void CDlgFindEx::Reset()
{
  if (m_LC_result.m_hWnd)
    m_LC_result.DeleteAllItems();  
}

/////////////////////////////////////////////////////////////////////////////
void CDlgFindEx::OnChangefindhex() 
{
  if (m_bMod) return;
  m_bMod = TRUE;
  CString csTxt,csStr;
  m_ED_find_hex.GetWindowText(csTxt);
  csStr = HexToStr(csTxt);
  m_ED_find_txt.SetWindowText(csStr);	
  m_bMod = FALSE;	
  m_BT_find.EnableWindow(!csTxt.IsEmpty() && m_pDoc->GetSave());
}

void CDlgFindEx::OnChangefindtxt() 
{
  if (m_bMod) return;
  m_bMod = TRUE;
  CString csTxt,csHex;
	m_ED_find_txt.GetWindowText(csTxt);
  csHex = StrToHex(csTxt);
  m_ED_find_hex.SetWindowText(csHex);	
  m_bMod = FALSE;   
  m_BT_find.EnableWindow(!csTxt.IsEmpty() && m_pDoc->GetSave());
}

void CDlgFindEx::OnMode() 
{
  BOOL bHex = m_RB_hexa.GetCheck();
	m_ED_find_hex.EnableWindow(bHex);
  m_ED_find_txt.EnableWindow(!bHex);
  m_CB_match_case.EnableWindow(!bHex);
}

BOOL IsMemberOf(const CUIntArray& aArray, UINT iValue)
{
  int iSize = aArray.GetSize();
  for (int iX = 0; iX < iSize; iX++)  
    if (aArray.GetAt(iX) == iValue) return TRUE;
  return FALSE;
}

void CDlgFindEx::OnFind() 
{  
  BOOL bHex = m_RB_hexa.GetCheck();
  BOOL bCase= m_CB_match_case.GetCheck();
  _entry    *pData;	
  char      *pBuffer=NULL;
  unsigned char *pFind=NULL;
  CSave     *pSave  = m_pDoc->GetSave();
  ULONG     iSize;
  CString   csBuffer,csFind,csTmp;  
  POSITION  pos;
  int       iItem = 0;  
  int       iFind(0);
  BOOL      bOk;
  CList<_entry*,_entry*> aEntry;
  
  if (m_CB_find_result.GetCheck())  
  {
     for (pos = m_aEntry.GetHeadPosition(); pos;)
         aEntry.AddTail(m_aEntry.GetNext(pos));  
  }
  else
  {
      for (pos = pSave->m_aEntries.GetHeadPosition(); pos;)
         aEntry.AddTail(&pSave->m_aEntries.GetNext(pos));  
  }

  m_aEntry.RemoveAll();
  m_LC_result.DeleteAllItems();
	
  CDlgProgress Dlg(pSave->m_aEntries.GetCount(),this);	

  CUIntArray aChecked;
  for (int iX = 0; iX < m_LC_find.GetItemCount(); iX++)
  {
    if (m_LC_find.GetCheck(iX))
      aChecked.Add(m_LC_find.GetItemData(iX));
  }
  for (iX = 0; iX < m_LC_other.GetItemCount(); iX++)
  {
    if (m_LC_other.GetCheck(iX))
      aChecked.Add(m_LC_other.GetItemData(iX));
  }

  if (!bHex)
    m_ED_find_txt.GetWindowText(csFind);
  else
  {
    m_ED_find_hex.GetWindowText(csFind);
    csFind.Remove(' ');
    iFind = csFind.GetLength()/2;
    pFind = new unsigned char[iFind];    
    for (int iX = 0; iX < iFind*2; iX++)
    {
      if ((iX % 2) && iX)
      {
        csTmp = "0x"+CString(csFind[iX-1])+CString(csFind[iX]);
        pFind[iX/2] = (char)TextToDWORD(csTmp);        
      }
    }
  }
  
  Dlg.OpenWindow();	
  for (pos = aEntry.GetHeadPosition(),iX=0; pos;iX++)
  {
     pData = aEntry.GetNext(pos);			    		     
     if (!ProgressCallBack((long)&Dlg,iX)) break;
     //if (pData) pData->GetDecodedFile((char**)&pBuffer,&iSize);
     if (pData && IsMemberOf(aChecked,pData->flag))       
     {        
        pData->GetFile(&pBuffer,&iSize);
        bOk = FALSE;
        if (bHex)
        {
          int iOffset = 0;
          int iX = 0 , iY = 0;          
          while (iX < iSize && !bOk)          
          {
            if (pBuffer[iX++] == pFind[0])
            {
               iY = 1; bOk = TRUE;
               while (iX < iSize && bOk && iY < iFind)          
                  bOk = pBuffer[iX++] == pFind[iY++];

               bOk &= iY==iFind;
            }
          }          
        }
        else
        {
          if (pData->flag == FLG_LTEXT)
          {
              _ltext Data;
              Data.DecodeLText(pBuffer,iSize);  
              csBuffer = Data.text;
          }
          else
            csBuffer = (LPCSTR)pBuffer;

          if (!bCase) { csBuffer.MakeUpper(); csFind.MakeUpper(); }
          bOk = (csBuffer.Find(csFind)!=-1);           
        }
        if (bOk)
        { 
            m_LC_result.InsertItem(iItem,GetPreview(pData->flag));
            csTmp.Format("%d",iSize);
            m_LC_result.SetItemText(iItem,1,csTmp);
            csTmp.Format("%d",pData->order);
            m_LC_result.SetItemText(iItem,2,csTmp);
            csTmp.Format("0x%08x",pData->GetType());
            m_LC_result.SetItemText(iItem,3,csTmp);
            csTmp.Format("0x%08x",pData->GetGroup());
            m_LC_result.SetItemText(iItem,4,csTmp);
            csTmp.Format("0x%08x",pData->GetInst());
            m_LC_result.SetItemText(iItem,5,csTmp);

            m_LC_result.SetItemData(iItem,(long)pData);
            m_aEntry.AddTail(pData);
            iItem++;
          }
     }
      
  }

  csTmp.Format("%d entries found",iItem);
  m_ST_found.SetWindowText(csTmp);

  if (pFind) delete []pFind;
}


void CDlgFindEx::OnDblclkresult(NMHDR* pNMHDR, LRESULT* pResult) 
{
  *pResult = 0;
  OnPreview();  
}

void CDlgFindEx::OnRdblclkresult(NMHDR* pNMHDR, LRESULT* pResult) 
{		
	*pResult = 0;
  OnSync();  
}

void CDlgFindEx::OnRclickresult(NMHDR* pNMHDR, LRESULT* pResult) 
{	
  *pResult = 0;

  CPoint point;
	GetCursorPos(&point); 
	CMenu Menu;		
	Menu.LoadMenu(IDR_FIND_FOUND);
	
	CMenu* popup = Menu.GetSubMenu(0);
	int iRet = popup->TrackPopupMenu(TPM_LEFTALIGN|TPM_RETURNCMD, point.x, point.y, this, NULL); 
  if (iRet == ID_MENU_SYNC)
    OnSync();
	if (iRet == ID_MENU_PREVIEW)
    OnPreview();
}

void CDlgFindEx::OnPreview() 
{
	 _entry  *pData;	
  POSITION pos = m_LC_result.GetFirstSelectedItemPosition();  
  if (pos)
  {
      int nItem = m_LC_result.GetNextSelectedItem(pos);
      pData     = (_entry*)m_LC_result.GetItemData(nItem);
      if (pData)
      {
        CFrameFastPreview *pPreview = new CFrameFastPreview(m_pDoc,pData,this);
        pPreview->Show();	
      }      
  }  
}

void CDlgFindEx::OnSync() 
{
	  _entry  *pData;	
  POSITION pos = m_LC_result.GetFirstSelectedItemPosition();  
  if (pos)
  {
      int nItem = m_LC_result.GetNextSelectedItem(pos);
      pData     = (_entry*)m_LC_result.GetItemData(nItem);
      if (pData)
      {        
		    m_pParent->SendMessage(WM_USER_SELENTRY,1,(long)pData);        
      }      
  } 
}
