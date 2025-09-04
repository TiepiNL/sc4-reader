#include "stdafx.h"
#include "GlView.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "fshtool.h"
#include "GlViewS3D.h"
#include "s3d_ext.h"
#include <gl\gl.h>			// Header File For The OpenGL32 Library
#include <gl\glu.h>			// Header File For The GLu32 Library
#include <gl\glaux.h>		// Header File For The Glaux Library
#include "ximage.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

float g_rx   = 0;
float g_rz   = 0;
float g_ry   = 0;
float g_posx = 0;
float g_posy = 0;
float g_posz = 0;
float g_zoom = 0; 


CGlViewS3D::CGlViewS3D(CWnd *pclWnd,CWnd *pParent, long *p3DM)
 : CGlView(pclWnd)
{  
   m_bGrid     = TRUE;
   m_iSelected = 0;   
   m_p3DM      = p3DM;

   if (g_rx == 0)
      ResetCoord(); 
   else
   {
    m_rx =  g_rx;
    m_ry =  g_ry;
    m_rz =  g_rz;
    m_zoom =  g_zoom;
    m_posx =  g_posx;
    m_posy =  g_posy;
    m_posz =  g_posz;
   }

   for (int iX = 0; iX < 80; iX++)
     m_bGroup[iX] = TRUE;  

   m_pParent  = pParent;     
   m_bOnlyWire = FALSE;
   m_bWire     = FALSE;
   m_bTextured = TRUE;
   m_bColor    = FALSE;
   m_bBoth     = FALSE;
   m_maxX = m_maxY = 0;
   m_minX = m_minY = 0;
   m_bUseMinMax = FALSE;
   m_bShowSelFace= FALSE;
   m_bNight = FALSE;
   m_posz = 0;
   m_iFrame = -1;

   GetBlocksE(*p3DM,&m_BlockEx);   
}

int CGlViewS3D::OnCreate() 
{
  int iRet = CGlView::OnCreate();

  glEnable(GL_BLEND);
  glEnable(GL_ALPHA_TEST);
  glAlphaFunc(GL_GREATER,0);

  return iRet;
}

void CGlViewS3D::GetBlock()
{
  GetBlocksE(*m_p3DM,&m_BlockEx);   
}

void CGlViewS3D::ResetCoord()
{
   m_rx   =-131.;
   m_rz   = 25;
   m_ry   = 0;
   m_posx = 0;
   m_posy = 0;
   m_zoom = 1; 
   m_iFrame = -1;
}

void CGlViewS3D::SetSmooth()
{
  glShadeModel(GL_SMOOTH);  
}

void CGlViewS3D::SetFlat()
{
  glShadeModel(GL_FLAT);  
}



void CGlViewS3D::InitTexture(CReaderDoc *pDoc,DWORD dwPrefGroup)
{
  char * pBufferOut = NULL;
  char * pAlphaOut  = NULL;
  ULONG iSize = 0;
  int iSizeAlpha = 0; 
  
  DWORD dwInstance;
  CList<DWORD,DWORD> aInstance;
  GetFSHInstance(*m_p3DM,(long)&aInstance);
  
  glDeleteTextures(g_iTexture,g_pTexture);
  glGenTextures(max(aInstance.GetCount(),g_iTexture), g_pTexture);					// Create The Texture

  POSITION pos;
  int iFsh = 0;
  for ( pos = aInstance.GetHeadPosition(); pos; iFsh++)
  {    
    _entry		   *pEntry;    
    pBufferOut = NULL;
    dwInstance   = aInstance.GetNext(pos);	
    
    if (m_bNight) dwInstance += 0x8000;
    pEntry = pDoc?pDoc->SearchFastInstance(dwInstance,ENT_FSH,dwPrefGroup,NULL):NULL;
    if (!pEntry)  
      pEntry = pDoc?pDoc->SearchFastInstance(dwInstance,ENT_FSH,GRP_FSH,NULL):NULL;
    if (!pEntry)
      pEntry = pDoc?pDoc->SearchFastInstance(dwInstance,ENT_FSH,NULL,NULL):NULL;
    if (!pEntry && m_bNight)
    {
      dwInstance -= 0x8000;
      pEntry = pDoc?pDoc->SearchFastInstance(dwInstance,ENT_FSH,dwPrefGroup,NULL):NULL;
      if (!pEntry)  
        pEntry = pDoc?pDoc->SearchFastInstance(dwInstance,ENT_FSH,GRP_FSH,NULL):NULL;
      if (!pEntry)
        pEntry = pDoc?pDoc->SearchFastInstance(dwInstance,ENT_FSH,NULL,NULL):NULL;
    }
    if (pEntry)
		{      
			unsigned char * pBuffer;
      pEntry->GetFile((char**)&pBuffer,&iSize);

			CMemRFile Output,Alpha;      
      if (FSHtoBMP(pBuffer,iSize,&Output,&Alpha))
      {
        	iSize = Output.GetLength();								
          iSizeAlpha = Alpha.GetLength();
				  pBufferOut = new char[iSize];
          pAlphaOut  = new char[iSizeAlpha];
				  Output.Seek(0,CFile::begin);
				  Output.Read(pBufferOut,iSize);	                      
          Alpha.Seek(0,CFile::begin);
				  Alpha.Read(pAlphaOut,iSizeAlpha);	                      
      }      
    }
    if (pBufferOut)
    {      
      AddTexture(pBufferOut,(DWORD)iSize,pAlphaOut,(DWORD)iSizeAlpha,iFsh);
      delete []pBufferOut;
      if (pAlphaOut) delete []pAlphaOut;
    }
  }	
}


void CGlViewS3D::AddTexture(char *pBuffer,DWORD iSize,char *pAlpha,DWORD iSizeAlpha,int iIndex)
{
  CxImage Image((BYTE*)pBuffer,iSize,CXIMAGE_FORMAT_BMP);  
  CxImage Alpha((BYTE*)pAlpha,iSizeAlpha,CXIMAGE_FORMAT_BMP);  
  
  DWORD iDest(0),iSrc(0);
  DWORD dwSize = Image.GetWidth()*Image.GetHeight();
  DWORD dwSizeA= Alpha.GetWidth()*Alpha.GetHeight();
  BYTE  *pSrc = Image.GetBits();
  BYTE  *pDest = new BYTE[dwSize*4];  
  BYTE  *pSrcA = Alpha.GetBits();
  int iA = Alpha.GetSize();
  int iB = Image.GetSize();
  BYTE  alpha;
    
  for (DWORD iX=0; iX<dwSize; iX++)  
  {
    alpha = 255;        
   if (pSrcA && pSrcA[iX] == 0 && !m_bNight)
      alpha = 0;
    pDest[iDest++]  =  pSrc[iSrc++];
    pDest[iDest++]  =  pSrc[iSrc++];
    pDest[iDest++]  =  pSrc[iSrc++];
    pDest[iDest++]  =  alpha;    
  } 
  
	// Typical Texture Generation Using Data From The Bitmap
 	glBindTexture(GL_TEXTURE_2D, g_pTexture[iIndex]);                         //GL_BGRA_EXT
	//glTexImage2D(GL_TEXTURE_2D, 0, 3, Image.GetWidth(), Image.GetHeight(), 0, GL_BGR_EXT, GL_UNSIGNED_BYTE, Image.GetBits());    
  glTexImage2D(GL_TEXTURE_2D, 0, 4, Image.GetWidth(), Image.GetHeight(), 0, GL_BGRA_EXT, GL_UNSIGNED_BYTE, pDest);    
 	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
 	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);         

  delete []pDest;
}

void CGlViewS3D::OnDraw()
{
   wglMakeCurrent(m_hDC,m_hglRC);

   CRect rWnd;
	 m_pclWnd->GetWindowRect(&rWnd);
   m_pParent->ScreenToClient(rWnd);
   
   if (m_bUseMinMax)
   {
     DrawGLScene(0,TRUE,FALSE,FALSE,FALSE);
     glViewport(0,0,rWnd.Width(),rWnd.Height());						// Reset The Current Viewport
   }
  else
      glViewport((rWnd.Width()/2.0f)-384,(rWnd.Height()/2.0f)-384,768,768);						// Reset The Current Viewport

   glMatrixMode(GL_PROJECTION);		// Select The Projection Matrix
	 glLoadIdentity();					      // Reset The Projection Matrix	
   if (m_bUseMinMax)
   {
      double dDiffX = (m_maxX-m_minX);
      double dDiffY = (m_maxY-m_minY);  
      double dDiff  = max(dDiffX,dDiffY);
      double minX = m_minX-((dDiff-dDiffX)/2);
      double maxX = m_maxX+((dDiff-dDiffX)/2);
      double minY = m_minY-((dDiff-dDiffY)/2);
      double maxY = m_maxY+((dDiff-dDiffY)/2); 
      glOrtho( minX-15, maxX+15, minY-20,maxY+10, 40000, -40000);
   }

	 glMatrixMode(GL_MODELVIEW);			// Select The Modelview Matrix
	 glLoadIdentity();		

   DrawGLScene();
   SwapBuffers(m_hDC); 	
}

int CGlViewS3D::DrawGLScene(GLvoid)					// Here's Where We Do All The Drawing
{    
  int iX = 0, iY = 0 , iZ = 0;

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glLoadIdentity();						// Reset The View
	glTranslatef(m_posx,m_posy,m_posz);			// Move Left And Into The Screen  

	glRotatef(m_ry,0.0f,1.0f,0.0f);		// Rotate On It's Y Axis
  glRotatef(m_rx,1.0f,0.0f,0.0f);		// Rotate On It's X Axis  
  glRotatef(m_rz,0.0f,0.0f,1.0f);		// Rotate On It's Z Axis  
    
   
  if (!m_bOnlyWire)
  {
   
    if (m_bGrid)
    {
      glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);	 
      glDisable(GL_TEXTURE_2D); 
      glColor3f(0.0f,0.5f,1.0f);	
      
      if (!m_bUseMinMax)
      {
        for (iZ = -10; iZ <= 10; iZ+=2)
        {
             glBegin(GL_LINES);			    
             glVertex3f(float(-10/10.)*m_zoom,float(iZ/10.)*m_zoom,float(0/10.)*m_zoom);                  
             glVertex3f(float(10/10.)*m_zoom,float(iZ/10.)*m_zoom,float(0/10.)*m_zoom);                      
             glEnd();
        }  
        for (iX = -10; iX <= 10; iX+=2)
        {
             glBegin(GL_LINES);			    
             glVertex3f(float(iX/10.)*m_zoom,float(-10/10.)*m_zoom,float(0/10.)*m_zoom);                  
             glVertex3f(float(iX/10.)*m_zoom,float(10/10.)*m_zoom,float(0/10.)*m_zoom);                      
             glEnd();
        }  
         glColor3f(1.0f,1.0f,0.0f);	  
         glBegin(GL_LINES);					
         glVertex3f(float(-10/10.)*m_zoom,float(0/10.)*m_zoom,float(0/10.)*m_zoom);                  
         glVertex3f(float(10/10.)*m_zoom,float(0/10.)*m_zoom,float(0/10.)*m_zoom);                  
         glEnd();
         glBegin(GL_LINES);					
         glVertex3f(float(0/10.)*m_zoom,float(-10/10.)*m_zoom,float(0/10.)*m_zoom);                  
         glVertex3f(float(0/10.)*m_zoom,float(10/10.)*m_zoom,float(0/10.)*m_zoom);      
      }
      else
      {
        int iMaxY = (m_maxY/10)+20;
        int iMaxX = (m_maxX/10)+20;
        int iMax  = max(iMaxY,iMaxX);
        for (iZ = -iMax; iZ <= iMax; iZ+=2)
        {
             glBegin(GL_LINES);			    
             glVertex3f(float(-iMax),float(iZ),float(0/10.));                  
             glVertex3f(float(iMax),float(iZ),float(0/10.));                      
             glEnd();
        }  
        for (iX = -iMax; iX <= iMax; iX+=2)
        {
             glBegin(GL_LINES);			    
             glVertex3f(float(iX),float(-iMax),float(0.));                  
             glVertex3f(float(iX),float(iMax),float(0.));                      
             glEnd();
        }  
         glColor3f(1.0f,1.0f,0.0f);	  
         glBegin(GL_LINES);					
         glVertex3f(float(-iMax),float(0/10.),float(0/10.));                  
         glVertex3f(float(iMax),float(0/10.),float(0/10.));                  
         glEnd();
         glBegin(GL_LINES);					
         glVertex3f(float(0/10.),float(-iMax),float(0/10.));                  
         glVertex3f(float(0/10.),float(iMax),float(0/10.));      

      }
                  
      glEnd();
    }
  }
  else
  {
    m_bBoth     = FALSE;
	  m_bWire     = TRUE;
    m_bTextured = FALSE;

  }
  
  if (m_bBoth)
  {
    DrawGLScene(m_iSelected,TRUE,m_bColor,FALSE,FALSE);
    DrawGLScene(m_iSelected,FALSE,m_bColor,TRUE,TRUE);
  }
  else
    DrawGLScene(m_iSelected,m_bTextured,m_bColor,m_bOnlyWire,m_bWire);    
  return TRUE;										
}


void CGlViewS3D::DrawGLScene(int iSelected, BOOL bTextured, BOOL bColor, BOOL bOnlyWire,BOOL bWire) 
{
  int iBlueGroup(0);
  int iBlueElem(0) ;

  if (!m_p3DM) return;
  
  int iY = 0 ,  iTexture = 0 ;    

  float x,y,z,u,v;

   if (bTextured)
    glEnable(GL_TEXTURE_2D); 
  else
    glDisable(GL_TEXTURE_2D); 

  glPolygonMode(GL_FRONT_AND_BACK,bWire?GL_LINE:GL_FILL);	  

 
  if (!bColor)
    glColor3f(1.0f,1.0f,1.0f);	

  if (iSelected)
  {
    iBlueGroup = (iSelected / 10000)-1;
    iBlueElem  = iSelected % 10000;
  }

   WORD       t1,t2,t3;    
   int        iGroup=0;
  _s3d_primitive       *pPrim;   
  _s3d_index_block     *pIndex;
  _s3d_vertex_block    *pVertex;
  _s3d_vertex          *pVertexElem;
  
  POSITION    posPrim,posIndex,posVertex,posAnim,posFrame;    
       
  _s3d_animation_mesh *pMeshes;
  _s3d_animation_mesh_frame *pFrame;
  for (posAnim =  m_BlockEx.anim.meshes.GetHeadPosition(); posAnim;)
  {
      pMeshes = &m_BlockEx.anim.meshes.GetNext(posAnim);

      posFrame =  pMeshes->frames.GetHeadPosition();
      pFrame   = NULL;
      
      if (m_iFrame!=-1)               
      {
        posFrame = pMeshes->frames.FindIndex(m_iFrame);
        if (!posFrame) m_iFrame = 0;
      }
      
      if (posFrame)
      {  
         pFrame = &pMeshes->frames.GetNext(posFrame);
         posIndex = m_BlockEx.indice.FindIndex(pFrame->indexBlock);
         posVertex= m_BlockEx.vertex.FindIndex(pFrame->vertBlock);
         posPrim  = m_BlockEx.primitive.FindIndex(pFrame->primBlock);
         pIndex  = NULL;        if (posIndex)  pIndex = &m_BlockEx.indice.GetAt(posIndex);
         pVertex = NULL;        if (posVertex) pVertex = &m_BlockEx.vertex.GetAt(posVertex);
         pPrim   = NULL;        if (posPrim)   pPrim = &m_BlockEx.primitive.GetAt(posPrim);
      
         iGroup =  pFrame->materialBlock;

         if (!pIndex || !pVertex || !pPrim) continue;

          if (iGroup < 80 && m_bGroup[iGroup]==0) continue;       
      
          if (bTextured)
            	  glBindTexture(GL_TEXTURE_2D, g_pTexture[iGroup]);
           
          if (iSelected && m_bShowSelFace)
          {
               if (!iBlueElem && iBlueGroup == iGroup)
                    glColor3f(0.0f,0.0f,1.0f);
               else
                    glColor3f(1.0f,1.0f,1.0f);
          }
      
      
           glBegin(GL_TRIANGLES);	
           for (int iIndx = 0; iIndx < pIndex->indices.GetSize()/3; iIndx++)
           {
              t1 = pIndex->indices.GetAt(iIndx*3);
              t2 = pIndex->indices.GetAt(iIndx*3+1);
              t3 = pIndex->indices.GetAt(iIndx*3+2);
          
              if (t1 >= pVertex->vertices.GetSize()  ||
                  t2 >= pVertex->vertices.GetSize()  ||
                  t3 >= pVertex->vertices.GetSize())
              {
                 TRACE("\nERREUR");
                 continue;
              }
                 
             
              if (iSelected && iBlueElem && m_bShowSelFace)
              {            
                 if (iBlueElem == iIndx+1 && iBlueGroup == iGroup)
                    glColor3f(0.0f,0.0f,1.0f);
                 else
                   glColor3f(1.0f,1.0f,1.0f);
              }
          
          
              if (bColor) glColor3f(1.0f,0.0f,0.0f);	
           	  pVertexElem = &pVertex->vertices.GetAt(t1);
              x = pVertexElem->x;
              y = pVertexElem->y;
              z = pVertexElem->z;    	  	
              u = pVertexElem->u0;
              v = pVertexElem->v0;    	  	
              if (bTextured) glTexCoord2f(u, -v);
              if (m_bUseMinMax)
                 glVertex3f(x,z,y);     
              else 
                 glVertex3f(float(x/100.)*m_zoom,float(z/100.)*m_zoom,float(y/100.)*m_zoom);                  
              m_maxX = max(m_maxX,x);
              m_maxY = max(m_maxY,y);         
              m_minX = min(m_minX,x);
              m_minY = min(m_minY,y);  
             
             if (bColor)  glColor3f(0.0f,1.0f,0.0f);
           	 pVertexElem = &pVertex->vertices.GetAt(t2);
              x = pVertexElem->x;
              y = pVertexElem->y;
              z = pVertexElem->z;    	  	
              u = pVertexElem->u0;
              v = pVertexElem->v0; 
             if (bTextured) glTexCoord2f(u, -v);
             if (m_bUseMinMax)
                glVertex3f(x,z,y);     
             else          
                glVertex3f(float(x/100.)*m_zoom,float(z/100.)*m_zoom,float(y/100.)*m_zoom);         
             m_maxX = max(m_maxX,x);
             m_maxY = max(m_maxY,y);         
             m_minX = min(m_minX,x);
             m_minY = min(m_minY,y);  
           
             if (bColor)  glColor3f(0.0f,0.0f,1.0f);
           	 pVertexElem = &pVertex->vertices.GetAt(t3);         
              x = pVertexElem->x;
              y = pVertexElem->y;
              z = pVertexElem->z;    	  	
              u = pVertexElem->u0;
              v = pVertexElem->v0;  
             if (bTextured) glTexCoord2f(u, -v);  
             if (m_bUseMinMax)
                glVertex3f(x,z,y);     
             else          
                glVertex3f(float(x/100.)*m_zoom,float(z/100.)*m_zoom,float(y/100.)*m_zoom);         
             m_maxX = max(m_maxX,x);
             m_maxY = max(m_maxY,y);         
             m_minX = min(m_minX,x);
             m_minY = min(m_minY,y);            
           }
         
           glEnd();						// Done Drawing The Pyramid
      }
                                                    
  }  
                       
/*  WORD       t1,t2,t3;  
  _s3d_vertex *pVertex;
  _s3d_block  Block;
  long lCount = GetBlocksCount(*m_p3DM,2);
  for (int iX = 0; iX < lCount; iX++)
  {
    if (iX < 80 && m_bGroup[iX]==0) continue;       

    if (bTextured)
     	  glBindTexture(GL_TEXTURE_2D, g_pTexture[iX]);
    
    if (iSelected && m_bShowSelFace)
    {
        if (!iBlueElem && iBlueGroup == iX)
             glColor3f(0.0f,0.0f,1.0f);
        else
             glColor3f(1.0f,1.0f,1.0f);
    }

    if (GetBlocksT(*m_p3DM,iX,&Block))
    {
        glBegin(GL_TRIANGLES);	
        for (int iIndx = 0; iIndx < Block.indices.GetSize()/3; iIndx++)
        {
          t1 = Block.indices.GetAt(iIndx*3);
          t2 = Block.indices.GetAt(iIndx*3+1);
          t3 = Block.indices.GetAt(iIndx*3+2);

          if (t1 >= Block.vertex_blocks.GetSize()  ||
              t2 >= Block.vertex_blocks.GetSize()  ||
              t3 >= Block.vertex_blocks.GetSize())
          {
             TRACE("\nERREUR");
             continue;
          }
             
         
          if (iSelected && iBlueElem && m_bShowSelFace)
          {            
             if (iBlueElem == iIndx+1 && iBlueGroup == iX)
                glColor3f(0.0f,0.0f,1.0f);
             else
               glColor3f(1.0f,1.0f,1.0f);
          }


          if (bColor) glColor3f(1.0f,0.0f,0.0f);	
    		  pVertex = &Block.vertex_blocks.GetAt(t1);
          x = pVertex->x;
          y = pVertex->y;
          z = pVertex->z;    	  	
          u = pVertex->u0;
          v = pVertex->v0;    	  	
          if (bTextured) glTexCoord2f(u, -v);
          if (m_bUseMinMax)
             glVertex3f(x,z,y);     
          else 
             glVertex3f(float(x/100.)*m_zoom,float(z/100.)*m_zoom,float(y/100.)*m_zoom);                  
          m_maxX = max(m_maxX,x);
          m_maxY = max(m_maxY,y);         
          m_minX = min(m_minX,x);
          m_minY = min(m_minY,y);  
         
         if (bColor)  glColor3f(0.0f,1.0f,0.0f);
    		 pVertex = &Block.vertex_blocks.GetAt(t2);
         x = pVertex->x;
         y = pVertex->y;
         z = pVertex->z;    	  	
         u = pVertex->u0;
         v = pVertex->v0;   
         if (bTextured) glTexCoord2f(u, -v);
         if (m_bUseMinMax)
            glVertex3f(x,z,y);     
         else          
            glVertex3f(float(x/100.)*m_zoom,float(z/100.)*m_zoom,float(y/100.)*m_zoom);         
         m_maxX = max(m_maxX,x);
         m_maxY = max(m_maxY,y);         
         m_minX = min(m_minX,x);
         m_minY = min(m_minY,y);  
    
         if (bColor)  glColor3f(0.0f,0.0f,1.0f);
    		 pVertex = &Block.vertex_blocks.GetAt(t3);         
         x = pVertex->x;
         y = pVertex->y;
         z = pVertex->z;    	  	
         u = pVertex->u0;
         v = pVertex->v0;   
         if (bTextured) glTexCoord2f(u, -v);  
         if (m_bUseMinMax)
            glVertex3f(x,z,y);     
         else          
            glVertex3f(float(x/100.)*m_zoom,float(z/100.)*m_zoom,float(y/100.)*m_zoom);         
         m_maxX = max(m_maxX,x);
         m_maxY = max(m_maxY,y);         
         m_minX = min(m_minX,x);
         m_minY = min(m_minY,y);  


        }

        glEnd();						// Done Drawing The Pyramid
    }  
  }
*/	         
}    
      