// DlgGroupPatch.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgGroupPatch.h"

#include "FrameFastPreview.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgGroupPatch dialog


CDlgGroupPatch::CDlgGroupPatch(CReaderDoc *pDoc, _entry *pEntry, CWnd* pParent /*=NULL*/)
	: CDialog(CDlgGroupPatch::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgGroupPatch)
	//}}AFX_DATA_INIT
  m_pDoc = pDoc;
  m_pEntry = pEntry;
}


void CDlgGroupPatch::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgGroupPatch)
	DDX_Control(pDX, TC_group, m_TC_group);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgGroupPatch, CDialog)
	//{{AFX_MSG_MAP(CDlgGroupPatch)
	ON_BN_CLICKED(BT_remove, OnRemove)
	ON_BN_CLICKED(BT_preview, OnPreview)
	ON_NOTIFY(NM_DBLCLK, TC_group, OnDblclkgroup)
	ON_BN_CLICKED(BT_parent, OnParent)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgGroupPatch message handlers

BOOL CDlgGroupPatch::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
  CSave	* pSave = m_pDoc->GetSave();
	if (!pSave) return TRUE;		

  m_TC_group.DeleteAllItems();

  if (!m_pEntry || (m_pEntry->flag != FLG_EQZB && m_pEntry->flag != FLG_CQZB))  
    AfxMessageBox("You must choose an exemplar/cohort file");       
  else
    AddGroupPatch(pSave,m_pEntry,TVI_ROOT);

   HTREEITEM hItem = m_TC_group.GetRootItem();
   if (hItem)
      m_TC_group.Expand(hItem,TVE_EXPAND);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CDlgGroupPatch::AddGroupPatch(CSave *pSave, _entry* pEntry,HTREEITEM hParent)
{  
  BOOL      bFound;
  DWORD     dwInstance;
  POSITION  pos;
  _examplar Ex,*pEx;
  _examplar_prop *pProp = NULL; 
  CString   csTxt;
  HTREEITEM hItem;
      
  Ex.ExemplarDecode(pEntry);

  csTxt.Format("%s (0x%08X)",Ex.csName,*(DWORD*)(pEntry->buffer+8));
  hItem = m_TC_group.InsertItem(TVIF_TEXT|TVIF_PARAM,csTxt,0,0,0,0,(long)pEntry,hParent,TVI_LAST);
  
  bFound = FALSE;
  pProp  = NULL;   
  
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
          AddGroupPatch(pSave,pEx->entry,hItem);
    }

    for (pos = pSave->m_aExemplar.GetHeadPosition(); pos;)
    {
      pEx = &pSave->m_aExemplar.GetNext(pos);
      if (pEx->dwParentCohort[0] == pEntry->GetType() && 
          pEx->dwParentCohort[1] == pEntry->GetGroup() && 
          pEx->dwParentCohort[2] == pEntry->GetInst()) 
          AddGroupPatch(pSave,pEx->entry,hItem);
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
      pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_EXEMP,NULL,FALSE,GRP_EXEMP_LOT);    
      if (!pEntry)
      {
         dwInstance += 0x10000000;      // == cohort family name
         pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_COHORT,NULL);
         if (pEntry)
         {
           for (POSITION pos2 = pSave->m_aExemplar.GetHeadPosition(); pos2;)
           {
              pEx = &pSave->m_aExemplar.GetNext(pos2);
              if (pEx->dwParentCohort[2] == dwInstance && pEx->dwParentCohort[0] == ENT_COHORT) 
              {
                 AddGroupPatch(pSave,pEx->entry,hItem);
              }             
           }   
         }      
      }
      else
      {
        Ex.ExemplarDecode(pEntry);  
        AddGroupPatch(pSave,Ex.entry,hItem);
      }
    }      
  }
  else
  {          
      pProp = Ex.FindProp(0x8A416A99); // User Visible Name
      if (pProp && pProp->dwValue.GetSize()>=3)
      {
        pEntry = NULL;
        if (m_pDoc->m_pLocalDat)        
          pEntry = m_pDoc->m_pLocalDat->FastSearchInstance(pProp->dwValue.GetAt(2),pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1));        
        if (!pEntry)
          pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(2),pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1));    
        if (pEntry) 
        {
          csTxt.Format("%s / %s (0x%08X)",GetNameFromDesc(0x8A416A99),GetPreview(pEntry->flag),*(DWORD*)(pEntry->buffer+8));
          m_TC_group.InsertItem(TVIF_TEXT|TVIF_PARAM,csTxt,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
        }       
      }

      pProp = Ex.FindProp(0xCA416AB5); // Description Key
      if (pProp && pProp->dwValue.GetSize()>=3)
      {
        if (m_pDoc->m_pLocalDat)        
          pEntry = m_pDoc->m_pLocalDat->FastSearchInstance(pProp->dwValue.GetAt(2),pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1));                
        if (!pEntry)
          pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(2),pProp->dwValue.GetAt(0),pProp->dwValue.GetAt(1));    
        if (pEntry) 
        {
          csTxt.Format("%s / %s (0x%08X)",GetNameFromDesc(0xCA416AB5),GetPreview(pEntry->flag),*(DWORD*)(pEntry->buffer+8));
          m_TC_group.InsertItem(TVIF_TEXT|TVIF_PARAM,csTxt,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
        }        
      }   

      pProp = Ex.FindProp(0xC9B93A56); // SFX,Default Plop Sound
      if (pProp && pProp->dwValue.GetSize()>=1)
      {        
        pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_TRK2,GRP_SFX);    
        if (pEntry) 
        {
          csTxt.Format("%s / %s (0x%08X)",GetNameFromDesc(0xC9B93A56),GetPreview(pEntry->flag),*(DWORD*)(pEntry->buffer+8));
          m_TC_group.InsertItem(TVIF_TEXT|TVIF_PARAM,csTxt,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
        }        
      } 

      pProp = Ex.FindProp(0x8A2602B8); // Item Icon Key
      if (pProp && pProp->dwValue.GetSize()>=1)
      {
         pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_BMP,GRP_PNG_ICON);    
        if (pEntry) 
        {
          csTxt.Format("%s / %s (0x%08X)",GetNameFromDesc(0x8A2602B8),GetPreview(pEntry->flag),*(DWORD*)(pEntry->buffer+8));
          m_TC_group.InsertItem(TVIF_TEXT|TVIF_PARAM,csTxt,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
        }        
      }  
   
      pProp = Ex.FindProp(0x2A499F85);   // Query exemplar GUID
      if (pProp && pProp->dwValue.GetSize()>=1)
      {
        pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_UI,NULL);    
        if (pEntry) 
        {
          csTxt.Format("%s / %s (0x%08X)",GetNameFromDesc(0x2A499F85),GetPreview(pEntry->flag),*(DWORD*)(pEntry->buffer+8));
          m_TC_group.InsertItem(TVIF_TEXT|TVIF_PARAM,csTxt,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
        }        
      }

      pProp = Ex.FindProp(0x2A57C516);   // Lot Resource Key
      if (pProp && pProp->dwValue.GetSize()>=1)
      {
        pEntry = m_pDoc->SearchFastInstance(pProp->dwValue.GetAt(0),ENT_EXEMP,NULL);    
        if (pEntry) 
        {
          csTxt.Format("%s / %s (0x%08X)",GetNameFromDesc(0x2A57C516),GetPreview(pEntry->flag),*(DWORD*)(pEntry->buffer+8));
          m_TC_group.InsertItem(TVIF_TEXT|TVIF_PARAM,csTxt,0,0,0,0,(long)pEntry,hItem,TVI_LAST);
        }        
      }

      
  }

  m_TC_group.Expand(hItem,TVE_EXPAND);
  return 1;
}

void CDlgGroupPatch::OnRemove() 
{
	 HTREEITEM hItem = m_TC_group.GetSelectedItem();
   if (!hItem) return;
   
   if (AfxMessageBox("Do you want to remove this entry and its children from the 'Group Add to patch' ?",MB_YESNO) == IDNO)
     return;

   m_TC_group.DeleteItem(hItem);
}

void CDlgGroupPatch::OnPreview() 
{
	 HTREEITEM hItem = m_TC_group.GetSelectedItem();
   if (!hItem) return;
  
   _entry *pEntry = (_entry*)m_TC_group.GetItemData(hItem);  
   if (pEntry)
   {
      CFrameFastPreview *pPreview = new CFrameFastPreview(m_pDoc,pEntry,this);
      pPreview->Show();  
   }
}

void CDlgGroupPatch::OnDblclkgroup(NMHDR* pNMHDR, LRESULT* pResult) 
{
	OnPreview();	
	*pResult = 0;
}

void CDlgGroupPatch::ParseTree(CSave	* pSave,HTREEITEM htiBranch)
{
  HTREEITEM hChild;
    
  _entry *pEntry = (_entry*)m_TC_group.GetItemData(htiBranch);  
  if (pEntry) pSave->m_aRecorded.AddTail(*pEntry);
  
  hChild = m_TC_group.GetChildItem(htiBranch);
  while( hChild != NULL)
  {      
      ParseTree(pSave,hChild);  
      hChild = m_TC_group.GetNextSiblingItem( hChild );
  }
}

void CDlgGroupPatch::OnParent() 
{  
   _entry *pEntry = m_pEntry;
   if (!pEntry) return;

   CSave	* pSave = m_pDoc->GetSave();
	 if (!pSave) return;		
   
   POSITION pos;
   BOOL  bFound;
   DWORD dwInstance;
   _examplar Ex,Cohort;   
   _examplar_prop *pProp = NULL; 
   Ex.ExemplarDecode(pEntry);
   
   bFound = FALSE;
   pEntry = m_pDoc->SearchFastInstance(Ex.dwParentCohort[2],Ex.dwParentCohort[0],Ex.dwParentCohort[1]);    
   if (pEntry)
   {
     Cohort.ExemplarDecode(pEntry);
     pProp = Cohort.FindProp(0x27812870);     
     bFound = pProp!=NULL;
   }
   for (pos = Ex.aExamplar.GetHeadPosition(); pos && !bFound;)
   {
     pProp = &Ex.aExamplar.GetNext(pos);
     if (pProp->dwDesc >= 0x88EDC900 && pProp->dwDesc < 0x88EDCDFF && pProp->dwValue.GetSize()>=12)    
         bFound = (pProp->dwValue.GetAt(0) == 0);              
   }    
   if (bFound && pProp)
   {
      dwInstance = pProp->dwValue.GetAt(pProp->dwValue.GetSize()-1);
      pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_EXEMP,NULL,FALSE,GRP_EXEMP_LOT);    
      if (!pEntry)
      {
         dwInstance += 0x10000000;      // == cohort family name
         pEntry = m_pDoc->SearchFastInstance(dwInstance,ENT_COHORT,NULL);
         if (!pEntry) return;
      
         m_TC_group.DeleteAllItems();
      
         m_pEntry = pEntry;
         AddGroupPatch(pSave,m_pEntry,TVI_ROOT);
         HTREEITEM hItem = m_TC_group.GetRootItem();
         if (hItem) m_TC_group.Expand(hItem,TVE_EXPAND);
      }
   }    
}


void CDlgGroupPatch::OnOK() 
{    
  CSave	* pSave = m_pDoc->GetSave();
  if (pSave)
    ParseTree(pSave,m_TC_group.GetRootItem());
  
	CDialog::OnOK();
}

void CDlgGroupPatch::OnCancel() 
{
  if (AfxMessageBox("The files will NOT add to patch. Are you sure ?",MB_YESNO)==IDNO)
    return;
	CDialog::OnCancel();
}

