// ReaderDoc.cpp : implementation of the CReaderDoc class
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "s3d_ext.h"
#include "common.h"
#include <io.h>
#include "DlgTweakerSetup.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CReaderDoc

IMPLEMENT_DYNCREATE(CReaderDoc, CDocument)

BEGIN_MESSAGE_MAP(CReaderDoc, CDocument)
	//{{AFX_MSG_MAP(CReaderDoc)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CReaderDoc construction/destruction

CReaderDoc::CReaderDoc()
{
  m_pLocalDat	= NULL;
  m_bLoadAllExamplar = FALSE;
  m_pProfile = NULL;  
  m_bTweakerMode = FALSE;
  
  char drive[_MAX_DRIVE];
  char dir[_MAX_DIR];
  char fname[_MAX_FNAME];
  char ext[_MAX_EXT];                     
  int  iX(0);
                                                            
  DWORD reserved=0,type(REG_SZ);      
  HKEY  keyHandle;
  if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, "Software\\Maxis\\SimCity 4\\EP1", reserved,
                   KEY_QUERY_VALUE | KEY_ENUMERATE_SUB_KEYS, &keyHandle) == ERROR_SUCCESS) 
    m_bRushHour = TRUE;
  else
    m_bRushHour = FALSE;


   CString csPath;
   GetModuleFileName(NULL,csPath.GetBuffer(MAX_PATH),MAX_PATH);
	 _splitpath( csPath, drive, dir, fname, ext );
   m_csPath = CString(drive)+CString(dir);
   
   ReadINI();
   
   InitPropertyList(m_Option.sc4+"\\apps\\sc4exemplar.xml");
      
   for (iX = 0; iX < m_Option.properties.GetSize(); iX++)
   {
     _splitpath(m_Option.properties.GetAt(iX), drive, dir, fname, ext );
     if (drive[0] == 0 && dir[0] == 0)
        InitPropertyList(m_csPath+m_Option.properties.GetAt(iX));
     else   
        InitPropertyList(m_Option.properties.GetAt(iX));
   }  
   if (m_Option.properties.GetSize()==0)
    InitPropertyList("tropod_Properties.xml");

   
   InitPropMapList();

   SetLoadingMode(m_Option.loading_mode);
   
   if (!m_Option.local.IsEmpty())
   {
     m_pLocalDat = new CLocalDat(m_Option.local,&m_Option);
     m_pLocalDat->Read();
   }
   if (!m_Option.sc4.IsEmpty())
   {     
     CSaveProfile Profile;
     CString	  csFile;    
   
     CSaveLight * pLight;
     csFile = m_Option.sc4+CString("\\simcity_1.dat");
     pLight = new CSaveLight(csFile,&m_Option);
     pLight->m_bFile = 1;
     pLight->Read();
     Profile.SetSave(pLight);
     m_aSaveLight.AddTail(Profile);          
             
     csFile = m_Option.sc4+CString("\\simcity_2.dat");
     pLight = new CSaveLight(csFile,&m_Option);
     pLight->m_bFile = 2;
     pLight->Read();
     Profile.SetSave(pLight);
     m_aSaveLight.AddTail(Profile);         

     csFile = m_Option.sc4+CString("\\simcity_3.dat");
     pLight = new CSaveLight(csFile,&m_Option);
     pLight->m_bFile = 3;
     pLight->Read();
     Profile.SetSave(pLight);
     m_aSaveLight.AddTail(Profile);
     csFile = m_Option.sc4+CString("\\simcity_4.dat");
     pLight = new CSaveLight(csFile,&m_Option);
     pLight->m_bFile = 4;
     pLight->Read();
     Profile.SetSave(pLight);
     m_aSaveLight.AddTail(Profile);
     csFile = m_Option.sc4+CString("\\simcity_5.dat");
     pLight = new CSaveLight(csFile,&m_Option);
     pLight->m_bFile = 5;
     pLight->Read();	   
     Profile.SetSave(pLight);
     m_aSaveLight.AddTail(Profile);
     csFile = m_Option.sc4+CString("\\sound.dat");
     pLight = new CSaveLight(csFile,&m_Option);
     pLight->m_bFile = 6;
     pLight->Read();	   
     Profile.SetSave(pLight);
     m_aSaveLight.AddTail(Profile);

     


     long   hFile;
     int    iRet;
     struct _finddata_t c_file;           
                                    
     iX = 7;
     csFile = m_Option.sc4;
     csFile += "\\ep*.dat";
     hFile = _findfirst( csFile,& c_file );
     if (hFile != -1)
     {
        iRet = 0;
        while (iRet != -1)
        {
           csFile = m_Option.sc4+CString("\\")+CString(c_file.name);
       	   pLight = new CSaveLight(csFile,&m_Option);
           pLight->m_bFile = iX++;
           pLight->Read();	   
           Profile.SetSave(pLight);
           m_aSaveLight.AddTail(Profile);
           iRet = _findnext(hFile,&c_file);
         }
     }
     
     if (!m_Option.local.IsEmpty())
     {
       csFile = m_Option.local;
	      pLight = new CSaveLight(csFile,&m_Option);
        pLight->m_bFile = 20;
        pLight->Read();	   
        Profile.SetSave(pLight);
        m_aSaveLight.AddTail(Profile);
     }
     if (!m_Option.lot.IsEmpty())
       csFile = m_Option.lot;
     else
       csFile = m_Option.sc4+CString("\\loteditor.dat");
     pLight = new CSaveLight(csFile,&m_Option);
     pLight->m_bFile = 21;
     pLight->Read();	   
     Profile.SetSave(pLight);
     m_aSaveLight.AddTail(Profile);
     
     iX = 22;
     if (m_Option.preload_plugins && !m_Option.sc4.IsEmpty() )
     {
       CString csPath = m_Option.sc4+CString("plugins\\");
            
       long   hFile;
       int    iRet;
       struct _finddata_t c_file;           
       
       CString csFile = csPath;
       csFile += "*.dat";
       hFile = _findfirst( csFile,& c_file );
       if (hFile != -1)
       {
         iRet = 0;
         while (iRet != -1)
         {
           csFile = csPath+CString(c_file.name);
       	   pLight = new CSaveLight(csFile,&m_Option);
           pLight->m_bFile = iX++;
           pLight->Read();	   
           Profile.SetSave(pLight);
           m_aPlugins.AddTail(Profile);
           iRet = _findnext(hFile,&c_file);
         }	  	
      }
      
      csFile = csPath;
      csFile += "*.sc4lot";
      hFile = _findfirst( csFile,& c_file );
      if (hFile != -1)
      {
        iRet = 0;
        while (iRet != -1)
        {
          csFile = csPath+CString(c_file.name);
      	  pLight = new CSaveLight(csFile,&m_Option);
          pLight->m_bFile = iX++;
          pLight->Read();	   
          Profile.SetSave(pLight);
          m_aPlugins.AddTail(Profile);
          iRet = _findnext(hFile,&c_file);
        }	  	
      }

      csFile = csPath;
      csFile += "*.sc4model";
      hFile = _findfirst( csFile,& c_file );
      if (hFile != -1)
      {
        iRet = 0;
        while (iRet != -1)
        {
          csFile = csPath+CString(c_file.name);
      	  pLight = new CSaveLight(csFile,&m_Option);
          pLight->m_bFile = iX++;
          pLight->Read();	   
          Profile.SetSave(pLight);
          m_aPlugins.AddTail(Profile);
          iRet = _findnext(hFile,&c_file);
        }	  	
      }

      csFile = csPath;
      csFile += "*.sc4desc";
      hFile = _findfirst( csFile,& c_file );
      if (hFile != -1)
      {
        iRet = 0;
        while (iRet != -1)
        {
          csFile = csPath+CString(c_file.name);
      	  pLight = new CSaveLight(csFile,&m_Option);
          pLight->m_bFile = iX++;
          pLight->Read();	   
          Profile.SetSave(pLight);
          m_aPlugins.AddTail(Profile);
          iRet = _findnext(hFile,&c_file);
        }	  	
      }

    }


    char  szData[255];
/*     DWORD reserved=0,type(REG_SZ);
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
         {
           CString csPath = CString(szData)+CString("plugins\\");
           
           long   hFile;
           int    iRet;
           struct _finddata_t c_file;           
           
           CString csFile = csPath;
           csFile += "*.dat";
           hFile = _findfirst( csFile,& c_file );
           if (hFile != -1)
           {
             iRet = 0;
             while (iRet != -1)
             {
               csFile = csPath+CString(c_file.name);
          	    pLight = new CSaveLight(csFile,&m_Option);
                pLight->m_bFile = iX++;
                pLight->Read();	   
                Profile.SetSave(pLight);
                m_aPlugins.AddTail(Profile);
                iRet = _findnext(hFile,&c_file);
             }	  	
           }
           
           csFile += "*.sc4lot";
           hFile = _findfirst( csFile,& c_file );
           if (hFile != -1)
           {
             iRet = 0;
             while (iRet != -1)
             {
               csFile = csPath+CString(c_file.name);
          	    pLight = new CSaveLight(csFile,&m_Option);
                pLight->m_bFile = iX++;
                pLight->Read();	   
                Profile.SetSave(pLight);
                m_aPlugins.AddTail(Profile);
                iRet = _findnext(hFile,&c_file);
             }	  	
           }
         }
       }
     }   */  
          
     if (m_Option.preload_plugins && SHGetSpecialFolderPath(0,(LPSTR)szData,CSIDL_PERSONAL,FALSE))
     {
       if (szData[0])      
       {
         CString csPath = CString(szData)+CString("\\Simcity 4\\plugins\\");
         
         long   hFile;
         int    iRet;
         struct _finddata_t c_file;           
         
         CString csFile = csPath;
         csFile += "*.dat";
         hFile = _findfirst( csFile,& c_file );
         if (hFile != -1)
         {
           iRet = 0;
           while (iRet != -1)
           {
             csFile = csPath+CString(c_file.name);
        	    pLight = new CSaveLight(csFile,&m_Option);
              pLight->m_bFile = iX++;
              pLight->Read();	   
              Profile.SetSave(pLight);
              m_aPlugins.AddTail(Profile);
              iRet = _findnext(hFile,&c_file);
           }	  	
         }
         
         csFile = csPath;
         csFile += "*.sc4lot";
         hFile = _findfirst( csFile,& c_file );
         if (hFile != -1)
         {
           iRet = 0;
           while (iRet != -1)
           {
             csFile = csPath+CString(c_file.name);
        	    pLight = new CSaveLight(csFile,&m_Option);
              pLight->m_bFile = iX++;
              pLight->Read();	   
              Profile.SetSave(pLight);
              m_aPlugins.AddTail(Profile);
              iRet = _findnext(hFile,&c_file);
           }	  	
         }

         csFile = csPath;
         csFile += "*.sc4model";
         hFile = _findfirst( csFile,& c_file );
         if (hFile != -1)
         {
           iRet = 0;
           while (iRet != -1)
           {
             csFile = csPath+CString(c_file.name);
        	    pLight = new CSaveLight(csFile,&m_Option);
              pLight->m_bFile = iX++;
              pLight->Read();	   
              Profile.SetSave(pLight);
              m_aPlugins.AddTail(Profile);
              iRet = _findnext(hFile,&c_file);
           }	  	
         }

         csFile = csPath;
         csFile += "*.sc4desc";
         hFile = _findfirst( csFile,& c_file );
         if (hFile != -1)
         {
           iRet = 0;
           while (iRet != -1)
           {
             csFile = csPath+CString(c_file.name);
        	    pLight = new CSaveLight(csFile,&m_Option);
              pLight->m_bFile = iX++;
              pLight->Read();	   
              Profile.SetSave(pLight);
              m_aPlugins.AddTail(Profile);
              iRet = _findnext(hFile,&c_file);
           }	  	
         }

       }
     }
  }

  AddColumnHeader();    
  CreateVirtualDat();
}

CReaderDoc::~CReaderDoc()
{  
  if (m_VirtualDat.GetSave()) delete m_VirtualDat.GetSave();
	if (m_pLocalDat) delete m_pLocalDat;		
  m_aLoadedSave.RemoveAll();
  m_aSaveLight.RemoveAll();  
  m_aPlugins.RemoveAll();
}

void CReaderDoc::SetProfile(CSaveProfile *pProfile)
{
  if (!pProfile) return;
  CString csTitle = pProfile->GetSave()->m_csFilename;
  if (csTitle.IsEmpty()) csTitle = "blank.dat";
  SetPathName(csTitle,FALSE);          
  m_pProfile = pProfile;
}

void CReaderDoc::CreateVirtualDat()
{
  if (!m_Option.virtual_dat) return;
  if (!m_aSaveLight.GetCount()) return;

  CString      csFile;
  CSaveLight * pLight;
  csFile = "Virtual DAT";
  pLight = new CSaveLight(csFile,&m_Option);
  pLight->m_bFile = -1;

  CSaveProfile *pProfile;
  CSave        *pSave;
  _entry       *pEntry;
  for (POSITION pos = m_aSaveLight.GetHeadPosition(); pos;)
  {
    pProfile = &m_aSaveLight.GetNext(pos);
    pSave = pProfile->GetSave();
    if (pSave)
    {
      for (POSITION pos2 = pSave->m_aEntries.GetHeadPosition(); pos2;)
      {
        pEntry = &pSave->m_aEntries.GetNext(pos2);
        if (pEntry->flag == FLG_DIR) continue;
        pLight->m_aEntries.AddTail(*pEntry);
      }
    }
  }
  pLight->RebuildDirectory();
  
  m_VirtualDat.SetSave(pLight);  
}

void CReaderDoc::AddColumnHeader()
{
  ReadColumns(); 
}

CSaveProfile * CReaderDoc::GetProfile()
{
  return  m_pProfile;
}

CSave * CReaderDoc::GetSimcity1()
{  
  if (m_aSaveLight.GetCount())
  {
   CSaveProfile *pProfile = &m_aSaveLight.GetHead();
   if (pProfile)
     return pProfile->GetSave();
  }
  return NULL;
}

CSave * CReaderDoc::GetSave()
{
  if (!GetProfile()) return NULL;
  return GetProfile()->GetSave();
}

BOOL CReaderDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())  
		return FALSE;
  
  CSave *pSave = new CSave(NULL,&m_Option);
  pSave->Create();
  CSaveProfile Profile(TRUE);
  Profile.SetSave(pSave);
  m_aLoadedSave.AddTail(Profile);   
  SetProfile(&m_aLoadedSave.GetTail());
  UpdateAllViews(NULL,(m_Option.autofill)?2:3,0);	   	 
 
	return TRUE;
}


BOOL CReaderDoc::DoSave(LPCTSTR lpszPathName, BOOL bReplace)
	// Save the document data to a file
	// lpszPathName = path name where to save document file
	// if lpszPathName is NULL then the user will be prompted (SaveAs)
	// note: lpszPathName can be different than 'm_strPathName'
	// if 'bReplace' is TRUE will change file name if successful (SaveAs)
	// if 'bReplace' is FALSE will not change path name (SaveCopyAs)
{
	CString newName = lpszPathName;
	if (newName.IsEmpty())
	{
		CDocTemplate* pTemplate = GetDocTemplate();
		ASSERT(pTemplate != NULL);

		newName = m_strPathName;
		if (bReplace && newName.IsEmpty())
		{
			newName = m_strTitle;
			// check for dubious filename
			int iBad = newName.FindOneOf(_T(" #%;/\\"));
			if (iBad != -1)
				newName.ReleaseBuffer(iBad);

			// append the default suffix if there is one
			CString strExt;
        if (pTemplate->GetDocString(strExt, CDocTemplate::filterExt) &&
            !strExt.IsEmpty())
        {
          ASSERT(strExt[0] == '.');

          int nSemi;                       //added
          if(nSemi = strExt.Find(';'))    //added
          strExt = strExt.Left(nSemi);     //added

          newName += strExt;
        }
		}

		if (!AfxGetApp()->DoPromptFileName(newName,
		  bReplace ? AFX_IDS_SAVEFILE : AFX_IDS_SAVEFILECOPY,
		  OFN_HIDEREADONLY | OFN_PATHMUSTEXIST, FALSE, pTemplate))
			return FALSE;       // don't even attempt to save
	}

	CWaitCursor wait;

	if (!OnSaveDocument(newName))
	{
		if (lpszPathName == NULL)
		{
			// be sure to delete the file
			TRY
			{
				CFile::Remove(newName);
			}
			CATCH_ALL(e)
			{
				TRACE0("Warning: failed to delete file after failed SaveAs.\n");
				 e->Delete();     
			}
			END_CATCH_ALL
		}
		return FALSE;
	}

	// reset the title and change the document name
	if (bReplace)
		SetPathName(newName);

	return TRUE;        // success
}


/////////////////////////////////////////////////////////////////////////////
// CReaderDoc serialization

void CReaderDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}

                               

/////////////////////////////////////////////////////////////////////////////
// CReaderDoc commands

BOOL CReaderDoc::OnOpenDocument(LPCTSTR lpszPathName) 
{            
   CSave *pSave = new CSave(lpszPathName,&m_Option);
   if (pSave->Read())      
   {          
     CSaveProfile Profile(TRUE);
     Profile.SetSave(pSave);     
     m_aLoadedSave.AddTail(Profile);
     SetProfile(&m_aLoadedSave.GetTail());
  	 m_Option.lastfile = lpszPathName;
  	 if (m_Option.autoload) WriteINI();
     UpdateAllViews(NULL,(m_Option.autofill)?2:3,0);	   	      
     if (AfxGetMainWnd())
       AfxGetMainWnd()->SendMessage(WM_USER_FILE_OPENED,0,0);
  	 return TRUE;
   }
   else
   {
     delete pSave;
   }
	 return FALSE;
}


BOOL CReaderDoc::OnSaveDocument(LPCTSTR lpszPathName)
{
  CSave * pSave = GetSave();
  if (!pSave) return FALSE;   
  
  if (pSave->m_csFilename == lpszPathName)
  {
    CString csTmp;
    csTmp.Format("Do you want to overwrite the file %s ?",pSave->m_csFilename);
	 if (AfxMessageBox(csTmp, MB_YESNO)==IDNO)
		 return 0;
  }

   POSITION pFailed=NULL;
   CString csMsg;
   do
   {
     pFailed = pSave->CheckIndex(pFailed);
     if (pFailed)
     {	  
       csMsg.Format("The index num %d seems invalid. Do you want to abort the save ?",pSave->m_aEntries.GetAt(pFailed).order);
       if (AfxMessageBox(csMsg, MB_YESNO)==IDYES)
         return FALSE;	   
     }
   } 
   while (pFailed);
   
   pSave->Save(lpszPathName);
   return TRUE;
}

void CReaderDoc::ReadINI()
{  
	m_Option.autoload =  GetPrivateProfileInt("READER","AUTOLOAD",0,m_csPath+"READER.INI");	
	m_Option.orphan  =  GetPrivateProfileInt("READER","ORPHAN",0,m_csPath+"READER.INI");	
  m_Option.asksave =  GetPrivateProfileInt("READER","ASKSAVE",0,m_csPath+"READER.INI");	
  m_Option.autofill =  GetPrivateProfileInt("READER","AUTOFILL",0,m_csPath+"READER.INI");	
  m_Option.loading_mode =  GetPrivateProfileInt("READER","LOADING_MODE",1,m_csPath+"READER.INI");	  
  m_Option.loading_mode = 1;
  m_Option.hash            = GetPrivateProfileInt("READER","HASH",2001,m_csPath+"READER.INI");	  
  m_Option.preload_plugins = GetPrivateProfileInt("READER","PRELOAD_PLUGINS",1,m_csPath+"READER.INI");	  
  m_Option.virtual_dat     = GetPrivateProfileInt("READER","VIRTUAL_DAT",0,m_csPath+"READER.INI");	  
  m_Option.hex_editor      = GetPrivateProfileInt("READER","HEX_EDITOR",16,m_csPath+"READER.INI");	  
  m_Option.sidebar         = GetPrivateProfileInt("READER","SIDEBAR",1,m_csPath+"READER.INI");	
  m_Option.ui_preview      = GetPrivateProfileInt("READER","UI_PREVIEW",1,m_csPath+"READER.INI");	 
  m_Option.prompt_exit     = GetPrivateProfileInt("READER","PROMPT_EXIT",1,m_csPath+"READER.INI");	  
	GetPrivateProfileString("READER","LOCAL","",m_Option.local.GetBuffer(MAX_PATH),MAX_PATH,m_csPath+"READER.INI");
	m_Option.local.ReleaseBuffer();
  GetPrivateProfileString("READER","LOT","",m_Option.lot.GetBuffer(MAX_PATH),MAX_PATH,m_csPath+"READER.INI");
	m_Option.lot.ReleaseBuffer();
	GetPrivateProfileString("READER","LASTFILE","",m_Option.lastfile.GetBuffer(MAX_PATH),MAX_PATH,m_csPath+"READER.INI");
	m_Option.lastfile.ReleaseBuffer();
	GetPrivateProfileString("READER","SC4","",m_Option.sc4.GetBuffer(MAX_PATH),MAX_PATH,m_csPath+"READER.INI");
	m_Option.sc4.ReleaseBuffer();
	GetPrivateProfileString("READER","FPRDIR","",m_Option.FPRdir.GetBuffer(MAX_PATH),MAX_PATH,m_csPath+"READER.INI");
	m_Option.FPRdir.ReleaseBuffer();
  GetPrivateProfileString("READER","DEF_FOLDER","",m_Option.def_folder.GetBuffer(MAX_PATH),MAX_PATH,m_csPath+"READER.INI");
	m_Option.def_folder.ReleaseBuffer();  
  GetPrivateProfileString("READER","BUILDING_TWEAKER","blg_prop.xml",m_Option.building_tweaker.GetBuffer(MAX_PATH),MAX_PATH,m_csPath+"READER.INI");
	m_Option.building_tweaker.ReleaseBuffer();

  CString csTmp,csProp;
  GetPrivateProfileString("READER","PROPERTIES","",csTmp.GetBuffer(MAX_PATH),MAX_PATH,m_csPath+"READER.INI");   csTmp.ReleaseBuffer();
  if (!csTmp.IsEmpty())
    m_Option.properties.Add(csTmp);
  for (int iX = 1; iX < 50; iX++)
  {
     csProp.Format("PROPERTIES%d",iX);
     GetPrivateProfileString("READER",csProp,"",csTmp.GetBuffer(MAX_PATH),MAX_PATH,m_csPath+"READER.INI");   csTmp.ReleaseBuffer();
     if (!csTmp.IsEmpty())
        m_Option.properties.Add(csTmp);
  }  
  
  SetHashSize(m_Option.hash);

  m_bTweakerMode =  GetPrivateProfileInt("TWEAKER","TWEAKER",0,m_csPath+"READER.INI");	
   
  char drive[_MAX_DRIVE];
  char dir[_MAX_DIR];
  char fname[_MAX_FNAME];
  char ext[_MAX_EXT];

  CString csPath;
  GetModuleFileName(NULL,csPath.GetBuffer(MAX_PATH),MAX_PATH);
	_splitpath( csPath, drive, dir, fname, ext );
  CString csName = fname;
  if (!m_bTweakerMode)
    m_bTweakerMode = (csName.Find("tweaker")==0);  

  if (m_bTweakerMode && m_Option.sc4.IsEmpty())
  {
    CDlgTweakerSetup dlg(m_Option.sc4,m_Option.local);
    dlg.DoModal();
    m_Option.sc4  = dlg.m_csSC4;
    m_Option.local= dlg.m_csLocal;
    WritePrivateProfileString("READER","SC4",m_Option.sc4,m_csPath+"READER.INI");	
    WritePrivateProfileString("READER","LOCAL",m_Option.local,m_csPath+"READER.INI");	
  }

  if (!m_bTweakerMode)
  {
    CWinApp * pApp = AfxGetApp();
    if (pApp)
    {
      CString csCmdLine = pApp->m_lpCmdLine;
      m_bTweakerMode = csCmdLine.Find("-tweak")!=-1;
    }
  }    
}

void CReaderDoc::WriteINI()
{
	CString csTmp;
	csTmp.Format("%d",m_Option.orphan);
	WritePrivateProfileString("READER","ORPHAN",csTmp,m_csPath+"READER.INI");
	csTmp.Format("%d",m_Option.asksave);
  WritePrivateProfileString("READER","ASKSAVE",csTmp,m_csPath+"READER.INI");
  csTmp.Format("%d",m_Option.autofill);
  WritePrivateProfileString("READER","AUTOFILL",csTmp,m_csPath+"READER.INI");	
	csTmp.Format("%d",m_Option.autoload);
	WritePrivateProfileString("READER","AUTOLOAD",csTmp,m_csPath+"READER.INI");
  csTmp.Format("%d",m_Option.loading_mode);
  WritePrivateProfileString("READER","LOADING_MODE",csTmp,m_csPath+"READER.INI");
  csTmp.Format("%d",m_Option.sidebar);
  WritePrivateProfileString("READER","SIDEBAR",csTmp,m_csPath+"READER.INI");
  csTmp.Format("%d",m_Option.preload_plugins);
  WritePrivateProfileString("READER","PRELOAD_PLUGINS",csTmp,m_csPath+"READER.INI");
  csTmp.Format("%d",m_Option.hash);
  WritePrivateProfileString("READER","HASH",csTmp,m_csPath+"READER.INI");
  csTmp.Format("%d",m_Option.virtual_dat);
  WritePrivateProfileString("READER","VIRTUAL_DAT",csTmp,m_csPath+"READER.INI");  
  csTmp.Format("%d",m_Option.hex_editor);
  WritePrivateProfileString("READER","HEX_EDITOR",csTmp,m_csPath+"READER.INI");  	
  csTmp.Format("%d",m_Option.ui_preview);  
  WritePrivateProfileString("READER","UI_PREVIEW",csTmp,m_csPath+"READER.INI");    
  csTmp.Format("%d",m_Option.prompt_exit);
  WritePrivateProfileString("READER","PROMPT_EXIT",csTmp,m_csPath+"READER.INI");    
	WritePrivateProfileString("READER","LOCAL",m_Option.local,m_csPath+"READER.INI");	
  WritePrivateProfileString("READER","LOT",m_Option.lot,m_csPath+"READER.INI");	
	WritePrivateProfileString("READER","LASTFILE",m_Option.lastfile,m_csPath+"READER.INI");	
	WritePrivateProfileString("READER","SC4",m_Option.sc4,m_csPath+"READER.INI");	
  WritePrivateProfileString("READER","FPRDIR",m_Option.FPRdir,m_csPath+"READER.INI");	
  WritePrivateProfileString("READER","DEF_FOLDER",m_Option.def_folder,m_csPath+"READER.INI");	  
  WritePrivateProfileString("READER","BUILDING_TWEAKER",m_Option.building_tweaker,m_csPath+"READER.INI");	
  
  if (m_Option.properties.GetSize())
  {
    CString csTmp;
    WritePrivateProfileString("READER","PROPERTIES",m_Option.properties.GetAt(0),m_csPath+"READER.INI");	    
    for (int iX = 1; iX <m_Option.properties.GetSize();iX++) 
    {
      csTmp.Format("PROPERTIES%d",iX);
      WritePrivateProfileString("READER",csTmp,m_Option.properties.GetAt(iX),m_csPath+"READER.INI");	
    }
  }
  else
  WritePrivateProfileString("READER","PROPERTIES","",m_csPath+"READER.INI");	

  
}


void CReaderDoc::WriteColumns()
{              
  CString csTmp,csID;
  _column_header *pCol;

  int iX = 0;
  for (POSITION pos = m_aColHeader.GetHeadPosition(); pos; iX++)
  {
    pCol = &m_aColHeader.GetNext(pos);
    csID.Format("%d-ID",iX);
    csTmp.Format("%d",pCol->id);
	  WritePrivateProfileString("COLUMNS",csID,csTmp,m_csPath+"READER.INI");
    csID.Format("%d-VISIBLE",iX);
    csTmp.Format("%d",pCol->visible);
    WritePrivateProfileString("COLUMNS",csID,csTmp,m_csPath+"READER.INI");
  }
}

void CReaderDoc::ReadColumns()
{
  POSITION pos;
  BOOL bFound;
  m_aColHeader.RemoveAll();
  _column_header ColHeader,*pColHeader;
  CString csTmp;
  for (int iX = 0; iX < 9; iX++)
  {    
    csTmp.Format("%d-ID",iX);
    ColHeader.id      =  GetPrivateProfileInt("COLUMNS",csTmp,iX,m_csPath+"READER.INI");	
    csTmp.Format("%d-VISIBLE",iX);
    ColHeader.visible =  GetPrivateProfileInt("COLUMNS",csTmp,1,m_csPath+"READER.INI");	    
    for (pos = m_aColHeader.GetHeadPosition(),bFound=FALSE; pos&&!bFound; )
    {
      pColHeader = &m_aColHeader.GetNext(pos);
      bFound =  (pColHeader->id == ColHeader.id);
    }
    if (!bFound && ColHeader.id!=1)
    m_aColHeader.AddTail(ColHeader);
  }
}

////////////////////////////////////////////////////
////////////////////////////////////////////////////
////////////////////////////////////////////////////

CView* CReaderDoc::GetNextView(POSITION& rPosition) const
{
  ASSERT(rPosition != BEFORE_START_POSITION);
		// use CDocument::GetFirstViewPosition instead !
	if (rPosition == NULL)
		return NULL;    // nothing left
	
  CWnd *pWnd = (CWnd*)m_viewList.GetNext(rPosition);  
  CWnd *pTest = NULL;
  if (pWnd)
  {    
    pTest = CWnd::FromHandlePermanent(pWnd->m_hWnd);
  }
  if (pTest && pTest->IsKindOf(RUNTIME_CLASS(CView))) 
  {
    
    CView* pView = (CView*)pTest;

	  ASSERT_KINDOF(CView, pView);
    return pView;    
  }
  else
  {
    rPosition = NULL;
    return NULL;
  }

}

////////////////////////////////////////////////////
////////////////////////////////////////////////////
////////////////////////////////////////////////////
BOOL CReaderDoc::IsUserSave()
{
  CSave * pSave = GetSave();
  if (!pSave) return FALSE;
  for (POSITION pos = m_aLoadedSave.GetHeadPosition(); pos;)  
    if (m_aLoadedSave.GetNext(pos).GetSave()==pSave)
      return TRUE;
  
  return FALSE;
}

void CReaderDoc::CloseSave()
{
  CSave * pSave = GetSave();
  if (!pSave) return;

  POSITION pos,oldPos;
  CSaveProfile *pProfile;
  for (pos = m_aLoadedSave.GetHeadPosition(); pos;)  
  {
    oldPos = pos;
    pProfile  = &m_aLoadedSave.GetNext(pos);
    if (pProfile->GetSave()==pSave)
    {      
      m_aLoadedSave.RemoveAt(oldPos);      
      break;
    }     
  }

  if (pProfile == m_pProfile)
    m_pProfile = NULL;
}
////////////////////////////////////////////////////
////////////////////////////////////////////////////
////////////////////////////////////////////////////
_entry* CReaderDoc::SearchFastInstance(DWORD dwInstance, DWORD lType, DWORD lGroup,BOOL bLocalOnly,DWORD lExcludeGroup)
{
	_entry * pEntry = NULL;  

  CSave * pSave = GetSave();
  if (!pSave) return FALSE;

	if (pSave)	
		pEntry = pSave->FastSearchInstance(dwInstance,lType,lGroup,NULL,lExcludeGroup);			// Search in the loaded file
	
	if (!pEntry && !bLocalOnly)
	{
    POSITION pos,oldPos;
		CSaveLight *pLight;
		for (pos = m_aSaveLight.GetHeadPosition(); pos && !pEntry;)	// Search in all simcity files
		{
      oldPos = pos;
			pLight = (CSaveLight *)m_aSaveLight.GetNext(pos).GetSave();
			pEntry = pLight->FastSearchInstance(dwInstance,lType,lGroup,NULL,lExcludeGroup);						
		}
    for (pos = m_aPlugins.GetHeadPosition(); pos && !pEntry;)	// Search in all simcity files
		{
      oldPos = pos;
			pLight = (CSaveLight *)m_aPlugins.GetNext(pos).GetSave();
			pEntry = pLight->FastSearchInstance(dwInstance,lType,lGroup,NULL,lExcludeGroup);						
		}
		if (pEntry)	// if found but not loaded, so load it
		{
			if (pEntry->GetRawSize() == 0)      
				pLight->LoadFile(pEntry);      
		}
	}
	return pEntry;
}


void CReaderDoc::LoadAllExamplar()
{
  POSITION pos;
	CSaveLight *pLight;  
  if (m_bLoadAllExamplar) return;
  pos = m_aSaveLight.GetHeadPosition();
  if (pos) 
    m_aSaveLight.GetNext(pos);

	for (; pos;)	// Search in all simcity files (except simcity_1.dat)
	{        
		pLight = (CSaveLight *)m_aSaveLight.GetNext(pos).GetSave();    
		pLight->LoadExemplar();
	}
  m_bLoadAllExamplar = 1;
}

////////////////////////////////////////////////////
////////////////////////////////////////////////////
////////////////////////////////////////////////////
static char BASED_CODE szFilter[] = "FPR Files (*.fpr)|*.frp|All Files (*.*)|*.*||";
void CReaderDoc::SavePropFolder(_examplar_file *paPropFolder)
{  
  if (!paPropFolder->prop_list.GetCount()) return;

  CXFileDialog Dlg(FALSE,"fpr",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
  Dlg.m_ofn.lpstrInitialDir = m_Option.FPRdir;
  if (Dlg.DoModal()==IDCANCEL) return;
  
   WORD     wLen;
   DWORD    dwVal;
   ULONGLONG llVal;
   CFile    File;	
   char     szBuffer[10];
   ZeroMemory(szBuffer,10);
   if (File.Open(Dlg.GetPathName(),CFile::modeWrite | CFile::modeCreate))
   {          
      File.Write(szBuffer,10);
      dwVal = paPropFolder->prop_list.GetCount();      
      File.Write(&dwVal,4);
      _examplar_prop *pProp;
      for (POSITION pos = paPropFolder->prop_list.GetHeadPosition(); pos;)
      {
        pProp = &paPropFolder->prop_list.GetNext(pos);                          
        File.Write(&pProp->dwDesc,4);
        File.Write(&pProp->wType,2);
        File.Write(&pProp->w8,2);
        File.Write(&pProp->wRep,2);
        wLen = pProp->csValue.GetLength();
        File.Write(&wLen,2);        
        if (wLen)
          File.Write((LPCSTR)pProp->csValue,pProp->csValue.GetLength());
        
        wLen = pProp->dwValue.GetSize();
        File.Write(&wLen,2);        
        if (wLen)
          for (int iX = 0; iX < pProp->dwValue.GetSize(); iX++)
          {
            dwVal = pProp->dwValue.GetAt(iX);
            File.Write(&dwVal,4);
          }
        wLen = pProp->llValue.GetSize();
        File.Write(&wLen,2);        
        if (wLen)
          for (int iX = 0; iX < pProp->llValue.GetSize(); iX++)
          {
            llVal = pProp->llValue.GetAt(iX);
            File.Write(&llVal,8);
          }
      }            
      File.Close();
   }
}

void CReaderDoc::LoadPropFolder(_examplar_file *paPropFolder,LPCSTR szFilename)
{
  CString csFilename;
  if (!szFilename)
  {
    CXFileDialog Dlg(TRUE,"fpr",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
    Dlg.m_ofn.lpstrInitialDir = m_Option.FPRdir;
    if (Dlg.DoModal()==IDCANCEL) return;
    csFilename = Dlg.GetPathName();
  }
  else
    csFilename = szFilename;
 
  CFile    File;	
  WORD     wLen;
  DWORD    dwVal,dwCount,dwX(0);
  ULONGLONG llVal;
  char   * pBuffer;
  char     szBuffer[10];
   
  if (File.Open(csFilename,CFile::modeRead))
  {  
     paPropFolder->filename = csFilename;
     File.Read(szBuffer,10);
     File.Read(&dwCount,4);          
     
     while (dwX < dwCount)
     {
        _examplar_prop Prop;
        File.Read(&Prop.dwDesc,4);
        File.Read(&Prop.wType,2);
        File.Read(&Prop.w8,2);
        File.Read(&Prop.wRep,2);
        File.Read(&wLen,2);        
        if (wLen)
        {
          pBuffer = new char [wLen+1];
          ZeroMemory(pBuffer,wLen+1);
          File.Read(pBuffer,wLen);
          Prop.csValue = pBuffer;
          delete pBuffer;
        }
        File.Read(&wLen,2);        
        if (wLen)
        {
          for (int iX = 0; iX <wLen; iX++)
          {
             File.Read(&dwVal,4);
             Prop.dwValue.Add(dwVal);          
          }
        }
        File.Read(&wLen,2);        
        if (wLen)
        {
          for (int iX = 0; iX <wLen; iX++)
          {
             File.Read(&llVal,8);
             Prop.llValue.Add(llVal);          
          }
        }
        dwX++;
        paPropFolder->prop_list.AddTail(Prop);
     }
     File.Close();
  }
}

void CReaderDoc::RescanPropFolder()
{  
  CString csFind = m_Option.FPRdir+"*.frp"; 

  m_aPropFiles.RemoveAll();

  WIN32_FIND_DATA Win32_Data;
  HANDLE hHandle = FindFirstFile(csFind,&Win32_Data);
  if (hHandle != INVALID_HANDLE_VALUE)
  {
    do
    {
      POSITION pos;
      _examplar_file aPropFolder,*paPropFolder;
      pos = m_aPropFiles.AddTail(aPropFolder);
      paPropFolder = &m_aPropFiles.GetAt(pos);
      LoadPropFolder(paPropFolder,m_Option.FPRdir+Win32_Data.cFileName); 
    }
    while (FindNextFile(hHandle,&Win32_Data));
  }  
}

CString GetPath(LPCSTR szPath)
{  
   CString csPath;
	 char drive[_MAX_DRIVE];
   char dir[_MAX_DIR];
   char fname[_MAX_FNAME];
   char ext[_MAX_EXT];

   _splitpath( szPath, drive, dir, fname, ext );
   csPath = CString(drive)+CString(dir);
   return csPath;
}


/*typedef BOOL (*HANDLEGROUP)(long,long); 
void CReaderDoc::InitDll()
{  
  CString csFind = m_csPath+"*.dll";   

  WIN32_FIND_DATA Win32_Data;
  HANDLE hHandle = FindFirstFile(csFind,&Win32_Data);
  if (hHandle != INVALID_HANDLE_VALUE)
  {
    do
    {      
      HINSTANCE hInst = LoadLibrary(m_csPath+Win32_Data.cFileName);
      if (hInst)
      {
        HANDLEGROUP hgProc;
        hgProc = (HANDLEGROUP)GetProcAddress(hInst,"HandleGroup");
        if (hgProc)
        {
          if ((hgProc)(FLG_MCO,ENT_MCO)) m_csMCO = m_csPath+Win32_Data.cFileName;
        }
        FreeLibrary(hInst);
      }

    }
    while (FindNextFile(hHandle,&Win32_Data));
  }    
} */

BOOL CReaderDoc::FillAnimInfo(DWORD dwInstance, _anim_info & Data)
{  
  _entry * pEntry = SearchFastInstance(dwInstance, ENT_MCO, 0);
  if (pEntry)
  {
     char * pBuffer;
     ULONG  iSize;
     pEntry->GetRawFile(&pBuffer,&iSize);
     Data.mco.DecodeMCO(pBuffer, iSize); 
     pEntry = SearchFastInstance(Data.mco.f1b_instance_zoom5, Data.mco.f1b_type, Data.mco.f1b_group);
     if (pEntry)
       Data.f1b_1.DecodeF1B(pEntry);
     pEntry = SearchFastInstance(Data.mco.f1b_instance_zoom4, Data.mco.f1b_type, Data.mco.f1b_group);
     if (pEntry)
       Data.f1b_2.DecodeF1B(pEntry);
     pEntry = SearchFastInstance(Data.mco.f1b_instance_zoom3, Data.mco.f1b_type, Data.mco.f1b_group);
     if (pEntry)
       Data.f1b_3.DecodeF1B(pEntry);
     pEntry = SearchFastInstance(Data.mco.f1b_instance_zoom2, Data.mco.f1b_type, Data.mco.f1b_group);
     if (pEntry)
       Data.f1b_4.DecodeF1B(pEntry);
     pEntry = SearchFastInstance(Data.mco.f1b_instance_zoom1, Data.mco.f1b_type, Data.mco.f1b_group);
     if (pEntry)
       Data.f1b_5.DecodeF1B(pEntry);
     return TRUE;
  }
  else
  {
    CString csTmp;
    csTmp.Format("MCO not found (Instance : 0x%08x)",dwInstance);
    AfxMessageBox(csTmp);
    return FALSE;
  }

}

void CReaderDoc::SearchOverlayTexture(int iMode)
{
  CSave  *pSave;
  _entry *pEntry;
  _examplar *pEx;
  _examplar_prop *pProp,*pPropName,*pPropType;
  DWORD         dwValue;
  BOOL          bFound;
  CSaveProfile *pProfile; 
  _int64        lExGrp;


  POSITION pos = m_aSaveLight.GetHeadPosition();
  if (!pos) return;
  pProfile = &m_aSaveLight.GetHead();
  pSave = pProfile->GetSave();
  if (!pSave) return;
 
  m_aOverlay.RemoveAll();
  if (iMode >= 10 && iMode <= 59)
  {
     /*for (pos = pSave->m_aExemplar.GetHeadPosition(); pos;)
     {
        pEx = &pSave->m_aExemplar.GetNext(pos);
        if (pEx)
        {
          pProp = pEx->FindProp(0xC9A5A1BE);
          if (pProp && pProp->dwValue.GetSize())
          {
            dwValue = pProp->dwValue.GetAt(0);
            
            bFound = FALSE;
            iSize  = m_aOverlay.GetSize();
            for (int iX = 0; iX < iSize && !bFound; iX++)
              bFound = m_aOverlay.GetAt(iX)==dwValue;
            if (!bFound) 
               m_aOverlay.Add(dwValue);
          }
        }
     }*/  
     int iSelected;
     switch (iMode%10)
     {
        case 0:  iSelected = 0x05;  break;
        case 1:  iSelected = 0x00;  break;
        case 2:  iSelected = 0x03;  break;
        case 3:  iSelected = 0x02;  break;
        case 4:  iSelected = 0x08;  break;
        case 5:  iSelected = 0x04;  break;
        case 6:  iSelected = 0x0D;  break;
        case 7:  iSelected = 0x09;  break;
     }

     DWORD dwInstance,dwRoad;
     for (pos = pSave->m_aEntries.GetHeadPosition(); pos;)
     {
       pEntry = &pSave->m_aEntries.GetNext(pos);
       if (pEntry->flag != FLG_SC4PATH) continue;

       dwInstance = *(DWORD*)(pEntry->buffer+8);
       dwRoad     = dwInstance>>24;
       if (dwRoad != iSelected) continue;
       switch (dwRoad)
       {
        case 0x05:
        case 0x04:
        case 0x00:        
          dwValue = dwInstance+0x00;     m_aOverlay.Add(dwValue);
          dwValue = dwInstance+0x10;     m_aOverlay.Add(dwValue);
          dwValue = dwInstance+0x20;     m_aOverlay.Add(dwValue);
          dwValue = dwInstance+0x30;     m_aOverlay.Add(dwValue);
          break;
        case 0x02:
        case 0x03:
        case 0x08:
        case 0x0D:
        case 0x09:
          dwValue = dwInstance+0x00;     m_aOverlay.Add(dwValue);          
          break;        
        case 0x06:
        case 0x0A:          
          break;
       }

     }
  }
  else if (iMode == 2 || iMode == 3 || iMode == 4)
  {
     if (pSave->m_aExemplar.GetCount()==0)
        pSave->BuildExemplarList(FLG_EQZB,pSave->m_aExemplar,FALSE,pSave->m_aExemplarType);


     for (pos = pSave->m_aExemplar.GetHeadPosition(); pos;)
     {
        pEx = &pSave->m_aExemplar.GetNext(pos);
        if (pEx)
        {          
          pEntry = pEx->entry;
          if (!pEntry) continue; // || !IsVehicule(pEntry)) continue;    
          pPropName  = pEx->FindProp(0x20);	
          pPropType  = pEx->FindProp(0x10);	
          
          lExGrp = GetExGroup(pPropName,pPropType,pEx);
          if (!(lExGrp == FL_EX_VEH || lExGrp == FL_EX_STREET)  ||
              (lExGrp == FL_EX_VEH && (iMode == 3 || iMode == 4)) ||
              (lExGrp == FL_EX_STREET && iMode == 2)) continue;

          pProp = NULL;
          if (iMode == 3 || iMode == 2)
            pProp = pEx->FindProp(0x09C80416);              // Search 3dm
          if (iMode == 4)          
            pProp = pEx->FindProp(0x27812821);              // Search 3dm                      
            
          if (pProp && pProp->dwValue.GetSize()>=3)
          {   
            pEntry = SearchFastInstance(pProp->dwValue.GetAt(2),pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1));
            if (pEntry && pEntry->flag == FLG_3DM)
            {               
              char *pBuffer;
             	ULONG   iSize;
              long iS3D = NewS3D();
              pEntry->GetFile(&pBuffer,&iSize);
              DecodeS3D(iS3D,pBuffer,iSize);

              CList<DWORD,DWORD> aInstance;
              GetFSHInstance(iS3D,(long)&aInstance);
              

              int iX = 0;
              for (POSITION pos = aInstance.GetHeadPosition(); pos;)
              {
                dwValue = aInstance.GetNext(pos);
                bFound = FALSE;
                iSize  = m_aOverlay.GetSize();

                if (iMode == 4)
                    for (int iY = 0; iY < iSize && !bFound; iY++)
                      bFound = m_aOverlay.GetAt(iY)==dwValue+0x400;
                  else
                    for (int iY = 0; iY < iSize && !bFound; iY++)
                      bFound = m_aOverlay.GetAt(iY)==dwValue;


                 
                  if (!bFound) 
                  {
                    if (iMode == 4)
                      dwValue += 0x400;

                    m_aOverlay.Add(dwValue);
                  }
              }
              DelS3D(iS3D);             
            }
          }   
        }
     }
  }
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
BOOL CReaderDoc::AddGroupPatch(CSave *pSave, _entry* pEntry,BOOL bMsg)
{  
  BOOL      bFound;
  DWORD     dwInstance;
  POSITION  pos;
  _examplar Ex,*pEx;
  _examplar_prop *pProp = NULL;

  if (!pEntry || (pEntry->flag != FLG_EQZB && pEntry->flag != FLG_CQZB))
  {
    if (bMsg) AfxMessageBox("You must choose an exemplar/cohort file");
    return 0;
  } 

  pSave->m_aRecorded.AddTail(*pEntry);
  bFound = FALSE;
  pProp  = NULL;
  
  Ex.ExemplarDecode(pEntry);
  
  if (pEntry->flag == FLG_CQZB)
  {   
    if (!pSave->m_aExemplar.GetCount())    
      pSave->BuildExemplarList(FLG_EQZB,pSave->m_aExemplar,FALSE,pSave->m_aExemplarType);
    if (!pSave->m_aCohort.GetCount())    
      pSave->BuildExemplarList(FLG_CQZB,pSave->m_aCohort,FALSE);
    
    for (pos = pSave->m_aCohort.GetHeadPosition(); pos;)
    {
      pEx = &pSave->m_aCohort.GetNext(pos);
      if (pEx->dwParentCohort[0] == pEntry->GetType() && 
          pEx->dwParentCohort[1] == pEntry->GetGroup() && 
          pEx->dwParentCohort[2] == pEntry->GetInst()) 
          AddGroupPatch(pSave,pEx->entry,FALSE);
    }

    for (pos = pSave->m_aExemplar.GetHeadPosition(); pos;)
    {
      pEx = &pSave->m_aExemplar.GetNext(pos);
      if (pEx->dwParentCohort[0] == pEntry->GetType() && 
          pEx->dwParentCohort[1] == pEntry->GetGroup() && 
          pEx->dwParentCohort[2] == pEntry->GetInst()) 
          AddGroupPatch(pSave,pEx->entry,FALSE);
    }

    return TRUE;
  }

  if (Ex.dwType == 0x10)
  {
    bFound = FALSE;
    for (pos = Ex.aExamplar.GetHeadPosition(); pos && !bFound;)
    {
      pProp = &Ex.aExamplar.GetNext(pos);
      if (pProp->dwDesc >= 0x88EDC900 && pProp->dwDesc < 0x88EDCDFF && pProp->dwValue.GetSize()>=12)    
        bFound = (pProp->dwValue.GetAt(0) == 0);              
    }    
    if (bFound)
    {
      dwInstance = pProp->dwValue.GetAt(pProp->dwValue.GetSize()-1);
      pEntry = SearchFastInstance(dwInstance,ENT_EXEMP,NULL,FALSE,GRP_EXEMP_LOT);    
      if (!pEntry)
      {
         dwInstance += 0x10000000;      // == cohort family name
         pEntry = SearchFastInstance(dwInstance,ENT_COHORT,NULL);
         if (pEntry)
         {
           for (POSITION pos2 = pSave->m_aExemplar.GetHeadPosition(); pos2;)
           {
              pEx = &pSave->m_aExemplar.GetNext(pos2);
              if (pEx->dwParentCohort[2] == dwInstance && pEx->dwParentCohort[0] == ENT_COHORT) 
              {
                 AddGroupPatch(pSave,pEx->entry,FALSE);
              }             
           }   
         }      
      }
      else
      {
        Ex.ExemplarDecode(pEntry);  
        AddGroupPatch(pSave,Ex.entry,FALSE);
      }
    }      
  }
  else
  {          
      pProp = Ex.FindProp(0x8A416A99); // User Visible Name
      if (pProp && pProp->dwValue.GetSize()>=3)
      {
        pEntry = SearchFastInstance(pProp->dwValue.GetAt(2),pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1));    
        if (pEntry) pSave->m_aRecorded.AddTail(*pEntry);
      }

      pProp = Ex.FindProp(0xCA416AB5); // Description Key
      if (pProp && pProp->dwValue.GetSize()>=3)
      {
        pEntry = SearchFastInstance(pProp->dwValue.GetAt(2),pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1));    
        if (pEntry) pSave->m_aRecorded.AddTail(*pEntry);
      }   

      pProp = Ex.FindProp(0xC9B93A56); // SFX,Default Plop Sound
      if (pProp && pProp->dwValue.GetSize()>=1)
      {
        pEntry = SearchFastInstance(pProp->dwValue.GetAt(0),ENT_TRK2,GRP_SFX);    
        if (pEntry) pSave->m_aRecorded.AddTail(*pEntry);
      } 

      pProp = Ex.FindProp(0x8A2602B8); // Item Icon Key
      if (pProp && pProp->dwValue.GetSize()>=1)
      {
        pEntry = SearchFastInstance(pProp->dwValue.GetAt(0),ENT_BMP,GRP_PNG_ICON);    
        if (pEntry) pSave->m_aRecorded.AddTail(*pEntry);
      }  
   
      pProp = Ex.FindProp(0x2A499F85);   // Query exemplar GUID
      if (pProp && pProp->dwValue.GetSize()>=1)
      {
        pEntry = SearchFastInstance(pProp->dwValue.GetAt(0),ENT_UI,NULL);    
        if (pEntry) pSave->m_aRecorded.AddTail(*pEntry);
      }
  }
  return 1;
}

