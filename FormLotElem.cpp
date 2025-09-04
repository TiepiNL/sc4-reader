// FormLotElem.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"   
#include "ReaderDoc.h"
#include "common.h"
#include "anim.h"
#include "s3d_ext.h"
#include "FormLotElem.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormLotElem

IMPLEMENT_DYNCREATE(CFormLotElem, CFormView)

CFormLotElem::CFormLotElem()
	: CFormView(CFormLotElem::IDD)
{
	//{{AFX_DATA_INIT(CFormLotElem)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pEx = NULL;
  m_pclGlView = NULL;  
  m_p3D = NULL;
}

CFormLotElem::~CFormLotElem()
{  
   if (m_pclGlView)
  {
    m_pclGlView->OnDestroy();
    delete m_pclGlView;
  }

}

void CFormLotElem::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormLotElem)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormLotElem, CFormView)
	//{{AFX_MSG_MAP(CFormLotElem)
	ON_WM_PAINT()
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
  ON_MESSAGE(WM_USER_DISPLAY, OnDisplaySel)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormLotElem message handlers

void CFormLotElem::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
	
}

void CFormLotElem::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
  SetScrollSizes(MM_TEXT, CSize(cx, cy));	
}


void CFormLotElem::SetPtr(CReaderDoc* pDoc,CLotDoc *pLotDoc, _examplar *pEx)
{
  m_pDoc = pDoc;  
  m_pLotDoc = pLotDoc;
  m_pEx  = pEx;
  m_pclGlView = NULL;
  m_p3D = NULL;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
LRESULT CFormLotElem::OnDisplaySel(WPARAM wParam, LPARAM lParam)
{  
  POSITION pos = (POSITION)wParam;
  _examplar_prop *pProp;

  if (pos)
  {  
    DWORD dwPrefGroup = m_pEx->entry?m_pEx->entry->GetGroup():NULL;
     pProp = &m_pEx->aExamplar.GetAt(pos);
     


     if (m_pclGlView) 
     {
         m_pclGlView->OnDestroy();
         delete m_pclGlView;
         m_pclGlView = NULL;
     }     
          
     m_p3D = m_pLotDoc->FindLot3D(pProp);
     if (m_p3D)
     {           
       m_pclGlView = new CGlViewS3D(this,this,&m_p3D->m_a3D);
       m_pclGlView->OnCreate();   
       m_pclGlView->m_bGrid   = FALSE;
       m_pclGlView->InitTexture(m_pDoc,dwPrefGroup);   	     
       m_pclGlView->m_bUseMinMax = TRUE;
     }      
  }
  Invalidate();

  return 1;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormLotElem::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	if (m_pclGlView)
  {
    m_pclGlView->OnDraw(); 
    if (m_p3D)
    {
      if (m_p3D->m_iType == 1)
      {        
         glBindTexture(GL_TEXTURE_2D, m_p3D->m_aGLuint.GetAt(0));
         glBegin(GL_QUADS);		
         glVertex3f((float)0,(float)0,0);
         glTexCoord2f(0,0);
         glVertex3f((float)0,(float)1,0);
         glTexCoord2f(0,1);
         glVertex3f((float)1,(float)1,0);
         glTexCoord2f(1,1);
         glVertex3f((float)1,(float)0,0);
         glTexCoord2f(1,0);    
         glEnd();
      }
    }
  }
}

