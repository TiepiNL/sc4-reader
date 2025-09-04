// DlgLotTexture.cpp : implementation file
//

#include "stdafx.h"
#include "reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "ModDialog.h"
#include "DlgLotTexture.h"
#include "fshtool.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNAMIC(CDlgLotTexture, CModDialog)

/////////////////////////////////////////////////////////////////////////////
// CDlgLotTexture dialog


CDlgLotTexture::CDlgLotTexture(CReaderDoc *pDoc, int iMode,CWnd *pParent)
	: CModDialog(CDlgLotTexture::IDD, NULL,pDoc,pParent)
{
	//{{AFX_DATA_INIT(CDlgLotTexture)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pDoc  = pDoc;
  m_iMode = iMode;
  m_iZoom = 0;
  switch (iMode)
  {
    case 0:
      m_pArray = &pDoc->m_aOverlay;
      break;
    default:
      m_pArray = NULL;
  }
}


void CDlgLotTexture::DoDataExchange(CDataExchange* pDX)
{
	CModDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgLotTexture)
	DDX_Control(pDX, ED_type, m_ED_type);
	DDX_Control(pDX, ED_instance, m_ED_instance);
	DDX_Control(pDX, ED_group, m_ED_group);
	DDX_Control(pDX, ED_file, m_ED_file);
	DDX_Control(pDX, TC_index, m_TC_index);
	DDX_Control(pDX, LC_list, m_LC_list);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgLotTexture, CModDialog)
	//{{AFX_MSG_MAP(CDlgLotTexture)
	ON_NOTIFY(TVN_SELCHANGED, TC_index, OnSelchangedindex)
	ON_NOTIFY(NM_RCLICK, LC_list, OnRclicklist)
	ON_COMMAND(ID_MENU_SAVETEXTURE, OnMenuSavetexture)	
	ON_NOTIFY(LVN_ITEMCHANGED, LC_list, OnItemchangedlist)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgLotTexture message handlers


BOOL CDlgLotTexture::OnInitDialog() 
{  
 
  HTREEITEM hR,hZ1,hZ2,hZ3,hZ4,hZ5,hV,hCar,hTrain,hBridge;

	CModDialog::OnInitDialog();
   
  m_TC_index.DeleteAllItems(); 
  hR    = m_TC_index.InsertItem("Street/Road/Rail/Highway");
  hZ1   = m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Zoom 1",0,0,0,0,0,hR,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Street",0,0,0,0,10,hZ1,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Road",0,0,0,0,11,hZ1,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"One Way Road",0,0,0,0,17,hZ1,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Rail",0,0,0,0,12,hZ1,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Highway",0,0,0,0,13,hZ1,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Elevated Rail",0,0,0,0,14,hZ1,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Avenue",0,0,0,0,15,hZ1,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Mono Rail",0,0,0,0,16,hZ1,TVI_LAST);
  hZ2   = m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Zoom 2",0,0,0,0,0,hR,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Street",0,0,0,0,20,hZ2,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Road",0,0,0,0,21,hZ2,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"One Way Road",0,0,0,0,27,hZ2,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Rail",0,0,0,0,22,hZ2,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Highway",0,0,0,0,23,hZ2,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Elevated Rail",0,0,0,0,24,hZ2,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Avenue",0,0,0,0,25,hZ2,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Mono Rail",0,0,0,0,26,hZ2,TVI_LAST);
  hZ3   = m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Zoom 3",0,0,0,0,0,hR,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Street",0,0,0,0,30,hZ3,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Road",0,0,0,0,31,hZ3,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"One Way Road",0,0,0,0,37,hZ3,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Rail",0,0,0,0,32,hZ3,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Highway",0,0,0,0,33,hZ3,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Elevated Rail",0,0,0,0,34,hZ3,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Avenue",0,0,0,0,35,hZ3,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Mono Rail",0,0,0,0,36,hZ3,TVI_LAST);
  hZ4   = m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Zoom 4",0,0,0,0,0,hR,TVI_LAST);  
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Street",0,0,0,0,40,hZ4,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Road",0,0,0,0,41,hZ4,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"One Way Road",0,0,0,0,47,hZ4,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Rail",0,0,0,0,42,hZ4,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Highway",0,0,0,0,43,hZ4,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Elevated Rail",0,0,0,0,44,hZ4,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Avenue",0,0,0,0,45,hZ4,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Mono Rail",0,0,0,0,46,hZ4,TVI_LAST);
  hZ5   = m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Zoom 5",0,0,0,0,0,hR,TVI_LAST);  
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Street",0,0,0,0,50,hZ5,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Road",0,0,0,0,51,hZ5,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"One Way Road",0,0,0,0,57,hZ5,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Rail",0,0,0,0,52,hZ5,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Highway",0,0,0,0,53,hZ5,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Elevated Rail",0,0,0,0,54,hZ5,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Avenue",0,0,0,0,55,hZ5,TVI_LAST);
  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Mono Rail",0,0,0,0,56,hZ5,TVI_LAST);
  hV    = m_TC_index.InsertItem("Other");
  hCar  = m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Car",0,0,0,0,6,hV,TVI_LAST);
  hTrain= m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Train",0,0,0,0,7,hV,TVI_LAST);
  hBridge= m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,"Bridge",0,0,0,0,8,hV,TVI_LAST);
  

  
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE     8AB40491
}


void CDlgLotTexture::OnSelchangedindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	  
  m_LC_list.DeleteAllItems();    
  HTREEITEM hItem   = pNMTreeView->itemNew.hItem;	  
  if (hItem)
  {      
     int iOldZoom = m_iZoom, iMode;
     m_iZoom = m_TC_index.GetItemData(hItem);	
     if (m_iZoom != 0) 
     {
        if (m_pArray->GetSize()==0 || m_iZoom != iOldZoom)
        {          
          if (m_iZoom == 6) iMode = 2;
          else if (m_iZoom == 7) iMode = 3;
          else if (m_iZoom == 8) iMode = 4;
          else iMode = m_iZoom;
          m_pDoc->SearchOverlayTexture(iMode);	
        }

        DisplayList(m_iZoom);                
     }
  }           
	 
	*pResult = 0;
}

void  CDlgLotTexture::DisplayList(int iZoom)
{
  CDC * pDC = GetDC();
  DWORD   dwInstance;
  _entry *pEntry;
  CString csTmp;  
  int     nGap = 6;
  CPoint  ptPos;
  int     iHeight;
  int     iItem(0);

   
  m_ImageList.DeleteImageList();     
  if (iZoom>=10) iZoom = (iZoom / 10);
  switch (iZoom-1)
  {
    case 0 : iHeight = 8; break;
    case 1 : iHeight = 16; break;
    case 2 : iHeight = 32; break;
    case 3 : iHeight = 64; break;
    case 4 : iHeight = 128; break;
    case 5 : iHeight = 128; break;
    case 6 : iHeight = 128; break;    
    case 7 : iHeight = 128; break;        
  }
  m_ImageList.Create(iHeight, iHeight, ILC_COLOR24, 10, 10);
  m_LC_list.SetImageList(&m_ImageList, LVSIL_NORMAL);  	
        
  if (m_pArray)  
   for (int iX = 0; iX < m_pArray->GetSize(); iX++)    
   {
     dwInstance = m_pArray->GetAt(iX);  
     if (iZoom >= 0 && iZoom <= 5)
        dwInstance += iZoom-1;   
                                                  
     pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_FSH,GRP_FSH);
     if (!pEntry)
        pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_FSH,NULL);
     if (pEntry)
     {      
        ULONG iSize;
        unsigned char * pBuffer;
        pEntry->GetFile((char**)&pBuffer,&iSize);     	       		 			
     	  CMemRFile Output,Alpha;
     	  if (FSHtoBMP(pBuffer,iSize,&Output,&Alpha))
        {
     		 		int iSize = Output.GetLength();					
     		 	
     		 		char * pBufferOut = new char[iSize];
     		 		Output.Seek(0,CFile::begin);
     		 		Output.Read(pBufferOut,iSize);		
     		 	
     		 	  CxImage* pImg = new CxImage((BYTE *)pBufferOut,(DWORD)iSize,CXIMAGE_FORMAT_BMP);    					        
            pImg->Resample(iHeight,iHeight);
            HBITMAP hBmp =  pImg->MakeBitmap(pDC->m_hDC);
            CBitmap * pImage = CBitmap::FromHandle(hBmp);            
            
            m_ImageList.Add(pImage,(CBitmap*)NULL);            
            delete []pBufferOut;
            delete pImg;
        }     	  
                
        csTmp.Format("0x%08x",dwInstance);
        iItem = m_LC_list.InsertItem(iItem, csTmp, iItem);
        m_LC_list.SetItemData(iItem,(long)pEntry);
  
        m_LC_list.GetItemPosition(iItem, &ptPos);	 
        ptPos.x = nGap + iItem*(iHeight + nGap);
        iItem++;
     	//m_LC_list.SetItemPosition(iX, ptPos);		  
     }    
   };

   ReleaseDC(pDC);
}

////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////
void CDlgLotTexture::OnRclicklist(NMHDR* pNMHDR, LRESULT* pResult) 
{
 	CPoint point;
	GetCursorPos(&point); 
	CMenu Menu;		
	Menu.LoadMenu(IDR_TEXTURE);
	
	CMenu* popup = Menu.GetSubMenu(0);
	popup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this, NULL); 
			
	*pResult = 0;
}

static char BASED_CODE szFilter[] = "FSH Files (*.fsh)|*.fsh|All Files (*.*)|*.*||";
void CDlgLotTexture::OnMenuSavetexture() 
{
  int iX = 0;
  CString csTmp,csPath;
  _entry *pEntry;
  DWORD dwInstance;
	POSITION posLC = m_LC_list.GetFirstSelectedItemPosition();
  if (posLC)
  {
    TCHAR path[MAX_PATH];
  	BROWSEINFO bi = { 0 }; 	
  	LPITEMIDLIST pidl = SHBrowseForFolder ( &bi ); 
  	if ( pidl == 0 ) return;
  	 
  		SHGetPathFromIDList ( pidl, path ); 
  	  IMalloc * imalloc = 0; 
  		if ( SUCCEEDED( SHGetMalloc ( &imalloc )) ) 
  		{ 
  			imalloc->Free ( pidl ); 
  			imalloc->Release ( ); 
  		} 		
  		csPath = path;
  		
  }
	while (posLC)  
  {
  	LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_list.GetNextSelectedItem(posLC);	
		m_LC_list.GetItem(&lvi);		    
    pEntry = (_entry*)lvi.lParam;
    if (pEntry)
    {
      ULONG iSize;
			unsigned char * pBuffer;
      pEntry->GetFile((char**)&pBuffer,&iSize);
					   
      dwInstance = *(DWORD*)(pEntry->buffer+8);
      csTmp.Format("%s\\0x%08x.fsh",csPath,dwInstance);
                                 
      CFile File;	
			File.Open(csTmp,CFile::modeCreate|CFile::modeWrite);
			File.Write(pBuffer,iSize);
			File.Close();		
      iX++;
    }
  }
  
  csTmp.Format("%d files saved",iX);
  AfxMessageBox(csTmp);
}

/*void CDlgLotTexture::OnMenuReplacetexture() 
{    
  _entry *pEntry;
  POSITION posLC = m_LC_list.GetFirstSelectedItemPosition();
  if (posLC)
  {
   	LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_list.GetNextSelectedItem(posLC);	
		m_LC_list.GetItem(&lvi);		    
    pEntry = (_entry*)lvi.lParam;
    if (pEntry)
    {
      CFileDialog Dlg(TRUE,"fsh",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
      if (Dlg.DoModal()==IDOK) 
      {        
        char * pBuffer;
        int    iSize;

        CFile File;	
			  File.Open(Dlg.GetPathName(),CFile::modeRead);
        iSize = File.GetLength();
        pBuffer = new char [iSize];
			  File.Read(pBuffer,iSize);
			  File.Close();			
        pSave->UpdateInput((unsigned char*)pBuffer,iSize,pEntry);
        delete []pBuffer;        
      }			

    }
  }
}

void CDlgLotTexture::OnMenuRefresh() 
{
  DisplayList(m_iZoom);
}
   */

void CDlgLotTexture::OnItemchangedlist(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
 	if (pNMListView->uNewState != 3) return;

  CString csTmp;
  _entry *pEntry;
  POSITION posLC = m_LC_list.GetFirstSelectedItemPosition();
  if (posLC)
  {
   	LVITEM lvi;
		lvi.mask     = LVIF_PARAM;
		lvi.iItem    =  m_LC_list.GetNextSelectedItem(posLC);	
		m_LC_list.GetItem(&lvi);		    
    pEntry = (_entry*)lvi.lParam;
    if (pEntry)
    {
      if (pEntry->parentname)
        m_ED_file.SetWindowText(*pEntry->parentname);      
      csTmp.Format("0x%08x",pEntry->GetInst());      
      m_ED_instance.SetWindowText(csTmp);
      csTmp.Format("0x%08x",pEntry->GetGroup());      
      m_ED_group.SetWindowText(csTmp);
      csTmp.Format("0x%08x",pEntry->GetType());      
      m_ED_type.SetWindowText(csTmp);
    }
  }

	*pResult = 0;
}
