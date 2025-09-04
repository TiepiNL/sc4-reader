// DlgBuilding.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgBuilding.h"
#include "markup.h"
#include "common.h"
#include "DlgTweakerProp.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define RGB_BLUE1     RGB(31,102,182)
#define RGB_BLUE2     RGB(31,102,255)
#define RGB_ORANGE    RGB(255,215,29)     
#define RGB_RED       RGB(250,125,82)
#define RGB_GREEN     RGB(10,202,73)
#define RGB_GREEN2    RGB(10,186,202)



CList<_bld_prop,_bld_prop&> g_aBdlgProp;


/*_bld_prop g_aBldProperties[] = {
  {0x49CAC341, "Plop Cost", 0,RGB_ORANGE},
  {0x099AFACD, "Bulldoze Cost", 0,RGB_ORANGE},
  {0xEA54D286, "Maintenance Cost", 0,RGB_ORANGE},
  {0x6AD54804, "Maintenance Cost", 0,RGB_ORANGE},
  {0x27812852, "Power Generated", 0,RGB_RED},
  {0x27812854, "Power Consumed", 0,RGB_RED},
  {0x88ED3303, "Water Produced", 0,RGB_RED},
  {0xC8ED2D84, "Water Consumed", 0,RGB_RED},  
  {0x69220415, "Capacity", 0,RGB_GREEN},  
  {0x8922041B, "Capacity", 0,RGB_GREEN},  
  {0xA92AE446, "EQ Boost", 0,RGB_GREEN},    
  {0xC9299659, "HQ Boost", 0,RGB_GREEN},    

  {0x27812834, "Number of residence or job $", 1,RGB_GREEN},
  {0x27812834, "Number of residence or job $$", 3,RGB_GREEN},
  {0x27812834, "Number of residence or job $$$", 5,RGB_GREEN},  

  {0x27812851, "Pollution amount (Air)",0,RGB_BLUE1},
  {0x27812851, "Pollution amount (Water)",1,RGB_BLUE1},
  {0x27812851, "Pollution amount (Garbage)",2,RGB_BLUE1},
  {0x27812851, "Pollution amount (Radiation)",3,RGB_BLUE1},

  {0x68EE9764, "Pollution radii (Air)",0,RGB_BLUE2},
  {0x68EE9764, "Pollution radii (Water)",1,RGB_BLUE2},
  {0x68EE9764, "Pollution radii (Garbage)",2,RGB_BLUE2},
  {0x68EE9764, "Pollution radii (Radiation)",3,RGB_BLUE2},
{0}};*/


void InitBuildingPropertyList(LPCSTR szXMLExt)
{
  char *stopstring;
  DWORD dwDesc;
  int iX = 0, iColor,iR,iG,iB,iOp;    
  CString csName,csDesc,csColor,csField,csTmp,csOp,csOpValue;

  g_aBdlgProp.RemoveAll();
  if (szXMLExt)
  {
    char *szFile;
    CFile File;
    if (File.Open(szXMLExt,CFile::modeRead))
    {

      szFile = new char[File.GetLength()];
      File.Read(szFile,File.GetLength());

      CMarkup *pXML = new CMarkup(szFile);
      if (pXML->IsWellFormed())
      {   
        pXML->ResetPos();
        pXML->FindElem("bdlg_tweaker");      
        while (pXML->FindChildElem("properties"))
        {
            pXML->IntoElem();
            while (pXML->FindChildElem("property"))
            { 
              csDesc   = pXML->GetChildAttrib("desc");
              csName   = pXML->GetChildAttrib("name");
              csField  = pXML->GetChildAttrib("field");
              csColor  = pXML->GetChildAttrib("color");  
              csOp     = pXML->GetChildAttrib("op");  
              csOpValue= pXML->GetChildAttrib("op_value");  
                             
              iX = csDesc.Find("x");	// if x , base 16 else base 10
      			  if (iX != -1)
      			  {
      			    csDesc = csDesc.Right(csDesc.GetLength()-iX-1);
       			  	dwDesc = strtoul(csDesc,&stopstring,16);                
      	  		}
              iColor = RGB(255,255,255);;
              iX = csColor.Find(",");
              if (iX != -1)
              {
                csTmp   = csColor.Left(iX);
                csColor = csColor.Right(csColor.GetLength()-iX-1);
                iR      = atoi(csTmp);
                iX = csColor.Find(",");
                if (iX != -1)
                {
                   csTmp   = csColor.Left(iX);
                   csColor = csColor.Right(csColor.GetLength()-iX-1);
                   iG      = atoi(csTmp);
                   iB      = atoi(csColor);                          
                   iColor  = RGB(iR,iG,iB);
                }
              }
              
              if (csOp == "/") iOp = 1;
              else if (csOp == "*") iOp = 2;
              else if (csOp == "+") iOp = 3;
              else if (csOp == "-") iOp = 4;
              else if (csOp == "1/x") { iOp = 5; csOpValue = "1"; }
              else iOp = 0;              

              _bld_prop Data;
              Data.desc     =  dwDesc;
              Data.name     =  csName;
              Data.field    =  csField.IsEmpty()?0:atoi(csField);
              Data.color    =  iColor;                                   
              Data.op       =  iOp;
              Data.op_value =  csOpValue.IsEmpty()?0:atoi(csOpValue);
              g_aBdlgProp.AddTail(Data);                     
            }
            pXML->OutOfElem();                 
        }            
      }
      delete pXML;
      delete szFile;
    }
  }  
}

/////////////////////////////////////////////////////////////////////////////
// CDlgBuilding dialog


CDlgBuilding::CDlgBuilding(CReaderDoc *pDoc,CWnd* pParent /*=NULL*/)
	: CDialog(CDlgBuilding::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgBuilding)
	//}}AFX_DATA_INIT
    m_pDoc = pDoc;
    m_p3D  = NULL;
    m_pEntry  = NULL;
    m_pUserScreen = NULL;
    m_pCxIcon = NULL;
    m_pReadSave = NULL;
}

CDlgBuilding::~CDlgBuilding()
{
  if (m_p3D) delete m_p3D;
  if (m_pCxIcon) delete ((CxImage*)m_pCxIcon);  
}


void CDlgBuilding::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgBuilding)
	DDX_Control(pDX, ED_desc, m_ED_desc);
	DDX_Control(pDX, ST_icon, m_ST_icon);
	DDX_Control(pDX, BT_save, m_BT_save);
	DDX_Control(pDX, BT_reinit, m_BT_reinit);
	DDX_Control(pDX, CB_preview, m_CB_preview);
	DDX_Control(pDX, ST_frame, m_ST_frame);
	DDX_Control(pDX, LC_index, m_LC_index);
	DDX_Control(pDX, CB_type, m_CB_type);
  DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgBuilding, CDialog)
	//{{AFX_MSG_MAP(CDlgBuilding)
	ON_CBN_SELCHANGE(CB_type, OnSelchangetype)
	ON_NOTIFY(LVN_ITEMCHANGED, LC_index, OnItemchangedindex)
	ON_BN_CLICKED(BT_save, OnSave)
	ON_BN_CLICKED(BT_reinit, OnReinit)
	ON_BN_CLICKED(BT_prop, OnProp)
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_BN_CLICKED(BT_import_icon, OnImportIcon)
	ON_BN_CLICKED(BT_save_icon, OnSaveIcon)
	ON_EN_KILLFOCUS(ED_desc, OnKillfocusdesc)
	//}}AFX_MSG_MAP
  ON_NOTIFY(GVN_ENDLABELEDIT, FG_grid, OnGridEndEdit)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgBuilding message handlers

BOOL CDlgBuilding::OnInitDialog() 
{
  char drive[_MAX_DRIVE];
  char dir[_MAX_DIR];
  char fname[_MAX_FNAME];
  char ext[_MAX_EXT];

	CDialog::OnInitDialog();

 	m_pUserScreen = new CUserScreen("DlgBuilding",m_hWnd);
  m_pUserScreen->Resize(TRUE);


  if (!m_pDoc->m_BuildingTweak.m_aEntries.GetCount())
    Reinit();
    
  int iIdx;
  iIdx = m_CB_type.AddString("Residential $");
  m_CB_type.SetItemData(iIdx,FL_EX_R);
  iIdx = m_CB_type.AddString("Residential $$");
  m_CB_type.SetItemData(iIdx,FL_EX_RR);
  iIdx = m_CB_type.AddString("Residential $$$");   
  m_CB_type.SetItemData(iIdx,FL_EX_RRR);
  iIdx = m_CB_type.AddString("Commercial Office $$");
  m_CB_type.SetItemData(iIdx,FL_EX_CC);
  iIdx = m_CB_type.AddString("Commercial Office $$$");
  m_CB_type.SetItemData(iIdx,FL_EX_CCC);
  iIdx = m_CB_type.AddString("Commercial Service $");
  m_CB_type.SetItemData(iIdx,FL_EX_CS);
  iIdx = m_CB_type.AddString("Commercial Service $$");
  m_CB_type.SetItemData(iIdx,FL_EX_CCS);
  iIdx = m_CB_type.AddString("Commercial Service $$$");
  m_CB_type.SetItemData(iIdx,FL_EX_CCCS);

  iIdx = m_CB_type.AddString("Industrial Resource");
  m_CB_type.SetItemData(iIdx,FL_EX_IR);
  iIdx = m_CB_type.AddString("Industrial Dirty");
  m_CB_type.SetItemData(iIdx,FL_EX_ID);
  iIdx = m_CB_type.AddString("Industrial Manufacturing");
  m_CB_type.SetItemData(iIdx,FL_EX_IM);
  iIdx = m_CB_type.AddString("Industrial High Tech");
  m_CB_type.SetItemData(iIdx,FL_EX_IH);
  iIdx = m_CB_type.AddString("Park");
  m_CB_type.SetItemData(iIdx,FL_EX_PZ);
  iIdx = m_CB_type.AddString("Power");
  m_CB_type.SetItemData(iIdx,FL_EX_UP);
  iIdx = m_CB_type.AddString("Water");
  m_CB_type.SetItemData(iIdx,FL_EX_UW);
  iIdx = m_CB_type.AddString("Landmark");
  m_CB_type.SetItemData(iIdx,FL_EX_LM);
  iIdx = m_CB_type.AddString("Transport");
  m_CB_type.SetItemData(iIdx,FL_EX_UT);
  iIdx = m_CB_type.AddString("Reward");
  m_CB_type.SetItemData(iIdx,FL_EX_RW);   
  iIdx = m_CB_type.AddString("Civic buildings");
  m_CB_type.SetItemData(iIdx,FL_EX_CV);
  iIdx = m_CB_type.AddString("Other (plugins, lot ...)");
  m_CB_type.SetItemData(iIdx,-1);
  
  m_CB_preview.SetCheck(1);

  if (m_pDoc->m_Option.building_tweaker.IsEmpty())
    m_pDoc->m_Option.building_tweaker = "blg_prop.xml";    
  
  CString csPath;
  _splitpath(m_pDoc->m_Option.building_tweaker, drive, dir, fname, ext );
  if (drive[0] == 0 && dir[0] == 0)
    csPath = m_pDoc->m_csPath+m_pDoc->m_Option.building_tweaker;
  else
    csPath = m_pDoc->m_Option.building_tweaker;
  
  /*InitBuildingPropertyList(csPath);
  if (g_aBdlgProp.GetCount()==0)
  {
    AfxMessageBox("XML Building Tweaker file not found or invalid.");
    OnOK();
    return FALSE;
  } */
			
	CRect rect;
	m_LC_index.GetClientRect(&rect);
	int nColIntervalI = rect.Width(); 
  
	m_LC_index.InsertColumn(0, _T("Buildings"));
  m_LC_index.SetColumnWidth(0, nColIntervalI);    

  CSave	* pSave = &m_pDoc->m_BuildingTweak;  
  BOOL    bFound= pSave->m_aExemplar.GetCount()!=0;
  if (!bFound)
  {
    pSave = &m_pDoc->m_BuildingTweakPlugins;
    bFound= pSave->m_aExemplar.GetCount()!=0;
  }
  
  m_BT_save.EnableWindow(bFound);
  m_BT_reinit.EnableWindow(bFound);
  
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
     
void CDlgBuilding::OnDestroy() 
{
  if (m_pUserScreen) delete m_pUserScreen;
	CDialog::OnDestroy();	
}
         
void CDlgBuilding::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
  if (m_pCxIcon)	 
  {	   	
	  CRect rWnd,rClip;
	  m_ST_icon.GetWindowRect(rWnd);	    
    ScreenToClient(rWnd);    
    rClip = rWnd;          
    ((CxImage*)m_pCxIcon)->Draw(dc.m_hDC,rWnd.left,rWnd.top,-1,-1,NULL);    
  }	
}


void CDlgBuilding::OnSelchangetype() 
{
	  DisplayList();	
}

void CDlgBuilding::DisplayList()
{   
  long        lData,iSel; 
  CSave	      * pSave;

  m_Grid.DeleteAllItems();  
  m_Grid.Invalidate();
  m_LC_index.DeleteAllItems();
  if (m_p3D) delete m_p3D;
  m_p3D = NULL;  
  
  if (m_pDoc->m_BuildingTweak.m_aEntries.GetCount()==0 &&
      m_pDoc->m_BuildingTweakPlugins.m_aEntries.GetCount()==0)
  {
    AfxMessageBox("You need to fill the 'SimCity folder' & 'SimCityLocale.dat file' fields in the Option Screen (menu option/option) in order to use the Building Tweaker");
    return;
  }      	

  iSel = m_CB_type.GetCurSel();
  if (iSel==CB_ERR) return;
  lData = m_CB_type.GetItemData(iSel);

  if (lData != -1)  
    pSave = &m_pDoc->m_BuildingTweak;  
  else  
    pSave = &m_pDoc->m_BuildingTweakPlugins;
 
  if (lData != -1 && m_pDoc->m_BuildingTweak.m_aExemplar.GetCount()==0)      
    m_pDoc->m_BuildingTweak.UpdateEntryList(&m_pDoc->m_BuildingTweakPlugins);      
    
  m_pReadSave = pSave;
  DisplayList(pSave,lData);
}


void CDlgBuilding::DisplayList(CSave *pSave,long lData)
{  
  POSITION    posEx,pos;
 	_examplar	  *pEx;
  _entry      *pEntry;
  _examplar   ExData;
  _examplar_prop *pProp = NULL; 
  _examplar_prop *pPropName,*pPropType;
  _int64      lExGrp;  
  BOOL        bFound = FALSE;
  CString     csName;
  CDWordArray aCohort;
  
   if (pSave->m_aExemplar.GetCount()==0)  
    pSave->BuildExemplarList(FLG_EQZB,pSave->m_aExemplar,FALSE,pSave->m_aExemplarType);  
 
 
  m_BT_save.EnableWindow(pSave->m_aExemplar.GetCount()==0?FALSE:TRUE);
  m_BT_reinit.EnableWindow(pSave->m_aExemplar.GetCount()==0?FALSE:TRUE);
   
  for (posEx = pSave->m_aExemplar.GetHeadPosition(); posEx;)
	{		
		pEx = &pSave->m_aExemplar.GetNext(posEx);
 		if (pEx->dwType != 0x010) continue;    
    pPropName  = pEx->FindProp(0x20);	
    pPropType  = pEx->FindProp(0x10);	
    
    if (lData != -1)
    {
      lExGrp = GetExGroup(pPropName,pPropType,pEx);
      if (lExGrp != lData) continue;
    }
    else 
      lExGrp = FL_EX_PLUGINS;
	
    bFound = FALSE;
    for (pos = pEx->aExamplar.GetHeadPosition(); pos && !bFound;)
    {
      pProp = &pEx->aExamplar.GetNext(pos);
      if (pProp->dwDesc >= 0x88EDC900 && pProp->dwDesc < 0x88EDCDFF && pProp->dwValue.GetSize()>6)
      {
        if (pProp->dwValue.GetAt(0)==0x00)         
          bFound = TRUE;;      
      }
    } 
    if (bFound && pProp)
    {
      pEntry = NULL;
      DWORD dwInstance = pProp->dwValue.GetAt(pProp->dwValue.GetSize()-1);      
      if (lExGrp >=FL_EX_PZ) 
      {        
        long lGroup = (lExGrp==FL_EX_PZ || lExGrp==FL_EX_CV)?GRP_EXEMP_CVPZ:NULL;
        pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_EXEMP,lGroup,0,GRP_EXEMP_LOT);     // Exclude GRP_EXEMP_LOT
        if (pEntry)                  
          ExData.ExemplarDecode(pEntry);                            
      }
      if (pEntry)
      {    
        csName = ExData.csName;
        if (m_pDoc->m_pLocalDat && lExGrp != FL_EX_PLUGINS)
        {
           pProp  = ExData.FindProp(0x8a416a99); 
           if (pProp && pProp->dwValue.GetSize()==3)      
     	        csName = m_pDoc->m_pLocalDat->SearchLocal(pProp->dwValue.GetAt(2));                
        }
        InsertList((long)pEntry,csName);       
      } 
      else
      {
        dwInstance += 0x10000000;      // == cohort family name

        int iSize = aCohort.GetSize();
        BOOL bFound = FALSE;
        for (int iX = 0; iX < iSize && !bFound; iX++)
        {         
          bFound = (aCohort.GetAt(iX) == dwInstance);
        }
        if (bFound) continue;
        aCohort.Add(dwInstance);
    
        pEntry = pSave->FastSearchInstance(dwInstance,ENT_COHORT,NULL);
        if (pEntry)                      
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

                 csName = pEx->csName;
                 if (m_pDoc->m_pLocalDat)
                 {
                    pProp  = pEx->FindProp(0x8a416a99); 
                    if (pProp && pProp->dwValue.GetSize()==3)      
               	    csName = m_pDoc->m_pLocalDat->SearchLocal(pProp->dwValue.GetAt(2));                
                 }
                 InsertList((long)pEntry,csName);                                      
               }              
             }
           }
        }         
      }
    }
  }
}

/////////////////////////////////////////////////////////
void CDlgBuilding::InsertList(long lData,LPCSTR szName)
{
  int         iIdx;
  LVFINDINFO lvInfo;
  lvInfo.flags = LVFI_PARAM;
  lvInfo.lParam = lData;
  //if (m_LC_index.FindItem(&lvInfo)!=-1) return;

  LVITEM		  lvi;
 	lvi.mask     = LVIF_TEXT | LVIF_PARAM;
	lvi.iSubItem = 0;  
	lvi.iImage   = 0;   

  lvi.pszText  = (LPSTR)(LPCSTR)szName;	   
	lvi.iItem    = m_LC_index.GetItemCount();				
	lvi.lParam   = (long)lData;
	iIdx = m_LC_index.InsertItem(&lvi);  

}

/////////////////////////////////////////////////////////
void CDlgBuilding::OnItemchangedindex(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;

 	LVITEM		lvi;  

	if (pNMListView->uNewState != 3) return;

  lvi.mask     = LVIF_PARAM;
	lvi.iItem    = pNMListView->iItem;	  
	m_LC_index.GetItem(&lvi);	
  m_pEntry = (_entry*)lvi.lParam;  
  
  CRect rWnd;
  m_ST_frame.GetWindowRect(rWnd);
  ScreenToClient(rWnd);

  if (m_p3D) delete m_p3D;
  m_p3D = NULL;
  if (m_CB_preview.GetCheck())
  {
    m_p3D = new CDlgBuilding3D;
    m_p3D->Create(NULL,"Display",WS_VISIBLE|WS_CHILD,rWnd,this,1001);    
    m_p3D->SetPtr(m_pDoc,m_pEntry);
    m_p3D->ShowWindow(SW_SHOW);
    m_p3D->Invalidate();    
  }

  DisplayProperties(m_pEntry);
	*pResult = 0;
}

/////////////////////////////////////////////////////////
CString SetValue(long lValue,_bld_prop* pProp)
{
  CString csValue;
  if (!pProp) csValue.Format("%d",lValue);
  else
  {
     if (pProp->op && pProp->op_value)
     {
       switch (pProp->op)
       {
          case 1: //   Div
             lValue = lValue / pProp->op_value;
             break;
          case 2: //   Mul
             lValue = lValue * pProp->op_value;
             break;
          case 3: //   +
             lValue = lValue + pProp->op_value;
             break;
          case 4: //   -
             lValue = lValue - pProp->op_value;
             break;
          case 5: // 1/x
             lValue = 1./lValue;
             break;
       }       
     }
     csValue.Format("%d",lValue);
  }
  return csValue;
}

CString SetValue(float fValue,_bld_prop* pProp)
{
  CString csValue;
  long lFormat;

  lFormat = MakeFloatFormat(0,0,1,0,4);
  if (!pProp) csValue = ConvertFloatToString(fValue,lFormat);
  else
  {
     if (pProp->op && pProp->op_value)
     {
       switch (pProp->op)
       {
          case 1: //   Div
             fValue = fValue / pProp->op_value;
             break;
          case 2: //   Mul
             fValue = fValue * pProp->op_value;
             break;
          case 3: //   +
             fValue = fValue + pProp->op_value;
             break;
          case 4: //   -
             fValue = fValue - pProp->op_value;
             break;
          case 5: // 1/x
             fValue = 1./fValue;
             break;
       }       
     }
     csValue = ConvertFloatToString(fValue,lFormat);
  }
  return csValue;
}

long GetValue(long lValue,_bld_prop* pProp)
{
  if (!pProp) return lValue;
  if (pProp->op && pProp->op_value)
  {
    switch (pProp->op)
    {
      case 1: //   Div
         lValue = lValue * pProp->op_value;
         break;
      case 2: //   Mul
         lValue = lValue / pProp->op_value;
         break;
      case 3: //   +
         lValue = lValue - pProp->op_value;
         break;
      case 4: //   -
         lValue = lValue + pProp->op_value;
         break;
      case 5: //   1/x
         lValue = 1./lValue;
         break;
    }
  }
  return lValue;
}


float GetValue(float fValue,_bld_prop* pProp)
{
  if (!pProp) return fValue;
  if (pProp->op && pProp->op_value)
  {
    switch (pProp->op)
    {
      case 1: //   Div
         fValue = fValue * pProp->op_value;
         break;
      case 2: //   Mul
         fValue = fValue / pProp->op_value;
         break;
      case 3: //   +
         fValue = fValue - pProp->op_value;
         break;
      case 4: //   -
         fValue = fValue + pProp->op_value;
         break;
       case 5: //   1/x
         fValue = 1./fValue;
         break;

    }
  }
  return fValue;
}


/////////////////////////////////////////////////////////
//0x2781284F Landmark effect(commercial)
//0x27812850 Park effect (residential)


void CDlgBuilding::DisplayProperties(_entry *pEntry)
{
  _examplar_prop *pProp; 
  int       iRow(0);
  float     fValue;
  char      cVal[4];
  long      lValue;
  CString   csTxt,csDesc;
  long      lFormat;
  DWORD     dwInstance,dwGroup,dwType,dwValue(0);  
  _entry    *pIcon,*pDesc;


  lFormat = MakeFloatFormat(0,0,1,0,4);

  m_Grid.DeleteAllItems();  
	m_Grid.SetColumnCount(2);
	m_Grid.SetRowCount(50);

  m_ExData.ExemplarDecode(pEntry);
  m_Grid.SetItemText(iRow,0,"Name");
  m_Grid.SetItemText(iRow,1,m_ExData.csName);
  m_Grid.SetItemData(iRow,0,0x20);
  m_Grid.SetItemData(iRow,1,0);  
  m_Grid.SetItemBkColour(iRow,0,RGB_ORANGE);
  iRow++;
  
  int iX = 0;

  // 0x49CAC341 Plop Cost
  lValue = 0;
  pProp = m_ExData.FindProp(0x49CAC341);
  if (pProp && pProp->llValue.GetSize())
  {
    lValue = (long)pProp->llValue.GetAt(0);   
  }  
  m_Grid.SetItemText(iRow,0,"Plop cost");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(lValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x49CAC341);
  m_Grid.SetItemData(iRow,1,0);  
  m_Grid.SetItemBkColour(iRow,0,RGB(255,215,29));
  iRow++;

  // 0x099AFACD Bulldoze Cost
  lValue = 0;
  pProp = m_ExData.FindProp(0x099AFACD);
  if (pProp && pProp->llValue.GetSize())
  {
    lValue = (long)pProp->llValue.GetAt(0);   
  }  
  m_Grid.SetItemText(iRow,0,"Bulldoze cost");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(lValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x099AFACD);
  m_Grid.SetItemData(iRow,1,0);  
  m_Grid.SetItemBkColour(iRow,0,RGB(255,215,29));
  iRow++;

  // 0xEA54D286 Maintenance Cost
  lValue = 0;
  pProp = m_ExData.FindProp(0xEA54D286);
  if (pProp && pProp->llValue.GetSize())
  {
    lValue = (long)pProp->llValue.GetAt(0);   
  }  
  m_Grid.SetItemText(iRow,0,"Maintenance cost");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(lValue,lFormat));
  m_Grid.SetItemData(iRow,0,0xEA54D286);
  m_Grid.SetItemData(iRow,1,0);  
  m_Grid.SetItemBkColour(iRow,0,RGB(255,215,29));
  iRow++;



  // Effect (% on EQ) on age
  pProp = m_ExData.FindProp(0xC9299662);
  if (pProp && pProp->dwValue.GetSize())
  {    
    for (int iX = 0; iX < pProp->dwValue.GetSize()/2; iX++)
    {
      *(DWORD*)cVal = pProp->dwValue.GetAt(iX*2);
      fValue        = *(float*)cVal;      
      csTxt.Format("Effect (%% on EQ) on age %d",(long)fValue);
      m_Grid.SetItemText(iRow,0,csTxt);
      *(DWORD*)cVal = pProp->dwValue.GetAt(iX*2+1);
      fValue        = *(float*)cVal;      
      m_Grid.SetItemText(iRow,1,ConvertFloatToString(fValue,lFormat));
      m_Grid.SetItemData(iRow,0,0xC9299662);
      m_Grid.SetItemData(iRow,1,iX*2+1);  
      m_Grid.SetItemBkColour(iRow,0,RGB_GREEN2);
      iRow++;
    }    
  }  

  // 0x27812834 Number of residence $/$$/$$$
  dwValue = 0;
  pProp = m_ExData.FindProp(0x27812834);
  if (pProp && pProp->dwValue.GetSize()>=2)
  {
    for (int iX = 0; iX < pProp->dwValue.GetSize()-1; iX++)
      if (pProp->dwValue.GetAt(iX) == 0x01010)
      {
        dwValue = pProp->dwValue.GetAt(iX+1);       
        break;
      }    
  }  
  m_Grid.SetItemText(iRow,0,"Number of residence $");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812834);
  m_Grid.SetItemData(iRow,1,0x01010);  
  m_Grid.SetItemBkColour(iRow,0,RGB(10,202,73));
  iRow++;

  dwValue = 0;
  if (pProp && pProp->dwValue.GetSize()>=2)
  {
    for (int iX = 0; iX < pProp->dwValue.GetSize()-1; iX++)
      if (pProp->dwValue.GetAt(iX) == 0x01020)
      {
        dwValue = pProp->dwValue.GetAt(iX+1);       
        break;
      }    
  }  
  m_Grid.SetItemText(iRow,0,"Number of residence $$");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812834);
  m_Grid.SetItemData(iRow,1,0x01020);  
  m_Grid.SetItemBkColour(iRow,0,RGB(10,202,73));
  iRow++;
  
  dwValue = 0;
  if (pProp && pProp->dwValue.GetSize()>=2)
  {
    for (int iX = 0; iX < pProp->dwValue.GetSize()-1; iX++)
      if (pProp->dwValue.GetAt(iX) == 0x01030)
      {
        dwValue = pProp->dwValue.GetAt(iX+1);       
        break;
      }    
  }  
  m_Grid.SetItemText(iRow,0,"Number of residence $$$");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812834);
  m_Grid.SetItemData(iRow,1,0x01030);  
  m_Grid.SetItemBkColour(iRow,0,RGB(10,202,73));
  iRow++;

  // 0x27812834 Number of CS $/$$/$$$
  dwValue = 0;
  pProp = m_ExData.FindProp(0x27812834);
  if (pProp && pProp->dwValue.GetSize()>=2)
  {
    for (int iX = 0; iX < pProp->dwValue.GetSize()-1; iX++)
      if (pProp->dwValue.GetAt(iX) == 0x03110)
      {
        dwValue = pProp->dwValue.GetAt(iX+1);       
        break;
      }    
  }  
  m_Grid.SetItemText(iRow,0,"Number of CS job $");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812834);
  m_Grid.SetItemData(iRow,1,0x03110);  
  m_Grid.SetItemBkColour(iRow,0,RGB(10,202,73));
  iRow++;

  dwValue = 0;
  if (pProp && pProp->dwValue.GetSize()>=2)
  {
    for (int iX = 0; iX < pProp->dwValue.GetSize()-1; iX++)
      if (pProp->dwValue.GetAt(iX) == 0x03120)
      {
        dwValue = pProp->dwValue.GetAt(iX+1);       
        break;
      }    
  }  
  m_Grid.SetItemText(iRow,0,"Number of CS job $$");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812834);
  m_Grid.SetItemData(iRow,1,0x03120);  
  m_Grid.SetItemBkColour(iRow,0,RGB(10,202,73));
  iRow++;
  
  dwValue = 0;
  if (pProp && pProp->dwValue.GetSize()>=2)
  {
    for (int iX = 0; iX < pProp->dwValue.GetSize()-1; iX++)
      if (pProp->dwValue.GetAt(iX) == 0x03130)
      {
        dwValue = pProp->dwValue.GetAt(iX+1);       
        break;
      }    
  }  
  m_Grid.SetItemText(iRow,0,"Number of CS job $$$");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812834);
  m_Grid.SetItemData(iRow,1,0x03130);  
  m_Grid.SetItemBkColour(iRow,0,RGB(10,202,73));
  iRow++;

   // 0x27812834 Number of CO $/$$/$$$
  dwValue = 0;
  pProp = m_ExData.FindProp(0x27812834);
  if (pProp && pProp->dwValue.GetSize()>=2)
  {
    for (int iX = 0; iX < pProp->dwValue.GetSize()-1; iX++)
      if (pProp->dwValue.GetAt(iX) == 0x03310)
      {
        dwValue = pProp->dwValue.GetAt(iX+1);       
        break;
      }    
  }  
  m_Grid.SetItemText(iRow,0,"Number of CO job $");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812834);
  m_Grid.SetItemData(iRow,1,0x03310);  
  m_Grid.SetItemBkColour(iRow,0,RGB(10,202,73));
  iRow++;

  dwValue = 0;
  if (pProp && pProp->dwValue.GetSize()>=2)
  {
    for (int iX = 0; iX < pProp->dwValue.GetSize()-1; iX++)
      if (pProp->dwValue.GetAt(iX) == 0x03120)
      {
        dwValue = pProp->dwValue.GetAt(iX+1);       
        break;
      }    
  }  
  m_Grid.SetItemText(iRow,0,"Number of CO job $$");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812834);
  m_Grid.SetItemData(iRow,1,0x03120);  
  m_Grid.SetItemBkColour(iRow,0,RGB(10,202,73));
  iRow++;
  
  dwValue = 0;
  if (pProp && pProp->dwValue.GetSize()>=2)
  {
    for (int iX = 0; iX < pProp->dwValue.GetSize()-1; iX++)
      if (pProp->dwValue.GetAt(iX) == 0x03330)
      {
        dwValue = pProp->dwValue.GetAt(iX+1);       
        break;
      }    
  }  
  m_Grid.SetItemText(iRow,0,"Number of CO job $$$");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812834);
  m_Grid.SetItemData(iRow,1,0x03330);  
  m_Grid.SetItemBkColour(iRow,0,RGB(10,202,73));
  iRow++;

  

   // 0x27812834 Number of IR 
  dwValue = 0;
  pProp = m_ExData.FindProp(0x27812834);
  if (pProp && pProp->dwValue.GetSize()>=2)
  {
    for (int iX = 0; iX < pProp->dwValue.GetSize()-1; iX++)
      if (pProp->dwValue.GetAt(iX) == 0x04100)
      {
        dwValue = pProp->dwValue.GetAt(iX+1);       
        break;
      }    
  }  
  m_Grid.SetItemText(iRow,0,"Number of job (farm)");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812834);
  m_Grid.SetItemData(iRow,1,0x04100);  
  m_Grid.SetItemBkColour(iRow,0,RGB(10,202,73));
  iRow++;

   // 0x27812834 Number of ID
  dwValue = 0;
  pProp = m_ExData.FindProp(0x27812834);
  if (pProp && pProp->dwValue.GetSize()>=2)
  {
    for (int iX = 0; iX < pProp->dwValue.GetSize()-1; iX++)
      if (pProp->dwValue.GetAt(iX) == 0x04200)
      {
        dwValue = pProp->dwValue.GetAt(iX+1);       
        break;
      }    
  }  
  m_Grid.SetItemText(iRow,0,"Number of job (dirty industry)");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812834);
  m_Grid.SetItemData(iRow,1,0x04200);  
  m_Grid.SetItemBkColour(iRow,0,RGB(10,202,73));
  iRow++;

   // 0x27812834 Number of IM 
  dwValue = 0;
  pProp = m_ExData.FindProp(0x27812834);
  if (pProp && pProp->dwValue.GetSize()>=2)
  {
    for (int iX = 0; iX < pProp->dwValue.GetSize()-1; iX++)
      if (pProp->dwValue.GetAt(iX) == 0x04300)
      {
        dwValue = pProp->dwValue.GetAt(iX+1);       
        break;
      }    
  }  
  m_Grid.SetItemText(iRow,0,"Number of job (medium industry)");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812834);
  m_Grid.SetItemData(iRow,1,0x04300);  
  m_Grid.SetItemBkColour(iRow,0,RGB(10,202,73));
  iRow++;

    // 0x27812834 Number of IH
  dwValue = 0;
  pProp = m_ExData.FindProp(0x27812834);
  if (pProp && pProp->dwValue.GetSize()>=2)
  {
    for (int iX = 0; iX < pProp->dwValue.GetSize()-1; iX++)
      if (pProp->dwValue.GetAt(iX) == 0x04400)
      {
        dwValue = pProp->dwValue.GetAt(iX+1);       
        break;
      }    
  }  
  m_Grid.SetItemText(iRow,0,"Number of job (high industry)");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812834);
  m_Grid.SetItemData(iRow,1,0x04400);  
  m_Grid.SetItemBkColour(iRow,0,RGB(10,202,73));
  iRow++;



  // 0x27812851 Pollution amount 
  lValue = 0;
  pProp = m_ExData.FindProp(0x27812851);
  if (pProp && pProp->dwValue.GetSize())
  {
    lValue = pProp->dwValue.GetAt(0);   
  }  
  m_Grid.SetItemText(iRow,0,"Pollution amount (Air)");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(lValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812851);
  m_Grid.SetItemData(iRow,1,0);  
  m_Grid.SetItemBkColour(iRow,0,RGB(31,102,182));
  iRow++;

  lValue = 0;
  if (pProp && pProp->dwValue.GetSize()>=1)
  {
    lValue = pProp->dwValue.GetAt(1);   
  }  
  m_Grid.SetItemText(iRow,0,"Pollution amount (Water)");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(lValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812851);
  m_Grid.SetItemData(iRow,1,1);  
  m_Grid.SetItemBkColour(iRow,0,RGB(31,102,182));
  iRow++;
  
  lValue = 0;
  if (pProp && pProp->dwValue.GetSize()>=2)
  {
    lValue = pProp->dwValue.GetAt(2);   
  }  
  m_Grid.SetItemText(iRow,0,"Pollution amount (Garbage)");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(lValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812851);
  m_Grid.SetItemData(iRow,1,2);  
  m_Grid.SetItemBkColour(iRow,0,RGB(31,102,182));
  iRow++;

  lValue = 0;
  if (pProp && pProp->dwValue.GetSize()>=3)
  {
    lValue = pProp->dwValue.GetAt(3);   
  }  
  m_Grid.SetItemText(iRow,0,"Pollution amount (Radiation)");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(lValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812851);
  m_Grid.SetItemData(iRow,1,3);  
  m_Grid.SetItemBkColour(iRow,0,RGB(31,102,182));
  iRow++;

   // 0x68EE9764 Pollution radius 
  fValue = 0;
  pProp = m_ExData.FindProp(0x68EE9764);
  if (pProp && pProp->dwValue.GetSize())
  {
     *(DWORD*)cVal = pProp->dwValue.GetAt(0);
    fValue        = *(float*)cVal;                                         
  }  
  m_Grid.SetItemText(iRow,0,"Pollution radius (Air)");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(fValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x68EE9764);
  m_Grid.SetItemData(iRow,1,0);  
  m_Grid.SetItemBkColour(iRow,0,RGB(31,102,255));
  iRow++;
  
  fValue = 0;
  if (pProp && pProp->dwValue.GetSize()>=1)
  {
    *(DWORD*)cVal = pProp->dwValue.GetAt(1);
    fValue        = *(float*)cVal;          
  }  
  m_Grid.SetItemText(iRow,0,"Pollution radius (Water)");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(fValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x68EE9764);
  m_Grid.SetItemData(iRow,1,1);  
  m_Grid.SetItemBkColour(iRow,0,RGB(31,102,255));
  iRow++;
  
  fValue = 0;
  if (pProp && pProp->dwValue.GetSize()>=2)
  {
    *(DWORD*)cVal = pProp->dwValue.GetAt(2);
    fValue        = *(float*)cVal;           
  }  
  m_Grid.SetItemText(iRow,0,"Pollution radius (Garbage)");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(fValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x68EE9764);
  m_Grid.SetItemData(iRow,1,2);  
  m_Grid.SetItemBkColour(iRow,0,RGB(31,102,255));
  iRow++;
  
  fValue = 0;
  if (pProp && pProp->dwValue.GetSize()>=3)
  {
    *(DWORD*)cVal = pProp->dwValue.GetAt(3);
    fValue        = *(float*)cVal;        
  }  
  m_Grid.SetItemText(iRow,0,"Pollution radius (Radiation)");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(fValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x68EE9764);
  m_Grid.SetItemData(iRow,1,3);  
  m_Grid.SetItemBkColour(iRow,0,RGB(31,102,255));
  iRow++;

  // 0x27812852 Power generated 
  dwValue = 0;
  pProp = m_ExData.FindProp(0x27812852);
  if (pProp && pProp->dwValue.GetSize())
  {
    dwValue = pProp->dwValue.GetAt(0);   
  }  
  m_Grid.SetItemText(iRow,0,"Power Generated");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812852);
  m_Grid.SetItemData(iRow,1,0);  
  m_Grid.SetItemBkColour(iRow,0,RGB_RED);
  iRow++;

  // 0x88ED3303 Water Produced 
  dwValue = 0;
  pProp = m_ExData.FindProp(0x88ED3303);
  if (pProp && pProp->dwValue.GetSize())
  {
    dwValue = pProp->dwValue.GetAt(0);   
  }  
  m_Grid.SetItemText(iRow,0,"Water Produced");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x88ED3303);
  m_Grid.SetItemData(iRow,1,0);  
  m_Grid.SetItemBkColour(iRow,0,RGB_RED);
  iRow++;


  // 0x27812852 Power generated 
  dwValue = 0;
  pProp = m_ExData.FindProp(0x27812854);
  if (pProp && pProp->dwValue.GetSize())
  {
    dwValue = pProp->dwValue.GetAt(0);   
  }  
  m_Grid.SetItemText(iRow,0,"Power Consumed");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812854);
  m_Grid.SetItemData(iRow,1,0);  
  m_Grid.SetItemBkColour(iRow,0,RGB_RED);
  iRow++;

   // 0xC8ED2D84 Water Consumed 
  dwValue = 0;
  pProp = m_ExData.FindProp(0xC8ED2D84);
  if (pProp && pProp->dwValue.GetSize())
  {
    dwValue = pProp->dwValue.GetAt(0);   
  }  
  m_Grid.SetItemText(iRow,0,"Water Consumed");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwValue,lFormat));
  m_Grid.SetItemData(iRow,0,0xC8ED2D84);
  m_Grid.SetItemData(iRow,1,0);  
  m_Grid.SetItemBkColour(iRow,0,RGB_RED);
  iRow++;


  //0x2781284F Landmark effect(commercial)
  //0x27812850 Park effect (residential)
  long dwEffAmount(0),dwEffRadius(0);  
  pProp = m_ExData.FindProp(0x2781284F);
  if (pProp && pProp->dwValue.GetSize()==2)
  {
    dwEffAmount = pProp->dwValue.GetAt(0);
    dwEffRadius = pProp->dwValue.GetAt(1);
  }  
  m_Grid.SetItemText(iRow,0,"Commercial desirability : amount");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwEffAmount,lFormat));
  m_Grid.SetItemData(iRow,0,0x2781284F);
  m_Grid.SetItemData(iRow,1,0);  
  m_Grid.SetItemBkColour(iRow,0,RGB_GREEN2);
  iRow++;

  m_Grid.SetItemText(iRow,0,"Commercial desirability : radius");      
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwEffAmount,lFormat));
  m_Grid.SetItemData(iRow,0,0x2781284F);
  m_Grid.SetItemData(iRow,1,1);  
  m_Grid.SetItemBkColour(iRow,0,RGB_GREEN2);
  iRow++;

  pProp = m_ExData.FindProp(0x27812850);
  if (pProp && pProp->dwValue.GetSize()==2)
  {
    dwEffAmount = pProp->dwValue.GetAt(0);
    dwEffRadius = pProp->dwValue.GetAt(1);
  }  
  m_Grid.SetItemText(iRow,0,"Residential desirability : amount");  
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwEffAmount,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812850);
  m_Grid.SetItemData(iRow,1,0);  
  m_Grid.SetItemBkColour(iRow,0,RGB_GREEN2);
  iRow++;

  m_Grid.SetItemText(iRow,0,"Residential desirability : radius");      
  m_Grid.SetItemText(iRow,1,ConvertFloatToString(dwEffAmount,lFormat));
  m_Grid.SetItemData(iRow,0,0x27812850);
  m_Grid.SetItemData(iRow,1,1);  
  m_Grid.SetItemBkColour(iRow,0,RGB_GREEN2);
  iRow++;



  //Item Icon Key
  if (m_pCxIcon) delete ((CxImage*)m_pCxIcon);  
  m_pCxIcon = NULL;
  pProp = m_ExData.FindProp(0x8A2602B8); 
  if (pProp && pProp->dwValue.GetSize()==1)
  {
    dwInstance = pProp->dwValue.GetAt(0);
    pIcon      = m_pReadSave->FastSearchInstance(dwInstance,ENT_BMP,GRP_PNG_ICON,NULL,NULL);
    if (pIcon)
    {
      ULONG iSize;
	    unsigned char * pBuffer;  
      pIcon->GetFile((char**)&pBuffer,&iSize);      
      m_pCxIcon = new CxImage((BYTE *)pBuffer,(DWORD)iSize,CXIMAGE_FORMAT_PNG);      
    }
  }

  //Description Key
  pProp = m_ExData.FindProp(0xCA416AB5);
  if (pProp && pProp->dwValue.GetSize()==3)
  {
    dwInstance = pProp->dwValue.GetAt(2);
    dwGroup    = pProp->dwValue.GetAt(1);
    dwType     = pProp->dwValue.GetAt(0);

    pDesc      = m_pReadSave->FastSearchInstance(dwInstance,dwType,dwGroup,NULL,NULL);
    if (!pDesc)
      pDesc      = m_pDoc->SearchFastInstance(dwInstance,dwType,dwGroup,NULL,NULL);
    if (pDesc)
    {
      if (pDesc->flag == FLG_LTEXT)
      {
        _ltext LText;
        LText.DecodeLText(pDesc);
        csDesc= LText.text;
      }
      else
      {
        char *pBuffer;
      	ULONG   iSize;
        pDesc->GetFile(&pBuffer,&iSize);	        
        LPSTR szName = csDesc.GetBuffer(iSize);
        strncpy(szName,pBuffer,iSize);	            
        csDesc.ReleaseBuffer(iSize);
      }
    }
  }  
  m_csDesc = csDesc;
  m_ED_desc.SetWindowText(m_csDesc);

  Invalidate();
    

  m_Grid.SetRowCount(iRow);
  m_Grid.ExpandColumnsToFit();  
}

/////////////////////////////////////////////////////////
void CDlgBuilding::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;    	
    
  if (!m_pEntry) return;  
  if (!pItem) return;
	
  DWORD dwDesc;
  int   iPos,iX;
  CString csValue;
  _examplar_prop *pProp,*pLng;  
  _property_name * pDesc;
  ULONGLONG llValue;
  DWORD     dwValue;
  char      cVal[4];
  float     fValue;   
  BOOL      bFound;

  dwDesc = m_Grid.GetItemData(pItem->iRow,0);
  iPos   = m_Grid.GetItemData(pItem->iRow,1);  
  pProp  = m_ExData.FindProp(dwDesc);  
  pDesc  = GetPropertyFromDesc(dwDesc);
  csValue= m_Grid.GetItemText(pItem->iRow,1);
  dwValue= atol(csValue);
  fValue = atof(csValue);    
 
  _examplar_prop Prop;      

  switch (dwDesc)
  {
    case 0x20:                              
      pLng = m_ExData.FindProp(0x8a416a99);
      if (pLng)
      {
        for (int iX = 0; iX < pLng->dwValue.GetSize(); iX++)
          pLng->dwValue.SetAt(iX,0);                       
      }      
      pProp->csValue = csValue; 
      break;   
          
    case 0x27812834:      
      if (pProp)
        Prop = *pProp;
      else
      {
        Prop.dwDesc = dwDesc;  
        Prop.wType = pDesc->type;
        Prop.w8 = 0x80;        
      }      

      bFound = FALSE;
      for (iX = 0; iX <Prop.dwValue.GetSize(); iX+=2)
        if (Prop.dwValue[iX] == iPos)
        {
          Prop.dwValue[iX+1] = dwValue;
          bFound = TRUE;
          break;
        }

      if (!bFound)
      {
        Prop.wRep +=2;
        Prop.dwValue.Add(iPos);
        Prop.dwValue.Add(dwValue);      
      }

      if (pProp)
        *pProp = Prop;
      else
        m_ExData.aExamplar.AddTail(Prop);
      break;

    case 0x2781284F:
    case 0x27812850:      
      if (pProp)
        Prop = *pProp;
      else
      {
        Prop.dwDesc = dwDesc;  
        Prop.wType = pDesc->type;
        Prop.wRep = 2;
        Prop.w8 = 0x80;
        Prop.dwValue.SetAtGrow(1,0);
      }      
      Prop.dwValue.SetAt(iPos,dwValue);         

      if (pProp)
        *pProp = Prop;
      else
        m_ExData.aExamplar.AddTail(Prop);
      break;         

    case 0x27812851:
    case 0x68EE9764:     
      if (pProp)
        Prop = *pProp;
      else
      {
        Prop.dwDesc = dwDesc;  
        Prop.wType = pDesc->type;
        Prop.wRep = 4;
        Prop.w8 = 0x80;
        Prop.dwValue.SetAtGrow(3,0);
      }

      if (pDesc->type == PROP_FLOAT32)
      {
        *(float*)cVal = fValue;
        dwValue = *(DWORD*)cVal;   
      }
      Prop.dwValue.SetAt(iPos,dwValue);         

      if (pProp)
        *pProp = Prop;
      else
        m_ExData.aExamplar.AddTail(Prop);
      break;         
    default:
      {       
        Prop.dwDesc = dwDesc;  
        Prop.wType = pDesc->type;
        Prop.wRep = 0;
        Prop.w8 = 0;

        switch (pDesc->type)
        {
          case PROP_SINT64:             
             llValue = dwValue;
             Prop.llValue.SetAtGrow(iPos,llValue);                 
             break;
          case PROP_SINT32:
          case PROP_UINT32:
          case PROP_UINT8:
          case PROP_BOOL:             
             Prop.dwValue.SetAtGrow(iPos,dwValue);                 
             break;
          case PROP_FLOAT32:
             *(float*)cVal = fValue;
             dwValue = *(DWORD*)cVal;             
             Prop.dwValue.SetAtGrow(iPos,dwValue);                              
             break;
        }

        if (pProp)
          *pProp = Prop;
        else
          m_ExData.aExamplar.AddTail(Prop);   

      }         
  }
    
  
  char * pBuffer;
	int  iSize=0;
	if (m_ExData.ExemplarEncode(&pBuffer,&iSize))
  {
	  m_Save.UpdateInput((unsigned char*)pBuffer,iSize,m_pEntry);
	  delete []pBuffer;
  }  
  m_Save.m_aRecorded.AddTail(*m_pEntry);

	*pResult = TRUE;
}

/////////////////////////////////////////////////////////
static char BASED_CODE szFilterDat[] = "DAT Files (*.dat)|*.dat|All Files (*.*)|*.*||";
void CDlgBuilding::OnSave() 
{
  if (m_Save.m_aRecorded.GetCount()==0)
  {
    AfxMessageBox("No properties have been changed");
    return;
  }

	CString csInfo;
  CXFileDialog dlg(FALSE,"dat",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilterDat); 
  if (dlg.DoModal()==IDCANCEL) return;
  
  if (m_Save.SaveDat(dlg.GetPathName(),csInfo,NULL))
    AfxMessageBox("DAT created");
  else
    AfxMessageBox("Failed to create DAT");
}

void CDlgBuilding::OnReinit() 
{
  if (AfxMessageBox("ReInit will reinitialize the building list. All your modifications will be lost. Are you sure ?", MB_ICONWARNING|MB_YESNO) == IDNO)
    return;
  Reinit();
}

void CDlgBuilding::Reinit() 
{
   ULONG iSize;
   unsigned char * pBuffer;  

   BOOL bDisplay = FALSE;
   if (m_pDoc->m_aSaveLight.GetCount())
   {
      BOOL bFound = FALSE;
      CSaveProfile *pProfile;
      for (POSITION pos = m_pDoc->m_aSaveLight.GetHeadPosition(); pos && !bFound;)
      {
        pProfile = &m_pDoc->m_aSaveLight.GetNext(pos);
        if (pProfile->GetSave())
        {                     
          CSaveLight * pLight = (CSaveLight*)pProfile->GetSave();
          if (pLight->FastSearchInstance(0x01,ENT_EFF_DIR0,NULL))
          {
            m_pDoc->m_BuildingTweak.Copy(pLight);
            bFound = TRUE;
          }
        }
      }
      bDisplay = TRUE;
   }
   if (m_pDoc->m_aPlugins.GetCount())
   {
      _entry *pEntry;
      CSaveProfile *pProfile;
      for (POSITION pos = m_pDoc->m_aPlugins.GetHeadPosition(); pos;)
      {        
        pProfile = &m_pDoc->m_aPlugins.GetNext(pos);
        CSaveLight * pLight = (CSaveLight*)pProfile->GetSave();
        for (POSITION pos2 = pLight->m_aEntries.GetHeadPosition(); pos2;)
        {
          pEntry = &pLight->m_aEntries.GetNext(pos2);        
          pEntry->GetFile((char**)&pBuffer,&iSize);              
          m_pDoc->m_BuildingTweakPlugins.AddEntry(pEntry);
        }        
      }
      bDisplay = TRUE;
   }

   if (bDisplay) 
     DisplayList();
}
                                      

void CDlgBuilding::OnProp() 
{
  CDlgTweakerProp dlg(g_aBdlgProp);
  if (dlg.DoModal()==IDOK)
  {
    WriteXML();
  }
}


void CDlgBuilding::WriteXML()
{
  char drive[_MAX_DRIVE];
  char dir[_MAX_DIR];
  char fname[_MAX_FNAME];
  char ext[_MAX_EXT];

  CString csPath,csTmp,csXML,csOpValue;
  _splitpath(m_pDoc->m_Option.building_tweaker, drive, dir, fname, ext );
  if (drive[0] == 0 && dir[0] == 0)
    csPath = m_pDoc->m_csPath+m_pDoc->m_Option.building_tweaker;
  else
    csPath = m_pDoc->m_Option.building_tweaker;
  
  CMarkup xml;
  xml.SetDoc( "<?xml version=\"1.0\" encoding=\"utf-8\"?>\r\n" );
  xml.AddElem("bdlg_tweaker");
  xml.AddChildElem("properties");
  xml.IntoElem();  
  
  _bld_prop *pProp;
  for (POSITION pos = g_aBdlgProp.GetHeadPosition(); pos;)
  {
    pProp = &g_aBdlgProp.GetNext(pos);    
    xml.AddChildElem("property");
    xml.IntoElem();
    csTmp.Format("0x%08X", pProp->desc);
    xml.SetAttrib("desc", csTmp);
    xml.SetAttrib("name", pProp->name);
    csTmp.Format("%d,%d,%d", GetRValue(pProp->color),GetGValue(pProp->color),GetBValue(pProp->color));
    xml.SetAttrib("color", csTmp);
    csTmp.Format("%d",pProp->field);
    xml.SetAttrib("field", csTmp);  
    
    if (pProp->op != 0)
    {
      switch (pProp->op)
      {
          case 1: csTmp = "/"; break;
          case 2: csTmp = "*"; break;
          case 3: csTmp = "+"; break;
          case 4: csTmp = "-"; break;
          case 5: csTmp = "1/x"; break;          
      }   
      xml.SetAttrib("op", csTmp);  
    }

    if (pProp->op_value)
    {
      csTmp.Format("%0.lf",pProp->op_value);
      xml.SetAttrib("op_value", csTmp);  
    }
    xml.OutOfElem();
  }
  csXML = xml.GetDoc();
  
  CFile File;
  if (File.Open(csPath,CFile::modeCreate|CFile::modeWrite))
  {    
     File.Write(csXML,csXML.GetLength());
  }
  File.Close();
}



static char BASED_CODE szFilterGraphic[] = "PNG Files (*.png)|*.png|All Files (*.*)|*.*||";
void CDlgBuilding::OnImportIcon() 
{
	CXFileDialog Dlg(TRUE,"png",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilterGraphic);
	if (Dlg.DoModal()==IDOK) 
  {     
    if (m_pCxIcon) delete ((CxImage*)m_pCxIcon);
    m_pCxIcon = NULL;
    m_pCxIcon = new CxImage(Dlg.GetPathName(),CXIMAGE_FORMAT_PNG);
    Invalidate();   
        
    BOOL           bCompressed = 0;
    DWORD          dwType = ENT_BMP;
    DWORD          dwGroup = GRP_PNG_ICON;
    DWORD          dwInstance = 0;
    _entry         *pIcon;
    _examplar_prop *pProp;
    POSITION        pos;

    pProp = m_ExData.FindProp(0x8A2602B8); //Item Icon Key
    if (pProp && pProp->dwValue.GetSize()==1)
    {
      dwInstance = pProp->dwValue.GetAt(0);
      pIcon  = m_pReadSave->FastSearchInstance(dwInstance,ENT_BMP,GRP_PNG_ICON,&pos,NULL);
      if (pIcon)
        m_pReadSave->RemoveEntry(pIcon);  
    }
    else
      dwInstance = *(DWORD*)(m_pEntry->buffer+8);

    char *pBuffer=NULL;
    int   iLength;
    if (((CxImage*)m_pCxIcon)->Encode((unsigned char *&)pBuffer,(long&)iLength,CXIMAGE_FORMAT_PNG))
    {
      pos = NULL;
      if (m_pReadSave->AddFile(pBuffer,iLength,pos,bCompressed,dwType,dwGroup,dwInstance))
      {
        pIcon = &m_pReadSave->m_aEntries.GetTail(); 
        if (pIcon)        
           m_Save.m_aRecorded.AddTail(*pIcon);        
      }
    }        
  }		
}

void CDlgBuilding::OnSaveIcon() 
{
	CXFileDialog Dlg(FALSE,"png",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilterGraphic);
	if (Dlg.DoModal()==IDOK) 
  {
    DWORD          dwInstance;
    _entry         *pIcon;
    _examplar_prop *pProp;
    pProp = m_ExData.FindProp(0x8A2602B8); //Item Icon Key
    if (pProp && pProp->dwValue.GetSize()==1)
    {
      dwInstance = pProp->dwValue.GetAt(0);
      pIcon      = m_pReadSave->FastSearchInstance(dwInstance,ENT_BMP,GRP_PNG_ICON,NULL,NULL);
      if (pIcon && pIcon->flag == FLG_PNG)
      {
        ULONG iSize;
  	    unsigned char * pBuffer;  
        pIcon->GetFile((char**)&pBuffer,&iSize);      
        try
        {
          CFile File(Dlg.GetPathName(),CFile::modeCreate|CFile::modeWrite);        
          File.Write(pBuffer,iSize);
          File.Close();
        }
        catch (...)
        {
          AfxMessageBox("Unexepected exception");
        }
      }
    }
  }	
}

void CDlgBuilding::OnKillfocusdesc() 
{
  BOOL    bCompressed;
  CString csTxt;
  DWORD   dwInstance,dwGroup,dwType;
  POSITION pos;
  _examplar_prop *pProp;
  _entry         *pDesc;


  m_ED_desc.GetWindowText(csTxt);	
  if (m_csDesc != csTxt)
  {
    m_csDesc    = csTxt;
    bCompressed = 0;
    dwInstance  = dwGroup = dwType = 0;
    pProp = m_ExData.FindProp(0xCA416AB5);   
    if (pProp && pProp->dwValue.GetSize()==3)
    {
      dwInstance = pProp->dwValue.GetAt(2);
      dwGroup    = pProp->dwValue.GetAt(1);
      dwType     = pProp->dwValue.GetAt(0);    
    }   
    else
    {
      dwType     =  ENT_LTEXT;
      dwGroup    =  m_pEntry->GetGroup();
      dwInstance =  m_pEntry->GetInst();
    }
    pDesc  = m_pReadSave->FastSearchInstance(dwInstance,dwType,dwGroup,NULL,NULL);
    if (pDesc)
        m_pReadSave->RemoveEntry(pDesc);  

            
    _examplar_prop Prop;
    Prop.dwDesc = 0xCA416AB5;
    Prop.dwValue.Add(dwType);
    Prop.dwValue.Add(dwGroup);
    Prop.dwValue.Add(dwInstance);
    Prop.wType = 0x300;
    Prop.wRep = 3;
    Prop.w8 = 0x80;
    
     if (pProp)
      *pProp = Prop;
    else
      m_ExData.aExamplar.AddTail(Prop);   

    pDesc  = m_pReadSave->FastSearchInstance(m_pEntry->GetInst(),m_pEntry->GetType(),m_pEntry->GetGroup(),NULL,NULL);
    if (pDesc)
       m_pReadSave->RemoveEntry(pDesc);  
    
    char * pBuffer;
	  int  iSize=0;
	  if (m_ExData.ExemplarEncode(&pBuffer,&iSize))
    {
	    m_pReadSave->UpdateInput((unsigned char*)pBuffer,iSize,m_pEntry);
	    delete []pBuffer;
      m_Save.m_aRecorded.AddTail(*m_pEntry);
    }  
    
    pos = NULL;
    _ltext Text;
    Text.text =m_csDesc; 
    Text.EncodeLText(&pBuffer,&iSize);      
    bCompressed = FALSE;

    if (m_pReadSave->AddFile(pBuffer,iSize,pos,bCompressed,dwType,dwGroup,dwInstance))
    {
      pDesc = &m_pReadSave->m_aEntries.GetTail(); 
      if (pDesc)        
           m_Save.m_aRecorded.AddTail(*pDesc);              
    }
  }
}
