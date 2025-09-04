// FormNavTree.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "s3d_ext.h"
#include "FormNavTree.h"
#include "common.h"
#include "DlgGroupPatch.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormNavTree

IMPLEMENT_DYNCREATE(CFormNavTree, CFormView)

CFormNavTree::CFormNavTree()
	: CFormView(CFormNavTree::IDD)
{
	//{{AFX_DATA_INIT(CFormNavTree)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pDoc = NULL;
}

CFormNavTree::~CFormNavTree()
{
}

void CFormNavTree::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormNavTree)
	DDX_Control(pDX, TC_index, m_TC_index);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormNavTree, CFormView)
	//{{AFX_MSG_MAP(CFormNavTree)
	ON_WM_SIZE()
	ON_NOTIFY(TVN_SELCHANGED, TC_index, OnSelchangedindex)
	ON_NOTIFY(NM_RCLICK, TC_index, OnRclickindex)
	ON_COMMAND(ID_MENU_SYNC, OnMenuSync)
	ON_COMMAND(ID_MENU_RECORD, OnMenuRecord)
	ON_COMMAND(ID_MENU_RECORD_GROUP, OnMenuRecordGroup)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormNavTree message handlers

void CFormNavTree::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
	OnSize(0,m_iCX,m_iCY);

}

void CFormNavTree::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	m_iCX = cx;
	m_iCY = cy;

  if (m_TC_index.m_hWnd)  
    m_TC_index.SetWindowPos(NULL,0,0,cx,cy,SWP_NOZORDER);  
}

/////////////////////////////////////////////////////////////////////////////
void CFormNavTree::SetPtr(CReaderDoc* pDoc)
{
  m_pDoc       = pDoc;
  Display();
}

/////////////////////////////////////////////////////////////////////////////
BOOL OneOfType(DWORD dwType)
{
  //return (dwType == 0x10 || dwType == 0x24 || dwType == 0x01 || dwType == 0x03 || dwType == 0x04 || dwType == 0x28 || dwType == 0x05 || dwType == 0x23 || dwType == 0x1E || dwType == 0x22 || dwType == 0x27 || dwType == 0x0E || dwType == 0x0F);
  return TRUE;
}

void CFormNavTree::Display()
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

  


  /* h00        = m_TC_index.InsertItem("Other/Unknown");
   h01        = m_TC_index.InsertItem("Tuning");
   h02        = m_TC_index.InsertItem("Buildings");
   h03        = m_TC_index.InsertItem("RCI");  
   h04       = m_TC_index.InsertItem("Developer");  
   h05       = m_TC_index.InsertItem("Simulator");  
   h06       = m_TC_index.InsertItem("Road");  
   h07       = m_TC_index.InsertItem("Bridge");  
   h08       = m_TC_index.InsertItem("MiscNetwork");  
   h09       = m_TC_index.InsertItem("NetworkIntersection");  
   h0A       = m_TC_index.InsertItem("Rail");  
   h0B       = m_TC_index.InsertItem("Highway");  
   h0C       = m_TC_index.InsertItem("PowerLine");  
   h0D       = m_TC_index.InsertItem("Terrain");  
   h0E       = m_TC_index.InsertItem("Ordinances");  
   h0F       = m_TC_index.InsertItem("Flora");  
   h10       = m_TC_index.InsertItem("LotConfigurations");  
   h11       = m_TC_index.InsertItem("Foundations");  
   h12       = m_TC_index.InsertItem("Advice");  
   h13       = m_TC_index.InsertItem("Lighting");  
   h14       = m_TC_index.InsertItem("Cursor");  
   h15       = m_TC_index.InsertItem("LotRetainingWalls");  
   h16       = m_TC_index.InsertItem("Vehicles");  
   h17       = m_TC_index.InsertItem("Pedestrians");  
   h18       = m_TC_index.InsertItem("Aircraft");  
   h19       = m_TC_index.InsertItem("Watercraft");  
   h1E       = m_TC_index.InsertItem("Props");  
   h1F       = m_TC_index.InsertItem("Construction");  
   h20       = m_TC_index.InsertItem("Automata Tuning");  
   h21       = m_TC_index.InsertItem("Network Lots");  
   h22       = m_TC_index.InsertItem("Disasters");  
   h23       = m_TC_index.InsertItem("Data view");  
   h24       = m_TC_index.InsertItem("Crime");  
   h25       = m_TC_index.InsertItem("Audio");  
   h26       = m_TC_index.InsertItem("My Sim Template");  
   h27       = m_TC_index.InsertItem("TerrainBrush");  
   h28       = m_TC_index.InsertItem("Misc Catalog");  
   h2A       = m_TC_index.InsertItem("2A ???");  
   h2B       = m_TC_index.InsertItem("Graph Control"); */       

  CExamplarList* pExemplar = &pSave->m_aExemplar;	    

  if (pExemplar->GetCount()==0)
  {
    AfxMessageBox("No exemplar found. You have to open & select the file simcity1.dat in the main screen in order to use the navigator");
  }

   DWORD dwType=0;

	for (pos = pExemplar->GetHeadPosition(); pos;)
	{
		oldPos = pos; 
		pEx    = &pExemplar->GetNext(pos);
    pEntry = pEx->entry;
    if (!pEntry) continue;    
		if (!OneOfType(pEx->dwType) && !IsVehicule(pEntry)) continue;
    pPropName  = pEx->FindProp(0x20);	
    pPropType  = pEx->FindProp(0x10);	
		
    pPropLngName = NULL;    		
		csTmp.Format("%d",pEntry->order);		
		    
    lExGrp = GetExGroup(pPropName,pPropType,pEx);
     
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
    hItem = m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEx->entry,hParent,TVI_LAST);
		
			
	/*	if (pLocal)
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

		}	*/	
    pPropLngName = NULL;
		if (pPropName && !pPropLngName) 				
			m_TC_index.SetItemText(hItem,pPropName->csValue);    						

	}

  m_TC_index.SortChildren(hOther);
  m_TC_index.SortChildren(hGeneral1);
  m_TC_index.SortChildren(hGeneral2);
  m_TC_index.SortChildren(hGeneral3);
  m_TC_index.SortChildren(hGeneral4);
  m_TC_index.SortChildren(hFlora1);
  m_TC_index.SortChildren(hFlora2);
  m_TC_index.SortChildren(hObject);
  
}



/////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////
void CFormNavTree::OnSelchangedindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;

  CSave	* pSave = m_pDoc->GetSave();
  if (!pSave || !pNMTreeView) return;
	  
  _entry   *pEntry;
  CString csTxt;

	HTREEITEM hItem   = pNMTreeView->itemNew.hItem;	  
  if (hItem)
  {    
    csTxt  = m_TC_index.GetItemText(hItem);
    pEntry = (_entry*)m_TC_index.GetItemData(hItem);	        
    if (csTxt == "Lot preview")     
    {
        GetParentFrame()->SendMessage(WM_USER_SHOWPROP,(long)pEntry,1);              
    }
    else
    {
	      GetParentFrame()->SendMessage(WM_USER_SHOWPROP,(long)pEntry,0);      
        Expand(hItem);
    }    
  }

	*pResult = 0;
}

/////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////
void CFormNavTree::Expand(HTREEITEM hItem)
{
  
  CString  csTxt;
  _entry * pEntry = (_entry*)m_TC_index.GetItemData(hItem);
  if (!pEntry) return;

  if (m_TC_index.GetChildItem(hItem)) return;
  
  /*while (hChild)
  {
    hNextChild = hChild;    
    hChild = m_TC_index.GetNextItem(hChild,TVGN_NEXT);
    m_TC_index.DeleteItem(hNextChild);
  } */ 
  csTxt = m_TC_index.GetItemText(hItem);

  if (pEntry->flag == FLG_EQZB)
  {
    _examplar Data;
    Data.ExemplarDecode(pEntry);
    Data.entry = pEntry;
    
    if (Data.dwType == 0x010)  
    {
      if (csTxt == "LotConfig")
        ExpandLotInfo(&Data,hItem);    
      else
      if (csTxt != "Lot preview")     
      {
        ExpandParentCohort(&Data,hItem);    
        ExpandExemplar0x10(&Data,hItem);                  
      }
    }
    else
    {
      ExpandParentCohort(&Data,hItem);    
      ExpandExemplar(&Data,hItem);
    }
  }
  if (pEntry->flag == FLG_CQZB)
  {
    _examplar Data;
    Data.ExemplarDecode(pEntry);
    ExpandParentCohort(&Data,hItem);      
    ExpandExemplar(&Data,hItem);
  }
  if (pEntry->flag == FLG_3DM)
  {
    char *pBuffer;
  	ULONG   iSize;

    long iS3D;
    iS3D = NewS3D();
    pEntry->GetFile(&pBuffer,&iSize);
    DecodeS3D(iS3D,pBuffer,iSize);
    ExpandS3D(iS3D,hItem);
    DelS3D(iS3D);   
  }
 /*if (pEntry->flag == FLG_TRK)
  {
    _tkd		Data;
    Data.DecodeTKD(pEntry);
    ExpandTKD(&Data,hItem);
  }*/
  m_TC_index.Expand(hItem,TVE_EXPAND);

}

/////////////////////////////////////////////////////////////////////
void CFormNavTree::ExpandParentCohort(_examplar *pEx, HTREEITEM hItem)
{  
  _entry         *pEntry;
  CString         csTmp;
  _examplar       ExData;

  if (pEx->dwParentCohort[0] || pEx->dwParentCohort[1] || pEx->dwParentCohort[2])
  {
     pEntry = m_pDoc->SearchFastInstance(pEx->dwParentCohort[2],pEx->dwParentCohort[0],pEx->dwParentCohort[1],TRUE);

     if (pEntry)
     {  
        ExData.ExemplarDecode(pEntry);          
        csTmp  = "Parent Cohort";
        if (!ExData.csName.IsEmpty()) csTmp += " ("+ExData.csName+")";
        m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
     }
  }
}

/////////////////////////////////////////////////////////////////////

void CFormNavTree::ExpandS3D(long iS3D, HTREEITEM hItem)
{  
  _s3d_material_elem *pElem;
  _entry		   *pEntry;
  CString       csTmp;
  CS3DBlock     aBlock;
  int           iX = 0;
      
  _s3d_block  Block,*pBlock;
  long lCount = GetBlocksCount(iS3D,4);
  for (iX = 0; iX < lCount; iX++)
  {
     GetBlocksT(iS3D,iX,&Block,4);
     aBlock.AddTail(Block);
  }
         
  iX = 0;
  for (POSITION pos = aBlock.GetHeadPosition(); pos;)
  {
    pBlock = &aBlock.GetNext(pos);
    for (POSITION pos2 = pBlock->material_block.material.GetHeadPosition(); pos2;)
    {
       pElem = &pBlock->material_block.material.GetNext(pos2);
       csTmp.Format("%d : %s",iX++,(!pElem->name.IsEmpty())?pElem->name:"Unknown");
       pEntry = m_pDoc->SearchFastInstance(pElem->id,ENT_FSH,GRP_FSH);
        if (!pEntry)
            pEntry = m_pDoc->SearchFastInstance(pElem->id,ENT_FSH,NULL);
        if (pEntry)
          m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);

    }
  }
}
/////////////////////////////////////////////////////////////////////
struct _tri_prop
{
  DWORD dwProp[3];
  DWORD dwType;

  _tri_prop()
  {
    dwType = -1;
    dwProp[0] = dwProp[1] = dwProp[2] = 0;
  }
  BOOL operator==(const _tri_prop& other)
  {
    return (dwType == other.dwType && dwProp[0] == other.dwProp[0] && dwProp[1] == other.dwProp[1] && dwProp[2] == other.dwProp[2]);
  }
};

void CFormNavTree::ExpandLotInfo(_examplar *pEx, HTREEITEM hItem)
{
  CString  csTmp;
  POSITION pos,pos2;  
  BOOL     bFound;
  DWORD    dwInstance;
  _tri_prop      *pTriProp = NULL;
  _examplar_prop *pProp = NULL; 
  _entry         *pEntry;
  CList<_tri_prop,_tri_prop&> aTriProp;  
  CSave          *pSave  = m_pDoc->GetSave();  

  for (pos = pEx->aExamplar.GetHeadPosition(); pos;)
  {
    pProp = &pEx->aExamplar.GetNext(pos);
    if (pProp->dwDesc >= 0x88EDC900 && pProp->dwDesc < 0x88EDCDFF && pProp->dwValue.GetSize()>=12)
    {
      _tri_prop   TriProp;
      TriProp.dwType = pProp->dwValue.GetAt(0);           

      if (pProp->dwValue.GetSize()>=13)
        TriProp.dwProp[0] = pProp->dwValue.GetAt(12);
      if (pProp->dwValue.GetSize()>=14)
        TriProp.dwProp[1] = pProp->dwValue.GetAt(13);
      if (pProp->dwValue.GetSize()>=15)
        TriProp.dwProp[2] = pProp->dwValue.GetAt(14);

      bFound = FALSE;      // Don't add already added properties
      for (pos2 = aTriProp.GetHeadPosition(); pos2 && !bFound;)
      {        
        pTriProp = &aTriProp.GetNext(pos2); 
        bFound   = (*pTriProp == TriProp);
      }
      if (bFound) continue;
      
      aTriProp.AddTail(TriProp);
    }
  }   

  if (pEx->entry)
  {
    csTmp = "Lot preview";
    m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEx->entry,hItem,TVI_LAST);
  }  

  for (pos = aTriProp.GetHeadPosition(); pos;)
  {
    pTriProp = &aTriProp.GetNext(pos); 
    if (pTriProp->dwType == 0)
    {
      csTmp = "Type 0 : Building";
      dwInstance = pTriProp->dwProp[0];
      pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_EXEMP,NULL);      
      if (!pEntry)
      {
        dwInstance += 0x10000000;      // == cohort family name
        
        for (POSITION pos3 = m_pDoc->m_aSaveLight.GetHeadPosition(); pos3;)
        {
          CSaveLight *pLight = (CSaveLight *)m_pDoc->m_aSaveLight.GetNext(pos3).GetSave();
          for (POSITION pos2 = pLight->m_aExemplar.GetHeadPosition(); pos2;)
          {
            pEx = &pLight->m_aExemplar.GetNext(pos2);
            if (pEx)
            {
              if (pEx->dwParentCohort[2] == dwInstance) 
              {
                if (pEx->entry)               
                   m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEx->entry,hItem,TVI_LAST);                                              
              }
            }
          }   
        }
      }
      else           
        m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);  
    }
    else if (pTriProp->dwType == 1)
    {
      dwInstance = pTriProp->dwProp[0];
      csTmp.Format("Type 1 : Property 0x%08X",dwInstance);         
      if (dwInstance != 0x01234 && (dwInstance < 0xA0000000 || dwInstance > 0xAFFFFFFF)) // Use 0x27812870 property        
      {
        pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_EXEMP,NULL);      
        if (!pEntry)              
          csTmp += " unknown value";      
      }
      HTREEITEM hParent = m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);           
      
      if (pSave && dwInstance == 0x01234 || (dwInstance >= 0xA0000000 && dwInstance <= 0xAFFFFFFF)) // Use 0x27812870 property
      {
         int iChoice = 0;
         _examplar *pExA = NULL;          
         _examplar_prop *pPropA = NULL;
         for (POSITION posA = pSave->m_aExemplar.GetHeadPosition(); posA;)
         {
           pExA = &pSave->m_aExemplar.GetNext(posA);
           if (pExA->dwType == 0x1E)
           {             
             pPropA = pExA->FindProp(0x27812870);
             if (pPropA)
             {
               if (pPropA->HasValue(dwInstance,PROP_UINT32))                 
               {
                  pExA->ExemplarDecode(pExA->entry);             
                  csTmp.Format("Type 1E %d",iChoice++);
                  if (m_pDoc->m_pLocalDat)
                  {
                     pPropA  = pExA->FindProp(0x8A416A99); 
                     if (pPropA && pPropA->dwValue.GetSize()==3)      
                    	 csTmp = m_pDoc->m_pLocalDat->SearchLocal(pPropA->dwValue.GetAt(2));                
                  }                  
                  m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pExA->entry,hParent,TVI_LAST);    
               }
             }
           }
         }
      }

    }
    else if (pTriProp->dwType == 4)
    {
      dwInstance = pTriProp->dwProp[0];
      csTmp.Format("Type 4 : Other Property 0x%08X",dwInstance);      
      pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_EXEMP,NULL);      
      if (!pEntry)
        csTmp += " unknown value";
      m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);    
    }
    else if (pTriProp->dwType == 2)
    {
      dwInstance = pTriProp->dwProp[0];
      csTmp.Format("Type 2 : Texture 0x%08X (zoom 5)",dwInstance);      
      pEntry = m_pDoc->SearchFastInstance(dwInstance+4,ENT_FSH,NULL);      
      if (!pEntry)
        csTmp += " unknown value";
      m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);    
    }
    else if (pTriProp->dwType == 5)
    {
      dwInstance = pTriProp->dwProp[0];
      csTmp.Format("Type 5 : Water 0x%08X",dwInstance);      
      pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_FSH,NULL);      
      if (!pEntry)
        csTmp += " unknown value";
      m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);    
    }
    else if (pTriProp->dwType == 6)
    {
      dwInstance = pTriProp->dwProp[0];
      csTmp.Format("Type 6 : Land 0x%08X",dwInstance);      
      pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_FSH,NULL);      
      if (!pEntry)
        csTmp += " unknown value";
      m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);    
    }
    else if (pTriProp->dwType == 7)
    {
      dwInstance = pTriProp->dwProp[0];
      csTmp.Format("Type 7 : RUL/SC4PATH 0x%08X",dwInstance);      
      pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_FSH,NULL);      
      if (!pEntry)
        csTmp += " unknown value";
      m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);    
    }


  }
}
/////////////////////////////////////////////////////////////////////
void CFormNavTree::ExpandExemplar0x10(_examplar *pEx, HTREEITEM hItem)
{
  _examplar_prop *pProp = NULL; 
  _examplar_prop *pRKTProp=NULL;
  _entry         *pEntry;
  _examplar       ExData;
  POSITION        pos;
  HTREEITEM       hParent;
  CString         csTmp,csName;
  BOOL            bFound = FALSE;
  CSave          *pSave  = m_pDoc->GetSave();  
   
  for (pos = pEx->aExamplar.GetHeadPosition(); pos && !bFound;)
  {
    pProp = &pEx->aExamplar.GetNext(pos);
    if (pProp->dwDesc >= 0x88EDC900 && pProp->dwDesc < 0x88EDCDFF && pProp->dwValue.GetSize()>6)
    {
      if (pProp->dwValue.GetAt(0)==0x00)         
        bFound = TRUE;;      
    }
  }   
  
  if (pEx->entry)
  {
    csTmp = "LotConfig";
    m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEx->entry,hItem,TVI_LAST);
  }

  if (bFound && pProp)
  {
    DWORD dwInstance = pProp->dwValue.GetAt(pProp->dwValue.GetSize()-1);      

    if (pSave)
    {
      pEntry = pSave->FastSearchInstance(dwInstance,ENT_EXEMP,NULL,&pos);    
      if (pEntry)
      {
        if (pEntry->GetGroup() == GRP_EXEMP_LOT)     
        {
          pEntry = pSave->FastSearchNextInstance(dwInstance,ENT_EXEMP,NULL,pos,&pos);    
          if (pEntry)
            ExData.ExemplarDecode(pEntry);             
        }
        else
          ExData.ExemplarDecode(pEntry);        
      }
    }
    if (!pEntry && m_pDoc->m_aSaveLight.GetCount())
    {
      CSaveProfile * pProfile = &m_pDoc->m_aSaveLight.GetHead();
      CSave *pLight = pProfile->GetSave();
      pEntry = pLight->FastSearchInstance(dwInstance,ENT_EXEMP,NULL,&pos);    
      if (pEntry)
        if (pEntry->GetGroup() == GRP_EXEMP_LOT)     
        {
          pEntry = pLight->FastSearchNextInstance(dwInstance,ENT_EXEMP,NULL,pos,&pos);    
          if (pEntry)
            ExData.ExemplarDecode(pEntry);             
        }
        else
          ExData.ExemplarDecode(pEntry);             
    }
    if (pEntry)
    {                      
      csTmp = "Building Exemplar";
      if (!ExData.csName.IsEmpty()) csTmp += " ("+ExData.csName+")";
      hItem = m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
    } 
    else
    {
      dwInstance += 0x10000000;      // == cohort family name
  
      pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_COHORT,NULL);
      if (pEntry)
      {         
        ExData.ExemplarDecode(pEntry);  
        csTmp = "Building Cohort";
        if (!ExData.csName.IsEmpty()) csTmp += " ("+ExData.csName+")";
        m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
      } 
      
      hParent = hItem;
      bFound = FALSE;      
      for (POSITION pos2 = pSave->m_aExemplar.GetHeadPosition(); pos2;)
      {
         pEx = &pSave->m_aExemplar.GetNext(pos2);
         if (pEx)
         {
           if (pEx->dwParentCohort[2] == dwInstance) 
           {
             if (pEx->entry) 
             {
               _entry *pEntry = pEx->entry;
               pEx->ExemplarDecode(pEntry);
      
               csTmp = "Exemplar";
               if (!pEx->csName.IsEmpty()) csTmp += " ("+pEx->csName+")";               
               hItem = m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hParent,TVI_LAST);    
               bFound = TRUE;
             }
      
             ExpandExemplar(pEx,hItem);              
           }
         }
      }      

      if (!bFound)
      for (POSITION pos3 = m_pDoc->m_aSaveLight.GetHeadPosition(); pos3;)
      {
         CSaveLight *pLight = (CSaveLight *)m_pDoc->m_aSaveLight.GetNext(pos3).GetSave();        
         for (POSITION pos2 = pLight->m_aExemplar.GetHeadPosition(); pos2;)
         {
            pEx = &pLight->m_aExemplar.GetNext(pos2);
            if (pEx)
            {
              if (pEx->dwParentCohort[2] == dwInstance) 
              {
                if (pEx->entry) 
                {
                  _entry *pEntry = pEx->entry;
                  pEx->ExemplarDecode(pEntry);
      
                  csTmp = "Exemplar";
                  if (!pEx->csName.IsEmpty()) csTmp += " ("+pEx->csName+")";
                  hItem = m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hParent,TVI_LAST);    
                }
      
                ExpandExemplar(pEx,hItem);              
              }
            }
         }
       } 
    }
  }
}

/////////////////////////////////////////////////////////////////////
void CFormNavTree::ExpandExemplar(_examplar *pEx, HTREEITEM hItem)
{
  _examplar_prop *pProp = NULL; 
  _examplar       ExData;
  _entry         *pEntry;
  CString         csTmp,csName;
  DWORD           dwInstance,dwGroup,dwType;
  CList<_tri_prop,_tri_prop&> aTriProp;  
  _tri_prop       TriProp,*pTriProp;


    // User Visible Name Key
  csName = "Resource Key Type 1";
  if (m_pDoc->m_pLocalDat)
  {
     pProp  = pEx->FindProp(0x8a416a99); 
     if (pProp && pProp->dwValue.GetSize()==3)      
    	 csName = m_pDoc->m_pLocalDat->SearchLocal(pProp->dwValue.GetAt(2));                
  }


  // Resource Key Type 1
  pProp = pEx->FindProp(0x27812821);
  if (!pProp)    
    pProp = pEx->FindProp(0x27812820);
  if (!pProp)
    pProp = pEx->FindProp(0x09C80416);  // Model Resource Key
  if (!pProp)
    pProp = pEx->FindProp(0x27812825);     
  if (pProp && pProp->dwValue.GetSize()>=3)
  {
     TriProp.dwProp[2] = pProp->dwValue.GetAt(2);
     TriProp.dwProp[1] = pProp->dwValue.GetAt(1);
     TriProp.dwProp[0] = pProp->dwValue.GetAt(0);
     TriProp.dwType = pProp->dwDesc;
     aTriProp.AddTail(TriProp);
  }
  else  
  {
    pProp = pEx->FindProp(0x27812824);
    if (pProp)
    {
       DWORD dwKey1;
       for (int iX = 0; iX < pProp->dwValue.GetSize(); iX++)
       {
         dwKey1 = pProp->dwValue.GetAt(iX);
         if (dwKey1 == 0x27812821 || dwKey1 == 0x27812820)      //Resource Key Type 1
         {
           TriProp.dwProp[2] = pProp->dwValue.GetAt(iX+3);
           TriProp.dwProp[1] = pProp->dwValue.GetAt(iX+2);
           TriProp.dwProp[0] = pProp->dwValue.GetAt(iX+1);
           TriProp.dwType = dwKey1;
           aTriProp.AddTail(TriProp);
         }                  
       }
    }
    
  }
    
  for (POSITION pos = aTriProp.GetHeadPosition(); pos;)
  {
    pTriProp = &aTriProp.GetNext(pos);
    dwInstance = pTriProp->dwProp[2];
    dwGroup    = pTriProp->dwProp[1];
    dwType     = pTriProp->dwProp[0];

    pEntry = m_pDoc->SearchFastInstance(dwInstance+0x400,dwType,dwGroup);
    if (pEntry)
    {
      if (pEntry)
      {              
          csTmp = csName + "(Side 1)";        
          m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
      }        
      pEntry = m_pDoc->SearchFastInstance(dwInstance+0x410,dwType,dwGroup);
      if (pEntry)
      {              
          csTmp = csName + "(Side 2)";        
          m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
      }  
    
      pEntry = m_pDoc->SearchFastInstance(dwInstance+0x420,dwType,dwGroup);
      if (pEntry)
      {              
          csTmp = csName + "(Side 3)";        
          m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
      }  
    
      pEntry = m_pDoc->SearchFastInstance(dwInstance+0x430,dwType,dwGroup);
      if (pEntry)
      {              
          csTmp = csName + "(Side 4)";        
          m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
      }  
    }
    else     
    {
      pEntry = m_pDoc->SearchFastInstance(dwInstance,dwType,dwGroup);
      if (pEntry)
      {
        csTmp = csName;        
        m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
      }
    }   
  } 


  // Query exemplar GUID
  pProp = pEx->FindProp(0x2A499F85);
  if (pProp && pProp->dwValue.GetSize())
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_UI,NULL);
    if (pEntry)
    {              
        csTmp = "Query exemplar GUID";        
        m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
    }            
  }  
  // 0x88EDC798
  pProp = pEx->FindProp(0x88EDC798);
  if (pProp &&  pProp->dwValue.GetSize())
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_EXEMP,NULL);
    if (pEntry)
    {   
        ExData.ExemplarDecode(pEntry);  
        csTmp = "Exemplar";        
        if (!ExData.csName.IsEmpty()) csTmp += " ("+ExData.csName+")";
        m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
    }            
  }
  // 0x88FCD877
  pProp = pEx->FindProp(0x88FCD877);
  if (pProp &&  pProp->dwValue.GetSize())
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_EXEMP,NULL);
    if (pEntry)
    {   
        ExData.ExemplarDecode(pEntry);  
        csTmp = "Exemplar";        
        if (!ExData.csName.IsEmpty()) csTmp += " ("+ExData.csName+")";
        m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
    }            
  }
  
  // 0xC9B93A56 SFX,Default Plop Sound
  pProp = pEx->FindProp(0xC9B93A56);
  if (pProp &&  pProp->dwValue.GetSize())
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_TRK,NULL);
    if (pEntry)
    {   
       csTmp = "SFX,Default Plop Sound";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  }   

   // 0x6A416B21 Name Key
  pProp = pEx->FindProp(0x6A416B21);
  if (pProp &&  pProp->dwValue.GetSize()>=3)
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(2),pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1));
    if (pEntry)
    {   
       csTmp = "Name Key";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  }   
                   
   // 0xCA416B2A Description Key Type 2
  pProp = pEx->FindProp(0xCA416B2A);
  if (pProp &&  pProp->dwValue.GetSize()>=3)
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(2),pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1));
    if (pEntry)
    {   
       csTmp = "Description Key Type 2";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  }  

   // 0xCA416AB5 Description Key Type 1
  pProp = pEx->FindProp(0xCA416AB5);
  if (pProp &&  pProp->dwValue.GetSize()>=3)
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(2),pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1));
    if (pEntry)
    {   
       csTmp = "Description Key Type 1";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  }  

   // 0x8A416A99 User Visible Name Key
  pProp = pEx->FindProp(0x8A416A99);
  if (pProp &&  pProp->dwValue.GetSize()>=3)
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(2),pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1));
    if (pEntry)
    {   
       csTmp = "User Visible Name Key";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  }  

   // 0xAA12FCB1 Crime Data: View Symbol
  pProp = pEx->FindProp(0xAA12FCB1);
  if (pProp &&  pProp->dwValue.GetSize()>=3)
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(2),pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1));
    if (pEntry)
    {   
       csTmp = "Crime Data: View Symbol";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  }  

   // 0x4A0B47F4 Graph map titles
  pProp = pEx->FindProp(0x4A0B47F4);
  if (pProp &&  pProp->dwValue.GetSize())
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_LTEXT,NULL);
    if (pEntry)
    {   
       csTmp = "Graph map titles";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  }   

     // 0x8A020200 Terraforming Resource Type 1
  pProp = pEx->FindProp(0x8A020200);
  if (pProp &&  pProp->dwValue.GetSize())
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_FSH,NULL);
    if (pEntry)
    {   
       csTmp = "Terraforming Resource Type 1";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  } 

  //0x8A2602B8 Item Icon Key
  pProp = pEx->FindProp(0x8A2602B8);
  if (pProp &&  pProp->dwValue.GetSize())
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_BMP,GRP_PNG_ICON);
    if (pEntry)
    {   
       csTmp = "Item Icon Key";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  } 

  //0x4A0B47F4 Graph map titles
  pProp = pEx->FindProp(0x8A2602B8);
  if (pProp &&  pProp->dwValue.GetSize())
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_LTEXT,0);
    if (pEntry)
    {   
       csTmp = "Graph map titles";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  } 

  //0xAA2ED804 UIActiveCursorId
  pProp = pEx->FindProp(0xAA2ED804);
  if (pProp &&  pProp->dwValue.GetSize())
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_ICON,0x32);
    if (pEntry)
    {   
       csTmp = "UIActiveCursorId";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  } 

  //0xAA2ED805 UIIdleCursorId
  pProp = pEx->FindProp(0xAA2ED805);
  if (pProp &&  pProp->dwValue.GetSize())
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_ICON,0x32);
    if (pEntry)
    {   
       csTmp = "UIIdleCursorId";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  } 

  //0x2BE8E61B UI Panel
  pProp = pEx->FindProp(0x2BE8E61B);
  if (pProp &&  pProp->dwValue.GetSize())
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),0,0);
    if (pEntry)
    {   
       csTmp = "UI Panel";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  } 

  // 0xEBFC5E5E My Sim Icon Image
  pProp = pEx->FindProp(0x2BE8E61B);
  if (pProp &&  pProp->dwValue.GetSize())
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_PNG,0);
    if (pEntry)
    {   
       csTmp = "My Sim Icon Image";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  } 
      
  //0xEA296F8D My Sim: Bitmap ID
  pProp = pEx->FindProp(0xEA296F8D);
  if (pProp &&  pProp->dwValue.GetSize())
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_PNG,0);
    if (pEntry)
    {   
       csTmp = "My Sim Bitmap ID";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  } 

   // 0xCA416B3F My Sim : User Visible Name Key
  pProp = pEx->FindProp(0xCA416B3F);
  if (pProp &&  pProp->dwValue.GetSize()>=3)
  {
    pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(2),pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1));
    if (pEntry)
    {   
       csTmp = "User Visible Name Key";
       m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
    }            
  }  


}

/////////////////////////////////////////////////////////////////////
void CFormNavTree::ExpandTKD(_tkd *pTrk, HTREEITEM hItem)
{  
  _entry         *pEntry;
  char	         *stopstring;
  int             iPos;
  DWORD           dwPos;
  CString         csTmp,csVal;

  if (pTrk->value.GetSize()>=3)
  {         
     csTmp = pTrk->value.GetAt(2);
     iPos = csTmp.Find("0x");       
     csVal = (iPos != -1)?csTmp.Right(csTmp.GetLength()-2):csTmp;      
     dwPos = strtoul(csVal,&stopstring,16);
     pEntry = m_pDoc->SearchFastInstance(dwPos,ENT_XA,NULL);    
     csTmp = "Sound";
     m_TC_index.InsertItem(TVIF_TEXT|TVIF_PARAM,csTmp,0,0,0,0,(long)pEntry,hItem,TVI_LAST);        
  }
}

/////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////
void CFormNavTree::OnRclickindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CPoint point;
	GetCursorPos(&point); 
	CMenu Menu;		
	Menu.LoadMenu(IDR_NAV);
	
	CMenu* popup = Menu.GetSubMenu(0);
	popup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this, NULL); 
  
	*pResult = 0;
}

void CFormNavTree::OnMenuSync() 
{
  CSave	* pSave = m_pDoc->GetSave();
  if (!pSave) return;
	  
  _entry   *pEntry;
  HTREEITEM hItem;

	hItem = m_TC_index.GetSelectedItem();
  if (hItem)
  {
    pEntry = (_entry*)m_TC_index.GetItemData(hItem);	
    if (pEntry)    	  
      AfxGetMainWnd()->SendMessage(WM_USER_SELENTRY,1,(LPARAM)pEntry);
  }
}

void CFormNavTree::OnMenuRecord() 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

  _entry   *pEntry,*pRecord;
  HTREEITEM hItem;

  hItem = m_TC_index.GetSelectedItem();
  if (hItem)
  {
    pEntry = (_entry*)m_TC_index.GetItemData(hItem);	
    if (pEntry) 
    {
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

void CFormNavTree::OnMenuRecordGroup() 
{
	CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return;

  _entry   *pEntry;
  HTREEITEM hItem;

  hItem = m_TC_index.GetSelectedItem();
  if (hItem)
  {
    pEntry = (_entry*)m_TC_index.GetItemData(hItem);	
    if (pEntry) 
    {
      CDlgGroupPatch dlg(m_pDoc,pEntry);
      dlg.DoModal();

      //m_pDoc->AddGroupPatch(pSave,pEntry,TRUE);
    } 
  }
}

