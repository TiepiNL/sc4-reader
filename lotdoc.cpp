#include "stdafx.h"
#include "reader.h"
#include "sim015.h"
#include "s3d_ext.h"
#include "common.h"
#include "ReaderDoc.h"
#include "lotdoc.h"
#include "fshtool.h"
#include "texture.h"	
#include "anim.h"


CLotDoc::CLotDoc()
{
  m_pEx = NULL;
  m_pDoc= NULL;
  m_iZoom  = 4;
}

CLotDoc::~CLotDoc()
{
  Reset();
}

void CLotDoc::Reset()
{
  _img_lot_3d *pData;  
  POSITION pos;
  for (pos = m_aImg00.GetHeadPosition();pos;)
  {
     pData = &m_aImg00.GetNext(pos);     
     if (pData->m_a3D) DelS3D(pData->m_a3D);
  }
  for (pos = m_aImg01.GetHeadPosition();pos;)
  {
     pData = &m_aImg01.GetNext(pos);     
     if (pData->m_a3D) DelS3D(pData->m_a3D);
  }

  for (pos = m_aImg02.GetHeadPosition();pos;)
  {
     pData = &m_aImg02.GetNext(pos);     
     if (pData->m_a3D) DelS3D(pData->m_a3D);
  }
  for (pos = m_aImg04.GetHeadPosition();pos;)   
  {
     pData = &m_aImg04.GetNext(pos);     
     if (pData->m_a3D) DelS3D(pData->m_a3D);
  }
}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
void CLotDoc::SetData(CReaderDoc *pDoc, _examplar *pEx)
{
  m_pDoc = pDoc;
  m_pEx  = pEx;
}


_img_lot_3d* CLotDoc::FindLot3D(_examplar_prop *pProp)
{
  _img_lot_3d *pLot;
  for (POSITION pos = m_aImg02.GetHeadPosition(); pos;)
  {
    pLot = &m_aImg02.GetNext(pos);
    if (pLot->m_pProp == pProp) return pLot;
  }
  for (pos = m_aImg00.GetHeadPosition(); pos;)
  {
    pLot = &m_aImg00.GetNext(pos);
    if (pLot->m_pProp == pProp) return pLot;
  }
  for (pos = m_aImg04.GetHeadPosition(); pos;)
  {
    pLot = &m_aImg04.GetNext(pos);
    if (pLot->m_pProp == pProp) return pLot;
  }
  for (pos = m_aImg01.GetHeadPosition(); pos;)
  {
    pLot = &m_aImg01.GetNext(pos);
    if (pLot->m_pProp == pProp) return pLot;
  }

  return NULL;
}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
void CLotDoc::BuildStruct()
{
    POSITION pos;
   int      iFsh;   

   CList<_examplar_prop*,_examplar_prop*> aProp;
   CList<_examplar_prop*,_examplar_prop*> aOverlayProp;
   CList<_examplar_prop*,_examplar_prop*> a3DProp;
   CList<_examplar_prop*,_examplar_prop*> aOtherProp;   
   CList<_examplar_prop*,_examplar_prop*> aPropsProp;   
  _examplar_prop *pProp,*pProp2;      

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
        if (pProp->dwValue.GetAt(1)==0x20)
        {
          POSITION pos2,oldPos2;
          BOOL bFound2 = FALSE;
          for (pos2 = aOverlayProp.GetHeadPosition(); pos2 && !bFound2;)
          {
            oldPos2 = pos2;
            pProp2 = aOverlayProp.GetNext(pos2);
            bFound2 = (pProp2->dwValue.GetAt(2) > pProp->dwValue.GetAt(2));
          }
          if (!bFound2)
            aOverlayProp.AddTail(pProp);
          else
          {
            aOverlayProp.InsertBefore(oldPos2,pProp);
          }
        }        
        else
        {
          POSITION pos2,oldPos2;
          BOOL bFound2 = FALSE;         
          for (pos2 = aProp.GetHeadPosition(); pos2 && !bFound2;)
          {
            oldPos2 = pos2;
            pProp2 = aProp.GetNext(pos2);
            bFound2 = (pProp2->dwValue.GetAt(2) > pProp->dwValue.GetAt(2));
          }
          if (!bFound2)
            aProp.AddTail(pProp);
          else
          {
            aProp.InsertBefore(oldPos2,pProp);
          }
        }
      }     
      if (pProp->dwValue.GetAt(0)==0x00)      
         a3DProp.AddHead(pProp);      
      if (pProp->dwValue.GetAt(0)==0x04)      
         aOtherProp.AddHead(pProp);      
      if (pProp->dwValue.GetAt(0)==0x01)
        aPropsProp.AddTail(pProp);
    }    
  } 
          
  for (pos =  aProp.GetHeadPosition(); pos;)
  {
     pProp = aProp.GetNext(pos);
     InitGroundTexture(pProp,m_aImg02);
  }   
  
  for (pos =  aOverlayProp.GetHeadPosition(); pos;)
  {
     pProp = aOverlayProp.GetNext(pos);
     InitGroundTexture(pProp,m_aImg02);
  } 
  

  if (a3DProp.GetCount())
  {
    pProp = a3DProp.GetHead();
    InitBuildingTexture(pProp);
  }
  
  for (pos = aOtherProp.GetHeadPosition(); pos;)
  {
    pProp = aOtherProp.GetNext(pos);    
    InitPropsTexture(pProp,m_aImg04,4);
  }
  
  for (iFsh = 0,pos = aPropsProp.GetHeadPosition(); pos;)
  {
    pProp = aPropsProp.GetNext(pos);
    InitPropsTexture(pProp,m_aImg01,1);
  } 
}          


////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
void CLotDoc::InitGroundTexture(_examplar_prop *pProp,CLot3DList &aImg)
{
  _entry         *pEntry;
  DWORD           dwInstance;
  _img_lot_3d    *pImgLot;                            

  // Find the property
  for (POSITION pos = aImg.GetHeadPosition(); pos;)
  {
    pImgLot = &aImg.GetNext(pos);
    if (pImgLot->m_dwDesc == pProp->dwDesc)
       return;
  }

  // Find the FSH bitmap
  dwInstance     = pProp->dwValue.GetAt(pProp->dwValue.GetSize()-1);
  dwInstance    += m_iZoom;
  pEntry         = m_pDoc->SearchFastInstance(dwInstance,ENT_FSH,NULL);

  if (pEntry)
  {              
      CxImage *pImg=NULL,*pAlpha=NULL;
      char * pBufferOut = NULL;
      char * pAlphaOut  = NULL;
      unsigned char * pBuffer;  
      int iSizeAlpha = 0; 
      ULONG iSize;
      
      pEntry->GetFile((char**)&pBuffer,&iSize);
			
      CMemRFile Output,Alpha;      
      if (FSHtoBMP(pBuffer,iSize,&Output,&Alpha))
      {
        	iSize      = Output.GetLength();								
          iSizeAlpha = Alpha.GetLength();
          pBufferOut = (char*)Output.Detach();			                
          if (iSizeAlpha)          
            pAlphaOut = (char*)Alpha.Detach();                    
      }      
    
      if (pBufferOut)
      {      
        pImg= new CxImage((BYTE *)pBufferOut,(DWORD)iSize,CXIMAGE_FORMAT_BMP);    			
        free(pBufferOut);
      }
      if (iSizeAlpha)
      {
        pAlpha = new CxImage((BYTE *)pAlphaOut,(DWORD)iSizeAlpha,CXIMAGE_FORMAT_BMP);    			        
        free(pAlphaOut);
      }		 	
      
      if (!pImg) return;

      DWORD dwSide,dwSide180,dwVal;
      dwVal     = pProp->dwValue.GetAt(2);      
      dwSide180 = (dwVal & 0xF0000000);
      if (dwSide180)
      {
          pImg->Mirror();
          if (pAlpha) pAlpha->Mirror();          
      }   
      pImg->Flip();
      if (pAlpha) pAlpha->Flip();          
      dwSide = (dwVal & 0x0000000F);      
      switch (dwSide)
      {
        case 1 :break;
        case 2 :pImg->RotateLeft(); if (pAlpha) pAlpha->RotateLeft();break;
        case 3 :pImg->Rotate180(); if (pAlpha) pAlpha->Rotate180(); break;
        case 0 :pImg->RotateRight();  if (pAlpha) pAlpha->RotateRight(); break;        
      }          

      GLuint iTexture;
      glGenTextures(1, &iTexture);  
      AddTexture(pImg,pAlpha,&iTexture,0);      
      
      delete pImg;
      delete pAlpha;

      _img_lot_3d Data; 
      Data.m_iType = 1;
      Data.m_aGLuint.Add(iTexture);
      Data.m_dwDesc= pProp->dwDesc;
      Data.m_pProp = pProp;
      m_aImg02.AddTail(Data);
  }
}


////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
void CLotDoc::InitPropsTexture(_examplar_prop *pProp,CLot3DList &aImg,int iMode)
{
   ULONG iSize = 0;  
  _entry *pEntry;
  //_3dm Data3D;
  long Data3D;
  _examplar ExData;  
  _examplar_prop *pRKTProp;
  DWORD   dwKey1;
  CString csName;

  CSave	* pSave = m_pDoc->GetSave();
  if (!pSave) return;

  _img_lot_3d    *pImgLot;                            
  for (POSITION pos = aImg.GetHeadPosition(); pos;)
  {
    pImgLot = &aImg.GetNext(pos);
    if (pImgLot->m_dwDesc == pProp->dwDesc)
      return;
  }

  DWORD dwInstance = pProp->dwValue.GetAt(pProp->dwValue.GetSize()-1);     
  DWORD dwGroup = 0;
  DWORD dwType = ENT_3DM;

  if (dwInstance>= 0xA0000000 && dwInstance <= 0xAFFFFFFF)
  {
    pEntry = NULL;
    int iChoice = 0;
    _examplar *pExA = NULL;          
    _examplar_prop *pPropA = NULL;
    for (POSITION posA = pSave->m_aExemplarType[0x1E].GetHeadPosition(); posA && !pEntry;)
    {
      pExA = pSave->m_aExemplarType[0x1E].GetNext(posA);      
      pPropA = pExA->FindProp(0x27812870);
      if (pPropA && pPropA->HasValue(dwInstance,PROP_UINT32))                           
         pEntry = pExA->entry;                                                                  
    }
    if (!pEntry)
    {
       pSave = m_pDoc->GetSimcity1();
       if (pSave)
       {
         for (POSITION posA = pSave->m_aExemplarType[0x1E].GetHeadPosition(); posA && !pEntry;)
         {
           pExA = pSave->m_aExemplarType[0x1E].GetNext(posA);
           pPropA = pExA->FindProp(0x27812870);
           if (pPropA && pPropA->HasValue(dwInstance,PROP_UINT32))                           
               pEntry = pExA->entry;                                                                       
         }
       }
    } 
  }
  else
  {
    pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_EXEMP,NULL);    
  }
  if (!pEntry) return;

  ExData.ExemplarDecode(pEntry);  
  pRKTProp = ExData.FindProp(0x27812825); 
  csName   = ExData.csName;
  if (pRKTProp && pRKTProp->dwValue.GetSize()>=3)
  {  
    dwInstance = pRKTProp->dwValue.GetAt(2);      
    dwGroup    = pRKTProp->dwValue.GetAt(1);
    dwType     = pRKTProp->dwValue.GetAt(0);    
  }
  else
  {
    pRKTProp = ExData.FindProp(0x27812824); 
    if (pRKTProp)
    {
       for (int iX = 0; iX < pRKTProp->dwValue.GetSize(); iX++)
       {
         dwKey1 = pRKTProp->dwValue.GetAt(iX);
         if (dwKey1 == 0x27812821 || dwKey1 == 0x27812820)      //Resource Key Type 1
         {
           dwInstance = pRKTProp->dwValue.GetAt(iX+3);
           dwGroup    = pRKTProp->dwValue.GetAt(iX+2);
           dwType     = pRKTProp->dwValue.GetAt(iX+1);
           break;
         }                  
       }
    }
    else
    {
      pRKTProp = ExData.FindProp(0x27812821); 
      if (pRKTProp && pRKTProp->dwValue.GetSize()>=3)
      {
        dwInstance = pRKTProp->dwValue.GetAt(2);      
        dwGroup    = pRKTProp->dwValue.GetAt(1);
        dwType     = pRKTProp->dwValue.GetAt(0); 
      }
      else                      

        return;
    }
  }

  pEntry = m_pDoc->SearchFastInstance(dwInstance,dwType,dwGroup);
  if (pEntry && pEntry->flag == FLG_MCO) 
  {
    _anim_info AnimData;
    DWORD dwInstance = *(DWORD*)(pEntry->buffer+8);  
    if (!m_pDoc->FillAnimInfo(dwInstance,AnimData)) return;

    pEntry = m_pDoc->SearchFastInstance(AnimData.mco.fsh_instance,AnimData.mco.fsh_type,AnimData.mco.fsh_group);
    if (!pEntry) return;

    ULONG iSize;
		unsigned char * pBuffer;      
		
    pEntry->GetFile((char**)&pBuffer,&iSize);
    
    CAnimation *pAnim;
   
                     
    pAnim = new CAnimation(pEntry,AnimData,2,ANIM_LOADLAST);        
    if (pAnim->m_BmpList.GetCount())
    {
      POSITION pos = pAnim->m_BmpList.GetTailPosition();
      pAnim->SetAnim(pos);          
      if (pAnim->m_AnimPos && pAnim->m_AnimPos->bmplist.GetHeadPosition())
      {
        CxImage *pImg = &pAnim->m_AnimPos->bmplist.GetHead();
        
        GLuint iTexture;
        glGenTextures(1, &iTexture);  
        AddTexture(pImg,NULL,&iTexture,0);         

        _img_lot_3d Data;   
        Data.m_aGLuint.Add(iTexture);
        Data.m_a3D   = NULL;
        Data.m_iType = 2;
        Data.m_dwDesc= pProp->dwDesc;
        Data.m_csName= csName;
        Data.m_pProp = pProp;   
        aImg.AddTail(Data);  
      }
    }   
    delete pAnim;
    
    return;
  }
  else
  if (pEntry && pEntry->flag != FLG_3DM) 
  {
    _img_lot_3d Data;   
    Data.m_iType = 0;
    Data.m_a3D   = NULL;
    Data.m_dwDesc= pProp->dwDesc;
    Data.m_csName= csName;
    Data.m_pProp = pProp;   
    aImg.AddTail(Data);   
    return;
  }

  switch (m_iZoom)
  {
      case 1: dwInstance+=0x100;  break;
      case 2: dwInstance+=0x200;  break;
      case 3: dwInstance+=0x300;  break;
      case 4: dwInstance+=0x400;  break;    
  }

  DWORD dwSide = pProp->dwValue.GetAt(2);
  dwSide &= 0xF;
  switch (dwSide)
  {
    case 0: dwInstance += 0x20; break;
    case 1: dwInstance += 0x30; break;    
    case 2: break;
    case 3: dwInstance += 0x10; break;
  }  
    
  if (iMode == 4)           // growing prop
    dwInstance += 0x30000;  
  
  pEntry = m_pDoc->SearchFastInstance(dwInstance,dwType,dwGroup);
  if (!pEntry) return;
     

  unsigned char * pBuffer;  
  pEntry->GetFile((char**)&pBuffer,&iSize);
	  
  Data3D = NewS3D();
  DecodeS3D(Data3D,(char*)pBuffer,iSize);  
  CList<DWORD,DWORD> aInstance;
  GetFSHInstance(Data3D,(long)&aInstance);
  
  _img_lot_3d Data;    
  for (pos = aInstance.GetHeadPosition(); pos;)
  {
    dwInstance = aInstance.GetNext(pos);
    pEntry = m_pDoc?m_pDoc->SearchFastInstance(dwInstance,ENT_FSH,NULL):NULL;
    Add3DTexture(pEntry,Data.m_aGLuint);
  }
   
   Data.m_a3D   = Data3D;
   Data.m_iType = 3;
   Data.m_dwDesc= pProp->dwDesc;
   Data.m_csName= csName;
   Data.m_pProp = pProp;   
   aImg.AddTail(Data);   
}



////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
void CLotDoc::InitBuildingTexture(_examplar_prop *pProp)
{
  ULONG iSize = 0;  
  _entry *pEntry;
  //_3dm Data3D;
  long Data3D;
  _examplar ExData,*pEx;
  _examplar_prop *pRKTProp;
  CString  csName;

  CSave	* pSave = m_pDoc->GetSave();
  	if (!pSave) return;

   _img_lot_3d    *pImgLot=NULL;                            
  for (POSITION pos = m_aImg00.GetHeadPosition(); pos;)
  {
    pImgLot = &m_aImg00.GetNext(pos);
    if (pImgLot->m_dwDesc == pProp->dwDesc)
      return;
  }

  DWORD dwInstance = pProp->dwValue.GetAt(pProp->dwValue.GetSize()-1);    

  pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_EXEMP,NULL);
  if (pEntry)
  {         
    ExData.ExemplarDecode(pEntry);
    pRKTProp = ExData.FindProp(0x27812821);    //Resource Key Type 1
    if (!pRKTProp || pRKTProp->dwValue.GetSize()<3) return;
  
    dwInstance = pRKTProp->dwValue.GetAt(2);      
    csName     = ExData.csName;
  }
  else
  {
     dwInstance += 0x10000000;      // == cohort family name

     for (POSITION pos = m_pDoc->m_aSaveLight.GetHeadPosition(); pos;)
     {
       CSaveLight *pLight = (CSaveLight *)m_pDoc->m_aSaveLight.GetNext(pos).GetSave();
       for (POSITION pos2 = pLight->m_aExemplar.GetHeadPosition(); pos2;)
       {
          pEx = &pLight->m_aExemplar.GetNext(pos2);
          if (pEx)
          {
            if (pEx->dwParentCohort[2] == dwInstance) 
            {
              if (pEx->entry) 
              {
                _entry *pEntry = pEx->entry;
                pEx->ExemplarDecode(pEntry);
              }
              pRKTProp = pEx->FindProp(0x27812821);    //Resource Key Type 1
              if (!pRKTProp || pRKTProp->dwValue.GetSize()<3) return;
              dwInstance = pRKTProp->dwValue.GetAt(2);      
              csName     = pEx->csName;
              break;
            }
          }
       }   
     }      
  }

  switch (m_iZoom)
  {
      case 1: dwInstance+=0x100;  break;
      case 2: dwInstance+=0x200;  break;
      case 3: dwInstance+=0x300;  break;
      case 4: dwInstance+=0x400;  break;    
  }

  DWORD dwSide = pProp->dwValue.GetAt(2);
  dwSide &= 0xF;
  switch (dwSide)
  {
    case 0: dwInstance += 0x20; break;
    case 1: dwInstance += 0x30; break;
    case 2: break;
    case 3: dwInstance += 0x10; break;
  }  
  

  pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_3DM,NULL);
  if (!pEntry) return;
     

  unsigned char * pBuffer;  
  pEntry->GetFile((char**)&pBuffer,&iSize);
	
   Data3D = NewS3D();
  DecodeS3D(Data3D,(char*)pBuffer,iSize);  
  CList<DWORD,DWORD> aInstance;
  GetFSHInstance(Data3D,(long)&aInstance);
   _img_lot_3d Data;   
  for (pos = aInstance.GetHeadPosition(); pos;)
  {
    dwInstance = aInstance.GetNext(pos);
    pEntry = m_pDoc?m_pDoc->SearchFastInstance(dwInstance,ENT_FSH,NULL):NULL;
    Add3DTexture(pEntry,Data.m_aGLuint);
  }
    
   Data.m_iType = 3;
   Data.m_a3D   = Data3D;
   Data.m_dwDesc= pProp->dwDesc;
   Data.m_csName= csName;
   Data.m_pProp = pProp;
   m_aImg00.AddTail(Data);     
}
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
void CLotDoc::Add3DTexture(_entry *pEntry,CGLuintArray& aGLuint)
{
  char * pBufferOut = NULL;
  char * pAlphaOut  = NULL;
  unsigned char * pBuffer;  
  int iSizeAlpha = 0; 
  ULONG iSize;

    if (pEntry)
		{   
   		pEntry->GetFile((char**)&pBuffer,&iSize);	
			
      CMemRFile Output,Alpha;      
      if (FSHtoBMP(pBuffer,iSize,&Output,&Alpha))
      {
        	iSize      = Output.GetLength();								          
          iSizeAlpha = Alpha.GetLength();
				  
          pBufferOut = (char*)Output.Detach();				  
          if (iSizeAlpha)          
            pAlphaOut  = (char*)Alpha.Detach();	                     
      }      
    }
    if (pBufferOut)
    {      
      AddTexture(pBufferOut,(DWORD)iSize,pAlphaOut,(DWORD)iSizeAlpha,aGLuint);      
      free(pBufferOut);
      if (pAlphaOut) free(pAlphaOut);
    }
}


void CLotDoc::AddTexture(char *pBuffer,DWORD iSize,char *pAlpha,DWORD iSizeAlpha,CGLuintArray&aGLuint)
{
  CxImage Image((BYTE*)pBuffer,iSize,CXIMAGE_FORMAT_BMP);  
  CxImage Alpha((BYTE*)pAlpha,iSizeAlpha,CXIMAGE_FORMAT_BMP);  
  
  GLuint iTexture;
  glGenTextures(1, &iTexture);  
  AddTexture(&Image,(iSizeAlpha)?&Alpha:NULL,&iTexture,0);
  aGLuint.Add(iTexture);
}

void CLotDoc::AddTexture(CxImage* pImg, CxImage* pAlpha,GLuint* pGLuint,int iIdx)
{  
  DWORD iDest(0),iSrc(0);
  DWORD dwSize = pImg->GetWidth()*pImg->GetHeight();
  DWORD dwSizeA= pAlpha?pAlpha->GetWidth()*pAlpha->GetHeight():0;
  BYTE  *pSrc = pImg->GetBits();
  BYTE  *pDest = new BYTE[dwSize*4];  
  BYTE  *pSrcA = pAlpha?pAlpha->GetBits():NULL;  
  BYTE  alpha;
    
  for (DWORD iX=0; iX<dwSize; iX++)  
  {
    alpha = 255;        
    if (pSrcA)
    {
      alpha = pSrcA[iX];
      //if (pSrcA[iX] == 0) alpha = 0;
    } 
    else 
    {
      if (pSrc[iSrc]==0 && pSrc[iSrc+1]==0 && pSrc[iSrc+2]==0)
        alpha =0;
    }
    pDest[iDest++]  =  pSrc[iSrc++];
    pDest[iDest++]  =  pSrc[iSrc++];
    pDest[iDest++]  =  pSrc[iSrc++];
    pDest[iDest++]  =  alpha;    
  } 
  	
 	glBindTexture(GL_TEXTURE_2D, pGLuint[iIdx]);                         //GL_BGRA_EXT	
  glTexImage2D(GL_TEXTURE_2D, 0, 4, pImg->GetWidth(), pImg->GetHeight(), 0, GL_BGRA_EXT, GL_UNSIGNED_BYTE, pDest);    
 	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
 	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);         

  delete []pDest;
}


