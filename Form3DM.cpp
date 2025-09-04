// Form3DM.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "s3d_ext.h"
#include "tab3dmhex.h"
#include "Tab3DMMat.h"
#include "Tab3DMVert.h"
#include "Tab3DMAnim.h"
#include "Tab3DMIndx.h"
#include "Tab3DMPrim.h"
#include "Tab3DMProp.h"
#include "tab3dMuv.h"
#include "Form3DM.h"  
#include "DlgProgress.h"
#include "s3d_ext.h"
#include "Tab3DMHExCont.h"




#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CForm3DM

IMPLEMENT_DYNCREATE(CForm3DM, CFormView)

CForm3DM::CForm3DM()
	: CFormView(CForm3DM::IDD)
{
	//{{AFX_DATA_INIT(CForm3DM)
	//}}AFX_DATA_INIT
	m_iCX = m_iCY = 0;  
  m_bWithPreview = TRUE;
  m_pDoc = NULL; 
  m_Data = 0;
}

CForm3DM::~CForm3DM()
{
	for (POSITION pos = m_aTab3DM.GetHeadPosition(); pos;)
	  delete m_aTab3DM.GetNext(pos);
	m_aTab3DM.RemoveAll();
 if (m_Data) DelS3D(m_Data);
}

void CForm3DM::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CForm3DM)	
	DDX_Control(pDX, TC_tab, m_TC_tab);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CForm3DM, CFormView)
	//{{AFX_MSG_MAP(CForm3DM)
	ON_WM_SIZE()
	ON_WM_HSCROLL()
	ON_BN_CLICKED(BT_3ds, On3ds)	
	ON_BN_CLICKED(BT_apply, OnApply)
	ON_BN_CLICKED(BT_merge, OnMerge)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CForm3DM message handlers

void CForm3DM::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();	

	OnSize(0,m_iCX,m_iCY);


}

void CForm3DM::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;

	if (m_TC_tab.m_hWnd)	
		m_TC_tab.SetWindowPos(NULL,0,0,cx,cy-37,SWP_NOZORDER|SWP_NOMOVE);					
}

void CForm3DM::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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

	CFormView::OnHScroll(nSBCode, nPos, pScrollBar);
}


void  CForm3DM::SetData(_entry *pData,CDocument *pDoc)
{		
	m_pEntry = pData;
	
	if (!pData) return;

  m_bWithPreview = (pDoc == NULL);  
  m_pDoc = (pDoc)?(CReaderDoc*)pDoc:GetDocument();

	char *pBuffer;
	ULONG   iSize;
  
  int iSliderPos = 8;
  CSave	* pSave = m_pDoc->GetSave();
  if (pSave && pSave->m_pOption)
    iSliderPos = pSave->m_pOption->hex_editor;

  try
  {
    pData->GetFile(&pBuffer,&iSize);
    if (m_Data) DelS3D(m_Data);
    m_Data = NewS3D();
    DecodeS3D(m_Data,pBuffer,iSize);
  			
  	Display();
  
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
  }
  catch (...)
  {
    AfxMessageBox("This entry is invalid (you have to refresh your list)",MB_ICONERROR);   
  }  
}
                            

/////////////////////////////////////////////////////////////////////////////
void CForm3DM::Display()
{
  CTabPageSSL * pTab;
  int iPage = 0;
  _entry* pData = m_pEntry;
  if (!pData) return;      
  
  int iActive = m_TC_tab.GetSSLActivePage();
  for (int iX = m_TC_tab.GetSSLPageCount()-1; iX >=0 ; iX--)	
    m_TC_tab.RemoveSSLPage(iX);
  
  m_aTab3DM.RemoveAll();  

  pTab = new CTab3DMAnim(&m_Data,NULL,m_pDoc,pData);
  pTab->Create(IDD_PREV_3DM_ANIM,this);
  m_TC_tab.AddSSLPage("Anim",iPage++,pTab);
  m_aTab3DM.AddTail(pTab);   

  pTab = new CTab3DMMat(&m_Data,NULL,m_pDoc,pData);
  pTab->Create(IDD_PREV_3DM_MAT,this);
  m_TC_tab.AddSSLPage("Mats",iPage++,pTab);
  m_aTab3DM.AddTail(pTab);  
  
  pTab = new CTab3DMUV(&m_Data,NULL,m_pDoc);
  pTab->Create(IDD_PREV_3DM_UVWRAPPER,this);
  m_TC_tab.AddSSLPage("UV map",iPage++,pTab);
  m_aTab3DM.AddTail(pTab);   

  pTab = new CTab3DMPrim(&m_Data,NULL,m_pDoc);
  pTab->Create(IDD_PREV_3DM_PRIM,this);
  m_TC_tab.AddSSLPage("Prim",iPage++,pTab);
  m_aTab3DM.AddTail(pTab);   
   
  pTab = new CTab3DMIndx(&m_Data,NULL,m_pDoc);
  pTab->Create(IDD_PREV_3DM_INDX,this);
  m_TC_tab.AddSSLPage("Indx",iPage++,pTab);
  m_aTab3DM.AddTail(pTab);   

  pTab = new CTab3DMVert(&m_Data,NULL,m_pDoc,pData);
  pTab->Create(IDD_PREV_3DM_VERT,this);
  m_TC_tab.AddSSLPage("Vert",iPage++,pTab);
  m_aTab3DM.AddTail(pTab);
 
 
  pTab = new CTab3DMProp(&m_Data,NULL,m_pDoc);
  pTab->Create(IDD_PREV_3DM_PROP,this);
  m_TC_tab.AddSSLPage("Prop",iPage++,pTab);
  m_aTab3DM.AddTail(pTab); 

  pTab = new CTab3DMHExCont(&m_Data,NULL,m_pDoc,pData);
  pTab->Create(IDD_PREV_3DM2,this);
  m_TC_tab.AddSSLPage("Hex",iPage++,pTab);
  m_aTab3DM.AddTail(pTab);   
  

  
  
  if (iActive!= -1 && iActive<m_TC_tab.GetSSLPageCount())
    m_TC_tab.ActivateSSLPage(iActive);
}

static char BASED_CODE szFilter3DS[] = "Autodesk 3DS Files (*.3ds)|*.3ds|All Files (*.*)|*.*||";
static char BASED_CODE szFilterS3D[] = "Maxis S3D Files (*.s3d)|*.s3d|All Files (*.*)|*.*||";

void CForm3DM::OnMerge() 
{
	CString csPath;
  CXFileDialog Dlg(TRUE, "s3d", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST,szFilterS3D);
  if (Dlg.DoModal ()==IDCANCEL) return;
  
  CFile File;	
	if (File.Open(Dlg.GetPathName(),CFile::modeRead))
  {
        char * pBuffer;
        int    iSize;

        iSize = File.GetLength();
        pBuffer = new char [iSize];
			  File.Read(pBuffer,iSize);
			  File.Close();		

        if (*(WORD*)(pBuffer+4) == COMPRESSED_SIG)
        {
          if (AfxMessageBox("This file seems compressed. This function doesn't support compressed files (the program may crash).\n\rDo you really want to add this file ?",MB_YESNO)==IDNO)
            return;
        }

        long lSrc = NewS3D();
        DecodeS3D(lSrc,pBuffer,iSize);
        delete []pBuffer;

        MergeS3D(m_Data,lSrc);  
  
        DelS3D(lSrc);

        Display();
        GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,1);       
        GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);

  }
}


void CForm3DM::On3ds() 
{
 	CPoint point;
	GetCursorPos(&point); 
	CMenu Menu;		
	Menu.LoadMenu(IDR_3DS);
	
	CMenu* popup = Menu.GetSubMenu(0);
	long lRet = popup->TrackPopupMenu(TPM_LEFTALIGN|TPM_RETURNCMD, point.x, point.y, this, NULL); 
  switch (lRet)
  {
    case ID_MENU_IMPORT3DS:  On3dsI(); break;
    case ID_MENU_EXPORTAS3DS: On3dsE(); break;
  }  
}

void CForm3DM::On3dsE() 
{
   CString csPath;
   CXFileDialog Dlg(FALSE, "3ds", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST,szFilter3DS);
   if (Dlg.DoModal ()==IDCANCEL) return;
   
   csPath = Dlg.GetPathName();
  
   ExportAs3DS(m_Data,csPath);   
}

void CForm3DM::On3dsI() 
{
   char *pInput;
	 int  iSize;

   CSave	* pSave = m_pDoc->GetSave();
	 if (!pSave) return;	

	 _entry* pData = m_pEntry;
	 if (!pData) return;

	 CString csPath;
   CXFileDialog Dlg(TRUE, "3ds", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST,szFilter3DS);
   if (Dlg.DoModal ()==IDCANCEL) return;
   
   csPath = Dlg.GetPathName();
     
   Import3DS(m_Data,csPath);     

   if (EncodeS3D(m_Data,&pInput,&iSize))   
   {
      pSave->UpdateInput((unsigned char*)pInput,iSize,pData);         
      delete []pInput;
      Display();
      GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,0);       
   }
}

void CForm3DM::GotoPreview()
{
  int iTab = m_TC_tab.GetSSLPageCount();
  if (iTab)
  {
    m_TC_tab.ActivateSSLPage(iTab-1);
    CWnd *pWnd = m_TC_tab.GetSSLPage(iTab-1);
    if (pWnd)
      pWnd->SendMessage(WM_USER_TEXTURED,1,0);
  }
}



void CForm3DM::OnApply() 
{
  CSave	* pSave = m_pDoc->GetSave();		
  if (!pSave) return;

  char         * pInput;
  int            iSize;

  if (EncodeS3D(m_Data,&pInput,&iSize))   
  {
    pSave->UpdateInput((unsigned char*)pInput,iSize,m_pEntry);         
    delete []pInput;    
    GetParentFrame()->SendMessage(WM_USER_MODIFIED,0,0);
  }   
  else
    AfxMessageBox("Failed to encode 3DM file");
}

