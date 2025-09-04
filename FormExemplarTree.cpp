// FormExemplarTree.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "ModDialog.h"
#include "DlgFiltersEx.h"
#include "dlgprogress.h"
#include "FormExemplarTree.h"
#include "HexEditDlg.h"
#include "dlgfind.h"
#include "DlgCohort.h"
#include "DlgGroupPatch.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormExemplarTree

IMPLEMENT_DYNCREATE(CFormExemplarTree, CFormView)

CFormExemplarTree::CFormExemplarTree()
	: CFormView(CFormExemplarTree::IDD)
{
	//{{AFX_DATA_INIT(CFormExemplarTree)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_iTypeScreen = 0;
  m_pDoc        = 0;
  m_lMessageID  = 0;
  m_pFilter     = 0;
  m_iSortCol    = 0;
  m_iSortAsc    = -1;
  m_hFind       = 0; 
}

CFormExemplarTree::~CFormExemplarTree()
{
}

void CFormExemplarTree::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormExemplarTree)
	DDX_Control(pDX, TC_index, m_TC_index);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormExemplarTree, CFormView)
	//{{AFX_MSG_MAP(CFormExemplarTree)
	ON_COMMAND(ID_MENU_HEXEDITOR, OnMenuHexeditor)
	ON_COMMAND(ID_MENU_SEARCH, OnMenuSearch)
	ON_COMMAND(ID_MENU_SEARCH_NEXT, OnMenuSearchNext)
	ON_COMMAND(ID_MENU_PARENTCOHORT, OnMenuParentcohort)
  ON_COMMAND(ID_MENU_PARENTCOHORT_SYNC, OnMenuParentcohortSync)		
	ON_COMMAND(ID_MENU_CLIPBOARD_ALL, OnMenuClipboardAll)		
	ON_WM_SIZE()
	ON_NOTIFY(NM_RCLICK, TC_index, OnRclickindex)
	ON_NOTIFY(TVN_SELCHANGED, TC_index, OnSelchangedindex)
	ON_COMMAND(ID_MENU_RECORD, OnMenuRecord)
	ON_COMMAND(ID_MENU_FILE_SYNC, OnMenuSync)
	ON_COMMAND(ID_MENU_LRK_SYNC, OnMenuLrkSync)
	ON_COMMAND(ID_MENU_ASSOC_CHILD, OnMenuAssocChild)
	ON_UPDATE_COMMAND_UI(ID_MENU_ASSOC_CHILD, OnUpdateMenuAssocChild)
	ON_COMMAND(ID_MENU_RECORD_GROUP, OnMenuRecordGroup)
	//}}AFX_MSG_MAP
  ON_MESSAGE(WM_USER_ANALYSE, OnAnalyse)
  ON_MESSAGE(WM_USER_RESET, OnReset)
  ON_MESSAGE(WM_USER_DISPLAY, OnDisplay)
  ON_MESSAGE(WM_USER_SELENTRY, OnSelEntry)
END_MESSAGE_MAP()

void CFormExemplarTree::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
	 SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;
	
	if (m_TC_index.m_hWnd)
		m_TC_index.SetWindowPos(NULL,0,0,cx,cy,SWP_NOZORDER);	

}


/////////////////////////////////////////////////////////////////////////////
// CFormExemplarTree message handlers
void CFormExemplarTree::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
		
  //m_hAccel=LoadAccelerators(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_MAINFRAME));	
 
  OnSize(0,m_iCX,m_iCY);
}

void CFormExemplarTree::SetPtr(CReaderDoc* pDoc, int lMessageID, int iTypeScreen, CDlgFiltersEx *pFilter)
{
  m_pDoc       = pDoc;
  m_lMessageID = lMessageID;
  m_iTypeScreen= iTypeScreen;
  m_pFilter    = pFilter;  
}

LRESULT CFormExemplarTree::OnReset(WPARAM,LPARAM)
{
  Reset();
  return 1;
}

void CFormExemplarTree::Reset()
{
	if (!m_TC_index.m_hWnd) return;
	
	m_TC_index.DeleteAllItems();
}


BOOL CFormExemplarTree::PreTranslateMessage(MSG* pMsg) 
{
/*	if (pMsg->message >= WM_KEYFIRST && pMsg->message <= WM_KEYLAST) {    
       return ::TranslateAccelerator(m_hWnd, m_hAccel, pMsg);
    }*/
	
	return CFormView::PreTranslateMessage(pMsg);
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
CExamplarList* CFormExemplarTree::GetExemplarList(CSave *pSave)
{
    switch (m_iTypeScreen)
    {
        case 0: return &pSave->m_aExemplar;
        case 1: return &pSave->m_aCohort;
    }
    return NULL;
}

int CFormExemplarTree::GetFlag()
{
    switch (m_iTypeScreen)
    {
        case 0: return FLG_EQZB;
        case 1: return FLG_CQZB;
    }
    return NULL;    
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

void CFormExemplarTree::OnRclickindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CPoint point;
	GetCursorPos(&point); 
	CMenu Menu;		
	Menu.LoadMenu(IDR_LC_EX);
	
	CMenu* popup = Menu.GetSubMenu(0);
  popup->EnableMenuItem(ID_MENU_ASSOC_CHILD, ((m_iTypeScreen==1)?MF_ENABLED:MF_GRAYED)|MF_BYCOMMAND);   
	popup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this, NULL); 

	
	*pResult = 0;
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
LRESULT CFormExemplarTree::OnAnalyse(WPARAM,LPARAM)
{
  Analyse();
  return 1;
}

void CFormExemplarTree::Analyse()
{   	
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

  CExamplarList *pList = GetExemplarList(pSave);
  if (pList->GetCount())
  {
    if (AfxMessageBox("The exemplars/cohorts list is already filled. Do you want to do a search again ?",MB_ICONWARNING|MB_YESNO)==IDNO)
      return;
  }

  pSave->BuildExemplarList(GetFlag(),*GetExemplarList(pSave));
}

LRESULT CFormExemplarTree::OnDisplay(WPARAM,LPARAM)
{
  Display();
  return 1;
}


void CFormExemplarTree::Display()
{
	HTREEITEM   hR,hRR,hRRR,hCCO,hCCCO,hCS,hCCS,hCCCS,hOther;
  HTREEITEM   hID,hIM,hIH,hPZ,hUP,hUW,hLM,hUT,hOrd,hRW,hVeh,hStreet,hCV,hIR;
  HTREEITEM   hEffect,hFlora,hDataV,hDisaster,hTerraform,hGeneral,hTerrain,hAudio,hPedestrian,hMySim;
  HTREEITEM   hUI,hCrime,hSimul,hObject,hUDriveIt,hFoundation;
  HTREEITEM   hR1,hRR1,hRRR1,hR2,hRR2,hRRR2;
  HTREEITEM   hCCO1,hCCCO1,hCCO2,hCCCO2;
  HTREEITEM   hCS1,hCCS1,hCCCS1,hCS2,hCCS2,hCCCS2;
  HTREEITEM   hIR1,hID1,hIM1,hIH1,hIR2,hID2,hIM2,hIH2;
  HTREEITEM   hPZ1,hPZ2,hUP1,hUP2,hUP3,hUW1,hUW2,hLM1,hLM2,hUT1,hUT2,hRW1,hRW2;
  HTREEITEM   hStreet1,hStreet2,hStreet3,hStreet4,hStreet5,hStreet6; 
  HTREEITEM   hGeneral1,hGeneral2,hGeneral3,hGeneral4;
  HTREEITEM   hDataV1,hDataV2,hDataV3,hFlora1,hFlora2,hCV1,hCV2;
  HTREEITEM   hParent,hItem;
	POSITION    pos,oldPos;
	_examplar	  *pEx;
	_examplar_prop *pPropName,*pPropType,*pPropLngName;
	_entry	  	*pEntry;
	CString     csTmp;
  _int64      lExGrp;

	CLocalDat* pLocal = m_pDoc->m_pLocalDat;	
	CSave	 * pSave = m_pDoc->GetSave();
	if (!pSave) return;

	m_TC_index.DeleteAllItems();   	
  hR      = m_TC_index.InsertItem("Residential $");  
  hRR     = m_TC_index.InsertItem("Residential $$");
  hRRR    = m_TC_index.InsertItem("Residential $$$");  
  hCCO    = m_TC_index.InsertItem("Commercial Office $$");
  hCCCO   = m_TC_index.InsertItem("Commercial Office $$$");
  hCS     = m_TC_index.InsertItem("Commercial Service $");
  hCCS    = m_TC_index.InsertItem("Commercial Service $$");
  hCCCS   = m_TC_index.InsertItem("Commercial Service $$$");

  hIR     = m_TC_index.InsertItem("Industrial Resource");
  hID     = m_TC_index.InsertItem("Industrial Dirty");
  hIM     = m_TC_index.InsertItem("Industrial Manufacturing");
  hIH     = m_TC_index.InsertItem("Industrial High Tech");
  hPZ     = m_TC_index.InsertItem("Park");
  hUP     = m_TC_index.InsertItem("Power");
  hUW     = m_TC_index.InsertItem("Water");
  hCV     = m_TC_index.InsertItem("Civic buildings");
  hLM     = m_TC_index.InsertItem("Landmark");
  hUT     = m_TC_index.InsertItem("Transport");
  hOrd    = m_TC_index.InsertItem("Ordinance");
  hRW     = m_TC_index.InsertItem("Reward");
  hVeh    = m_TC_index.InsertItem("Vehicule");
  hStreet = m_TC_index.InsertItem("Street, road, highway, rail");
  hUDriveIt=m_TC_index.InsertItem("U Drive It");

  hEffect = m_TC_index.InsertItem("Effect");
  hDataV  = m_TC_index.InsertItem("Data View & Graph");
  hFlora  = m_TC_index.InsertItem("Flora & Fauna");  
  hDisaster = m_TC_index.InsertItem("Disasters");
  hTerraform= m_TC_index.InsertItem("Terraform");
  hGeneral  = m_TC_index.InsertItem("General");
  hUI       = m_TC_index.InsertItem("UI");
  hCrime    = m_TC_index.InsertItem("Crime");
  hSimul    = m_TC_index.InsertItem("Simulator");
  hObject   = m_TC_index.InsertItem("Object");  
  hTerrain  = m_TC_index.InsertItem("Terrain");
  hPedestrian=m_TC_index.InsertItem("Pedestrian");
  hAudio    = m_TC_index.InsertItem("Audio");    
  hFoundation=m_TC_index.InsertItem("Foundations,retaining wall");            
  hMySim    = m_TC_index.InsertItem("My Sim");    
  hOther    = m_TC_index.InsertItem("Other");


  hR1      = m_TC_index.InsertItem("Lots",hR);              hR2      = m_TC_index.InsertItem("Buildings",hR);  
  hRR1     = m_TC_index.InsertItem("Lots",hRR);             hRR2     = m_TC_index.InsertItem("Buildings",hRR);  
  hRRR1    = m_TC_index.InsertItem("Lots",hRRR);            hRRR2    = m_TC_index.InsertItem("Buildings",hRRR);  

  hCCO1    = m_TC_index.InsertItem("Lots",hCCO);            hCCO2     = m_TC_index.InsertItem("Buildings",hCCO);  
  hCCCO1   = m_TC_index.InsertItem("Lots",hCCCO);           hCCCO2    = m_TC_index.InsertItem("Buildings",hCCCO);  

  hCS1     = m_TC_index.InsertItem("Lots",hCS);             hCS2      = m_TC_index.InsertItem("Buildings",hCS);  
  hCCS1    = m_TC_index.InsertItem("Lots",hCCS);            hCCS2     = m_TC_index.InsertItem("Buildings",hCCS);  
  hCCCS1   = m_TC_index.InsertItem("Lots",hCCCS);           hCCCS2    = m_TC_index.InsertItem("Buildings",hCCCS);  
  
  hIR1     = m_TC_index.InsertItem("Lots",hIR);             hIR2   = m_TC_index.InsertItem("Buildings",hIR);     
  hID1     = m_TC_index.InsertItem("Lots",hID);             hID2   = m_TC_index.InsertItem("Buildings",hID);     
  hIM1     = m_TC_index.InsertItem("Lots",hIM);             hIM2   = m_TC_index.InsertItem("Buildings",hIM);     
  hIH1     = m_TC_index.InsertItem("Lots",hIH);             hIH2   = m_TC_index.InsertItem("Buildings",hIH);     

  hPZ1     = m_TC_index.InsertItem("Lots",hPZ);             hPZ2   = m_TC_index.InsertItem("Buildings",hPZ);     
  hUP1     = m_TC_index.InsertItem("Lots",hUP);             hUP2   = m_TC_index.InsertItem("Buildings",hUP);    hUP3 = m_TC_index.InsertItem("PowerLine",hUP); 
  hUW1     = m_TC_index.InsertItem("Lots",hUW);             hUW2   = m_TC_index.InsertItem("Buildings",hUW);     
  hLM1     = m_TC_index.InsertItem("Lots",hLM);             hLM2   = m_TC_index.InsertItem("Buildings",hLM);     
  hUT1     = m_TC_index.InsertItem("Lots",hUT);             hUT2   = m_TC_index.InsertItem("Buildings",hUT);     
  hRW1     = m_TC_index.InsertItem("Lots",hRW);             hRW2   = m_TC_index.InsertItem("Buildings",hRW);     
  hCV1     = m_TC_index.InsertItem("Lots",hCV);             hCV2   = m_TC_index.InsertItem("Buildings",hCV);     
  hStreet1 = m_TC_index.InsertItem("Highway",hStreet);      hStreet2   = m_TC_index.InsertItem("Bridge",hStreet);     
  hStreet3   = m_TC_index.InsertItem("Intersection",hStreet);     hStreet4   = m_TC_index.InsertItem("Misc. Network",hStreet);     
  hStreet5   = m_TC_index.InsertItem("Road",hStreet);       hStreet6 =  m_TC_index.InsertItem("Rail",hStreet);
  hDataV1  = m_TC_index.InsertItem("Data view",hDataV);     hDataV2  = m_TC_index.InsertItem("Graph",hDataV);
  hDataV3  = m_TC_index.InsertItem("Trend bar",hDataV); 
  hFlora1  = m_TC_index.InsertItem("Flora",hFlora);         hFlora2  = m_TC_index.InsertItem("Fauna",hFlora);
  hGeneral2 = m_TC_index.InsertItem("RCI",hGeneral);        hGeneral3 = m_TC_index.InsertItem("Developer",hGeneral); 
  hGeneral1 = m_TC_index.InsertItem("Tuning",hGeneral);     hGeneral4 = m_TC_index.InsertItem("Automota tuning",hGeneral); 

  DWORD dwType=0;
  _int64 lFilter = m_pFilter->GetFilter();
  CExamplarList* pExemplar = GetExemplarList(pSave);	    
	for (pos = pExemplar->GetHeadPosition(); pos;)
	{
		oldPos = pos; 
		pEx    = &pExemplar->GetNext(pos);
		pPropName  = pEx->FindProp(0x20);	
    pPropType  = pEx->FindProp(0x10);	
		pEntry     = pEx->entry;
    pPropLngName = NULL;
		if (!pEntry) continue;
		csTmp.Format("%d",pEntry->order);		
		    
    lExGrp = GetExGroup(pPropName,pPropType,pEx);
    if (!m_pFilter->IsType(pEx->dwType)) continue;
		if (!CheckFilter(pEx,pPropName,pPropType,lFilter,lExGrp)) continue;

    dwType = 0;
    if (pPropType)
      dwType = pPropType->dwValue.GetAt(0);

    switch (lExGrp)
    {
      case FL_EX_RRR  :  hParent =  (dwType==0x10)?hRRR1:hRRR2; break;
      case FL_EX_RR  :   hParent =  (dwType==0x10)?hRR1:hRR2; break;
      case FL_EX_R  :    hParent =  (dwType==0x10)?hR1:hR2; break;
      case FL_EX_CCC :   hParent =  (dwType==0x10)?hCCCO1:hCCCO2; break;
      case FL_EX_CC:     hParent =  (dwType==0x10)?hCCO1:hCCO2; break;
      case FL_EX_CCCS:   hParent =  (dwType==0x10)?hCCCS1:hCCCS2; break;   
      case FL_EX_CCS :   hParent =  (dwType==0x10)?hCCS1:hCCS2; break;     
      case FL_EX_CS:     hParent =  (dwType==0x10)?hCS1:hCS2; break;       
      case FL_EX_IR:     hParent =  (dwType==0x10)?hIR1:hIR2; break;
      case FL_EX_ID:     hParent =  (dwType==0x10)?hID1:hID2; break;
      case FL_EX_IM:     hParent =  (dwType==0x10)?hIM1:hIM2; break;
      case FL_EX_IH:     hParent =  (dwType==0x10)?hIH1:hIH2; break;
      case FL_EX_PZ:     hParent =  (dwType==0x10)?hPZ1:hPZ2; break;
      case FL_EX_UP:     hParent =  (dwType==0x10)?hUP1:(dwType==0x0C)?hUP3:hUP2; break;
      case FL_EX_UW:     hParent =  (dwType==0x10)?hUW1:hUW2; break;
      case FL_EX_LM:     hParent =  (dwType==0x10)?hLM1:hLM2; break;
      case FL_EX_UT:     hParent =  (dwType==0x10)?hUT1:hUT2; break;
      case FL_EX_ORD:    hParent =  hOrd; break;
      case FL_EX_RW:     hParent =  (dwType==0x10)?hRW1:hRW2; break;
      case FL_EX_VEH:    hParent =  hVeh; break;
      case FL_EX_STREET: 
        switch (dwType)
        {
          case 0x0B: hParent = hStreet1; break;
          case 0x06: hParent = hStreet5; break;
          case 0x07: hParent = hStreet2; break;
          case 0x21: hParent = hStreet3; break;
          case 0x08: hParent = hStreet4; break;
          case 0x0A: hParent = hStreet6; break;
          default: hParent = hStreet; break;
        }
        break;
      case FL_EX_EFFECT: hParent =  hEffect; break;
      case FL_EX_DATAV : hParent =  (dwType==0x23)?hDataV1:(dwType ==0x2A)?hDataV3:hDataV2; break;
      case FL_EX_FLORA : hParent =  (dwType!=0)?hFlora1:hFlora2; break;
      case FL_EX_CV    : hParent =  (dwType==0x10)?hCV1:hCV2; break;
      case FL_EX_DISASTER :hParent = hDisaster; break;
      case FL_EX_TERRA:    hParent = hTerraform; break;      
      case FL_EX_GENERAL: 
        switch (dwType)
        {
          case 0x01: hParent = hGeneral1; break;
          case 0x03: hParent = hGeneral2; break;         
          case 0x04: hParent = hGeneral3; break;
          case 0x20: hParent = hGeneral4; break;         
          default: hParent = hGeneral; break;
        }
        break;

      case FL_EX_UI     :  hParent = hUI; break;
      case FL_EX_CRIME  :  hParent = hCrime; break;
      case FL_EX_SIMULATOR:hParent = hSimul; break;
      case FL_EX_OBJECT   :hParent = hObject; break;
      case FL_EX_UDRIVEIT :hParent = hUDriveIt; break;
      case FL_EX_TERRAIN  :hParent = hTerrain; break;
      case FL_EX_AUDIO    :hParent = hAudio; break;  
      case FL_EX_FOUNDATION:hParent= hFoundation; break;   
      case FL_EX_PEDESTRIAN:hParent= hPedestrian; break;   
      case FL_EX_MYSIM     :hParent= hMySim; break;
      default: hParent = hOther; break;
    }
    hItem = m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEx,hParent,TVI_LAST);
		
			
		if (pLocal && hParent!=hObject)
		{
		   pPropLngName  = pEx->FindProp(0x8a416a99); // User Visible Name Key
		   if (pPropLngName)
		   {
			   if (pPropLngName->dwValue.GetSize()==3)
			   {				  
				  DWORD dwInstance = pPropLngName->dwValue.GetAt(2);
				  csTmp = pLocal->SearchLocal(dwInstance);
				  if (!csTmp.IsEmpty())
				  	 m_TC_index.SetItemText(hItem,csTmp);    		
				  else
					 pPropLngName = NULL;
			   }
			   else
				   pPropLngName = NULL;
		   }

		}		
		if (pPropName && !pPropLngName) 				
			m_TC_index.SetItemText(hItem,pPropName->csValue);    						
	}
  
  m_TC_index.SortChildren(hMySim);           m_TC_index.SortChildren(hPedestrian);
  m_TC_index.SortChildren(hFoundation);      m_TC_index.SortChildren(hAudio);
  m_TC_index.SortChildren(hTerrain);         m_TC_index.SortChildren(hUDriveIt);
  m_TC_index.SortChildren(hObject);          m_TC_index.SortChildren(hSimul);
  m_TC_index.SortChildren(hCrime);           m_TC_index.SortChildren(hUI);
  m_TC_index.SortChildren(hGeneral1);        m_TC_index.SortChildren(hGeneral2);
  m_TC_index.SortChildren(hGeneral3);        m_TC_index.SortChildren(hGeneral4);
  m_TC_index.SortChildren(hTerraform);       m_TC_index.SortChildren(hDisaster);
  m_TC_index.SortChildren(hCV1);             m_TC_index.SortChildren(hCV2);
  m_TC_index.SortChildren(hDataV1);          m_TC_index.SortChildren(hDataV2);      m_TC_index.SortChildren(hDataV3);
  m_TC_index.SortChildren(hFlora1);          m_TC_index.SortChildren(hFlora2);
  m_TC_index.SortChildren(hEffect);          m_TC_index.SortChildren(hStreet);
  m_TC_index.SortChildren(hStreet1);         m_TC_index.SortChildren(hStreet2);
  m_TC_index.SortChildren(hStreet3);         m_TC_index.SortChildren(hStreet4); 
  m_TC_index.SortChildren(hStreet5);         m_TC_index.SortChildren(hStreet6);
  m_TC_index.SortChildren(hVeh);             m_TC_index.SortChildren(hOrd);
  m_TC_index.SortChildren(hRW1);             m_TC_index.SortChildren(hRW2);
  m_TC_index.SortChildren(hUT1);             m_TC_index.SortChildren(hUT2);

  m_TC_index.SortChildren(hLM1);             m_TC_index.SortChildren(hLM2);
  m_TC_index.SortChildren(hUW1);             m_TC_index.SortChildren(hUW2);
  m_TC_index.SortChildren(hUP1);             m_TC_index.SortChildren(hUP2);     m_TC_index.SortChildren(hUP3);
  m_TC_index.SortChildren(hPZ1);             m_TC_index.SortChildren(hPZ2);
  m_TC_index.SortChildren(hIH1);             m_TC_index.SortChildren(hIH2);
  m_TC_index.SortChildren(hIM1);             m_TC_index.SortChildren(hIM2);
  m_TC_index.SortChildren(hID1);             m_TC_index.SortChildren(hID2);
  m_TC_index.SortChildren(hIR1);             m_TC_index.SortChildren(hIR2);
  m_TC_index.SortChildren(hCS1);             m_TC_index.SortChildren(hCS2);
  m_TC_index.SortChildren(hCCS1);             m_TC_index.SortChildren(hCCS2);

  m_TC_index.SortChildren(hCCCS1);            m_TC_index.SortChildren(hCCCS2);
  m_TC_index.SortChildren(hCCO1);             m_TC_index.SortChildren(hCCO2);
  m_TC_index.SortChildren(hCCCO1);            m_TC_index.SortChildren(hCCCO2);
  m_TC_index.SortChildren(hR1);               m_TC_index.SortChildren(hR2);
  m_TC_index.SortChildren(hRR1);              m_TC_index.SortChildren(hRR2);
  m_TC_index.SortChildren(hRRR1);             m_TC_index.SortChildren(hRRR2);
  


  
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormExemplarTree::OnSelchangedindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	
 	_examplar	*pEx;	
	HTREEITEM hItem;		

	CSave	* pSave = m_pDoc->GetSave();
  if (!pSave || !pNMTreeView) return;
	
	hItem   = pNMTreeView->itemNew.hItem;	  
  if (hItem)
  {    
    pEx = (_examplar*)m_TC_index.GetItemData(hItem);	
    if (pEx)
    {
	    GetParentFrame()->SendMessage(WM_USER_SHOWPROP,(long)pEx,0);
      if (pEx->entry)
      {
        AfxGetMainWnd()->SendMessage(WM_USER_FILE_INFO,(WPARAM)pEx->entry,0);  
        GetParentFrame()->SendMessage(WM_USER_FILE_INFO,(WPARAM)pEx->entry,0);
      }
    }
  }

	*pResult = 0;
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////


void CFormExemplarTree::OnMenuHexeditor() 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;
	
	_examplar	*pEx;
	_entry		*pEntry;
	unsigned char * pBuffer;
	ULONG		iSize;

	HTREEITEM hItem = m_TC_index.GetSelectedItem();
	if (hItem)  
	{    
    pEx = (_examplar*)m_TC_index.GetItemData(hItem);	   
		if (pEx && pEx->entry)
		{
			pEntry	= pEx->entry;			
      pEntry->GetFile((char**)&pBuffer,&iSize);
			CHexEditDlg dlg(pBuffer,iSize,this);
			if (dlg.DoModal()==IDOK)
			{	
				pBuffer = dlg.m_pData;
				iSize   = dlg.m_iSize;

				pSave->UpdateInput(pBuffer,iSize,pEntry);
								
        pEntry->GetFile((char**)&pBuffer,&iSize);
						
				pEx->ExemplarDecode((char*)pBuffer,iSize);
			}

		}
	}   
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
HTREEITEM CFormExemplarTree::GetLastItem( HTREEITEM hItem )
{
        // Last child of the last child of the last child ...
        HTREEITEM htiNext;

        if( hItem == NULL ){
                // Get the last item at the top level
                htiNext = m_TC_index.GetRootItem();
                while( htiNext ){
                        hItem = htiNext;
                        htiNext = m_TC_index.GetNextSiblingItem( htiNext );
                }
        }

        while( m_TC_index.ItemHasChildren( hItem ) ){
                htiNext = m_TC_index.GetChildItem( hItem );
                while( htiNext ){
                        hItem = htiNext;
                        htiNext = m_TC_index.GetNextSiblingItem( htiNext );
                }
        }

        return hItem;
}

HTREEITEM CFormExemplarTree::GetPrevItem( HTREEITEM hItem )
{
        HTREEITEM       hti;

        hti = m_TC_index.GetPrevSiblingItem(hItem);
        if( hti == NULL )
                hti = m_TC_index.GetParentItem(hItem);
        else
                hti = GetLastItem(hti);
        return hti;
}

HTREEITEM CFormExemplarTree::GetNextItem( HTREEITEM hItem )
{
        HTREEITEM       hti;

        if( m_TC_index.ItemHasChildren( hItem ) )
                return m_TC_index.GetChildItem( hItem );           // return first child
        else{
                // return next sibling item
                // Go up the tree to find a parent's sibling if needed.
                while( (hti = m_TC_index.GetNextSiblingItem( hItem )) == NULL ){
                        if( (hItem = m_TC_index.GetParentItem( hItem ) ) == NULL )
                                return NULL;
                }
        }
        return hti;
}


BOOL CFormExemplarTree::IsFindValid( HTREEITEM )
{
	return TRUE;
}

HTREEITEM CFormExemplarTree::FindItem(CString &str, 
				BOOL bCaseSensitive /*= FALSE*/, 
				BOOL bDownDir /*= TRUE*/, 
				BOOL bWholeWord /*= FALSE*/, 
				HTREEITEM hItem /*= NULL*/)
{
	int lenSearchStr = str.GetLength();
	if( lenSearchStr == 0 ) return NULL;

	HTREEITEM htiSel = hItem ? hItem : m_TC_index.GetSelectedItem();
	HTREEITEM htiCur = bDownDir ? GetNextItem( htiSel ) : GetPrevItem( htiSel );
	CString sSearch = str;

	if( htiCur == NULL )
	{
		if( bDownDir )  htiCur = m_TC_index.GetRootItem();
		else htiCur = GetLastItem( NULL );
	}

	if( !bCaseSensitive )
		sSearch.MakeLower();

	while( htiCur && htiCur != htiSel )
	{
		CString sItemText = m_TC_index.GetItemText( htiCur );
		if( !bCaseSensitive )
			sItemText.MakeLower();

		int n;
		while( (n = sItemText.Find( sSearch )) != -1 )
		{
			// Search string found
			if( bWholeWord )
			{
				// Check preceding char
				if( n != 0 )
				{
					if( isalpha(sItemText[n-1]) || 
					    	sItemText[n-1] == '_' ){
						// Not whole word
						sItemText = sItemText.Right(
							sItemText.GetLength() - n - 
							lenSearchStr );
						continue;
					}
				}

				// Check succeeding char
				if( sItemText.GetLength() > n + lenSearchStr
					&& ( isalpha(sItemText[n+lenSearchStr]) ||
					sItemText[n+lenSearchStr] == '_' ) )
				{
					// Not whole word
					sItemText = sItemText.Right( sItemText.GetLength() 
							- n - sSearch.GetLength() );
					continue;
				}
			}
			
			if( IsFindValid( htiCur ) )
				return htiCur;
			else break;
		}


		htiCur = bDownDir ? GetNextItem( htiCur ) : GetPrevItem( htiCur );
		if( htiCur == NULL )
		{
			if( bDownDir )  htiCur = m_TC_index.GetRootItem();
			else htiCur = GetLastItem( NULL );
		}
	}
	return NULL;
}



void CFormExemplarTree::OnMenuSearch() 
{
	CDlgFind dlg(TRUE);
	dlg.m_ED_find = m_csFind;	
	if (dlg.DoModal()==IDOK)
	{		
		m_csFind = dlg.m_ED_find;
    m_hFind  = FindItem(m_csFind);		
    m_TC_index.SelectItem(m_hFind);
	}
}

void CFormExemplarTree::OnMenuSearchNext() 
{	
	m_hFind = FindItem(m_csFind,FALSE,TRUE,FALSE,m_hFind);	
  m_TC_index.SelectItem(m_hFind);
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
HTREEITEM CFormExemplarTree::FindItem(_examplar *pEx, 
				BOOL bDownDir /*= TRUE*/, 
				HTREEITEM hItem /*= NULL*/)
{	
	
  HTREEITEM htiSel = hItem ? hItem : m_TC_index.GetSelectedItem();
	HTREEITEM htiCur = bDownDir ? GetNextItem( htiSel ) : GetPrevItem( htiSel );	

	if( htiCur == NULL )
	{
		if( bDownDir )  htiCur = m_TC_index.GetRootItem();
		else htiCur = GetLastItem( NULL );
	}

	while( htiCur && htiCur != htiSel )
	{
    if (m_TC_index.GetItemData(htiCur)==(DWORD)pEx)
      return htiCur;		

		htiCur = bDownDir ? GetNextItem( htiCur ) : GetPrevItem( htiCur );
		if( htiCur == NULL )
		{
			if( bDownDir )  htiCur = m_TC_index.GetRootItem();
			else htiCur = GetLastItem( NULL );
		}
	}
	return NULL;
}

LRESULT CFormExemplarTree::OnSelEntry(WPARAM wParam,LPARAM lParam)
{
  HTREEITEM   hFind;
  _examplar * pEx;

  CSave	* pSave = m_pDoc->GetSave();
  if (!pSave) return 1;

  if (lParam)
     pEx = &GetExemplarList(pSave)->GetAt((POSITION)lParam);	  
  else if (wParam)
    pEx = (_examplar*)wParam;

  if (pEx)
  {
    hFind  = FindItem(pEx);		
    m_TC_index.SelectItem(hFind);

    GetParentFrame()->SendMessage(WM_USER_SHOWPROP,(long)pEx,0);
    if (pEx->entry)
        AfxGetMainWnd()->SendMessage(WM_USER_FILE_INFO,(WPARAM)pEx->entry,0);
  }
  return 1;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
_examplar* CFormExemplarTree::GetSelected()
{
  CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return NULL;

  HTREEITEM hItem = m_TC_index.GetSelectedItem();
	if (hItem)  	    
    return (_examplar*)m_TC_index.GetItemData(hItem);    
	
  return NULL;
}


void CFormExemplarTree::OnMenuParentcohort() 
{
	CDlgCohort	*pDlg = new CDlgCohort(m_pDoc,this);
	pDlg->OpenWindow();
	pDlg->Show();
}

void CFormExemplarTree::OnMenuParentcohortSync() 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

	_examplar      *pEx;	    	

  HTREEITEM hItem = m_TC_index.GetSelectedItem();
	if (hItem)  
	{    
    pEx = (_examplar*)m_TC_index.GetItemData(hItem);
    if (pEx)		
		  SyncFile(pEx->dwParentCohort[0],pEx->dwParentCohort[1],pEx->dwParentCohort[2]);		    
	}
}


void CFormExemplarTree::SyncFile(DWORD dwType,DWORD dwGroup,DWORD dwInstance)
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

	BOOL			  bFound = FALSE;
	_entry		 *pEntry;
	POSITION		pos;
	DWORD			  dwHType,dwHGroup,dwHInstance;	
	for (pos = pSave->m_aEntries.GetHeadPosition();pos && !bFound;)
	{	   
	   pEntry = &pSave->m_aEntries.GetNext(pos);			   
	   dwHType     = *(long*)(pEntry->buffer);
	   dwHGroup    = *(long*)(pEntry->buffer+4);
	   dwHInstance = *(long*)(pEntry->buffer+8);     
	   bFound =  (dwHType==dwType && dwHGroup==dwGroup && dwHInstance==dwInstance);	   	   
	}
	if (bFound)
  {
     CFrameWnd *pWnd = GetParentFrame();
		 pWnd->SendMessage(WM_USER_SELENTRY,1,(long)pEntry);		 
  }
	else	 
		AfxMessageBox("Nothing found");
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormExemplarTree::OnMenuRecord() 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

	_examplar      *pEx;	    	

  HTREEITEM hItem = m_TC_index.GetSelectedItem();
	if (hItem)  
	{    
    pEx = (_examplar*)m_TC_index.GetItemData(hItem);		  
		if (pEx && pEx->entry)	
    {
        _entry *pEntry = pEx->entry,*pRecord;
        BOOL bFound = FALSE;
        for (POSITION pos = pSave->m_aRecorded.GetHeadPosition(); pos && !bFound;)
        {
          pRecord = &pSave->m_aRecorded.GetNext(pos);
          bFound  = (pRecord->IsSameTGI(*pEntry));
        }
        if (bFound)
        {
          if (AfxMessageBox("This entry has already been added. Do you want to overwrite it ?",MB_ICONWARNING|MB_YESNO|MB_DEFBUTTON2) == IDNO)
            return;
        }
        pSave->m_aRecorded.AddTail(*pEntry);    
    }
  }
}

void CFormExemplarTree::OnMenuRecordGroup() 
{
  _examplar      *pEx;    

  CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;		

  HTREEITEM hItem = m_TC_index.GetSelectedItem();
	if (hItem)  
	{    
    pEx = (_examplar*)m_TC_index.GetItemData(hItem);		  
		if (pEx && pEx->entry)	
    {           
      CDlgGroupPatch dlg(m_pDoc,pEx->entry);
      dlg.DoModal();
    }
  }  
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////


void CFormExemplarTree::OnMenuClipboardAll() 
{
	CString			csClipboard,csTmp,csPath;        
	POSITION		pos;
	_examplar		*pEx;
	_examplar_prop  *pPropName,*pPropType,*pPropLngName;
	_entry			*pEntry;
	int				iX;
	CStdioFile		File;

	CLocalDat* pLocal = m_pDoc->m_pLocalDat;	
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;
	
	CXFileDialog dlg(FALSE);
	if (dlg.DoModal()==IDCANCEL) return;
	
	csPath = dlg.GetPathName();
  
  _int64 lFilter = m_pFilter->GetFilter();

	if (File.Open(csPath,CFile::modeCreate|CFile::modeWrite)) 	
	{
		CExamplarList* pExemplar = GetExemplarList(pSave);	    
	
		CDlgProgress Dlg(pExemplar->GetCount(),this);
		Dlg.OpenWindow();	
	
		for (pos = pExemplar->GetHeadPosition(),iX=0; pos;iX++)
		{		
			pEx = &pExemplar->GetNext(pos);
			csClipboard.Empty();
			
			pPropName  = pEx->FindProp(0x20);
      pPropType  = pEx->FindProp(0x10);
			pEntry = pEx->entry;
			if (!ProgressCallBack((long)&Dlg,iX)) break;
			if (!pEntry) continue;

      if (!m_pFilter->IsType(pEx->dwType)) continue;
			if (!CheckFilter(pEx,pPropName,pPropType,lFilter)) continue;
	
			csTmp.Format("%d",pEntry->order);
			csClipboard += csTmp;
			csClipboard+=char(0x09);		
			
			if (pLocal)
			{
			   pPropLngName  = pEx->FindProp(0x8a416a99); // User Visible Name Key
			   if (pPropLngName)
			   {
				   if (pPropLngName->dwValue.GetSize()==3)
				   {				  
					  DWORD dwInstance = pPropLngName->dwValue.GetAt(2);
					  csTmp = pLocal->SearchLocal(dwInstance);
					  if (!csTmp.IsEmpty())
					  	 csClipboard+=csTmp;    		
					  else
						 pPropLngName = NULL;
				   }
				   else
					   pPropLngName = NULL;
			   }
		
			}		
			if (pPropName && !pPropLngName) 		
				csClipboard += pPropName->csValue;			
			csClipboard+=char(0x09);
			
			csClipboard += GetStrProperties(pEx);			
			csClipboard += CString("\n");
			File.WriteString(csClipboard);
			
		}
		File.Close();
	}        
}



/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormExemplarTree::OnMenuSync() 
{
  CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

	_examplar      *pEx;	    	

  HTREEITEM hItem = m_TC_index.GetSelectedItem();
	if (hItem)  
	{    
    pEx = (_examplar*)m_TC_index.GetItemData(hItem);		  
  	if (pEx && pEx->entry)	
        GetParentFrame()->SendMessage(WM_USER_SELENTRY,1,(long)pEx->entry);		   
  }
	
}

void CFormExemplarTree::OnMenuLrkSync() 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

	_examplar       *pEx;	 
  _examplar_prop  *pPropName;
  POSITION        posLC ;

  HTREEITEM hItem = m_TC_index.GetSelectedItem();
	if (hItem)  
	{    
    pEx = (_examplar*)m_TC_index.GetItemData(hItem);		        
		if (pEx)
    {
       pPropName  = pEx->FindProp(0xea260589); // Lot resource key
       if (pPropName)
		   {          
		  	 if (pPropName->dwValue.GetSize()==1)
		  	 {	
            posLC = pSave->SearchEntry(ENT_EXEMP,GRP_EXEMP_LOT,(DWORD)pPropName->dwValue.GetAt(0));
		  		  if (posLC)
            {
                GetParentFrame()->SendMessage(WM_USER_SELENTRY,1,(long)&pSave->m_aEntries.GetAt(posLC));		 
            }
            else
              AfxMessageBox("No file found for Lot resource key property");
		  	 }
		  	 else
		  	    AfxMessageBox("No value found for Lot resource key property");
		   }
       else 
         AfxMessageBox("No Lot resource key property found");
    }    
  }
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CFormExemplarTree::OnMenuAssocChild() 
{
  CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

  POSITION  pos;
  CString   csTmp;
  _examplar *pEx;
  _entry    *pEntry;
  HTREEITEM hChildE=NULL,hChildC=NULL,hChild;
  HTREEITEM hItem = m_TC_index.GetSelectedItem();
	if (hItem)  
  {    
    hChild = m_TC_index.GetChildItem(hItem);
    while (hChild)
    {
      m_TC_index.DeleteItem(hChild);
      hChild = m_TC_index.GetChildItem(hItem);
    }
    
    pEx = (_examplar*)m_TC_index.GetItemData(hItem);		        
		if (pEx && pEx->entry)
    {
      pEntry = pEx->entry;
      DWORD lType     = *(DWORD*)(pEntry->buffer+0);
      DWORD lGroup    = *(DWORD*)(pEntry->buffer+4);
      DWORD lInstance = *(DWORD*)(pEntry->buffer+8);

      if (!pSave->m_aExemplar.GetCount())
      {
        AfxMessageBox("Exemplar list empty. You need to open the Exemplar Analyser & click search.");
        return;
      }

      for (pos = pSave->m_aExemplar.GetHeadPosition(); pos;)
      {
        pEx = &pSave->m_aExemplar.GetNext(pos);
        if (pEx)
        {          
          if (pEx->dwParentCohort[0] == lType && 
              pEx->dwParentCohort[1] == lGroup && 
              pEx->dwParentCohort[2] == lInstance) 
          {
            if (!hChildE)
            {
              csTmp = "Exemplars";
              hChildE = m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEx,hItem,TVI_LAST);
            }
            
            csTmp = pEx->csName;
            m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEx,hChildE,TVI_LAST);
          }
        }
      }

      for (pos = pSave->m_aCohort.GetHeadPosition(); pos;)
      {
        pEx = &pSave->m_aCohort.GetNext(pos);
        if (pEx)
        {          
          if (pEx->dwParentCohort[0] == lType && 
              pEx->dwParentCohort[1] == lGroup && 
              pEx->dwParentCohort[2] == lInstance) 
          {
            if (!hChildC)
            {
              csTmp = "Cohorts";
              hChildE = m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEx,hItem,TVI_LAST);
            }
            
            csTmp = pEx->csName;
            m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEx,hChildC,TVI_LAST);
          }
        }
      }
      m_TC_index.Expand(hItem,TVE_EXPAND);
      if (hChildE) m_TC_index.Expand(hChildE,TVE_EXPAND);
      if (hChildC) m_TC_index.Expand(hChildC,TVE_EXPAND);
    }
  }	
  Invalidate();
}

void CFormExemplarTree::OnUpdateMenuAssocChild(CCmdUI* pCmdUI) 
{
  pCmdUI->Enable(m_iTypeScreen == 1);	
}

