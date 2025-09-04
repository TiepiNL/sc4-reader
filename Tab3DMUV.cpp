// Tab3DMUV.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "s3d_ext.h"
#include "fshtool.h"
#include "ReaderDoc.h"

#include "Tab3DMUV.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTab3DMUV dialog


CTab3DMUV::CTab3DMUV(long *pData, CWnd* pParent,CReaderDoc* pDoc)
	: CTabPageSSL(CTab3DMUV::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTab3DMUV)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
   m_pDoc = pDoc;  
   m_pS3D = pData;
   m_pCxImage = NULL;
   m_bSelected= NULL;
   m_iSrcX    = 0;
   m_iSrcY    = 0;
   m_bErase   = FALSE;
   m_iCX      = m_iCY = 0;
  
   GetBlocksE(*m_pS3D,&m_BlockEx);   

}

CTab3DMUV::~CTab3DMUV()
{
	if (m_pCxImage) delete (CxImage*)m_pCxImage; 
}


void CTab3DMUV::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTab3DMUV)
  DDX_Control(pDX, SC_vert, m_VScroll);
	DDX_Control(pDX, SC_horz, m_HScroll);
	DDX_Control(pDX, ED_v, m_ED_v);
	DDX_Control(pDX, ED_u, m_ED_u);
  DDX_Control(pDX, ST_frame, m_ST_frame);  
  DDX_Control(pDX, BT_zoomp, m_BT_zoomp);
	DDX_Control(pDX, BT_zoomm, m_BT_zoomm);	
	DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTab3DMUV, CTabPageSSL)
	//{{AFX_MSG_MAP(CTab3DMUV)
	ON_WM_SIZE()	
	ON_WM_PAINT()	
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()	
	ON_WM_LBUTTONUP()
  ON_BN_CLICKED(BT_zoomm, OnZoomMinus)
	ON_BN_CLICKED(BT_zoomp, OnZoomPlus)
  ON_WM_VSCROLL()
	ON_WM_HSCROLL()
  ON_WM_ERASEBKGND()
	//}}AFX_MSG_MAP
  ON_NOTIFY(GVN_SELCHANGED, FG_grid, OnGridSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTab3DMUV message handlers
BOOL CTab3DMUV::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();    
  
  CDC *pDC = GetDC();
  m_dcMem.CreateCompatibleDC(pDC);
  ReleaseDC(pDC);

  m_brushBlue.CreateSolidBrush(RGB(0,0,255));
  m_penBlue.CreatePen(PS_SOLID,1,RGB(0,0,255));
  m_penWhite.CreatePen(PS_SOLID,1,RGB(255,255,255));
 
  m_pFrame = NULL;
  m_iBlock   = -1;
  m_iMoveVertex = -1;
  m_hBmp     = NULL;

  m_BT_zoomp.SetTooltipText("Zoom in");
	m_BT_zoomp.SetIcon(IDI_zoom_p,NULL);

	m_BT_zoomm.SetTooltipText("Zoom out");
	m_BT_zoomm.SetIcon(IDI_zoom_m,NULL);

  m_VScroll.ShowWindow(TRUE); 
  m_HScroll.ShowWindow(TRUE);

  m_fZoom = 1;

  Display();  


  return TRUE;
}

void CTab3DMUV::OnSize(UINT nType, int cx, int cy) 
{
	CTabPageSSL::OnSize(nType, cx, cy);
	  
  m_iCX = cx;
	m_iCY = cy;

	if (m_ST_frame.m_hWnd)
	{		
    CRect rWnd;
    GetClientRect(rWnd);

    m_ST_frame.SetWindowPos(NULL,0,0,cx-300,cy-20,SWP_NOMOVE|SWP_NOZORDER);	         
    m_ST_frame.Invalidate();
        
    m_Grid.SetWindowPos(NULL,0,0,220,cy,SWP_NOMOVE|SWP_NOZORDER);	         
    m_Grid.Invalidate();

    
    m_ST_frame.GetWindowRect(rWnd);
    ScreenToClient(rWnd);

    m_VScroll.MoveWindow(cx-18,0,18,cy-18);
    m_HScroll.MoveWindow(rWnd.left,rWnd.bottom,rWnd.Width(),18);

     if (m_pCxImage)
     {       
	     m_ST_frame.GetClientRect(rWnd);	     
      //Horizontal Scroll Info Structure
       horz.cbSize = sizeof(SCROLLINFO);
       horz.fMask = SIF_ALL;
       horz.nMin = 0;
       horz.nMax = (long)(((CxImage*)m_pCxImage)->GetWidth()*m_fZoom-rWnd.Width());
       horz.nPage =0;
       horz.nPos = 0;
       horz.nTrackPos=0;
       m_HScroll.SetScrollInfo(&horz);
       
       //Vertical Scroll Info Structure
       vert.cbSize = sizeof(SCROLLINFO);
       vert.fMask = SIF_ALL;
       vert.nMin = 0;
       vert.nMax = (long)(((CxImage*)m_pCxImage)->GetHeight()*m_fZoom-rWnd.Height());
       vert.nPage = 0;
       vert.nTrackPos=0;
       m_VScroll.SetScrollInfo(&vert);        
      }

	}	
}




void CTab3DMUV::OnActivatePage (int nIndex) 
{    
  m_pFrame     = NULL;
  m_iBlock  = -1;
  m_hBmp     = NULL;
  m_iMoveVertex = -1;

  Display();
}

BOOL CTab3DMUV::PreTranslateMessage(MSG* pMsg) 
{
  if (pMsg->message == WM_KEYDOWN)
  {
    if (pMsg->wParam == VK_UP || pMsg->wParam == VK_DOWN || pMsg->wParam == VK_LEFT || pMsg->wParam == VK_RIGHT)
    {    
       
      if (m_aSelected.GetSize())
      {
        _s3d_vertex *pVertElem;
        _s3d_vertex_block *pVert;
        POSITION posVert;

        posVert = m_BlockEx.vertex.FindIndex(m_pFrame->vertBlock);            
        pVert = NULL;  if (posVert)    pVert  = &m_BlockEx.vertex.GetAt(posVert);        
        if (pVert)
        {
           _s3d_vertex *pVertex;
           for (int iX = 0; iX < m_aSelected.GetSize(); iX++)
           {
             int iVert = m_aSelected.GetAt(iX);
             pVertex = &pVert->vertices.GetAt(iVert);
             if (pMsg->wParam == VK_UP)    pVertex->v0 -= 0.002f;
             if (pMsg->wParam == VK_DOWN)  pVertex->v0 += 0.002f;
             if (pMsg->wParam == VK_LEFT)  pVertex->u0 -= 0.002f;
             if (pMsg->wParam == VK_RIGHT) pVertex->u0 += 0.002f;             
             pVert->vertices.SetAt(iVert,*pVertex);
           }
    
           _s3d_block Block;      
            for (iX = 0; iX < pVert->vertices.GetSize(); iX++)
            {
                pVertElem = &pVert->vertices.GetAt(iX);
                Block.vertex_blocks.Add(*pVertElem);
            }
            Block.vertex_format = pVert->format;
            SetBlocksT(*m_pS3D,m_iBlock,&Block,1); 
            GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);
            GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,0);     

            CDC *pDC = GetDC();
            Paint(pDC);
            ReleaseDC(pDC);
            return 1;
        }
      }
    }    
  }

  
	return CTabPageSSL::PreTranslateMessage(pMsg);
}
    


void  CTab3DMUV::Display()
{
   m_Grid.DeleteAllItems();

  m_Grid.SetColumnCount(1);
  m_Grid.SetFixedRowCount(1);   
  m_Grid.SetItemText(0,0, "Material name");    
  m_Grid.SetItemData(0,0,0);
  
  CRect rRect;
  m_Grid.GetClientRect(rRect);    
  m_Grid.SetColumnWidth(0,rRect.Width());  

  int      iRow;
  POSITION pos,pos2;
  _s3d_animation_mesh * pMesh;
  _s3d_animation_mesh_frame *pFrame;
  for (pos = m_BlockEx.anim.meshes.GetHeadPosition(); pos;)
  {
    pMesh = &m_BlockEx.anim.meshes.GetNext(pos);    
    for (pos2 = pMesh->frames.GetHeadPosition(); pos2;)
    {
       pFrame = &pMesh->frames.GetNext(pos2);
       iRow = m_Grid.InsertRow(pMesh->name);  
       m_Grid.SetItemData(iRow,0,(long)pFrame);
    }    
  }
}

void CTab3DMUV::OnGridSelChanged(NMHDR *pNotifyStruct, LRESULT* pResult )
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;    
	*pResult = 0;
  
  CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;
  m_pFrame = (_s3d_animation_mesh_frame*)m_Grid.GetItemData(Cell.row,0);    
  
  if (m_pFrame)
  {
     m_aSelected.RemoveAll();
     m_bSelected = FALSE;
     POSITION posFrame = m_BlockEx.material.FindIndex(m_pFrame->materialBlock);
     if (posFrame)
     {
       _s3d_material *pMaterial = &m_BlockEx.material.GetAt(posFrame);
       if (pMaterial && pMaterial->material.GetHeadPosition())
       {
         	_entry		 *pEntry;		
          _s3d_material_elem *pElem = &pMaterial->material.GetHead();
          pEntry = m_pDoc->SearchFastInstance(pElem->id,ENT_FSH,GRP_FSH);
          if (!pEntry)
            pEntry = m_pDoc->SearchFastInstance(pElem->id,ENT_FSH,NULL);
        	if (pEntry)
          {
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
          		
          			m_pCxImage = new CxImage((BYTE *)pBufferOut,(DWORD)iSize,CXIMAGE_FORMAT_BMP);    			
          			delete []pBufferOut;
          
               CDC *pDC = GetDC();
               m_hBmp = ((CxImage*)m_pCxImage)->MakeBitmap(pDC->m_hDC);
               ReleaseDC(pDC);
           	   SelectObject(m_dcMem, m_hBmp);
          	}			
          	Invalidate();
          }
       }
     }
  }
} 




void CTab3DMUV::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
  Paint(&dc);
  m_bErase = FALSE;
}

void CTab3DMUV::Paint(CDC *pDC) 
{			
	if (m_pCxImage)	 // Display PNG , JPG & BMP file
	{	
		
		CRect rWnd;
		m_ST_frame.GetWindowRect(rWnd);	
		ScreenToClient(rWnd);
    CRgn rGn;
    rGn.CreateRectRgn(rWnd.left,rWnd.top,rWnd.right,rWnd.bottom);
    pDC->SelectClipRgn(&rGn);
		pDC->StretchBlt(rWnd.left,rWnd.top,rWnd.Width(),rWnd.Height(), &m_dcMem, m_iSrcX, m_iSrcY,rWnd.Width()/m_fZoom,rWnd.Height()/m_fZoom,SRCCOPY);           
    

    if (m_pFrame)
    {         
        _s3d_vertex_block *pVert;
        _s3d_index_block *pIndex;
        POSITION posIndex,posVert;
        WORD     t1,t2,t3;  
        CPoint   ptPos1,ptPos2,ptPos3;
        int     iX;    
        CBrush * pOldBrush = pDC->SelectObject(&m_brushBlue);
        CPen   * pOldPen   = pDC->SelectObject(&m_penBlue);
        DWORD dwWidth  = ((CxImage*)m_pCxImage)->GetWidth()*m_fZoom;
        DWORD dwHeight = ((CxImage*)m_pCxImage)->GetHeight()*m_fZoom;      
          
        posIndex = m_BlockEx.indice.FindIndex(m_pFrame->indexBlock);        
        pIndex = NULL; if (posIndex)   pIndex = &m_BlockEx.indice.GetAt(posIndex);        
        posVert = m_BlockEx.vertex.FindIndex(m_pFrame->vertBlock);        
        pVert = NULL;  if (posVert)    pVert  = &m_BlockEx.vertex.GetAt(posVert);        

        
        _s3d_vertex *pVertex;  
        int iRectSize = m_fZoom/2;   iRectSize = max(iRectSize,2); iRectSize = min(iRectSize,5);
        if (pIndex)
        for (iX = 0; iX < pIndex->indices.GetSize()/3; iX++)
        {
            t1 = pIndex->indices.GetAt(iX*3);
            t2 = pIndex->indices.GetAt(iX*3+1);
            t3 = pIndex->indices.GetAt(iX*3+2);

            if (t1 >= pVert->vertices.GetSize()  ||
                t2 >= pVert->vertices.GetSize()  ||
                t3 >= pVert->vertices.GetSize())                         
              continue;  
            
            pVertex = &pVert->vertices.GetAt(t1);   
            ptPos1.x =  dwWidth*pVertex->u0;    ptPos1.y =  dwHeight*pVertex->v0;
            pVertex = &pVert->vertices.GetAt(t2);
            ptPos2.x =  dwWidth*pVertex->u0;    ptPos2.y =  dwHeight*pVertex->v0;
            pVertex = &pVert->vertices.GetAt(t3);
            ptPos3.x =  dwWidth*pVertex->u0;    ptPos3.y =  dwHeight*pVertex->v0;
            pDC->SelectObject(&m_penWhite);
            pDC->MoveTo(-m_iSrcX*m_fZoom+rWnd.left+ptPos1.x,-m_iSrcY*m_fZoom+rWnd.top+ptPos1.y);
            pDC->LineTo(-m_iSrcX*m_fZoom+rWnd.left+ptPos2.x,-m_iSrcY*m_fZoom+rWnd.top+ptPos2.y);
            pDC->MoveTo(-m_iSrcX*m_fZoom+rWnd.left+ptPos2.x,-m_iSrcY*m_fZoom+rWnd.top+ptPos2.y);
            pDC->LineTo(-m_iSrcX*m_fZoom+rWnd.left+ptPos3.x,-m_iSrcY*m_fZoom+rWnd.top+ptPos3.y);
            pDC->MoveTo(-m_iSrcX*m_fZoom+rWnd.left+ptPos3.x,-m_iSrcY*m_fZoom+rWnd.top+ptPos3.y);
            pDC->LineTo(-m_iSrcX*m_fZoom+rWnd.left+ptPos1.x,-m_iSrcY*m_fZoom+rWnd.top+ptPos1.y);
            pDC->SelectObject(&m_penBlue);
            pDC->Rectangle(-m_iSrcX*m_fZoom+rWnd.left+ptPos1.x-iRectSize,-m_iSrcY*m_fZoom+rWnd.top+ptPos1.y-iRectSize,-m_iSrcX*m_fZoom+rWnd.left+ptPos1.x+iRectSize,-m_iSrcY*m_fZoom+rWnd.top+ptPos1.y+iRectSize);
            pDC->Rectangle(-m_iSrcX*m_fZoom+rWnd.left+ptPos2.x-iRectSize,-m_iSrcY*m_fZoom+rWnd.top+ptPos2.y-iRectSize,-m_iSrcX*m_fZoom+rWnd.left+ptPos2.x+iRectSize,-m_iSrcY*m_fZoom+rWnd.top+ptPos2.y+iRectSize);
            pDC->Rectangle(-m_iSrcX*m_fZoom+rWnd.left+ptPos3.x-iRectSize,-m_iSrcY*m_fZoom+rWnd.top+ptPos3.y-iRectSize,-m_iSrcX*m_fZoom+rWnd.left+ptPos3.x+iRectSize,-m_iSrcY*m_fZoom+rWnd.top+ptPos3.y+iRectSize);            
        }

        for (iX = 0; iX < m_aSelected.GetSize(); iX++)
        {
           pVertex = &pVert->vertices.GetAt(m_aSelected.GetAt(iX));
           ptPos1.x =  dwWidth*pVertex->u0;    ptPos1.y =  dwHeight*pVertex->v0;
           pDC->SelectObject(&m_penWhite);
           pDC->Rectangle(-m_iSrcX*m_fZoom+rWnd.left+ptPos1.x-iRectSize,-m_iSrcY*m_fZoom+rWnd.top+ptPos1.y-iRectSize,-m_iSrcX*m_fZoom+rWnd.left+ptPos1.x+iRectSize,-m_iSrcY*m_fZoom+rWnd.top+ptPos1.y+iRectSize);
        }
        
        pDC->SelectObject(pOldBrush);
        pDC->SelectObject(pOldPen);
    }
	}	
}
         
///////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////
void CTab3DMUV::OnLButtonDown(UINT nFlags, CPoint point) 
{
	CRect rWnd;
	m_ST_frame.GetWindowRect(rWnd);	
	ScreenToClient(rWnd);
  if (m_pCxImage)
  {    
    if (!m_bSelected && !m_aSelected.GetSize())
    {
        m_ptA = point;
        m_ptB = m_ptA;
        m_bSelected = TRUE;
        m_iMovePt = -1;
        m_aSelected.RemoveAll();
    }
    else
    {
       _s3d_vertex *pVertex;   
       _s3d_vertex_block *pVert;
       POSITION posVert;       
  
       posVert = m_BlockEx.vertex.FindIndex(m_pFrame->vertBlock);        
       m_iBlock = m_pFrame->vertBlock;
       pVert = NULL;  if (posVert)    pVert  = &m_BlockEx.vertex.GetAt(posVert);   

       m_iMovePt = -1;
       CPoint ptPos;
       point.x -= rWnd.left;
       point.y -= rWnd.top;
       DWORD dwWidth  = ((CxImage*)m_pCxImage)->GetWidth()*m_fZoom;
       DWORD dwHeight = ((CxImage*)m_pCxImage)->GetHeight()*m_fZoom;  
       int iRectSize = m_fZoom/2;   iRectSize = max(iRectSize,2); iRectSize = min(iRectSize,5);      
       for (int iX = 0; iX < m_aSelected.GetSize() && m_iMovePt==-1; iX++)
       {
           int iVert = m_aSelected.GetAt(iX);
           pVertex  = &pVert->vertices.GetAt(iVert);
           ptPos.x =  dwWidth*pVertex->u0;    ptPos.y =  dwHeight*pVertex->v0;           

           if (CRect(-m_iSrcX*m_fZoom+ptPos.x-iRectSize,-m_iSrcY*m_fZoom+ptPos.y-iRectSize,-m_iSrcX*m_fZoom+ptPos.x+iRectSize,-m_iSrcY*m_fZoom+ptPos.y+iRectSize).PtInRect(point))          
              m_iMovePt = iVert;
       }     

       if (m_iMovePt==-1)
       {
         m_aSelected.RemoveAll();
         Invalidate();
       }
    }    
  }
	
	CTabPageSSL::OnLButtonDown(nFlags, point);
}

void CTab3DMUV::OnMouseMove(UINT nFlags, CPoint point) 
{
  if (m_pCxImage)
  {
    CRect rWnd;
  	m_ST_frame.GetWindowRect(rWnd);	
  	ScreenToClient(rWnd);
    DWORD dwWidth  = ((CxImage*)m_pCxImage)->GetWidth()*m_fZoom;
    DWORD dwHeight = ((CxImage*)m_pCxImage)->GetHeight()*m_fZoom;      

    if (nFlags & MK_LBUTTON)
    {
      if (m_bSelected)
      {
        CDC *pDC = GetDC();
        int iPrevMode = pDC->SetROP2(R2_MERGEPENNOT);
    
        CRect rOld,rNew;
        rOld = CRect(m_ptA,m_ptB);
        rNew = CRect(m_ptA,point);
    
        rNew.NormalizeRect();
        rOld.NormalizeRect();
    
        CPen penBlack(PS_SOLID,1,RGB(0,0,0));
        CPen* pOldPen = pDC->SelectObject(&penBlack);
    
        pDC->MoveTo(rOld.left,rOld.top);
        pDC->LineTo(rOld.left,rOld.bottom);
        pDC->LineTo(rOld.right,rOld.bottom);
        pDC->LineTo(rOld.right,rOld.top);
        pDC->LineTo(rOld.left,rOld.top);
    
        pDC->MoveTo(rNew.left,rNew.top);
        pDC->LineTo(rNew.left,rNew.bottom);
        pDC->LineTo(rNew.right,rNew.bottom);
        pDC->LineTo(rNew.right,rNew.top);
        pDC->LineTo(rNew.left,rNew.top);
        
        pDC->SelectObject(pOldPen);
        pDC->SetROP2(iPrevMode);
        ReleaseDC(pDC);
        m_ptB = point;
      }
      else if (m_iMovePt != -1)
      {
         _s3d_vertex *pVertElem;
         _s3d_vertex_block *pVert;
         POSITION posVert;
         CPoint ptPos = point;
         ptPos.x -= rWnd.left;
         ptPos.y -= rWnd.top;
         ptPos.x += m_iSrcX*m_fZoom;
         ptPos.y += m_iSrcY*m_fZoom;
         float  fDifU(0),fDifV(0);

         posVert = m_BlockEx.vertex.FindIndex(m_pFrame->vertBlock);            
         pVert = NULL;  if (posVert)    pVert  = &m_BlockEx.vertex.GetAt(posVert);        
         if (pVert)
         {
            _s3d_vertex *pVertex = &pVert->vertices.GetAt(m_iMovePt);
            fDifU = ((float)ptPos.x/(float)dwWidth)-pVertex->u0;
            fDifV = ((float)ptPos.y/(float)dwHeight)-pVertex->v0;            
                        
            for (int iX = 0; iX < m_aSelected.GetSize(); iX++)
            {
              int iVert = m_aSelected.GetAt(iX);
              pVertex = &pVert->vertices.GetAt(iVert);
              pVertex->u0 += fDifU;
              pVertex->v0 += fDifV;                   
              pVert->vertices.SetAt(iVert,*pVertex);
            }  
            _s3d_block Block;      
            for (iX = 0; iX < pVert->vertices.GetSize(); iX++)
            {
                pVertElem = &pVert->vertices.GetAt(iX);
                Block.vertex_blocks.Add(*pVertElem);
            }
            Block.vertex_format = pVert->format;
            SetBlocksT(*m_pS3D,m_iBlock,&Block,1); 
            CDC *pDC = GetDC();
            Paint(pDC);
            ReleaseDC(pDC);

            GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);
            GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,0);     

         }
      }
    }


    point.x -= rWnd.left;
    point.y -= rWnd.top;

    float u0,v0;
    CString csTmp;
    u0 = (float)point.x/(float)dwWidth;
    v0 = (float)point.y/(float)dwHeight;
    csTmp.Format("%f",u0);
    m_ED_u.SetWindowText(csTmp);
    csTmp.Format("%f",v0);
    m_ED_v.SetWindowText(csTmp);
   
 
  }
	
	CTabPageSSL::OnMouseMove(nFlags, point);
}

void CTab3DMUV::OnLButtonUp(UINT nFlags, CPoint point) 
{
  if (m_pCxImage)
  {
    CRect rWnd;
	  m_ST_frame.GetWindowRect(rWnd);	
	  ScreenToClient(rWnd);

    DWORD dwWidth  = ((CxImage*)m_pCxImage)->GetWidth()*m_fZoom;
    DWORD dwHeight = ((CxImage*)m_pCxImage)->GetHeight()*m_fZoom;    

    if (m_bSelected)
    {
      m_aSelected.RemoveAll();
      m_ptB = point;

        

      m_ptB.x -= rWnd.left;
      m_ptB.y -= rWnd.top;
      m_ptA.x -= rWnd.left;
      m_ptA.y -= rWnd.top;
      point.x -= rWnd.left;
      point.y -= rWnd.top;

       CRect rTmp = CRect(m_ptA,m_ptB);
       rTmp.NormalizeRect();

      _s3d_vertex_block *pVert;
      _s3d_vertex *pVertex;      
      POSITION posVert;
      CPoint ptPos;
      posVert = m_BlockEx.vertex.FindIndex(m_pFrame->vertBlock);            
      pVert = NULL;  if (posVert)    pVert  = &m_BlockEx.vertex.GetAt(posVert);        
      int iRectSize = m_fZoom/2;   iRectSize = max(iRectSize,2); iRectSize = min(iRectSize,5);            
      if (pVert)
      {                  
         for (int iX = 0; iX < pVert->vertices.GetSize() ; iX++)
         {
              pVertex  = &pVert->vertices.GetAt(iX);              
              ptPos.x =  -m_iSrcX*m_fZoom+dwWidth*pVertex->u0;    ptPos.y =  -m_iSrcY*m_fZoom+dwHeight*pVertex->v0;
              if (m_ptB != m_ptA)
              {               
                if (rTmp.PtInRect(ptPos))          
                   m_aSelected.Add(iX);
              }
              else
              if (CRect(-m_iSrcX*m_fZoom+ptPos.x-iRectSize,-m_iSrcY*m_fZoom+ptPos.y-iRectSize,-m_iSrcX*m_fZoom+ptPos.x+iRectSize,-m_iSrcY*m_fZoom+ptPos.y+iRectSize).PtInRect(point))          
                 m_aSelected.Add(iX);
         }
         Invalidate();
      }
      m_bSelected = FALSE;
    }  
    else
    {
      if (m_iMovePt != -1)
      {        
        _s3d_vertex *pVertElem;
        _s3d_vertex_block *pVert;
        POSITION posVert;
        CPoint ptPos = point;
        ptPos.x -= rWnd.left;
        ptPos.y -= rWnd.top;
        ptPos.x += m_iSrcX*m_fZoom;
        ptPos.y += m_iSrcY*m_fZoom;
        float  fDifU(0),fDifV(0);
    
        posVert = m_BlockEx.vertex.FindIndex(m_pFrame->vertBlock);            
        pVert = NULL;  if (posVert)    pVert  = &m_BlockEx.vertex.GetAt(posVert);        
        if (pVert)
        {
           _s3d_vertex *pVertex = &pVert->vertices.GetAt(m_iMovePt);
           fDifU = ((float)ptPos.x/(float)dwWidth)-pVertex->u0;
           fDifV = ((float)ptPos.y/(float)dwHeight)-pVertex->v0;            
           
           for (int iX = 0; iX < m_aSelected.GetSize(); iX++)
           {
             int iVert = m_aSelected.GetAt(iX);
             pVertex = &pVert->vertices.GetAt(iVert);
             pVertex->u0 -= fDifU;
             pVertex->v0 -= fDifV;
             pVert->vertices.SetAt(iVert,*pVertex);
           }
    
           _s3d_block Block;      
            for (iX = 0; iX < pVert->vertices.GetSize(); iX++)
            {
                pVertElem = &pVert->vertices.GetAt(iX);
                Block.vertex_blocks.Add(*pVertElem);
            }
            Block.vertex_format = pVert->format;
            SetBlocksT(*m_pS3D,m_iBlock,&Block,1); 
            GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);
            GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,0);     
        }

        m_iMovePt = -1;      
      }
      else
        m_aSelected.RemoveAll();
    }
  }
 

    
	CTabPageSSL::OnLButtonUp(nFlags, point);
}


void CTab3DMUV::OnZoomMinus() 
{
	m_fZoom /= 2.;
  OnSize(0,m_iCX,m_iCY);
  Invalidate();
}

void CTab3DMUV::OnZoomPlus() 
{
  m_fZoom *= 2.;
  OnSize(0,m_iCX,m_iCY);
  Invalidate();
}



void CTab3DMUV::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	switch (nSBCode)
  {   
    case SB_TOP:
        m_iSrcY = 0;
        break;
    case SB_BOTTOM:
        m_iSrcY = INT_MAX;
        break;
    case SB_THUMBTRACK:
        m_iSrcY = nPos;
        break;
  }

  m_VScroll.SetScrollPos(m_iSrcY);
  CRect rWnd;
	m_ST_frame.GetWindowRect(rWnd);	  
  ScreenToClient(rWnd);
  m_bErase = TRUE;
  InvalidateRect(rWnd);

	CTabPageSSL::OnVScroll(nSBCode, nPos, pScrollBar);
}

void CTab3DMUV::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	switch (nSBCode)
  {
    case SB_TOP:
        m_iSrcX = 0;
        break;
    case SB_BOTTOM:
        m_iSrcX = INT_MAX;
        break;
    case SB_THUMBTRACK:
        m_iSrcX = nPos;
        break;
  }

  m_HScroll.SetScrollPos(m_iSrcX);
  CRect rWnd;
	m_ST_frame.GetWindowRect(rWnd);	        
  ScreenToClient(rWnd);
  m_bErase = TRUE;
  InvalidateRect(rWnd);

	CTabPageSSL::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CTab3DMUV::OnEraseBkgnd(CDC* pDC) 
{
    if (m_bErase)
      return false;
    else
      return CTabPageSSL::OnEraseBkgnd(pDC);
}
