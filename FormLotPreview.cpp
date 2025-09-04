// FormLotPreview.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"   
#include "ReaderDoc.h"
#include "FormLotPreview.h"
#include "DlgProgress.h"
#include "fshtool.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormLotPreview

IMPLEMENT_DYNCREATE(CFormLotPreview, CFormView)

CFormLotPreview::CFormLotPreview()
	: CFormView(CFormLotPreview::IDD)
{
	//{{AFX_DATA_INIT(CFormLotPreview)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
   m_pEx = NULL;
   m_dwSizeX = 0;
   m_dwSizeY = 0;
   m_dwSize  = 0;
}

CFormLotPreview::~CFormLotPreview()
{
  POSITION    pos;
  _img_lot    *pImg;

  for (pos = m_aImgList.GetHeadPosition(); pos;)
  {
    pImg = &m_aImgList.GetNext(pos);
    if (pImg->m_pImg)
      delete pImg->m_pImg;
    pImg->m_pImg = NULL;
  }
}

void CFormLotPreview::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormLotPreview)
	DDX_Control(pDX, RB_zoom1, m_RB_zoom1);
  DDX_Control(pDX, RB_zoom2, m_RB_zoom2);
  DDX_Control(pDX, RB_zoom3, m_RB_zoom3);
  DDX_Control(pDX, RB_zoom4, m_RB_zoom4);
  DDX_Control(pDX, RB_zoom5, m_RB_zoom5);
	DDX_Control(pDX, ST_frame, m_ST_frame);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormLotPreview, CFormView)
	//{{AFX_MSG_MAP(CFormLotPreview)
	ON_WM_SIZE()
	ON_BN_CLICKED(RB_zoom1, OnZoom)
	ON_BN_CLICKED(RB_zoom2, OnZoom)
	ON_BN_CLICKED(RB_zoom3, OnZoom)
	ON_BN_CLICKED(RB_zoom4, OnZoom)
	ON_BN_CLICKED(RB_zoom5, OnZoom)
	//}}AFX_MSG_MAP
  ON_MESSAGE(WM_USER_LOTEXCL, OnLotExcl)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormLotPreview message handlers

void CFormLotPreview::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();

  m_RB_zoom1.SetCheck(0);
  m_RB_zoom2.SetCheck(0);
  m_RB_zoom3.SetCheck(0);
  m_RB_zoom4.SetCheck(1);
  m_RB_zoom5.SetCheck(0);

  m_dwSize = 64;
  m_iZoom  = 3;
	
  OnSize(0,m_iCX,m_iCY);
}

void CFormLotPreview::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);

 	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;

	
	if (m_ST_frame.m_hWnd)
  {
    m_ST_frame.SetWindowPos(NULL,0,0,cx,cy,SWP_NOMOVE|SWP_NOZORDER);
    Display();
  }
}


/////////////////////////////////////////////////////////////////////////////
void CFormLotPreview::SetPtr(CReaderDoc* pDoc, _examplar *pEx)
{
  m_pEx  = pEx;
  m_pDoc = pDoc;
  BuildStruct();
}

void CFormLotPreview::BuildStruct()
{
   POSITION pos;

   CList<_examplar_prop*,_examplar_prop*> aProp;
  _examplar_prop *pProp;
  _img_lot       *pImg;
  _entry         *pEntry;

  for (pos = m_aImgList.GetHeadPosition(); pos;)
  {
    pImg = &m_aImgList.GetNext(pos);
    if (pImg->m_pImg)
      delete pImg->m_pImg;
    pImg->m_pImg = NULL;
  }
  m_aImgList.RemoveAll();

  for (pos = m_pEx->aExamplar.GetHeadPosition(); pos;)
  {
    pProp = &m_pEx->aExamplar.GetNext(pos);
    if (pProp->dwDesc == 0x88EDC790 && pProp->dwValue.GetSize()==2)
    {
      m_dwSizeX = pProp->dwValue.GetAt(0);
      m_dwSizeY = pProp->dwValue.GetAt(1);
    }
    if (pProp->dwDesc >= 0x88EDC900 && pProp->dwDesc < 0x88EDCDFF && pProp->dwValue.GetSize()>6)
    {      
      if (pProp->dwValue.GetAt(0)==0x02)
      {
        DWORD dwXT,dwYT,dwZT;
        DWORD dwX = pProp->dwValue.GetAt(3);
        DWORD dwZ = pProp->dwValue.GetAt(4);
        DWORD dwY = pProp->dwValue.GetAt(5);   
        dwX = ((dwX & 0x00F00000)>>20);       
        dwY = (dwY & 0x00F00000)>>20;       
        dwZ = (dwZ & 0x00F00000)>>20;
        _examplar_prop* pTmp;

        BOOL bFound = FALSE;
        POSITION pos2,oldPos2;
        for (pos2 = aProp.GetHeadPosition(); pos2 && !bFound;)
        {
          oldPos2 = pos2;
          pTmp = aProp.GetNext(pos2);
          dwXT = pTmp->dwValue.GetAt(3);
          dwZT = pTmp->dwValue.GetAt(4);
          dwYT = pTmp->dwValue.GetAt(5);   
          dwXT = ((dwXT & 0x00F00000)>>20);       
          dwYT = (dwYT & 0x00F00000)>>20;       
          dwZT = (dwZT & 0x00F00000)>>20;
          bFound = (dwXT==dwX && dwZT==dwZ && dwYT==dwY);
        }
        if (!bFound)
        {
          aProp.AddTail(pProp);
        }
        else if (pTmp)
        {
          if (pProp->dwValue.GetAt(1)==0x20 || pProp->dwValue.GetAt(2))
            aProp.InsertAfter(oldPos2,pProp);
          else
          if (pTmp->dwValue.GetAt(1)==0x20 || pTmp->dwValue.GetAt(2))          
            aProp.InsertBefore(oldPos2,pProp);
           else
            aProp.InsertAfter(oldPos2,pProp);          
        }
      }     
    }
  }

  for (pos =  aProp.GetHeadPosition(); pos;)
  {
     pProp = aProp.GetNext(pos);
     DWORD dwInstance = pProp->dwValue.GetAt(pProp->dwValue.GetSize()-1);
     dwInstance += m_iZoom;
     pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_FSH,NULL,NULL);
     if (pEntry)
     {
        _img_lot Data;
        ULONG iSize;
		 	  unsigned char * pBuffer;
        pEntry->GetFile((char**)&pBuffer,&iSize);		 	
		 			
		  	CMemRFile Output;
		  	if (FSHtoBMP(pBuffer,iSize,&Output))
		  	{
		  		int iSize = Output.GetLength();					
		  	
		  		char * pBufferOut = new char[iSize];
		  		Output.Seek(0,CFile::begin);
		  		Output.Read(pBufferOut,iSize);		
		  	
		  		Data.m_pImg = new CxImage((BYTE *)pBufferOut,(DWORD)iSize,CXIMAGE_FORMAT_BMP);    			
		  		delete []pBufferOut;
		  	}		 	

      DWORD dwVal = pProp->dwValue.GetAt(2);
      DWORD dwSide,dwSide180;
      dwSide = (dwVal & 0x0000000F);
      switch (dwSide)
      {
        case 0 :Data.m_pImg->Rotate180(); break;
        case 1 :Data.m_pImg->Rotate(270); break;
        case 2 : break;        
        case 3 : Data.m_pImg->Rotate(90); break;    //90    
      }
      dwSide180 = (dwVal & 0xF0000000)>>28;;
      if (dwSide180)
        Data.m_pImg->Mirror();

      RGBQUAD rgbQuad = {0, 0, 0, 0};;            
      Data.m_pImg->SetTransColor(rgbQuad);
      Data.m_pImg->SetTransIndex(0);
       
       DWORD dwX = pProp->dwValue.GetAt(3);
       DWORD dwZ = pProp->dwValue.GetAt(4);
       DWORD dwY = pProp->dwValue.GetAt(5);              
       
       Data.m_dPosX = ((dwX & 0x00F00000)>>20);
       //dLo = ((double)((dwX & 0x000FFFFF)*100))/((double)0xFFFFF);
       //dLo /= 100.;
       //Data.m_dPosX += dLo;

       Data.m_dPosY = (dwY & 0x00F00000)>>20;
       //dLo = ((double)((dwY & 0x000FFFFF)*100))/((double)0xFFFFF);
       //dLo /= 100.;
       //Data.m_dPosY += dLo;

       Data.m_dPosZ = (dwZ & 0x00F00000)>>20;
       //dLo = ((double)((dwZ & 0x000FFFFF)*100))/((double)0xFFFFF);
       //dLo /= 100.;
       //Data.m_dPosZ += dLo;

       Data.m_dwDesc = pProp->dwDesc;

       m_aImgList.AddTail(Data);
     }
  }


  Display();
}

/////////////////////////////////////////////////////////////////////////////
void CFormLotPreview::Display()
{
   Invalidate();
}



void CFormLotPreview::OnDraw(CDC* pDC) 
{	
	CRect     rWnd;
  CPoint    ptCenter;
  _img_lot *pData;
  CPoint    ptDest;

  m_ST_frame.GetWindowRect(rWnd);
  ScreenToClient(rWnd);
  
  ptCenter.x = rWnd.Width()/2+rWnd.left;
  ptCenter.y = rWnd.Height()/2+rWnd.top;  

  double dLeft = ((double)m_dwSizeX)/2.;
  double dTop  = ((double)m_dwSizeY)/2.;  
  
  for (POSITION pos = m_aImgList.GetHeadPosition();pos;)
  { 
    pData = &m_aImgList.GetNext(pos);
    if (!pData->m_bShow) continue;
    if (pData && pData->m_pImg)
    {
      ptDest.x = ptCenter.x-(int)(dLeft*m_dwSize)+(int)(m_dwSize*(pData->m_dPosX));
      ptDest.y = ptCenter.y-(int)(dTop*m_dwSize)+(int)(m_dwSize*(pData->m_dPosY));      
      pData->m_pImg->Draw(pDC->m_hDC,ptDest.x,ptDest.y);      
    }
  }

  pDC->MoveTo(ptCenter.x-(int)(dLeft*m_dwSize),ptCenter.y-(int)(dTop*m_dwSize));
  pDC->LineTo(ptCenter.x+(int)(dLeft*m_dwSize),ptCenter.y-(int)(dTop*m_dwSize));
  pDC->LineTo(ptCenter.x+(int)(dLeft*m_dwSize),ptCenter.y+(int)(dTop*m_dwSize));
  pDC->LineTo(ptCenter.x-(int)(dLeft*m_dwSize),ptCenter.y+(int)(dTop*m_dwSize));
  pDC->LineTo(ptCenter.x-(int)(dLeft*m_dwSize),ptCenter.y-(int)(dTop*m_dwSize));

  for (DWORD iX = 1; iX <= m_dwSizeX; iX++)
  {
    pDC->MoveTo(ptCenter.x-(int)(dLeft*m_dwSize)+m_dwSize*iX,ptCenter.y-(int)(dTop*m_dwSize));
    pDC->LineTo(ptCenter.x-(int)(dLeft*m_dwSize)+m_dwSize*iX,ptCenter.y-(int)(dTop*m_dwSize)+m_dwSize*m_dwSizeY);
  }
  for (iX = 1; iX <= m_dwSizeY; iX++)
  {
    pDC->MoveTo(ptCenter.x-(int)(dLeft*m_dwSize),ptCenter.y-(int)(dTop*m_dwSize)+m_dwSize*iX);
    pDC->LineTo(ptCenter.x-(int)(dLeft*m_dwSize)+m_dwSize*m_dwSizeX,ptCenter.y-(int)(dTop*m_dwSize)+m_dwSize*iX);
  }

}

//////////////////////////////////////////////////////////////////
void CFormLotPreview::OnZoom() 
{
  if (m_RB_zoom1.GetCheck()) { m_dwSize = 8; m_iZoom = 0; }
  else if (m_RB_zoom2.GetCheck()) { m_dwSize =  16;  m_iZoom = 1; }
  else if (m_RB_zoom3.GetCheck()) { m_dwSize =  32;  m_iZoom = 2; }
  else if (m_RB_zoom4.GetCheck()) { m_dwSize =  64;  m_iZoom = 3; }
  else if (m_RB_zoom5.GetCheck()) { m_dwSize = 	128; m_iZoom = 4; }
  BuildStruct();
}

//////////////////////////////////////////////////////////////////
LRESULT CFormLotPreview::OnLotExcl(WPARAM wParam, LPARAM lParam)
{
  if (m_pEx)
     CheckDisplayed((CDWordArray*)wParam);
  return 1;  
}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
void CFormLotPreview::CheckDisplayed(CDWordArray *pExcl)
{
   _img_lot    *pData;
   POSITION     pos;
   BOOL         bFound;    
   
   for (pos = m_aImgList.GetHeadPosition();pos;)
   {
     pData = &m_aImgList.GetNext(pos);
     bFound = FALSE;
     if (pExcl)
       for (int iX = 0; iX < pExcl->GetSize() && !bFound; iX++)        
          bFound = pData->m_dwDesc == pExcl->GetAt(iX);                    
     pData->m_bShow = !bFound;
   }
  
   Invalidate();
}
