// Frame3D.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "common.h"
#include "Frame3D.h"
#include "form3dm.h"
#include "form3dmpreview.h"
#include "formempty.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFrame3D

IMPLEMENT_DYNCREATE(CFrame3D, CFrameWnd)

CFrame3D::CFrame3D()
{
  m_pData     = NULL;
  m_bModified = 0;
}

CFrame3D::CFrame3D(_entry *pData)
{
  m_pData = pData;
  m_bModified = 0;
}

CFrame3D::~CFrame3D()
{
}

BEGIN_MESSAGE_MAP(CFrame3D, CFrameWnd)
	//{{AFX_MSG_MAP(CFrame3D)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
  ON_MESSAGE(WM_USER_CANEXIT, OnCanExit)
  ON_MESSAGE(WM_USER_MODIFIED, OnUserModified)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFrame3D message handlers

static SIZE posForm  = {0,250};

BOOL CFrame3D::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
  if (!m_wndSplitter.CreateStatic(this, 2, 1))
		return FALSE;

	if (!m_wndSplitter.CreateView(0, 0, RUNTIME_CLASS(CForm3DM), CSize(750, 200), NULL) ||
		!m_wndSplitter.CreateView(1, 0, RUNTIME_CLASS(CForm3DMPreview), CSize(750, 200), NULL))
	{
		m_wndSplitter.DestroyWindow();
		return FALSE;
	}
  m_wndSplitter.RecalcLayout(); 
  //m_wndSplitter.DeleteView(1, 0);    
  

  CRect rWnd;
  GetClientRect(rWnd);

  posForm.cy = 175;
  posForm.cx = 100;    
     
  
  m_pPane2 = new CUserScreen("FrP3",m_wndSplitter.GetPane(1,0)->m_hWnd);
  m_pHPane = new CUserScreen("FrH1",m_wndSplitter.GetPane(0,0)->m_hWnd);
  
  if (m_pPane2->m_iWidth != -1)   m_wndSplitter.SetRowInfo( 1, m_pPane2->m_iWidth, 0 );	
  if (m_pHPane->m_iWidth != -1)   m_wndSplitter.SetRowInfo( 0, m_pHPane->m_iHeight, 0 );	

  RecalcLayout();  


     		
	return CFrameWnd::OnCreateClient(lpcs, NULL);
}

void  CFrame3D::SetData(_entry *pData,CDocument *pDoc)
{		
  m_pData = pData;    
  m_bModified = 0;
  CForm3DM* pForm3DM = ((CForm3DM*)m_wndSplitter.GetPane(0,0));
  pForm3DM->SetData(m_pData,pDoc);  
  
  ((CForm3DMPreview*)m_wndSplitter.GetPane(1,0))->SetData(&pForm3DM->m_Data,(CReaderDoc*)pDoc,0); 
}

void CFrame3D::OnDestroy() 
{    
  delete m_pPane2;  
  delete m_pHPane;
	CFrameWnd::OnDestroy();		
}


LRESULT CFrame3D::OnUserModified(WPARAM wParam, LPARAM lParam)
{
  m_bModified = wParam;  
  return 0;
}


LRESULT CFrame3D::OnCanExit(WPARAM wParam, LPARAM lParam)
{
  return (m_bModified)?2:0;  
}
