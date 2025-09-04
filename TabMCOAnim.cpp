// TabMCOAnim.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "anim.h"
#include "TabMCOAnim.h"
#include "fshtool.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTabMCOAnim dialog


CTabMCOAnim::CTabMCOAnim(DWORD dwType,DWORD dwGroup,DWORD dwInstance,CReaderDoc *pDoc,CWnd* pParent /*=NULL*/)
	: CTabPageSSL(CTabMCOAnim::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTabMCOAnim)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_dwInstance = dwInstance;
  m_dwType     = dwType;
  m_dwGroup    = dwGroup;
  m_pDoc       = pDoc;

  m_fZoom    = 1.0;
  m_iMode    = 0;  
  m_iTimer   = 0;  
  m_pAnim    = NULL;

  m_hCursor = ::LoadCursor(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDC_ZOOM)); 

}

CTabMCOAnim::~CTabMCOAnim()
{     
  m_FshList.RemoveAll();
  if (m_pAnim) delete m_pAnim;
}


void CTabMCOAnim::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTabMCOAnim)
	DDX_Control(pDX, CB_img, m_CB_img);
  DDX_Control(pDX, CB_mode2, m_CB_mode);
  DDX_Control(pDX, BT_zoomout, m_BT_zoomout);
	DDX_Control(pDX, BT_zoomin, m_BT_zoomin);

	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTabMCOAnim, CTabPageSSL)
	//{{AFX_MSG_MAP(CTabMCOAnim)
	ON_WM_SIZE()
  ON_CBN_SELCHANGE(CB_img, OnSelchangeimg)	
	ON_WM_TIMER()
  ON_CBN_SELCHANGE(CB_mode2, OnSelchangemode)	
  ON_BN_CLICKED(BT_zoomin, OnZoomin)
	ON_BN_CLICKED(BT_zoomout, OnZoomout)
	ON_BN_CLICKED(BT_gif, OnGif)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTabMCOAnim message handlers
BOOL CTabMCOAnim::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();
	 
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

  SetData();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CTabMCOAnim::OnSize(UINT nType, int cx, int cy) 
{
	CTabPageSSL::OnSize(nType, cx, cy); 	
}

void CTabMCOAnim::OnSelchangemode() 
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

void CTabMCOAnim::OnSelchangeimg() 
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
     
void CTabMCOAnim::OnTimer(UINT nIDEvent) 
{
  if (nIDEvent == 1001)
  {        
    m_pAnim->NextPos();        
    CDC * pDC = GetDC();
    if (m_pAnim && m_iTimer)    
      m_pAnim->Draw(pDC->m_hDC,0,40,m_fZoom);       
    ReleaseDC(pDC);
  }
	CTabPageSSL::OnTimer(nIDEvent);
}


void CTabMCOAnim::OnZoomin() 
{
  m_fZoom*=2.;  
  Invalidate();	
}

void CTabMCOAnim::OnZoomout() 
{
	m_fZoom/=2.;  
  Invalidate();
}


void CTabMCOAnim::OnGif() 
{
	if (m_pAnim)
    m_pAnim->ExportGIF();
	
}

void  CTabMCOAnim::SetData()
{	
  if (m_iTimer) KillTimer(m_iTimer);
  m_iTimer = 0;

  m_pEntry = m_pDoc->SearchFastInstance(m_dwInstance,m_dwType,m_dwGroup,FALSE,0);	
	if (m_pEntry)
	{
    m_CB_img.ShowWindow(SW_HIDE);
    m_fZoom = 1.;
		
		if (m_pEntry->flag == FLG_FSH)
		{      
      _anim_info AnimData;
      DWORD dwInstance = *(DWORD*)(m_pEntry->buffer+8);          
      if (!m_pDoc->FillAnimInfo(dwInstance,AnimData)) return;

			ULONG iSize;
			unsigned char * pBuffer;      
			
      m_pEntry->GetFile((char**)&pBuffer,&iSize);
      
      m_FshList.RemoveAll();
      BeginWaitCursor();
			if (FSHtoBMP(pBuffer,iSize,m_FshList))
			{
        POSITION pos,oldPos;
        CString  csTmp;
        int      iX,nIndex;
                        
        if (m_pAnim) delete m_pAnim;        
        m_pAnim = new CAnimation(m_pEntry,AnimData,m_iMode);        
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
