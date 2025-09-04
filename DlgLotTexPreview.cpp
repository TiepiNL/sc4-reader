// DlgLotTexPreview.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "ModDialog.h"
#include "DlgLotTexPreview.h"   
#include "fshtool.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNAMIC(CDlgLotTexPreview, CModDialog)

/////////////////////////////////////////////////////////////////////////////
// CDlgLotTexPreview dialog


CDlgLotTexPreview::CDlgLotTexPreview(CReaderDoc *pDoc,_examplar *pEx, CWnd* pParent)
	: CModDialog(CDlgLotTexPreview::IDD,NULL,pDoc,pParent)
{
	//{{AFX_DATA_INIT(CDlgLotTexPreview)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pDoc  = pDoc;
  m_pEx   = pEx;
}


void CDlgLotTexPreview::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgLotTexPreview)
	DDX_Control(pDX, LC_list, m_LC_list);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgLotTexPreview, CModDialog)
	//{{AFX_MSG_MAP(CDlgLotTexPreview)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgLotTexPreview message handlers

BOOL CDlgLotTexPreview::OnInitDialog() 
{
	CModDialog::OnInitDialog();
 
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgLotTexPreview::SetData(_examplar *pEx)
{
  _examplar_prop *pProp;

  m_LC_list.DeleteAllItems();
	m_pEx   = pEx;
  pProp   = m_pEx->FindProp(0xC9A5A1BE);
  if (pProp && pProp->dwValue.GetSize()==1)  
    DisplayList(pProp->dwValue.GetAt(0));  	
}

void CDlgLotTexPreview::DisplayList(DWORD dwInstance)   
{
  int   iHeight = 128;  
  int   iItem(0);
  _entry *pEntry; 
  
  m_ImageList.DeleteImageList();
  m_ImageList.Create(iHeight, iHeight, ILC_COLOR24, 10, 10);
  m_LC_list.SetImageList(&m_ImageList, LVSIL_NORMAL);  	

  pEntry = m_pDoc->SearchFastInstance(dwInstance+0x04,ENT_FSH,GRP_FSH);
  if (pEntry) AddToList(pEntry,iItem);  
  pEntry = m_pDoc->SearchFastInstance(dwInstance+0x03,ENT_FSH,GRP_FSH);
  if (pEntry) AddToList(pEntry,iItem);
  pEntry = m_pDoc->SearchFastInstance(dwInstance+0x02,ENT_FSH,GRP_FSH);
  if (pEntry) AddToList(pEntry,iItem);
  pEntry = m_pDoc->SearchFastInstance(dwInstance+0x01,ENT_FSH,GRP_FSH);
  if (pEntry) AddToList(pEntry,iItem);
  pEntry = m_pDoc->SearchFastInstance(dwInstance+0x00,ENT_FSH,GRP_FSH);
  if (pEntry) AddToList(pEntry,iItem);
}

void CDlgLotTexPreview::AddToList(_entry *pEntry,int &iItem)
{
  int     iHeight = 128;  
  CString csTmp;    
  CDC * pDC = GetDC();
  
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
             
     csTmp.Format("0x%08x",*(DWORD*)(pEntry->buffer+8));
     iItem = m_LC_list.InsertItem(iItem, csTmp, iItem);
     m_LC_list.SetItemData(iItem,(long)pEntry);
      
     iItem++;  	
  } 
  ReleaseDC(pDC);
}