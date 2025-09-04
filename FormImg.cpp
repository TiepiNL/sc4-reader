// FormImg.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "ximage.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "FormImg.h"
#include "DlgProgress.h"
#include "fshtool.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormImg

IMPLEMENT_DYNCREATE(CFormImg, CFormView)

CFormImg::CFormImg()
	: CFormView(CFormImg::IDD)
{
	//{{AFX_DATA_INIT(CFormImg)
	//}}AFX_DATA_INIT
	m_pCxImage = NULL;
  m_fZoom    = 1.0;
  m_iMode    = 0;
  m_iSrcX    = 0;
  m_iSrcY    = 0;
  m_bErase   = FALSE;
  m_iCX      = m_iCY = 0;

  m_hCursor = ::LoadCursor(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDC_ZOOM)); 
}

CFormImg::~CFormImg()
{
	if (m_pCxImage) delete (CxImage*)m_pCxImage; 
  m_pCxImage = NULL;
}

void CFormImg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormImg)	
	DDX_Control(pDX, SC_vert, m_VScroll);
	DDX_Control(pDX, SC_horz, m_HScroll);
	DDX_Control(pDX, ST_frame, m_ST_frame);
	DDX_Control(pDX, BT_zoomout, m_BT_zoomout);
	DDX_Control(pDX, BT_zoomin, m_BT_zoomin);
	DDX_Control(pDX, CB_mode, m_CB_mode);
	DDX_Control(pDX, CB_img, m_CB_img);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormImg, CFormView)
	//{{AFX_MSG_MAP(CFormImg)	
	ON_WM_SIZE()
	ON_CBN_SELCHANGE(CB_img, OnSelchangeimg)
	ON_CBN_SELCHANGE(CB_mode, OnSelchangemode)
	ON_BN_CLICKED(PB_anim, OnAnim)
	ON_BN_CLICKED(BT_zoomin, OnZoomin)
	ON_BN_CLICKED(BT_zoomout, OnZoomout)
	ON_WM_VSCROLL()
	ON_WM_HSCROLL()
  ON_WM_ERASEBKGND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFormImg message handlers
void CFormImg::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
  HICON icoZoomI,icoZoomO;
  icoZoomI   = (HICON)LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_ZOOMIN),IMAGE_ICON,24,24,LR_DEFAULTCOLOR);
  icoZoomO   = (HICON)LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_ZOOMOUT),IMAGE_ICON,24,24,LR_DEFAULTCOLOR);

  m_BT_zoomin.SetIcon(icoZoomI);
  m_BT_zoomout.SetIcon(icoZoomO);  
  m_VScroll.ShowWindow(TRUE); 
  m_HScroll.ShowWindow(TRUE);
  
  OnSize(0,m_iCX,m_iCY);
}


void CFormImg::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));	
  m_iCX = cx;
	m_iCY = cy;

  if (m_ST_frame.m_hWnd)
  {
    m_ST_frame.SetWindowPos(NULL,0,50,cx-18,cy-50-18,SWP_NOZORDER);
    m_VScroll.MoveWindow(cx-18,50,18,cy-50-18);
    m_HScroll.MoveWindow(0,cy-18,cx-18,18);

    CRect rWnd;
	  m_ST_frame.GetClientRect(rWnd);	        
    
    if (m_pCxImage)
    {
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


void CFormImg::OnDraw(CDC* pDC) 
{
  if (m_pCxImage)	 // Display PNG , JPG & BMP file
  {	
	  CDC	  dcMem; 	
    dcMem.CreateCompatibleDC(pDC);

	  CRect rWnd,rClip;
	  m_ST_frame.GetWindowRect(rWnd);	    
    ScreenToClient(rWnd);    
    rClip = rWnd;    
    if (m_fZoom == 1.0)
      ((CxImage*)m_pCxImage)->Draw(pDC->m_hDC,rWnd.left-m_iSrcX,rWnd.top-m_iSrcY,-1,-1,&rClip);
    else
      ((CxImage*)m_pCxImage)->Draw(pDC->m_hDC,rWnd.left-m_iSrcX,rWnd.top-m_iSrcY,((CxImage*)m_pCxImage)->GetWidth()*m_fZoom,((CxImage*)m_pCxImage)->GetHeight()*m_fZoom,&rClip);
    m_bErase = FALSE;
  }		
}

void  CFormImg::SetData(_entry* pData)
{
  m_pEntry = pData;
	if (pData)
	{
    int nIndex;
    m_CB_mode.ResetContent();
    nIndex = m_CB_mode.AddString("Color only");
    m_CB_mode.SetItemData(nIndex,0);
    nIndex = m_CB_mode.AddString("Alpha only");
    m_CB_mode.SetItemData(nIndex,1);
    nIndex = m_CB_mode.AddString("Alpha blended");
    m_CB_mode.SetItemData(nIndex,2);
    m_CB_mode.SetCurSel(0);
    m_CB_mode.EnableWindow(FALSE);
    m_iMode = 0;

    m_CB_img.ResetContent();
    m_CB_img.AddString("<default>");
    m_CB_img.SetCurSel(0);
    m_CB_img.EnableWindow(FALSE);
    m_fZoom = 1.;
		if (m_pCxImage) delete ((CxImage*)m_pCxImage);
		m_pCxImage = NULL;

    ULONG iSize;
	  unsigned char * pBuffer;  
    pData->GetFile((char**)&pBuffer,&iSize);      

    if (pData->flag == FLG_U1)
    {
      m_pCxImage = new CxImage((BYTE *)pBuffer,(DWORD)iSize,CXIMAGE_FORMAT_ICO);    						
    }
		else if (pData->flag == FLG_PNG)
    {      
			m_pCxImage = new CxImage((BYTE *)pBuffer,(DWORD)iSize,CXIMAGE_FORMAT_PNG);    						
    }
		else if (pData->flag == FLG_JFIF)
    {
			m_pCxImage = new CxImage((BYTE*)pBuffer,(DWORD)iSize,CXIMAGE_FORMAT_JPG);    		
    }
		else if (pData->flag == FLG_BMP)
		{			
			m_pCxImage = new CxImage((BYTE *)pBuffer,(DWORD)iSize,CXIMAGE_FORMAT_BMP);    					
		}
		else if (pData->flag == FLG_FSH)
		{					            
      m_FshList.RemoveAll();
			if (FSHtoBMP(pBuffer,iSize,m_FshList))
			{
        POSITION pos;
        CString  csTmp;
        int      iX,nIndex;
        _fsh_bmp *pFsh;

        m_CB_img.ResetContent();
                
        for (pos = m_FshList.GetHeadPosition(), iX = 0; pos; iX++)
        {             
           pFsh = &m_FshList.GetNext(pos);
           csTmp.Format("#%d",iX);
           nIndex = m_CB_img.AddString(csTmp);
           m_CB_img.SetItemData(nIndex,(long)pFsh);           
        }        
        
        if (m_FshList.GetCount()>1)
          m_CB_img.EnableWindow(TRUE);

        if (pFsh->Alpha.GetLength())
        {
          m_CB_mode.EnableWindow(TRUE);
          m_CB_mode.SetCurSel(2);
          m_iMode = m_CB_mode.GetItemData(2);
        }
                
        m_CB_img.SetCurSel(0);
        

        OnSelchangeimg();
			}			
		}
	}
	Invalidate();
}

void CFormImg::OnSelchangeimg() 
{
	int nIndex = m_CB_img.GetCurSel();
  if (nIndex == CB_ERR) return;

   _fsh_bmp *pFsh= (_fsh_bmp *)m_CB_img.GetItemData(nIndex);
   if (pFsh)
   {
       int iSize      = pFsh->Bmp.GetLength();
       int iAlphaSize = pFsh->Alpha.GetLength();
			
			 char * pBufferOut = NULL, *pAlphaOut = NULL;       
    
       if (m_pCxImage) delete (CxImage*)m_pCxImage; 
       m_pCxImage = NULL;
       
       switch (m_iMode)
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
			
			 m_pCxImage = new CxImage((BYTE *)pBufferOut,(DWORD)iSize,CXIMAGE_FORMAT_BMP);    			             
       if (m_iMode == 2)
       {
         CxImage* pAlphaImg = new CxImage((BYTE *)pAlphaOut,(DWORD)iAlphaSize,CXIMAGE_FORMAT_BMP);    			
         pAlphaImg->GrayScale();
         ((CxImage*)m_pCxImage)->AlphaSet(*pAlphaImg);
         delete pAlphaImg;
         pAlphaImg = NULL;
       }
			 if (pBufferOut) delete []pBufferOut;
       if (pAlphaOut)  delete []pAlphaOut;       

       OnSize(0,m_iCX,m_iCY);
       Invalidate();
   }
}

void CFormImg::OnSelchangemode() 
{
  int nIndex = m_CB_mode.GetCurSel();
  if (nIndex == CB_ERR) return;

  m_iMode = m_CB_mode.GetItemData(nIndex);
  
  OnSelchangeimg();
}



void CFormImg::OnAnim() 
{  
 	_entry* pData = m_pEntry;
  if (pData)
  {
    DWORD   dwInstance = *(DWORD*)(pData->buffer+8);
    pData = GetDocument()->SearchFastInstance(dwInstance, ENT_MCO, 0);
    if (pData)
      AfxGetMainWnd()->SendMessage(WM_USER_SWITCH_VIEW,-2,(long)m_pEntry);
    else    
    {
      CString csTmp;
      csTmp.Format("MCO not found (Instance : 0x%08x) : this file may not be an animation",dwInstance);
      AfxMessageBox(csTmp);   
    }
  }
}

void CFormImg::OnZoomin() 
{
  m_fZoom*=2.;  
  OnSize(0,m_iCX,m_iCY);
  Invalidate();	
}

void CFormImg::OnZoomout() 
{
	m_fZoom/=2.; 
  OnSize(0,m_iCX,m_iCY);
  Invalidate();
}


void CFormImg::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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

	CFormView::OnVScroll(nSBCode, nPos, pScrollBar);
}

void CFormImg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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

	CFormView::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CFormImg::OnEraseBkgnd(CDC* pDC) 
{
    if (m_bErase)
      return false;
    else
      return CFormView::OnEraseBkgnd(pDC);
}