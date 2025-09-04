// DlgXmlGen.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgXmlGen.h"
#include "FrameFastPreview.h"
#include "DlgXmlGenName.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgXmlGen dialog


CDlgXmlGen::CDlgXmlGen(CReaderDoc *pDoc,CWnd* pParent /*=NULL*/)
	: CDialog(CDlgXmlGen::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgXmlGen)
	//}}AFX_DATA_INIT
  m_pDoc = pDoc;
  m_dwType = 0x02;
}


void CDlgXmlGen::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgXmlGen)
	DDX_Control(pDX, CB_type, m_CB_type);
	DDX_Control(pDX, LC_list, m_LC_list);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgXmlGen, CDialog)
	//{{AFX_MSG_MAP(CDlgXmlGen)
	ON_BN_CLICKED(BT_generate, OnGenerate)
	ON_CBN_KILLFOCUS(CB_type, OnKillfocustype)
	ON_CBN_SELCHANGE(CB_type, OnSelchangetype)
	ON_NOTIFY(NM_DBLCLK, LC_list, OnDblclklist)
	ON_BN_CLICKED(BT_preview_file, OnPreviewFile)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgXmlGen message handlers

BOOL CDlgXmlGen::OnInitDialog() 
{
	CDialog::OnInitDialog();
	

  CRect rect;
  m_LC_list.GetClientRect(&rect);
  int nColInterval = rect.Width()/7;  
 

 
  ListView_SetExtendedListViewStyle(m_LC_list.m_hWnd, LVS_EX_FULLROWSELECT);
  
  m_LC_list.InsertColumn(0,GetColHeader(COL_H_FILESIZE));  
  m_LC_list.InsertColumn(1,GetColHeader(COL_H_TYPE));  
  m_LC_list.InsertColumn(2,GetColHeader(COL_H_GROUP));  
  m_LC_list.InsertColumn(3,GetColHeader(COL_H_INSTANCE));  
  m_LC_list.SetColumnWidth(0, nColInterval);	
  m_LC_list.SetColumnWidth(1, nColInterval*2);	
  m_LC_list.SetColumnWidth(2, nColInterval*2);	
  m_LC_list.SetColumnWidth(3, nColInterval*2);	

  CString csTmp;
  for (int iX = 0; iX < 0xFF; iX++)
  {
    csTmp.Format("%02X",iX);
    m_CB_type.SetItemData(m_CB_type.AddString(csTmp),iX);
  }
  m_CB_type.SetCurSel(2);

  Display();
  	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgXmlGen::Display()
{
 	CSave *pSave = m_pDoc->GetSave();

   LVITEM  lvi; 
  if (pSave)
  {
     m_LC_list.DeleteAllItems();  

    _examplar *pExemplar;
    if (pSave->m_aExemplar.GetCount()==0)  
       pSave->BuildExemplarList(FLG_EQZB,pSave->m_aExemplar,TRUE,pSave->m_aExemplarType);       
    for (POSITION pos = pSave->m_aExemplar.GetHeadPosition(); pos;)
    {
      pExemplar = &pSave->m_aExemplar.GetNext(pos);
      _examplar_prop *pProp = pExemplar->FindProp(0x10);
      if (pProp && pProp->dwValue.GetAt(0)== m_dwType)
      {
        lvi.mask     = LVIF_TEXT | LVIF_PARAM;
  	  	lvi.iItem    = m_LC_list.GetItemCount();
  	  	lvi.iSubItem = 0;  
        lvi.pszText  = "";
  	  	lvi.iImage   = 0;      
  	  	lvi.lParam   = (long)pExemplar;
  	  	int iIdx = m_LC_list.InsertItem(&lvi);          
        m_LC_list.SetItemText(iIdx,0,GetItemInfo(pExemplar->entry,COL_H_FILESIZE));           
        m_LC_list.SetItemText(iIdx,1,GetItemInfo(pExemplar->entry,COL_H_TYPE));   
        m_LC_list.SetItemText(iIdx,2,GetItemInfo(pExemplar->entry,COL_H_GROUP));   
        m_LC_list.SetItemText(iIdx,3,GetItemInfo(pExemplar->entry,COL_H_INSTANCE));           
      }
    }
    m_LC_list.SetItemState(0,LVIS_SELECTED, LVIS_SELECTED);
  }
}

void CDlgXmlGen::OnGenerate() 
{
  _examplar_prop *pProp;
  _examplar *pData=NULL;
  LVITEM lvi;	
  int iSelected,iX;
  CString csXml,csTmp,csValue;
  char     cVal1[4],cVal2[4],cVal3[4];  

	POSITION posLC = m_LC_list.GetFirstSelectedItemPosition();
	if (posLC)	
  {
		iSelected =  m_LC_list.GetNextSelectedItem(posLC);		
	  
    lvi.mask     = LVIF_PARAM;
	  lvi.iItem    = iSelected;	  
	  m_LC_list.GetItem(&lvi);   
    pData = (_examplar*)lvi.lParam;	

    csXml ="<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n<SC4PLUGINDESC Version=\"0x00000030\">\r\n";
    
    pProp = pData->FindProp(0x27812810);
    if (pProp && pProp->dwValue.GetSize()>=3)
    {
      *(long*)cVal1 = pProp->dwValue.GetAt(2);
      *(long*)cVal2 = pProp->dwValue.GetAt(1);
      *(long*)cVal3 = pProp->dwValue.GetAt(0);
      csTmp.Format("<DIMENSIONS Depth=\"%.3f\" Height=\"%.3f\" Width=\"%.3f\"/>\r\n",*(float*)cVal1,*(float*)cVal2,*(float*)cVal3);
      csXml+=csTmp;
    }
    pProp = pData->FindProp(0x27812821);
    if (pProp && pProp->dwValue.GetSize()>=3)
    {
      CDlgXmlGenName dlg;
      dlg.m_ED_name.Format("%s-0x%08x_0x%08x_0x%08x.SC4Model",pData->csName,pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1),pProp->dwValue.GetAt(2));
      dlg.DoModal();
      csTmp.Format("<PLUGIN File=\"%s\" ResKey=\"0x%08x-0x%08x-0x%08x\"/>\r\n",dlg.m_ED_name,pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1),pProp->dwValue.GetAt(2));      
      csXml+=csTmp;
    }

    long    lFormat = MakeFloatFormat(0,0,1,0,3);
    for (POSITION pos = pData->aExamplar.GetHeadPosition(); pos;)
    {
      pProp = &pData->aExamplar.GetNext(pos);
      csTmp.Format("<PROPERTY ID=\"0x%08x\" Value=\"",pProp->dwDesc);
      switch (pProp->wType)
			{
        case (PROP_STR):  csTmp+=pProp->csValue; break;
        case (PROP_UINT32): 
           for (iX = 0; iX < pProp->dwValue.GetSize(); iX++)
					 {
              if (iX) csTmp +=" ";                                                                   
              csValue.Format("0x%08x",pProp->dwValue.GetAt(iX));
              csTmp += csValue;
           }
           break;
        case (PROP_UINT8):
           for (iX = 0; iX < pProp->dwValue.GetSize(); iX++)
					 {
              if (iX) csTmp +=" ";                                                                   
              csValue.Format("0x%02x",pProp->dwValue.GetAt(iX));
              csTmp += csValue;
           }
           break;
        case (PROP_BOOL):        
        case (PROP_SINT32):
           for (iX = 0; iX < pProp->dwValue.GetSize(); iX++)
					 {
              if (iX) csTmp +=" ";                                                                   
              csValue.Format("%d",pProp->dwValue.GetAt(iX));
              csTmp += csValue;
           }
           break;
        case (PROP_SINT64):                         
              for (iX = 0; iX < pProp->llValue.GetSize(); iX++)
					    {
                if (iX) csTmp +=" ";                                                                                   
                csValue.Format("%d",pProp->llValue.GetAt(iX));
                csTmp += csValue;
              }        
          break;
          case (PROP_FLOAT32):
           for (iX = 0; iX < pProp->dwValue.GetSize(); iX++)
					  {
						  if (iX) csTmp +=" ";                                                                   
              *(long*)cVal1 = pProp->dwValue.GetAt(iX);                                  
						  double dValue = *(float*)cVal1;                                               						  
              csTmp += ConvertFloatToString(dValue,lFormat);
					  }
					  break;
      }
      csTmp+="\"/>\r\n";
      csXml+=csTmp;
    }
    csXml+="</SC4PLUGINDESC>";

  	CSave *pSave = m_pDoc->GetSave();
    if (pSave)
    {
      pos = NULL;
      pSave->AddFile((char *)(LPCSTR)csXml,csXml.GetLength(),pos,0,0x88777602,pData->entry->GetGroup(),*(DWORD*)(pData->entry->buffer+4));
      AfxMessageBox("XML successfully generated. Don't forget to refresh the files list of the main screen (hit the F5 key)");
    }

  } 

}

void CDlgXmlGen::OnKillfocustype() 
{
 
}

void CDlgXmlGen::OnSelchangetype() 
{
	int iSel = m_CB_type.GetCurSel();
  if (iSel != CB_ERR)
  {
    m_dwType = m_CB_type.GetItemData(iSel);
    Display();	
  }	
}

void CDlgXmlGen::OnDblclklist(NMHDR* pNMHDR, LRESULT* pResult) 
{	
	*pResult = 0;
   OnPreviewFile();
  
}

void CDlgXmlGen::OnPreviewFile() 
{
	LVITEM  lvi; 
  POSITION posLC = m_LC_list.GetFirstSelectedItemPosition();
	if (posLC)	
  {
		int iSelected =  m_LC_list.GetNextSelectedItem(posLC);		
     
    lvi.mask     = LVIF_PARAM;
	  lvi.iItem    = iSelected;	  
	  m_LC_list.GetItem(&lvi);   
    _examplar *pData = (_examplar*)lvi.lParam;	
     
	  if (pData && pData->entry)
    {
      CFrameFastPreview *pPreview = new CFrameFastPreview(m_pDoc,pData->entry,this);
      pPreview->Show();	
    }
  }

}
