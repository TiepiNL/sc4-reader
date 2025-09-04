// FrameFastPreview.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "sim019.h"
#include "common.h"
#include "ReaderDoc.h"
#include "FrameFastPreview.h"

#include "anim.h"
#include "formempty.h"
#include "formimg.h"
#include "formsound.h"
#include "formtext.h"
#include "tab3dmhex.h"
#include "frame3d.h"
#include "formLev.h"
#include "formTKD.h"
#include "formXim.h"
#include "FormLTxt.h"
#include "formMCO.h"
#include "formDir.h"
#include "FrameUI.h"
#include "FormRichedit.h"
#include "FormList.h"
#include "FormProperty.h"
#include "FormEx.h"
#include "formanim.h"
#include "FormHex.h"
#include "FormDBPF.h"
#include "FormAVP.h"
#include "FormLotPreview3D.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFrameFastPreview

IMPLEMENT_DYNCREATE(CFrameFastPreview, CFrameWnd)

CFrameFastPreview::CFrameFastPreview()
{
}

CFrameFastPreview::CFrameFastPreview(CReaderDoc	* pDoc,_entry *pEntry,CWnd* pParent)
{
  m_pDoc      = pDoc;
  m_pParent   = pParent;
  m_pEntry    = pEntry;
  m_pUserScreen = NULL;
}


CFrameFastPreview::~CFrameFastPreview()
{
}


BEGIN_MESSAGE_MAP(CFrameFastPreview, CFrameWnd)
	//{{AFX_MSG_MAP(CFrameFastPreview)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFrameFastPreview message handlers

BOOL CFrameFastPreview::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{	
	HICON hIcon = (HICON)LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_NAVIGATOR),IMAGE_ICON,16,16,LR_DEFAULTCOLOR);
  SetIcon(hIcon,FALSE);
	
  m_pUserScreen = new CUserScreen("FastPreview",m_hWnd);
  m_pUserScreen->Resize();

	return CFrameWnd::OnCreateClient(lpcs, pContext);
}

void CFrameFastPreview::OnDestroy() 
{
  delete m_pUserScreen;
	CFrameWnd::OnDestroy();	
}


static RECT positionFen = {0, 44, 800, 674};                  
void CFrameFastPreview::OpenWindow()
{	
  CString csTitle;  
  csTitle += "Preview";
      
  if (!m_hWnd)   
	  Create(NULL,csTitle, WS_OVERLAPPEDWINDOW| WS_POPUP|WS_VISIBLE,positionFen,m_pParent);	  
  else
    SetWindowText(csTitle);
}


void CFrameFastPreview::Show()
{
	OpenWindow();	
	ShowWindow(SW_SHOW);                         
	BringWindowToTop(); 
  SwitchToView(m_pEntry->flag,m_pEntry->GetType(),m_pEntry);     
}



BOOL CFrameFastPreview::SwitchToView(UINT lFlag,UINT lGroup,_entry *pEntry)
{
  BOOL bRet = FALSE;
  CWnd *pWnd;
  
  if (lFlag == -1)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormEmpty));
    if (pWnd)
    {
      CFormEmpty* pView = (CFormEmpty*)pWnd;
      pView->Empty();
    }
  }  
  else if (lFlag == -2)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormAnim));
    if (pWnd)
    {
      CFormAnim* pView = (CFormAnim*)pWnd;
      pView->SetData(pEntry);
    }
  } 
  else if ((lFlag == -3) || (lFlag == FLG_PNG) || (lFlag == FLG_JFIF) || (lFlag == FLG_BMP) || (lFlag == FLG_FSH) || lFlag == FLG_PRE_BMP || lFlag == FLG_U1)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormImg));
    if (pWnd)
    {
      CFormImg* pView = (CFormImg*)pWnd;
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == -4)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormLotPreview3D));
    if (pWnd)
    {
      SetRedraw(FALSE);      
      CFormLotPreview3D* pView = (CFormLotPreview3D*)pWnd;      
      pView->SetData(m_pDoc,pEntry);      
      SetRedraw(TRUE);
      Invalidate();
    }
  }
  else if ((lFlag == FLG_WAVE) || (lFlag == FLG_XA))
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormSound));
    if (pWnd)
    {
      CFormSound* pView = (CFormSound*)pWnd;
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_3DM)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFrame3D));
    if (pWnd)
    {
      CFrame3D* pView = (CFrame3D*)pWnd;
      pView->SetData(pEntry,m_pDoc);
    } 
  }
  else if (lFlag == FLG_LEV)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormLev));
    if (pWnd)
    {
      CFormLev* pView = (CFormLev*)pWnd;
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_TRK)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormTKD));
    if (pWnd)
    {
      CFormTKD* pView = (CFormTKD*)pWnd;
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_HLS)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormXim));
    if (pWnd)
    {
      CFormXim* pView = (CFormXim*)pWnd;
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_F1B)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormAVP));
    if (pWnd)
    {
      CFormAVP* pView = (CFormAVP*)pWnd;
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_MCO)
  {   
    pWnd = SwitchToView(RUNTIME_CLASS(CFormMCO));
    if (pWnd)
    {
      CFormMCO* pView = (CFormMCO*)pWnd;
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_LTEXT)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormLTxt));
    if (pWnd)
    {
      CFormLTxt* pView = (CFormLTxt*)pWnd;
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_DBPF)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormDBPF));
    if (pWnd)
    {
      CFormDBPF* pView = (CFormDBPF*)pWnd;
      pView->SetData(pEntry,m_pDoc);
    }
  }
  else if (lFlag == FLG_MAD)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormEmpty));
  }
  else if (lGroup == ENT_DIR)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormDir));
    if (pWnd)
    {
      CFormDir* pView = (CFormDir*)pWnd;
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_UI && m_pDoc->m_Option.ui_preview)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFrameUI));
    if (pWnd)
    {
      CFrameUI* pView = (CFrameUI*)pWnd;
      pView->SetData(pEntry,m_pDoc);
    } 

    /*bRet = SwitchToView(RUNTIME_CLASS(CFormUI));
    if (bRet)
    {
      CFormUI* pView = (CFormUI*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pDoc,pEntry);
    } */

  }  
  /*else if (lFlag == FLG_EFF_DIR)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFrameEffDir));
    if (pWnd)
    {
      CFrameEffDir* pView = (CFrameEffDir*)pWnd;
      pView->SetData(pEntry,m_pDoc);
    } 
  } */
  else if ((lFlag == FLG_EQZB) || (lFlag == FLG_CQZB))
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormEx));
    if (pWnd)
    {
      CFormEx* pView = (CFormEx*)pWnd;
      pView->SetData(pEntry);
    }
  } 
  else if (lFlag == FLG_LD)
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormHex));
    if (pWnd)
    {
      CFormHex* pView = (CFormHex*)pWnd;
      pView->SetData(pEntry);
    }
  }
  else 
  {
    pWnd = SwitchToView(RUNTIME_CLASS(CFormRichEdit));
    if (pWnd)
    {
      CFormRichEdit* pView = (CFormRichEdit*)pWnd;
      pView->SetData(pEntry);
    }
    
  }
  
  return bRet;
}


CWnd* CFrameFastPreview::SwitchToView(CRuntimeClass* pNewViewClass)
{       
  CCreateContext Context;
  Context.m_pCurrentDoc   = m_pDoc;
  Context.m_pNewViewClass = pNewViewClass;  
	CWnd* pView = (CView*)CreateView(&Context);
  if (pView->IsKindOf(RUNTIME_CLASS(CView)))
  {
    CView* pNewView;
    pNewView = (CView*)pView;
    pNewView->OnInitialUpdate();
    SetActiveView(pNewView); 
    pNewView->SendMessage(WM_PAINT);      
  }
  else
    SendMessage(WM_SIZE,(WPARAM)SIZE_MAXIMIZED,0);

  return pView;
}


