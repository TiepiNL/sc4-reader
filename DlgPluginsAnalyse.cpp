// DlgPluginsAnalyse.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgPluginsAnalyse.h"
#include <io.h>
#include "DlgProgress.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgPluginsAnalyse dialog


CDlgPluginsAnalyse::CDlgPluginsAnalyse(CReaderDoc	* pDoc,CWnd* pParent /*=NULL*/)
	: CDialog(CDlgPluginsAnalyse::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgPluginsAnalyse)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pDoc = pDoc;
}


void CDlgPluginsAnalyse::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgPluginsAnalyse)
	DDX_Control(pDX, BT_refresh, m_BT_refresh);
	DDX_Control(pDX, CB_comon, m_CB_common);
	DDX_Control(pDX, IDOK, m_BT_ok);
	DDX_Control(pDX, LB_list, m_LB_list);
  DDX_Control(pDX, FG_grid, m_Grid); 
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgPluginsAnalyse, CDialog)
	//{{AFX_MSG_MAP(CDlgPluginsAnalyse)
	ON_LBN_SELCHANGE(LB_list, OnSelchangelist)
	ON_WM_DESTROY()
	ON_WM_SIZE()
	ON_BN_CLICKED(CB_comon, OnCommon)
	ON_BN_CLICKED(BT_refresh, OnRefresh)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgPluginsAnalyse message handlers

BOOL CDlgPluginsAnalyse::OnInitDialog() 
{
	CDialog::OnInitDialog();

  Rescan();
  
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgPluginsAnalyse::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);
	
 if (m_LB_list.m_hWnd)
 {   				
		m_LB_list.SetWindowPos(NULL,0,0,170,cy-50,SWP_NOMOVE|SWP_NOZORDER);			
    m_Grid.SetWindowPos(NULL,0,0,cx-200,cy-50,SWP_NOMOVE|SWP_NOZORDER);			
    m_BT_refresh.SetWindowPos(NULL,50,cy-32,0,0,SWP_NOSIZE|SWP_NOZORDER);			
    m_CB_common.SetWindowPos(NULL,190,cy-30,0,0,SWP_NOSIZE|SWP_NOZORDER);			    
    m_BT_ok.SetWindowPos(NULL,cx-85,cy-32,0,0,SWP_NOSIZE|SWP_NOZORDER);			
 }
}


void CDlgPluginsAnalyse::Rescan()
{

  m_aFilename.RemoveAll();
  m_LB_list.ResetContent();
  m_Grid.DeleteAllItems();   

  if (!m_pDoc->m_Option.sc4.IsEmpty())
  {    
    CString csFolder = m_pDoc->m_Option.sc4+"plugins\\";
    RecursiveFind(csFolder,"*.dat");     
    RecursiveFind(csFolder,"*.sc4lot");     
    RecursiveFind(csFolder,"*.sc4model");     
  }

  char  szData[255];
/*  DWORD reserved=0,type(REG_SZ);
  LONG  lRet;
  char  szData[255];
  DWORD dwBufLen=254;  
  HKEY  keyHandle;
  if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, "Software\\Maxis\\SimCity 4", reserved,
                   KEY_QUERY_VALUE | KEY_ENUMERATE_SUB_KEYS, &keyHandle) == ERROR_SUCCESS)
  { 
     lRet = RegQueryValueEx(keyHandle,_T("Install Dir"),NULL,NULL,(LPBYTE)szData,&dwBufLen);
     if (lRet ==ERROR_SUCCESS) 
     {
      if (szData[0])      
        Scan(CString(szData)+CString("plugins\\"));
     }
  }
  */

  if (SHGetSpecialFolderPath(0,(LPSTR)szData,CSIDL_PERSONAL,FALSE))
  {
    if (szData[0])    
    {
      CString csFolder = CString(szData)+CString("\\Simcity 4\\plugins\\");
      RecursiveFind(csFolder,"*.dat");     
      RecursiveFind(csFolder,"*.sc4lot");     
      RecursiveFind(csFolder,"*.sc4model");     
      
    }
  }      
}

void CDlgPluginsAnalyse::RecursiveFind(LPCTSTR szFolder, LPCTSTR szPattern)
{
 BOOL    bFound;
 int     iItem;
 CFileFind f;
 POSITION pos;
 CString csName = szFolder;
 _plugins_analyse Data,*pData;

 if (csName[csName.GetLength()-1] != '\\')
    csName += "\\";
 CString csPath = csName + "*.*"; 
 
 bFound = f.FindFile(csPath);
 while(bFound)
 { 
    bFound = f.FindNextFile();
    if(f.IsDirectory() && !f.IsDots())     
        RecursiveFind(f.GetFilePath(),szPattern);    
 } 

 csPath = csName + szPattern;
 bFound = f.FindFile(csPath);
 while(bFound)
 { 
  bFound = f.FindNextFile();
  if(!f.IsDirectory())
     { 
        iItem = m_LB_list.AddString(f.GetFileName());
        Data.csFilename = f.GetFilePath();       
        pos  = m_aFilename.AddTail(Data);
        pData= &m_aFilename.GetTail();
        pData->pSave = new CSaveLight(Data.csFilename,NULL);
        pData->pSave->Read();
        m_LB_list.SetItemData(iItem,(long)pos);
     } 
 } 
}




void CDlgPluginsAnalyse::OnSelchangelist() 
{  
  int iSel = m_LB_list.GetSelCount();
  if (iSel > 0)
  {
    CArray<int,int> aSel;
    CDWordArray aPos;
    POSITION    pos;

    if (iSel > 1)
    {
      aSel.SetSize(iSel);
      m_LB_list.GetSelItems(iSel, aSel.GetData()); 
  
      for (int iX = 0; iX < aSel.GetSize(); iX++)
      {
        pos = (POSITION)m_LB_list.GetItemData(aSel.GetAt(iX));
        aPos.Add((DWORD)pos);
      }
    }

    iSel = m_LB_list.GetCurSel();
    pos = (POSITION)m_LB_list.GetItemData(iSel);
    Analysis(pos,m_CB_common.GetCheck(),aPos);
  }
}


void CDlgPluginsAnalyse::Analysis(POSITION pos,BOOL bOnlyCommon,CDWordArray& aPos)
{  
  int iStep,iRow(2),iNum;
  CString csMsg,csPreview;
  _entry	*pData,*pData2;
  _plugins_analyse *pPlugins,*pOther;
  COLORREF cColor;   
  CPlugFileAnalyseList aPlugins;
  _plug_file_analyse   *pPlugFile;

  pPlugins = &m_aFilename.GetAt(pos);
  
  SetWindowText("Plugins Analyser - "+pPlugins->csFilename);

  csMsg.Format("Reading %s",pPlugins->csFilename);
  CDlgProgress Dlg(pPlugins->pSave->m_aEntries.GetCount(),this,csMsg);
	Dlg.OpenWindow();	

  for (pos = pPlugins->pSave->m_aEntries.GetHeadPosition(),iStep=0; pos; iStep++)
	{
		pData  = &pPlugins->pSave->m_aEntries.GetNext(pos);	 
    
		if (!ProgressCallBack((long)&Dlg,iStep)) break;
    _plug_file_analyse   Plugins;
    Plugins.pData   = pData;
    Plugins.preview = GetPreview(pData->flag);
    Plugins.type    = pData->GetType();
    Plugins.group   = pData->GetGroup();
    Plugins.instance= pData->GetInst();
     
    if (aPos.GetSize())
    {
      for (int iX = 0; iX < aPos.GetSize(); iX++)
      {
        pOther = &m_aFilename.GetAt((POSITION)aPos.GetAt(iX));
        if (pOther == pPlugins) continue;
        iNum=0;
        for (POSITION pos3 = pOther->pSave->m_aEntries.GetHeadPosition(); pos3;iNum++)
        {
          	pData2  = &pOther->pSave->m_aEntries.GetNext(pos3);	 
            if (pData2->GetType() == pData->GetType() && 
                pData2->GetGroup() == pData->GetGroup() &&
                pData2->GetInst() == pData->GetInst() )
            {
              Plugins.num  = iNum; 
              Plugins.aFilename.Add(pOther->csFilename);	            
              pos3 = NULL;                                    
            }
        }
      }
    }
    else
    for (POSITION pos2 = m_aFilename.GetHeadPosition(); pos2;)
    {
      pOther = &m_aFilename.GetNext(pos2);
      if (pOther == pPlugins) continue;
      iNum=0;
      for (POSITION pos3 = pOther->pSave->m_aEntries.GetHeadPosition(); pos3;iNum++)
      {
        	pData2  = &pOther->pSave->m_aEntries.GetNext(pos3);	 
          if (pData2->GetType() == pData->GetType() && 
              pData2->GetGroup() == pData->GetGroup() &&
              pData2->GetInst()  == pData->GetInst() )
          {
            Plugins.num  = iNum; 
            Plugins.aFilename.Add(pOther->csFilename);	            
            pos3 = NULL;                                    
          }
      }
    }                                                  
    aPlugins.AddTail(Plugins);
  }


  m_Grid.DeleteAllItems(); 
  m_Grid.SetColumnCount(7);
  m_Grid.SetFixedRowCount(1);
  m_Grid.SetItemText(0,1, "Num");
  m_Grid.SetItemText(0,2, "Type");
  m_Grid.SetItemText(0,3, "Group");
  m_Grid.SetItemText(0,4, "Instance");
 
  for (pos = aPlugins.GetHeadPosition(),iStep=0; pos;iStep++)
	{
		pPlugFile  = &aPlugins.GetNext(pos);	 		
		if (bOnlyCommon && !pPlugFile->aFilename.GetSize()) continue;

	  iRow = m_Grid.InsertRow(" ");	 
  
    m_Grid.SetItemText(iRow,0, pPlugFile->preview);		
    m_Grid.SetItemTextFmt(iRow,1,"%d",iStep);
    m_Grid.SetItemTextFmt(iRow,2,"0x%08x",pPlugFile->type);
    m_Grid.SetItemTextFmt(iRow,3,"0x%08x",pPlugFile->group);
    m_Grid.SetItemTextFmt(iRow,4,"0x%08x",pPlugFile->instance);

    cColor = (iStep%2)?RGB(36,209,219):RGB(43,157,213);

    BOOL bFirst = TRUE;
    for (int iX = 0; iX < pPlugFile->aFilename.GetSize(); iX++)
    {
      if (!bFirst)
        iRow = m_Grid.InsertRow(" ");
      m_Grid.SetItemBkColour(iRow,2,cColor);
      m_Grid.SetItemBkColour(iRow,3,cColor);
      m_Grid.SetItemBkColour(iRow,4,cColor);
      m_Grid.SetItemBkColour(iRow,5,cColor);
      m_Grid.SetItemBkColour(iRow,6,cColor);
      m_Grid.SetItemTextFmt(iRow,5,"%d",pPlugFile->num);
      m_Grid.SetItemText(iRow,6, pPlugFile->aFilename.GetAt(iX));	
      bFirst = FALSE;
    }
  }
  m_Grid.AutoSize();

  Dlg.DestroyWindow();
}

void CDlgPluginsAnalyse::OnDestroy() 
{
  _plugins_analyse *pPlugins;
  for (POSITION pos = m_aFilename.GetHeadPosition(); pos;)
  {
    pPlugins = &m_aFilename.GetNext(pos);
    if (pPlugins->pSave)
      delete pPlugins->pSave;
  }
  m_aFilename.RemoveAll();
  

	CDialog::OnDestroy();	
}


void CDlgPluginsAnalyse::OnCommon() 
{
	OnSelchangelist();
}

void CDlgPluginsAnalyse::OnRefresh() 
{
  Rescan();	
}
