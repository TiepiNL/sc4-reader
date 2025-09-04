// FrameNavigator.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "sim019.h"
#include "common.h"
#include "ReaderDoc.h"
#include "FrameNavigator.h"
#include "FormNavTree.h"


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

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
  ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFrameNavigator

IMPLEMENT_DYNCREATE(CFrameNavigator, CFrameWnd)

CFrameNavigator::CFrameNavigator()
{
  m_pDoc       = NULL;
  m_pUserScreen= NULL;
}



CFrameNavigator::CFrameNavigator(CReaderDoc	* pDoc,CWnd* pParent)
{
  m_pDoc      = pDoc;
  m_pParent   = pParent;
  m_pUserScreen = NULL;
}

CFrameNavigator::~CFrameNavigator()
{
}


BEGIN_MESSAGE_MAP(CFrameNavigator, CFrameWnd)
	//{{AFX_MSG_MAP(CFrameNavigator)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
   ON_MESSAGE(WM_USER_SHOWPROP,    OnShowProp)
   ON_MESSAGE(WM_USER_FILE_INFO,   OnShowFileInfo)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFrameNavigator message handlers

BOOL CFrameNavigator::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext) 
{
	if (!m_wndSplitter.CreateStatic(this, 1, 2))
		return FALSE;

	if (!m_wndSplitter.CreateView(0, 0, RUNTIME_CLASS(CFormNavTree), CSize(350, 200), pContext) ||
		!m_wndSplitter.CreateView(0, 1, RUNTIME_CLASS(CFormEmpty), CSize(450, 200), pContext))
	{
		m_wndSplitter.DestroyWindow();
		return FALSE;
	}

  if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		  sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}

  UINT nID,nStyle;
  int  csWidth;
  m_wndStatusBar.GetPaneInfo(0,nID,nStyle,csWidth);
  m_wndStatusBar.SetPaneInfo(0,nID,nStyle,csWidth-200);
  m_wndStatusBar.GetPaneInfo(1,nID,nStyle,csWidth);
  m_wndStatusBar.SetPaneInfo(1,nID,nStyle,csWidth+200);
	

  m_wndSplitter.RecalcLayout(); 
  RecalcLayout();  

  ((CFormEmpty*)m_wndSplitter.GetPane(0,1))->Empty();
  ((CFormNavTree*)m_wndSplitter.GetPane(0,0))->SetPtr(m_pDoc);
	
  HICON hIcon = (HICON)LoadImage(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDI_NAVIGATOR),IMAGE_ICON,16,16,LR_DEFAULTCOLOR);
  SetIcon(hIcon,FALSE);
	return CFrameWnd::OnCreateClient(lpcs, pContext);
}

static RECT positionFen = {0, 44, 800, 674};                  
void CFrameNavigator::OpenWindow()
{	
  CString csTitle;
  if (m_pDoc && m_pDoc->GetSave())
    csTitle = m_pDoc->GetSave()->m_csFilename+" - ";
  csTitle += "Navigator";
    
  if (m_pDoc->GetSave() && m_pDoc->GetSave()->m_aExemplar.GetCount()==0)  
     m_pDoc->GetSave()->BuildExemplarList(FLG_EQZB,m_pDoc->GetSave()->m_aExemplar,TRUE,m_pDoc->GetSave()->m_aExemplarType);       
  m_pDoc->LoadAllExamplar();
    

  if (!m_hWnd)   
	  Create(NULL,csTitle, WS_OVERLAPPEDWINDOW| WS_POPUP|WS_VISIBLE,positionFen,m_pParent);	  
  else
    SetWindowText(csTitle);
}


void CFrameNavigator::Show()
{
	OpenWindow();	
	ShowWindow(SW_SHOW);                         
	BringWindowToTop();      
}



LRESULT CFrameNavigator::OnShowProp(WPARAM wParam, LPARAM lParam)
{
  _entry* pEntry = (_entry*)wParam;
  if (pEntry)
  {
     if (lParam == 1)
      SwitchToView(-4,pEntry->GetType(),pEntry);
     else
      SwitchToView(pEntry->flag,pEntry->GetType(),pEntry);     
  }
  else
    SwitchToView(-1,0,0);

  SendMessage(WM_USER_FILE_INFO,(long)pEntry,0);

  return 1;
}


LRESULT CFrameNavigator::OnShowFileInfo(WPARAM wParam, LPARAM lParam)
{
  if (!wParam) return 0;
  _entry *pEntry;
  CString csTmp;
  
  pEntry = (_entry*)wParam;
  if (pEntry)  
    csTmp.Format("TGI : 0x%08x / 0x%08x / 0x%08x ; Num : %d", *(DWORD*)(pEntry->buffer), *(DWORD*)(pEntry->buffer+4), *(DWORD*)(pEntry->buffer+8),pEntry->order);    
  
  m_wndStatusBar.SetPaneText(1,csTmp);
  return 1;
}


//////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////
BOOL CFrameNavigator::SwitchToView(UINT lFlag,UINT lGroup,_entry *pEntry)
{
  BOOL bRet = FALSE;
  
  if (lFlag == -1)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormEmpty));
    if (bRet)
    {
      CFormEmpty* pView = (CFormEmpty*)m_wndSplitter.GetPane(0, 1);
      pView->Empty();
    }
  }  
  else if (lFlag == -2)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormAnim));
    if (bRet)
    {
      CFormAnim* pView = (CFormAnim*)m_wndSplitter.GetPane(0, 1);
      pView->SetData(pEntry);
    }
  } 
  else if ((lFlag == -3) || (lFlag == FLG_PNG) || (lFlag == FLG_JFIF) || (lFlag == FLG_BMP) || (lFlag == FLG_FSH) || lFlag == FLG_PRE_BMP || lFlag == FLG_U1)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormImg));
    if (bRet)
    {
      CFormImg* pView = (CFormImg*)m_wndSplitter.GetPane(0, 1);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == -4)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormLotPreview3D));
    if (bRet)
    {
      SetRedraw(FALSE);      
      CFormLotPreview3D* pView = (CFormLotPreview3D*)m_wndSplitter.GetPane(0, 1);      
      pView->SetData(m_pDoc,pEntry);      
      SetRedraw(TRUE);
      Invalidate();
    }
  }
  else if ((lFlag == FLG_WAVE) || (lFlag == FLG_XA))
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormSound));
    if (bRet)
    {
      CFormSound* pView = (CFormSound*)m_wndSplitter.GetPane(0, 1);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_3DM)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFrame3D));
    if (bRet)
    {
      CFrame3D* pView = (CFrame3D*)m_wndSplitter.GetPane(0, 1);
      pView->SetData(pEntry,m_pDoc);
    } 
  }
  else if (lFlag == FLG_LEV)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormLev));
    if (bRet)
    {
      CFormLev* pView = (CFormLev*)m_wndSplitter.GetPane(0, 1);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_TRK)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormTKD));
    if (bRet)
    {
      CFormTKD* pView = (CFormTKD*)m_wndSplitter.GetPane(0, 1);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_HLS)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormXim));
    if (bRet)
    {
      CFormXim* pView = (CFormXim*)m_wndSplitter.GetPane(0, 1);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_F1B)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormAVP));
    if (bRet)
    {
      CFormAVP* pView = (CFormAVP*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_MCO)
  {   
    bRet = SwitchToView(RUNTIME_CLASS(CFormMCO));
    if (bRet)
    {
      CFormMCO* pView = (CFormMCO*)m_wndSplitter.GetPane(0, 1);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_LTEXT)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormLTxt));
    if (bRet)
    {
      CFormLTxt* pView = (CFormLTxt*)m_wndSplitter.GetPane(0, 1);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_DBPF)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormDBPF));
    if (bRet)
    {
      CFormDBPF* pView = (CFormDBPF*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry,m_pDoc);
    }
  }
  else if (lFlag == FLG_MAD)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormEmpty));
  }
  else if (lGroup == ENT_DIR)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormDir));
    if (bRet)
    {
      CFormDir* pView = (CFormDir*)m_wndSplitter.GetPane(0,1);
      pView->SetData(pEntry);
    }
  }
  else if (lFlag == FLG_UI && m_pDoc->m_Option.ui_preview)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFrameUI));
    if (bRet)
    {
      CFrameUI* pView = (CFrameUI*)m_wndSplitter.GetPane(0, 1);
      pView->SetData(pEntry,m_pDoc);
    } 

    /*bRet = SwitchToView(RUNTIME_CLASS(CFormUI));
    if (bRet)
    {
      CFormUI* pView = (CFormUI*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pDoc,pEntry);
    } */

  }     
 /* else if (lFlag == FLG_EFF_DIR)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFrameEffDir));
    if (bRet)
    {
      CFrameEffDir* pView = (CFrameEffDir*)m_wndSplitter.GetPane(0, 2);
      pView->SetData(pEntry,((CView*)m_wndSplitter.GetPane(0,1))->GetDocument());
    }     
  }*/  
  else if ((lFlag == FLG_EQZB) || (lFlag == FLG_CQZB))
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormEx));
    if (bRet)
    {
      CFormEx* pView = (CFormEx*)m_wndSplitter.GetPane(0,1);
      pView->SetData(pEntry);
    }
  } 
  else if (lFlag == FLG_LD)
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormHex));
    if (bRet)
    {
      CFormHex* pView = (CFormHex*)m_wndSplitter.GetPane(0, 1);
      pView->SetData(pEntry);
    }
  }
  else 
  {
    bRet = SwitchToView(RUNTIME_CLASS(CFormRichEdit));
    if (bRet)
    {
      CFormRichEdit* pView = (CFormRichEdit*)m_wndSplitter.GetPane(0, 1);
      pView->SetData(pEntry);
    }
    
  }
  
  return bRet;
}


BOOL CFrameNavigator::SwitchToView(CRuntimeClass* pNewViewClass)
{   
  try
  {    
    CRect rView;    
    CWnd * pOldPane = NULL;
    CString csTmp;


    pOldPane = (CWnd*)m_wndSplitter.GetPane(0,1);
    
    if (!pOldPane)
    {      
      pOldPane = m_wndSplitter.GetDlgItem(m_wndSplitter.IdFromRowCol(0, 1));      
    }

    if (pOldPane)
    {
      try
      {
        // If we're already displaying this kind of view, no need to go further.
        if (pOldPane->IsKindOf(pNewViewClass))
           return TRUE;          
        
        pOldPane->GetWindowRect(&rView);                    
      }
      catch (...)
      {       
        pOldPane = NULL;
      }
    }

    try
    {
      if (!pOldPane)
      {     
        rView = CRect(0,0,300,200);
      }
    }
    catch (...)
    {
       AfxMessageBox("No Document");       
       return 0;
    }   
    
    m_pDoc->m_bAutoDelete = FALSE;       
   
    if (pOldPane)  // Delete existing view      
    {
      pOldPane->DestroyWindow();        
    }
       
    // set flag back to default 
    m_pDoc->m_bAutoDelete = TRUE;
    
    // Create new view                      
    CCreateContext context;
    context.m_pNewViewClass		= pNewViewClass;
    context.m_pCurrentDoc		= m_pDoc;
    context.m_pNewDocTemplate	= NULL;
    context.m_pLastView			= NULL;
    context.m_pCurrentFrame		= NULL;
    if (!m_wndSplitter.CreateView(0, 1, pNewViewClass, rView.Size(), &context))
    {
      AfxMessageBox("CreateView Failed");
      return FALSE;
    }    
    
    // Set active    
   CWnd *pWnd = m_wndSplitter.GetPane(0, 1);   
   if (pWnd->IsKindOf(RUNTIME_CLASS(CView)))
   {   
      CView* pNewView;
      pNewView = (CView*)pWnd;
      SetActiveView(pNewView);          
      pNewView->OnInitialUpdate();
      pNewView->SendMessage(WM_PAINT);    
   }

   m_wndSplitter.RecalcLayout(); 
   
   return TRUE;
  }
  catch (...)
  {
    AfxMessageBox("SwitchToView failed");
  }
  return FALSE;

}


int CFrameNavigator::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	m_pUserScreen = new CUserScreen("FrameNavigator",m_hWnd);
  m_pUserScreen->Resize();
	
	return 0;
}

void CFrameNavigator::OnDestroy() 
{
  if (m_pUserScreen) delete m_pUserScreen;
	CFrameWnd::OnDestroy();	
}
