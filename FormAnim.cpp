// FormImg.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "ximage.h"
#include "sim015.h"
#include "ReaderDoc.h" 
#include "common.h"
#include "anim.h"
#include "FormAnim.h"
#include "DlgProgress.h"
#include "fshtool.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormAnim

IMPLEMENT_DYNCREATE(CFormAnim, CFormView)

CFormAnim::CFormAnim()
	: CFormView(CFormAnim::IDD)
{
	//{{AFX_DATA_INIT(CFormAnim)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT	
  m_fZoom    = 1.0;
  m_iMode    = 0;  
  m_iTimer   = 0;  
  m_pAnim    = NULL;

  m_hCursor = ::LoadCursor(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDC_ZOOM)); 
}

CFormAnim::~CFormAnim()
{   
  m_FshList.RemoveAll();
  if (m_pAnim) delete m_pAnim;
}

void CFormAnim::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormAnim)	
	DDX_Control(pDX, CB_img, m_CB_img);
  DDX_Control(pDX, CB_mode2, m_CB_mode);
  DDX_Control(pDX, BT_zoomout, m_BT_zoomout);
	DDX_Control(pDX, BT_zoomin, m_BT_zoomin);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormAnim, CFormView)
	//{{AFX_MSG_MAP(CFormAnim)	
	ON_WM_SIZE()
	ON_CBN_SELCHANGE(CB_img, OnSelchangeimg)	
	ON_WM_TIMER()
  ON_CBN_SELCHANGE(CB_mode2, OnSelchangemode)
	ON_BN_CLICKED(PB_img, OnImg)
  ON_BN_CLICKED(BT_zoomin, OnZoomin)
	ON_BN_CLICKED(BT_zoomout, OnZoomout)
	ON_BN_CLICKED(BT_gif, OnGif)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFormAnim message handlers
void CFormAnim::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();

  int   nIndex;
  HICON icoZoomI,icoZoomO;
  icoZoomI   = (HICON)LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_ZOOMIN),IMAGE_ICON,24,24,LR_DEFAULTCOLOR);
  icoZoomO   = (HICON)LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_ZOOMOUT),IMAGE_ICON,24,24,LR_DEFAULTCOLOR);

  m_BT_zoomin.SetIcon(icoZoomI);
  m_BT_zoomout.SetIcon(icoZoomO);	  

  m_CB_mode.ResetContent();
  nIndex = m_CB_mode.AddString("Color only");
  m_CB_mode.SetItemData(nIndex,0);
  nIndex = m_CB_mode.AddString("Alpha only");
  m_CB_mode.SetItemData(nIndex,1);
  nIndex = m_CB_mode.AddString("Alpha blended");
  m_CB_mode.SetItemData(nIndex,2);
  m_CB_mode.SetCurSel(2);
  m_iMode = 2;   
}


void CFormAnim::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));	
}


void CFormAnim::OnDraw(CDC* pDC) 
{   
	  CDC	  dcMem; 	
    dcMem.CreateCompatibleDC(pDC);	  
        
    if (m_pAnim && m_iTimer)
    {
      m_pAnim->Draw(pDC->m_hDC,0,40,m_fZoom);    
    }
}


void  CFormAnim::SetData(_entry * pData)
{
  CReaderDoc *pDoc = GetDocument();
	
  if (m_iTimer) KillTimer(m_iTimer);
  m_iTimer = 0;

	m_pEntry = pData;	
	if (pData)
	{
    m_CB_img.ShowWindow(SW_HIDE);
    m_fZoom = 1.;
		
		if (pData->flag == FLG_FSH)
		{      
      _anim_info AnimData;
      DWORD dwInstance = *(DWORD*)(pData->buffer+8);          
      if (!pDoc->FillAnimInfo(dwInstance,AnimData)) return;

			ULONG iSize;
			unsigned char * pBuffer;      
			
      pData->GetFile((char**)&pBuffer,&iSize);
      
      m_FshList.RemoveAll();
      BeginWaitCursor();
			if (FSHtoBMP(pBuffer,iSize,m_FshList))
			{
        POSITION pos,oldPos;
        CString  csTmp;
        int      iX,nIndex;
                        
        if (m_pAnim) delete m_pAnim;        
        m_pAnim = new CAnimation(pData,AnimData,m_iMode);        
        if (m_pAnim->BuildBmpList())
        {
          m_CB_img.ShowWindow(SW_SHOW);
          m_CB_img.ResetContent();                  
          
          for (pos = m_pAnim->m_BmpList.GetHeadPosition(),iX=0; pos;iX++)        
          { 
            oldPos = pos;
            m_pAnim->m_BmpList.GetNext(pos);
            csTmp.Format("(1) #%d",iX);
            nIndex = m_CB_img.AddString(csTmp);
            m_CB_img.SetItemData(nIndex,(long)oldPos);                       
          }  
          m_CB_img.SetCurSel(nIndex);
        
          m_pAnim->SetAnim((POSITION)m_CB_img.GetItemData(nIndex));  

          if (m_pAnim->m_BmpList.GetHeadPosition())
          {            
            m_iTimer = SetTimer(1001,50,NULL);
            m_pAnim->ResetPos();
          }
        }         
			}
      EndWaitCursor();
		}
	}
	Invalidate();
}

void CFormAnim::OnSelchangemode() 
{
  int nSel = m_CB_mode.GetCurSel();
  if (nSel == CB_ERR) return;

  m_iMode = m_CB_mode.GetItemData(nSel);
  
  KillTimer(m_iTimer);
  m_iTimer = 0;  
  m_pAnim->SetMode(m_iMode);

  int      iX,nIndex;
  CString  csTmp;
  POSITION pos,oldPos;
  m_CB_img.ResetContent();
  for (pos = m_pAnim->m_BmpList.GetHeadPosition(),iX=0; pos;iX++)        
  { 
    oldPos = pos;
    m_pAnim->m_BmpList.GetNext(pos);
    csTmp.Format("(1) #%d",iX);
    nIndex = m_CB_img.AddString(csTmp);
    m_CB_img.SetItemData(nIndex,(long)oldPos);                       
  }    
  m_CB_img.SetCurSel(nSel);

  OnSelchangeimg();
}


void CFormAnim::OnSelchangeimg() 
{	
  int iSel = m_CB_img.GetCurSel();
  if (iSel == CB_ERR) return;
  if (m_iTimer) KillTimer(m_iTimer);
  m_iTimer = 0;
  m_fZoom = 1;
  m_pAnim->SetAnim((POSITION)m_CB_img.GetItemData(iSel));  
  m_pAnim->ResetPos();
  m_iTimer = SetTimer(1001,50,NULL);  
  Invalidate();
}


void CFormAnim::OnTimer(UINT nIDEvent) 
{
  if (nIDEvent == 1001)
  {        
    m_pAnim->NextPos();        
    CDC * pDC = GetDC();
    OnDraw(pDC);
    ReleaseDC(pDC);
  }
	CFormView::OnTimer(nIDEvent);
}

void CFormAnim::OnImg() 
{
  KillTimer(m_iTimer);
  m_iTimer = 0;
  if (m_pAnim) delete m_pAnim;
  m_pAnim = NULL;
  AfxGetMainWnd()->SendMessage(WM_USER_SWITCH_VIEW,-3,(long)m_pEntry);	
}



void CFormAnim::OnZoomin() 
{
  m_fZoom*=2.;  
  Invalidate();	
}

void CFormAnim::OnZoomout() 
{
	m_fZoom/=2.;  
  Invalidate();
}


void CFormAnim::OnGif() 
{
	if (m_pAnim)
    m_pAnim->ExportGIF();
	
}
