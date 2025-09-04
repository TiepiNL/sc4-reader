#include "stdafx.h"
#include "Reader.h"
#include "ximage.h"
#include "sim015.h"
#include "common.h"
#include "fshtool.h"
#include "anim.h"
#include "ximagif.h"

CAnimation::CAnimation(_entry *pEntry,_anim_info &AnimData, int iMode, int iLoad)
{
	m_Anim  = AnimData;
  m_iFrame= m_Anim.mco.frame_nb;
  m_iMode = iMode;
  m_iLoad = iLoad;
  m_AnimPos = NULL;

  if (pEntry->flag == FLG_FSH)
  {
    ULONG iSize;
		unsigned char * pBuffer;      
		pEntry->GetFile((char**)&pBuffer,&iSize);

    m_FshList.RemoveAll();
    FSHtoBMP(pBuffer,iSize,m_FshList);
      //BuildBmpList();        

    m_Brush.CreateSolidBrush(RGB(214,211,206));
    m_Pen.CreatePen(PS_SOLID,1,RGB(214,211,206));
  }
}


CAnimation::~CAnimation()
{
  m_BmpList.RemoveAll();
}

BOOL CAnimation::BuildBmpList()
{
  _f1b_elem * pElem=NULL;
  int  iX = 0;  

  CArray<_f1b_elem*,_f1b_elem*> aElem;

  m_BmpList.RemoveAll();
  
  for (iX = 0; iX < m_Anim.f1b_5.f1b_elem.GetSize(); iX++)
  {
     pElem  = &m_Anim.f1b_5.f1b_elem[iX];     
     aElem.Add(pElem);     
  }  
  for (iX = 0; iX < m_Anim.f1b_4.f1b_elem.GetSize(); iX++)
  {
     pElem  = &m_Anim.f1b_4.f1b_elem[iX];     
     aElem.Add(pElem);     
  }  
  for (iX = 0; iX < m_Anim.f1b_3.f1b_elem.GetSize(); iX++)
  {
     pElem  = &m_Anim.f1b_3.f1b_elem[iX];     
     aElem.Add(pElem);     
  }  
  for (iX = 0; iX < m_Anim.f1b_2.f1b_elem.GetSize(); iX++)
  {
     pElem  = &m_Anim.f1b_2.f1b_elem[iX];     
     aElem.Add(pElem);     
  }
  for (iX = 0; iX < m_Anim.f1b_1.f1b_elem.GetSize(); iX++)
  {
     pElem  = &m_Anim.f1b_1.f1b_elem[iX];     
     aElem.Add(pElem);     
  }

  switch (m_iLoad)
  {
    case ANIM_LOADALL:
      for (iX = 0; iX < aElem.GetSize(); iX++)
      {
        pElem = aElem.GetAt(iX);
        AddElem(pElem);
      }
      break;
    case ANIM_LOADLAST:
      if (aElem.GetSize()>0)
        AddElem(aElem.GetAt(aElem.GetSize()-1));
      break;
  }

  

  return TRUE;
}

BOOL CAnimation::AddElem(_f1b_elem * pElem)
{
     BOOL bFound = FALSE;
     int  iX = 0;

     if (pElem)
     {      
       _fsh_bmp      *pFshBmp;
       CxImage       *pCxImage,*pAlphaImg;
       _anim_bmplist Data;
       Data.elem = *pElem;       
       int iPlane = pElem->plane;
    
       pFshBmp = GetPlane(iPlane);
       if (!pFshBmp) return 0;
       FshBmpToCxImage(m_iMode,pFshBmp,&pCxImage,&pAlphaImg);          
       if (!pCxImage)
       {
         if (pAlphaImg) delete pAlphaImg;
         return 0;
       }
    
       UINT iHOffset = pElem->file_pos/pCxImage->GetWidth();
       UINT iWOffset = pElem->file_pos % pCxImage->GetWidth();
       for (int iImg = 0; iImg < m_iFrame;)
       {
          for (; (iWOffset+Data.elem.width) <= pCxImage->GetWidth() && iImg < m_iFrame; iImg++)
          {
             CxImage *pImg = new CxImage(*pCxImage);
             pImg->Crop(iWOffset,iHOffset,iWOffset+Data.elem.width,iHOffset+Data.elem.height);
         
             if (m_iMode == 2 && pAlphaImg)
             {            
               CxImage *pAlpha = new CxImage(*pAlphaImg);               
               pAlpha->Crop(iWOffset,iHOffset,iWOffset+Data.elem.width,iHOffset+Data.elem.height);
               pAlpha->GrayScale();               
               pImg->AlphaSet(*pAlpha);
               delete pAlpha;
             }       
             iWOffset += Data.elem.width;
             Data.bmplist.AddTail(*pImg);             
             delete pImg;
          } 
          iHOffset += Data.elem.height;
          iWOffset = 0;
          if ((iHOffset+Data.elem.height) > pCxImage->GetHeight() && iImg < m_iFrame)
          {
             pFshBmp = GetPlane(++iPlane);             

             if (pAlphaImg) delete pAlphaImg; 
             pAlphaImg = NULL;
             if (pCxImage) delete pCxImage;       
             pCxImage  = NULL;
             if (!pFshBmp) break;

             FshBmpToCxImage(m_iMode,pFshBmp,&pCxImage,&pAlphaImg);   
             if (!pCxImage)
             {
               if (pAlphaImg) delete pAlphaImg;
               return 0;
             }
             iHOffset = 0;
          } 
          if (iHOffset>= pCxImage->GetHeight())  // Change page          
            iHOffset = 0;          
       }
       m_BmpList.AddTail(Data);        

       if (pAlphaImg) delete pAlphaImg;
       if (pCxImage) delete pCxImage;       
     }    
  
  return TRUE;
}

////////////////////////////////////////////
////////////////////////////////////////////
////////////////////////////////////////////
void CAnimation::SetMode(int iMode)
{
  m_iMode   = iMode;  
  m_AnimPos = NULL;
  m_ImgPos  = NULL;
  BuildBmpList();
}

////////////////////////////////////////////
////////////////////////////////////////////
////////////////////////////////////////////
_fsh_bmp *CAnimation::GetPlane(int iPlane)
{
  _fsh_bmp      *pFshBmp;
  BOOL  bFound = FALSE;
  POSITION pos;
  int      iX;
  for (pos = m_FshList.GetHeadPosition(),iX=0;pos && !bFound;iX++)
  {
     pFshBmp = &m_FshList.GetNext(pos);
     bFound  = iX == iPlane;
  }
  if (!bFound) return NULL; // plane not found
  return pFshBmp;
}

void CAnimation::FshBmpToCxImage(int iMode,_fsh_bmp *pFsh,CxImage ** pCxImg,CxImage ** pAlphaImg)
{
   char * pBufferOut = NULL, *pAlphaOut = NULL;       
   int iSize      = pFsh->Bmp.GetLength();
   int iAlphaSize = pFsh->Alpha.GetLength();			       
   
   *pCxImg = *pAlphaImg = NULL;

   switch (iMode)
   {
        case 0:         
          if (!iSize) return;
          pBufferOut = new char[iSize];
          pFsh->Bmp.Seek(0,CFile::begin);
	        pFsh->Bmp.Read(pBufferOut,iSize);		          
          break;
        case 1:
          if (!iAlphaSize) return;
          pBufferOut = new char[iAlphaSize];
          pFsh->Alpha.Seek(0,CFile::begin);
	        pFsh->Alpha.Read(pBufferOut,iAlphaSize);		          
          break;
         case 2:
          if (!iSize) return;
          pBufferOut = new char[iSize];
          pFsh->Bmp.Seek(0,CFile::begin);
	        pFsh->Bmp.Read(pBufferOut,iSize);          
          if (iAlphaSize)
          {
            pAlphaOut = new char[iAlphaSize];
            pFsh->Alpha.Seek(0,CFile::begin);
	          pFsh->Alpha.Read(pAlphaOut,iAlphaSize);		              
          }
          break;
    }       
   if (pBufferOut)
   {
     *pCxImg    = new CxImage((BYTE *)pBufferOut,(DWORD)iSize,CXIMAGE_FORMAT_BMP);      
     delete pBufferOut;
   }
   if (pAlphaOut && iMode == 2)
   {
      *pAlphaImg = new CxImage((BYTE *)pAlphaOut,(DWORD)iAlphaSize,CXIMAGE_FORMAT_BMP);    			
      delete pAlphaOut;
   }
}
////////////////////////////////////////////
////////////////////////////////////////////
////////////////////////////////////////////
////////////////////////////////////////////
////////////////////////////////////////////
////////////////////////////////////////////
void CAnimation::SetAnim(POSITION pos)
{
  m_AnimPos = &m_BmpList.GetAt(pos); 
}

void CAnimation::ResetPos()
{
  m_ImgPos = NULL;
}

CxImage  *CAnimation::GetImage(POSITION pos)
{         
  if (!m_AnimPos || m_AnimPos->bmplist.GetCount()==0) return NULL;
  if (pos == NULL)
    return (CxImage*)&m_AnimPos->bmplist.GetHead();
  else
   return (CxImage*)&m_AnimPos->bmplist.GetAt(pos);
}
     

void CAnimation::NextPos()
{
  if (!m_AnimPos || m_AnimPos->bmplist.GetCount()==0) return;
  if (m_ImgPos == NULL)
    m_ImgPos = m_AnimPos->bmplist.GetHeadPosition();
  else
    m_AnimPos->bmplist.GetNext(m_ImgPos);
}
     

void CAnimation::Draw(HDC hDC,int x, int y, double dZoom)
{
  CDC *pDC = CDC::FromHandle(hDC);
  CxImage* pImg = NULL;
  pImg = GetImage(m_ImgPos);
  if (!pImg) return;

  CDC memDC ;
  CBitmap Bmp;
  memDC .CreateCompatibleDC(pDC);
  Bmp.CreateCompatibleBitmap(pDC,(long)(pImg->GetWidth()*dZoom),(long)(pImg->GetHeight()*dZoom));
  memDC.SelectObject(&Bmp);
  
  memDC .SelectObject(&m_Brush);
  memDC .SelectObject(&m_Pen);      
  memDC .Rectangle(0,0,(long)(pImg->GetWidth()*dZoom),(long)(pImg->GetHeight()*dZoom));
  if (dZoom == 1.0)
    pImg->Draw(memDC .m_hDC,0,0);
  else
    pImg->Draw(memDC .m_hDC,0,0,(long)(pImg->GetWidth()*dZoom),(long)(pImg->GetHeight()*dZoom));

  pDC->BitBlt(x,y,(long)(pImg->GetWidth()*dZoom),(long)(pImg->GetHeight()*dZoom),&memDC ,0,0,SRCCOPY);
}

void CAnimation::ExportGIF()
{ 
  if (!m_AnimPos || m_AnimPos->bmplist.GetCount()==0) return;
   
  CList<CxImage,CxImage&> ImgList;
  CxImage* pImg;
  for (POSITION pos = m_AnimPos->bmplist.GetHeadPosition(); pos;)
  {  
    CxImage ima1;
    pImg = (CxImage*)&m_AnimPos->bmplist.GetNext(pos);
    ima1.Copy(*pImg);
    ImgList.AddTail(ima1);
  }
  
  int iX;  
  LPVOID* pimage = new LPVOID[ImgList.GetCount()];
  for (pos = ImgList.GetHeadPosition(),iX=0; pos;iX++)
  {
    pImg = &ImgList.GetNext(pos);
    pImg->DecreaseBpp(8,0,0);
    //pImg->SetTransIndex(pImg->GetPixelIndex(0,0));
    pImg->SetFrameDelay(11);
    (*(pimage+iX))=pImg;
  }
				
	FILE* hFile;
	hFile = fopen("ani.gif","wb");

	CxImageGIF multiimage;
	multiimage.SetLoops(10);
	multiimage.SetDisposalMethod(2);
	multiimage.Encode(hFile,(CxImage**)pimage,ImgList.GetCount());

	fclose(hFile);	

	AfxMessageBox("file ""ani.gif"" saved to disk",MB_OK);

}