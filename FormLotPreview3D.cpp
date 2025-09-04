// FormLotPreview3D.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"   
#include "s3d_ext.h"
#include "ReaderDoc.h"
#include "common.h"
#include "FormLotPreview3D.h"
#include "DlgProgress.h"
#include "fshtool.h"
#include <gl\glaux.h>		// Header File For The Glaux Library
#include "texture.h"	
#include "anim.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static GLuint g_pTexture[200];


/////////////////////////////////////////////////////////////////////////////
// CFormLotPreview3D

IMPLEMENT_DYNCREATE(CFormLotPreview3D, CFormView)

CFormLotPreview3D::CFormLotPreview3D()
	: CFormView(CFormLotPreview3D::IDD)
{
	//{{AFX_DATA_INIT(CFormLotPreview3D)
	//}}AFX_DATA_INIT
   m_pEx = NULL;   
   m_pclGlView = NULL;   
    
   m_ry  = 0;
   m_rx  = 0;
   m_rz  = 0;
   m_posx = 0;
   m_posy = 0;      
   m_gen_zoom = 0.46f;
   m_dwSelected = 0;
}

CFormLotPreview3D::~CFormLotPreview3D()
{
 
  if (m_pclGlView)
  {
    m_pclGlView->OnDestroy();
    delete m_pclGlView;
  }
}

void CFormLotPreview3D::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormLotPreview3D)
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormLotPreview3D, CFormView)
	//{{AFX_MSG_MAP(CFormLotPreview3D)
  ON_WM_SIZE()
	ON_WM_RBUTTONUP()
	//}}AFX_MSG_MAP
  ON_MESSAGE(WM_USER_LOTEXCL, OnLotExcl)
  ON_MESSAGE(WM_USER_GETINFO, OnGetInfo)
  ON_MESSAGE(WM_USER_DISPLAY, OnDisplaySel)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormLotPreview3D message handlers

void CFormLotPreview3D::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	  

  m_pclGlView = new CGlView(this);
  m_pclGlView->OnCreate();  

  glEnable(GL_BLEND);
  glEnable(GL_ALPHA_TEST);
  glAlphaFunc(GL_GREATER,0);    
  glPolygonMode(GL_FRONT_AND_BACK,GL_FILL); //GL_LINE); //GL_FILL);	  
	
  m_rx =-135.;
  m_rz = 23; 
  m_ry = 0;
  

  OnSize(0,m_iCX,m_iCY);	
}

void CFormLotPreview3D::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);

 	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;	
}

/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
void CFormLotPreview3D::SetData(CReaderDoc* pDoc, _entry *pEntry)
{
  m_Ex.ExemplarDecode(pEntry);
  SetPtr(pDoc,&m_Ex);  
}

void CFormLotPreview3D::SetPtr(CReaderDoc* pDoc, _examplar *pEx)
{
  m_pEx  = pEx;
  m_pDoc = pDoc;    
  BeginWaitCursor();
  
  CSaveLight *pLight;
  if (m_pDoc->m_aSaveLight.GetCount())
  {
    pLight = (CSaveLight *)m_pDoc->m_aSaveLight.GetHead().GetSave();    
    if (!pLight->m_aExemplar.GetCount())
		  pLight->LoadExemplar();
  }	

  m_LotDoc.SetData(pDoc,pEx);
  m_LotDoc.BuildStruct();
  EndWaitCursor();
}


////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
void CFormLotPreview3D::CheckDisplayed(CDWordArray *pExcl)
{
   _img_lot_3d *pData;
   POSITION     pos;
   BOOL         bFound;

   for (pos = m_LotDoc.m_aImg00.GetHeadPosition();pos;)
   {
     pData = &m_LotDoc.m_aImg00.GetNext(pos);     
     bFound= FALSE;
     if (pExcl)             
        for (int iX = 0; iX < pExcl->GetSize() && !bFound; iX++)        
          bFound = pData->m_dwDesc == pExcl->GetAt(iX);                    
     pData->m_bShow = !bFound;
   }
  
   for (pos = m_LotDoc.m_aImg01.GetHeadPosition();pos;)
   {
     pData = &m_LotDoc.m_aImg01.GetNext(pos);     
     bFound= FALSE;
     if (pExcl)             
        for (int iX = 0; iX < pExcl->GetSize() && !bFound; iX++)        
          bFound = pData->m_dwDesc == pExcl->GetAt(iX);                    
     pData->m_bShow = !bFound;
   }

   for (pos = m_LotDoc.m_aImg02.GetHeadPosition();pos;)
   {
     pData = &m_LotDoc.m_aImg02.GetNext(pos);     
     bFound= FALSE;
     if (pExcl)             
        for (int iX = 0; iX < pExcl->GetSize() && !bFound; iX++)        
          bFound = pData->m_dwDesc == pExcl->GetAt(iX);                    
     pData->m_bShow = !bFound;
   }

   for (pos = m_LotDoc.m_aImg04.GetHeadPosition();pos;)
   {
     pData = &m_LotDoc.m_aImg04.GetNext(pos);     
     bFound= FALSE;
     if (pExcl)             
        for (int iX = 0; iX < pExcl->GetSize() && !bFound; iX++)        
          bFound = pData->m_dwDesc == pExcl->GetAt(iX);                    
     pData->m_bShow = !bFound;
   }
    
   Invalidate();
}

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormLotPreview3D::OnDraw(CDC* pDC) 
{		 
  wglMakeCurrent(m_pclGlView->m_hDC,m_pclGlView->m_hglRC);

	DrawGLScene();  
}


int CFormLotPreview3D::DrawGLScene(GLvoid)					// Here's Where We Do All The Drawing
{     
  BOOL bTextured = TRUE;
  BOOL bWire = FALSE;
 
  CRect rWnd;
  GetClientRect(&rWnd); 

  
  
  //glViewport(0,0,rWnd.Width(),rWnd.Height());						// Reset The Current Viewport
  glViewport((rWnd.Width()/2.0f)-384,(rWnd.Height()/2.0f)-384,768,768);						// Reset The Current Viewport    


	glMatrixMode(GL_PROJECTION);		// Select The Projection Matrix
	glLoadIdentity();					      // Reset The Projection Matrix	
  
  glOrtho( -20*m_gen_zoom, 20*m_gen_zoom, -15*m_gen_zoom,25*m_gen_zoom, 40000, -40000);

	glMatrixMode(GL_MODELVIEW);							// Select The Modelview Matrix
	glLoadIdentity();		                     

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glLoadIdentity();						// Reset The View

  if (bTextured)
    glEnable(GL_TEXTURE_2D);              
  else
    glDisable(GL_TEXTURE_2D); 
 
  glPolygonMode(GL_FRONT_AND_BACK,bWire?GL_LINE:GL_FILL);	  

  glTranslatef(0,-0.5f,0.0f);  

  glRotatef(m_rx,1.0f,0.0f,0.0f);		// Rotate On It's X Axis  
  glRotatef(m_rz,0.0f,0.0f,1.0f);		// Rotate On It's Z Axis  
  glRotatef(m_ry,0.0f,1.0f,0.0f);		// Rotate On It's Z Axis  


  DrawBuilding(&m_LotDoc.m_aImg00);  
  DrawBuilding(&m_LotDoc.m_aImg04);
  DrawBuilding(&m_LotDoc.m_aImg01);  
  DrawGround();    
  
  SwapBuffers(m_pclGlView->m_hDC); 

	return TRUE;								
}    


//////////////////////////////////////////////////////////////////
void CFormLotPreview3D::DrawBuilding(CLot3DList *pLot)
{
  _img_lot_3d   *pImgData; 
  GLuint        glUint;
  long          lData;

  int  iY = 0 , iTexture = 0 , iGroup = -1;  
  float x,y,z,u,v;    

  double dIntX = 2./(double)m_LotDoc.m_dwSizeX;
  double dIntY = 2./(double)m_LotDoc.m_dwSizeY; 
  
  DWORD dwX,dwZ,dwY;   
  float dPosX,dPosY,dPosZ;   

  for (POSITION pos = pLot->GetHeadPosition(); pos; ) 
  {      
    pImgData = &pLot->GetNext(pos);    
    if (!pImgData->m_bShow) continue;
    lData  = pImgData->m_a3D;    
    
    dwX = pImgData->m_pProp->dwValue.GetAt(3);
    dwZ = pImgData->m_pProp->dwValue.GetAt(4);
    dwY = pImgData->m_pProp->dwValue.GetAt(5);              
    
    dPosX = (dwX & 0xFFF00000)>>20;       
    dPosY = (dwY & 0xFFF00000)>>20;       
    dPosZ = (dwZ & 0xFFF00000)>>20;       
  
    dPosX += float((dwX & 0x000FFFFF))/0x00100000;       
    dPosY += float((dwY & 0x000FFFFF))/0x00100000;       
    dPosZ += float((dwZ & 0x000FFFFF))/0x00100000;    
    
    double dStepX = (m_LotDoc.m_dwSizeX/2.)-dPosX;
    double dStepY = (m_LotDoc.m_dwSizeY/2.)-dPosY;


    glPushMatrix();           
      
    glTranslatef(-dStepX,-dStepY,dPosZ);

    if (m_dwSelected == pImgData->m_dwDesc)
      glColor3f(0.0f,0.5f,1.0f);	
    else
      glColor3f(1.0f,1.0f,1.0f);	
    
    if (lData)
    {
     _s3d_block_ex   BlockEx;  
     GetBlocksE(lData,&BlockEx);   
  
     WORD       t1,t2,t3;    
     int        iGroup=0;
     _s3d_primitive       *pPrim;   
     _s3d_index_block     *pIndex;
     _s3d_vertex_block    *pVertex;
     _s3d_vertex          *pVertexElem;  
     POSITION    posPrim,posIndex,posVertex,posAnim,posFrame;       
  
     _s3d_animation_mesh *pMeshes;
     _s3d_animation_mesh_frame *pFrame;
     for (posAnim =  BlockEx.anim.meshes.GetHeadPosition(); posAnim;)
     {
       pMeshes = &BlockEx.anim.meshes.GetNext(posAnim);
       for (posFrame = pMeshes->frames.GetHeadPosition(); posFrame;)
       {        
          pFrame = &pMeshes->frames.GetNext(posFrame);
          posFrame = NULL;
          posIndex = BlockEx.indice.FindIndex(pFrame->indexBlock);
          posVertex= BlockEx.vertex.FindIndex(pFrame->vertBlock);
          posPrim  = BlockEx.primitive.FindIndex(pFrame->primBlock);
          pIndex  = NULL;        if (posIndex)  pIndex = &BlockEx.indice.GetAt(posIndex);
          pVertex = NULL;        if (posVertex) pVertex = &BlockEx.vertex.GetAt(posVertex);
          pPrim   = NULL;        if (posPrim)   pPrim = &BlockEx.primitive.GetAt(posPrim);
       
          iGroup =  pFrame->materialBlock;
          glUint = pImgData->m_aGLuint.GetAt(iGroup); 
        	glBindTexture(GL_TEXTURE_2D, glUint);                    
   
          if (!pIndex || !pVertex || !pPrim) continue;
  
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
  
               pVertexElem = &pVertex->vertices.GetAt(t1);
               x = pVertexElem->x;
               y = pVertexElem->y;
               z = pVertexElem->z;    	  	
               u = pVertexElem->u0;
               v = pVertexElem->v0;    	  	
               glTexCoord2f(u, -v);
               glVertex3f(float(x/16.),float(z/16.),float(y/16.));                  
              
              
              pVertexElem = &pVertex->vertices.GetAt(t2);
              x = pVertexElem->x;
              y = pVertexElem->y;
              z = pVertexElem->z;    	  	
              u = pVertexElem->u0;
              v = pVertexElem->v0;   
              glTexCoord2f(u, -v);
              glVertex3f(float(x/16.),float(z/16.),float(y/16.));         
                
         
              pVertexElem = &pVertex->vertices.GetAt(t3);         
              x = pVertexElem->x;
              y = pVertexElem->y;
              z = pVertexElem->z;    	  	
              u = pVertexElem->u0;
              v = pVertexElem->v0;   
              glTexCoord2f(u, -v);                  
              glVertex3f(float(x/16.),float(z/16.),float(y/16.));   
              
          }
          glEnd();						// Done Drawing The Pyramid
       }
     }
    }         
    else
    {
      if (pImgData->m_aGLuint.GetSize())
      {
       // glDisable(GL_TEXTURE_2D);  
       // glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);	  
        glBegin(GL_QUADS);	
        glUint = pImgData->m_aGLuint.GetAt(0); 
        glBindTexture(GL_TEXTURE_2D, glUint);                    
        glTexCoord2f(0, 0);  glVertex3f(float(0./16.),float(0./16.),float(0./16.));   
        glTexCoord2f(1, 0);  glVertex3f(float(1./16.),float(0./16.),float(0./16.));   
        glTexCoord2f(1, 1);  glVertex3f(float(1./16.),float(0./16.),float(2./16.));   
        glTexCoord2f(0, 1);  glVertex3f(float(0./16.),float(0./16.),float(2./16.));   
        glEnd();
        //glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);	  
        //glEnable(GL_TEXTURE_2D);  
      }
    }
    glPopMatrix(); 
  }                       
}

//////////////////////////////////////////////////////////////////
void CFormLotPreview3D::DrawGround()
{
  BOOL bTextured = TRUE;
 
   
  double dIntX = (double)m_LotDoc.m_dwSizeX/2.0;
  double dIntY = (double)m_LotDoc.m_dwSizeY/2.0;     

  double dL,dR,dT,dB;
  DWORD dwX,dwZ,dwY;   
  float dPosX,dPosY,dPosZ;   
 
   _img_lot_3d *pImgData;  
  for (POSITION pos = m_LotDoc.m_aImg02.GetHeadPosition(); pos;)
  {
    pImgData = &m_LotDoc.m_aImg02.GetNext(pos);        
    if (!pImgData->m_bShow) continue;

    dwX = pImgData->m_pProp->dwValue.GetAt(3);
    dwZ = pImgData->m_pProp->dwValue.GetAt(4);
    dwY = pImgData->m_pProp->dwValue.GetAt(5);              
    
    dPosX = (dwX & 0xFFF00000)>>20;       
    dPosY = (dwY & 0xFFF00000)>>20;       
    dPosZ = (dwZ & 0xFFF00000)>>20;       
  
  // dPosX += float((dwX & 0x000FFFFF))/0x00100000;       
  // dPosY += float((dwY & 0x000FFFFF))/0x00100000;       
  // dPosZ += float((dwZ & 0x000FFFFF))/0x00100000;    

      
    dL = -dIntX+dPosX;
    dR = -dIntX+(dPosX+1);  
    
    dT = -dIntY+dPosY;
    dB = -dIntY+(dPosY+1);
       
    if (bTextured)
    {      
      glBindTexture(GL_TEXTURE_2D, pImgData->m_aGLuint.GetAt(0));
    }

    if (m_dwSelected == pImgData->m_dwDesc)
      glColor3f(0.0f,0.5f,1.0f);	
    else
      glColor3f(1.0f,1.0f,1.0f);	
    
    for (int iX = 0;iX <2; iX++) // No real reason ; it's only to fix a bug I don't understand
    {   
      glBegin(GL_QUADS);		
      glVertex3f((float)dL,(float)dT,0);
      if (bTextured) glTexCoord2f(0,0);
      glVertex3f((float)dL,(float)dB,0);
      if (bTextured) glTexCoord2f(0,1);
      glVertex3f((float)dR,(float)dB,0);
      if (bTextured) glTexCoord2f(1,1);
      glVertex3f((float)dR,(float)dT,0);
      if (bTextured) glTexCoord2f(1,0);    
      glEnd();	
    }
 }   
}


//////////////////////////////////////////////////////////////////
LRESULT CFormLotPreview3D::OnLotExcl(WPARAM wParam, LPARAM lParam)
{
  if (m_pEx)
  {
    BeginWaitCursor();
    CheckDisplayed((CDWordArray*)wParam);
    EndWaitCursor();
  }
  return 1;  
}

LRESULT CFormLotPreview3D::OnDisplaySel(WPARAM wParam, LPARAM lParam)
{
  m_dwSelected = 0;
  POSITION pos = (POSITION)wParam;
  _examplar_prop *pProp;

  if (pos)
  {
    pProp = &m_pEx->aExamplar.GetAt(pos);
    m_dwSelected = pProp->dwDesc;
  }
  Invalidate();

  return 1;
}

LRESULT CFormLotPreview3D::OnGetInfo(WPARAM wParam, LPARAM lParam)
{
  POSITION pos;
  _img_lot_3d *pLot;

  for (pos = m_LotDoc.m_aImg00.GetHeadPosition(); pos;)
  {
    pLot = &m_LotDoc.m_aImg00.GetNext(pos);
    if (pLot->m_dwDesc == lParam) return (long)pLot;
  }

  for (pos = m_LotDoc.m_aImg01.GetHeadPosition(); pos;)
  {
    pLot = &m_LotDoc.m_aImg01.GetNext(pos);
    if (pLot->m_dwDesc == lParam) return (long)pLot;
  }

  for (pos = m_LotDoc.m_aImg02.GetHeadPosition(); pos;)
  {
    pLot = &m_LotDoc.m_aImg02.GetNext(pos);
    if (pLot->m_dwDesc == lParam) return (long)pLot;
  }

  for (pos = m_LotDoc.m_aImg04.GetHeadPosition(); pos;)
  {
    pLot = &m_LotDoc.m_aImg04.GetNext(pos);
    if (pLot->m_dwDesc == lParam) return (long)pLot;
  }

  return 0;
}


BOOL CFormLotPreview3D::PreTranslateMessage(MSG* pMsg) 
{
  if (pMsg->message == WM_KEYDOWN)
  {    
    if (pMsg->wParam == VK_LEFT)
      m_ry-=1.5;	
    if (pMsg->wParam == VK_RIGHT)
      m_ry+=1.5;	
    if (pMsg->wParam == VK_UP)
      m_rx-=1;	
    if (pMsg->wParam == VK_DOWN)
      m_rx+=1;	
    if (pMsg->wParam == VK_HOME)
      m_rz+=1;
    if (pMsg->wParam == VK_END)
      m_rz-=1;
    if (pMsg->wParam == VK_ADD)
      m_gen_zoom/=1.1f;		
    if (pMsg->wParam == VK_SUBTRACT)
      m_gen_zoom*=1.1f;	
    if (GetKeyState(VK_SHIFT) & 0x8000)
    {
      if (pMsg->wParam == VK_LEFT)
        m_posx-=0.02f;	
      if (pMsg->wParam == VK_RIGHT)
        m_posx+=0.02f;	
      if (pMsg->wParam == VK_UP)
        m_posy-=0.02f;	
      if (pMsg->wParam == VK_DOWN)
        m_posy+=0.02f;	
    }

    OnPaint();
  }

  return CFormView::PreTranslateMessage(pMsg);
}

void CFormLotPreview3D::OnRButtonUp(UINT nFlags, CPoint point) 
{
 GetCursorPos(&point);     
  
	CMenu Menu;		
	Menu.LoadMenu(IDR_LOT_3DM);
	  
	CMenu* popup = Menu.GetSubMenu(0);
   
	long lRet = popup->TrackPopupMenu(TPM_LEFTALIGN|TPM_RETURNCMD , point.x, point.y, this, NULL); 
  switch (lRet)
  {
   case ID_MENU_GETFOCUS:  GetFocus(); break;
   case ID_MENU_SIDE_DEFAULT: 
     {
       m_rx =-135.;
       m_rz = 23;
       m_ry = 0;              
       m_posx = 0;
       m_posy = 0;
       m_gen_zoom = 0.46f;
       Invalidate();
     }
     break;  
   case ID_MENU_ZOOM_P:
      m_gen_zoom/=1.1f;		
      Invalidate();
      break;
   case ID_MENU_ZOOM_M:
      m_gen_zoom*=1.1f;		
      Invalidate();
      break;
    default:
      break;
  }
	
	CFormView::OnRButtonUp(nFlags, point);
}
