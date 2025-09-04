// DlgBuilding3D.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"   
#include "sim015.h"   
#include "ReaderDoc.h"
#include "s3d_ext.h"
#include "DlgBuilding3D.h"
#include "DlgProgress.h"
	
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgBuilding3D

CDlgBuilding3D::CDlgBuilding3D()
{     
  m_pDoc     = NULL;
  m_pclGlView = NULL;   
  m_iData     = 0;
}

CDlgBuilding3D::~CDlgBuilding3D()
{
   if (m_iData) DelS3D(m_iData);     
   if (m_pclGlView)
  {
    m_pclGlView->OnDestroy();
    delete m_pclGlView;
  }
}


BEGIN_MESSAGE_MAP(CDlgBuilding3D, CWnd)
	//{{AFX_MSG_MAP(CDlgBuilding3D)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CDlgBuilding3D message handlers

int CDlgBuilding3D::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1; 

	return 0;
}

void CDlgBuilding3D::OnSize(UINT nType, int cx, int cy) 
{
	CWnd::OnSize(nType, cx, cy);
}

void CDlgBuilding3D::SetPtr(CReaderDoc* pDoc,_entry *pEntry)
{
  DWORD     dwInstance,dwGroup,dwType,dwPrefGroup;
  _examplar Ex;
  Ex.ExemplarDecode(pEntry);
  m_pDoc = pDoc;    
  dwPrefGroup = pEntry->GetGroup();

  _examplar_prop *pProp;   
  
  pProp = Ex.FindProp(0x27812821);
  if (!pProp)
     pProp = Ex.FindProp(0x27812820);

  if (pProp)
  {    
      dwInstance = pProp->dwValue.GetAt(2);
      dwGroup    = pProp->dwValue.GetAt(1);  
      dwType     = pProp->dwValue.GetAt(0);      

      dwInstance+=0x400;

      pEntry = m_pDoc->SearchFastInstance(dwInstance,dwType,dwGroup);      
      if (!pEntry) 
      {
        dwInstance-=0x400;
        pEntry = m_pDoc->SearchFastInstance(dwInstance,dwType,dwGroup);      
      }
      if (!pEntry) return;
  

      unsigned char * pBuffer; 
      unsigned long iSize;
      pEntry->GetFile((char**)&pBuffer,&iSize);
	
      if (m_iData) DelS3D(m_iData);
      m_iData = NewS3D();
      DecodeS3D(m_iData,(char*)pBuffer,iSize);      
  }

  m_pclGlView = new CGlViewS3D(this,this,&m_iData);
  m_pclGlView->OnCreate();   
  m_pclGlView->m_bGrid   = FALSE;
  m_pclGlView->InitTexture(m_pDoc,dwPrefGroup);   	     
  m_pclGlView->m_bUseMinMax = TRUE;
}



////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CDlgBuilding3D::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
  if (m_pclGlView)
    m_pclGlView->OnDraw(); 
}


