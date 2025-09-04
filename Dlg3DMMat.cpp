// Dlg3DMMat.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "s3d_ext.h"
#include "DlgChangeInstance.h"
#include "Dlg3DMMat.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlg3DMMat dialog


CDlg3DMMat::CDlg3DMMat(long *pS3D, CWnd* pParent,CReaderDoc*pDoc,_entry * pEntry)
	: CDlgScrollable(CDlg3DMMat::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlg3DMMat)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pSel     = NULL;
  m_iBlock   = -1;
  m_iID      = 0;
  m_pDoc     = pDoc;
  m_pS3D     = pS3D;
  m_pEntry   = pEntry;   
  Create(CDlg3DMMat::IDD,pParent);
}


void CDlg3DMMat::DoDataExchange(CDataExchange* pDX)
{
	CDlgScrollable::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlg3DMMat)
	DDX_Control(pDX, CB_texturing, m_CB_texturing);
	DDX_Control(pDX, CB_framebuffer, m_CB_framebuffer);
	DDX_Control(pDX, CB_depth_test, m_CB_depth_test);
	DDX_Control(pDX, CB_backface, m_CB_backface);
	DDX_Control(pDX, CB_alpha_test, m_CB_alpha_test);
	DDX_Control(pDX, CB_wrap_mode_t, m_CB_wrap_mode_t);
	DDX_Control(pDX, CB_wrap_mode_s, m_CB_wrap_mode_s);
	DDX_Control(pDX, CB_min_filter, m_CB_min_filter);
	DDX_Control(pDX, CB_mag_filter, m_CB_mag_filter);
	DDX_Control(pDX, CB_src_blend, m_CB_src_blend);
	DDX_Control(pDX, CB_dest_blend, m_CB_dest_blend);
	DDX_Control(pDX, CB_depth_func, m_CB_depth_func);
	DDX_Control(pDX, CB_alpha_func, m_CB_alpha_func);
	DDX_Control(pDX, ST_t, m_ST_t);
	DDX_Control(pDX, ED_type, m_ED_type);
	DDX_Control(pDX, ED_instance, m_ED_instance);
	DDX_Control(pDX, ED_group, m_ED_group);	
  DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlg3DMMat, CDlgScrollable)
	//{{AFX_MSG_MAP(CDlg3DMMat) 
	ON_WM_CONTEXTMENU()
	ON_COMMAND(ID_MENU_REPLACETEXTURE, OnMenuReplaceTexture)
	ON_COMMAND(ID_MENU_ADDTEXTURE_EXT, OnMenuAddTextureExtFile)	
  ON_COMMAND(ID_MENU_ADDTEXTURE, OnMenuAddTexture)	
	ON_BN_CLICKED(CB_alpha_test, OnChanged)
	ON_BN_CLICKED(CB_backface, OnChanged)
	ON_BN_CLICKED(CB_depth_test, OnChanged)
	ON_BN_CLICKED(CB_framebuffer, OnChanged)
	ON_BN_CLICKED(CB_texturing, OnChanged)
	ON_CBN_SELCHANGE(CB_alpha_func, OnChanged)
	ON_CBN_SELCHANGE(CB_depth_func, OnChanged)
	ON_CBN_SELCHANGE(CB_dest_blend, OnChanged)
	ON_CBN_SELCHANGE(CB_mag_filter, OnChanged)
	ON_CBN_SELCHANGE(CB_min_filter, OnChanged)
	ON_CBN_SELCHANGE(CB_src_blend, OnChanged)
	ON_CBN_SELCHANGE(CB_wrap_mode_s, OnChanged)
	ON_CBN_SELCHANGE(CB_wrap_mode_t, OnChanged)	
	//}}AFX_MSG_MAP
  ON_NOTIFY(GVN_SELCHANGED, FG_grid, OnGridSelChanged)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlg3DMMat message handlers
BOOL CDlg3DMMat::OnInitDialog() 
{
	CDlgScrollable::OnInitDialog();  
       
  m_CB_alpha_func.SetItemData(m_CB_alpha_func.AddString("never"),0);
  m_CB_alpha_func.SetItemData(m_CB_alpha_func.AddString("less than"),1);
  m_CB_alpha_func.SetItemData(m_CB_alpha_func.AddString("equal"),2);
  m_CB_alpha_func.SetItemData(m_CB_alpha_func.AddString("less than or equal"),3);
  m_CB_alpha_func.SetItemData(m_CB_alpha_func.AddString("greater"),4);
  m_CB_alpha_func.SetItemData(m_CB_alpha_func.AddString("not equal"),5);
  m_CB_alpha_func.SetItemData(m_CB_alpha_func.AddString("greater than or equal"),6);
  m_CB_alpha_func.SetItemData(m_CB_alpha_func.AddString("always"),7);

  m_CB_depth_func.SetItemData(m_CB_depth_func.AddString("never"),0);
  m_CB_depth_func.SetItemData(m_CB_depth_func.AddString("less than"),1);
  m_CB_depth_func.SetItemData(m_CB_depth_func.AddString("equal"),2);
  m_CB_depth_func.SetItemData(m_CB_depth_func.AddString("less than or equal"),3);
  m_CB_depth_func.SetItemData(m_CB_depth_func.AddString("greater"),4);
  m_CB_depth_func.SetItemData(m_CB_depth_func.AddString("not equal"),5);
  m_CB_depth_func.SetItemData(m_CB_depth_func.AddString("greater than or equal"),6);
  m_CB_depth_func.SetItemData(m_CB_depth_func.AddString("always"),7);

  m_CB_src_blend.SetItemData(m_CB_src_blend.AddString("zero"),0);
  m_CB_src_blend.SetItemData(m_CB_src_blend.AddString("one"),1);
  m_CB_src_blend.SetItemData(m_CB_src_blend.AddString("source color (dest only)"),2);
  m_CB_src_blend.SetItemData(m_CB_src_blend.AddString("one minus source color (dest only)"),3);
  m_CB_src_blend.SetItemData(m_CB_src_blend.AddString("source alpha"),4);
  m_CB_src_blend.SetItemData(m_CB_src_blend.AddString("one minus source alpha"),5);
  m_CB_src_blend.SetItemData(m_CB_src_blend.AddString("destination color (src only)"),8);
  m_CB_src_blend.SetItemData(m_CB_src_blend.AddString("one minus destination color (src only)"),9);
  
  m_CB_dest_blend.SetItemData(m_CB_dest_blend.AddString("zero"),0);
  m_CB_dest_blend.SetItemData(m_CB_dest_blend.AddString("one"),1);
  m_CB_dest_blend.SetItemData(m_CB_dest_blend.AddString("source color (dest only)"),2);
  m_CB_dest_blend.SetItemData(m_CB_dest_blend.AddString("one minus source color (dest only)"),3);
  m_CB_dest_blend.SetItemData(m_CB_dest_blend.AddString("source alpha"),4);
  m_CB_dest_blend.SetItemData(m_CB_dest_blend.AddString("one minus source alpha"),5);
  m_CB_dest_blend.SetItemData(m_CB_dest_blend.AddString("destination color (src only)"),8);
  m_CB_dest_blend.SetItemData(m_CB_dest_blend.AddString("one minus destination color (src only)"),9);
 
  m_CB_wrap_mode_s.SetItemData(m_CB_wrap_mode_s.AddString("clamb"),2);
  m_CB_wrap_mode_s.SetItemData(m_CB_wrap_mode_s.AddString("repeat"),3);
  m_CB_wrap_mode_t.SetItemData(m_CB_wrap_mode_t.AddString("clamb"),2);
  m_CB_wrap_mode_t.SetItemData(m_CB_wrap_mode_t.AddString("repeat"),3);

  m_CB_mag_filter.SetItemData(m_CB_mag_filter.AddString("nearest"),0);
  m_CB_mag_filter.SetItemData(m_CB_mag_filter.AddString("bilinear"),1);

  m_CB_min_filter.SetItemData(m_CB_min_filter.AddString("nearest , no mipmapping"),0);
  m_CB_min_filter.SetItemData(m_CB_min_filter.AddString("bilinear, no mipmapping"),1);
  m_CB_min_filter.SetItemData(m_CB_min_filter.AddString("nearest mipmap nearest"),2);
  m_CB_min_filter.SetItemData(m_CB_min_filter.AddString("linear mipmap nearest (bilinear with mipmapping)"),3);
  m_CB_min_filter.SetItemData(m_CB_min_filter.AddString("nearest mipmap linear"),4);
  m_CB_min_filter.SetItemData(m_CB_min_filter.AddString("linear mipmap linear (trilinear)"),5);
  
  _s3d_block  Block;
  long lCount = GetBlocksCount(*m_pS3D,4);
  for (int iX = 0; iX < lCount; iX++)
  {
     GetBlocksT(*m_pS3D,iX,&Block,4);
     m_aBlock.AddTail(Block);
  }
  m_iID      = 0;
  m_pSel     = NULL;
  m_iBlock   = -1;  

  Display();

  return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlg3DMMat::OnActivatePage (int nIndex) 
{ 
   _s3d_block  Block;
   m_aBlock.RemoveAll();
  long lCount = GetBlocksCount(*m_pS3D,4);
  for (int iX = 0; iX < lCount; iX++)
  {
     GetBlocksT(*m_pS3D,iX,&Block,4);
     m_aBlock.AddTail(Block);
  }
  m_iID      = 0;
  m_pSel     = NULL;
  m_iBlock   = -1;  

  Display();
}



void CDlg3DMMat::Display()
{
  CString csTmp;  
  int      iX,iY,iLine;
  POSITION pos,oldPos,pos2;

  _s3d_block  *pBlock;
  _s3d_material *pMaterial;
  _s3d_material_elem *pTexture;

  m_Grid.DeleteAllItems();

  m_Grid.SetColumnCount(3);
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetItemText(0,0, "Group"); 
  m_Grid.SetItemText(0,1, "Material name");  
  m_Grid.SetItemText(0,2, "Material id");  
  m_Grid.SetItemData(0,0,0);
  m_Grid.SetItemData(0,1,0);
  m_Grid.SetItemData(0,2,0);

  CRect rRect;
  m_Grid.GetClientRect(rRect);  
  int nInterval = rRect.Width()/7;
  m_Grid.SetColumnWidth(0,nInterval);
  m_Grid.SetColumnWidth(1,nInterval*3);
  m_Grid.SetColumnWidth(2,nInterval*3);


  for (pos = m_aBlock.GetHeadPosition(),iX = 0; pos;  iX++)
  {
     oldPos = pos;
     pBlock = &m_aBlock.GetNext(pos);          
     pMaterial = &pBlock->material_block;

     if (pMaterial->material.GetCount()==0)
     {
        csTmp.Format("%d",iX);
        iLine = m_Grid.InsertRow(csTmp);  
        m_Grid.SetItemText(iLine,1,"<no texture>");
        m_Grid.SetItemData(iLine,0,0);
        m_Grid.SetItemData(iLine,1,0);
        m_Grid.SetItemData(iLine,2,0);
     }

     for (pos2 = pMaterial->material.GetHeadPosition(),iY=0; pos2;iY++)
     {
       pTexture = &pMaterial->material.GetNext(pos2);   
       
       csTmp.Format("%d",iX);
       iLine = m_Grid.InsertRow(csTmp);    
                  
       csTmp = pTexture->name;       
       m_Grid.SetItemText(iLine,1,csTmp);
       csTmp.Format("0x%08x",pTexture->id);    
       m_Grid.SetItemText(iLine,2,csTmp);
       
       m_Grid.SetItemData(iLine,0,iX);
       m_Grid.SetItemData(iLine,1,iY);
       m_Grid.SetItemData(iLine,2,pTexture->id);
     }     
  }	

  for (int iCol = 0; iCol < m_Grid.GetColumnCount(); iCol++)
    for (int iRow = 0; iRow < m_Grid.GetRowCount(); iRow++)
      m_Grid.SetItemState(iRow,iCol, m_Grid.GetItemState(iRow,iCol) | GVIS_READONLY);  

  EnableControl();
}


void CDlg3DMMat::EnableControl()
{
  CCellID Cell = m_Grid.GetFocusCell();
  BOOL bEnable =  (Cell.row != -1);
 
  m_CB_alpha_test.EnableWindow(bEnable);
  m_CB_depth_test.EnableWindow(bEnable);
  m_CB_backface.EnableWindow(bEnable);
  m_CB_framebuffer.EnableWindow(bEnable);
  m_CB_texturing.EnableWindow(bEnable);
  m_CB_alpha_func.EnableWindow(bEnable);
  m_CB_depth_func.EnableWindow(bEnable);
  m_CB_src_blend.EnableWindow(bEnable);
  m_CB_dest_blend.EnableWindow(bEnable);
  m_CB_wrap_mode_s.EnableWindow(bEnable);
  m_CB_wrap_mode_t.EnableWindow(bEnable);
  m_CB_mag_filter.EnableWindow(bEnable);
  m_CB_min_filter.EnableWindow(bEnable);
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

void CDlg3DMMat::OnGridSelChanged(NMHDR *pNotifyStruct, LRESULT* pResult )
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;    
	*pResult = 0;

  OnSelchangeFsh();
} 


void CDlg3DMMat::OnSelchangeFsh() 
{
  CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return;
  POSITION pos;
  int iX;

  EnableControl();
	
  CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;
  m_iID         = m_Grid.GetItemData(Cell.row,2);  
  int iBlock      = m_Grid.GetItemData(Cell.row,0);                                 		  
  int iMat        = m_Grid.GetItemData(Cell.row,1);                                 		

  m_pSel = NULL;
  _s3d_material_elem *pTexture=NULL;
  _s3d_block  *pBlock = NULL;
  BOOL bFound = FALSE;
  for (pos = m_aBlock.GetHeadPosition(),iX = 0; pos && !bFound;  iX++)
  {     
     pBlock = &m_aBlock.GetNext(pos);          
     bFound = (iX == iBlock);       
  }
  if (!bFound ||!pBlock) return;		
  
  m_iBlock = iBlock;
  m_pSel = pBlock;
  CString csTmp;
	_entry		 *pEntry;		
	pEntry = m_pDoc->SearchFastInstance(m_iID,ENT_FSH,GRP_FSH);
  if (!pEntry)
    pEntry = m_pDoc->SearchFastInstance(m_iID,ENT_FSH,NULL);

  m_ED_type.SetWindowText("");
  m_ED_group.SetWindowText("");
  m_ED_instance.SetWindowText("");

	if (pEntry)
	{
		ULONG iSize;
		unsigned char * pBuffer;
    pEntry->GetFile((char**)&pBuffer,&iSize);

    csTmp.Format("0x%08x",pEntry->GetType());
    m_ED_type.SetWindowText(csTmp);
    csTmp.Format("0x%08x",pEntry->GetGroup());
    m_ED_group.SetWindowText(csTmp);
    csTmp.Format("0x%08x",pEntry->GetInst());
    m_ED_instance.SetWindowText(csTmp);
  }  
    
    m_CB_alpha_test.SetCheck(pBlock->material_block.flags & 0x01);
    m_CB_depth_test.SetCheck(pBlock->material_block.flags & 0x02);
    m_CB_backface.SetCheck(pBlock->material_block.flags & 0x08);
    m_CB_framebuffer.SetCheck(pBlock->material_block.flags & 0x10);    
    m_CB_texturing.SetCheck(pBlock->material_block.flags & 0x20);
    
    m_CB_alpha_func.SetCurSel(pBlock->material_block.alphaFunc);
    m_CB_depth_func.SetCurSel(pBlock->material_block.depthFunc);
    
    switch (pBlock->material_block.dstBlendFactor)
    {
      case 0:   m_CB_dest_blend.SetCurSel(0); break;
      case 1:   m_CB_dest_blend.SetCurSel(1); break;
      case 2:   m_CB_dest_blend.SetCurSel(2); break;
      case 3:   m_CB_dest_blend.SetCurSel(3); break;
      case 4:   m_CB_dest_blend.SetCurSel(4); break;
      case 5:   m_CB_dest_blend.SetCurSel(5); break;
      case 8:   m_CB_dest_blend.SetCurSel(6); break;
      case 9:   m_CB_dest_blend.SetCurSel(7); break;
    }
     switch (pBlock->material_block.srcBlendFactor)
    {
      case 0:   m_CB_src_blend.SetCurSel(0); break;
      case 1:   m_CB_src_blend.SetCurSel(1); break;
      case 2:   m_CB_src_blend.SetCurSel(2); break;
      case 3:   m_CB_src_blend.SetCurSel(3); break;
      case 4:   m_CB_src_blend.SetCurSel(4); break;
      case 5:   m_CB_src_blend.SetCurSel(5); break;
      case 8:   m_CB_src_blend.SetCurSel(6); break;
      case 9:   m_CB_src_blend.SetCurSel(7); break;
    }

    for (pos = pBlock->material_block.material.GetHeadPosition(),iX = 0,bFound = FALSE; pos && !bFound;  iX++)
    {     
      pTexture = &pBlock->material_block.material.GetNext(pos);          
      bFound = (iX == iMat);       
    }   
    if (bFound && pTexture)
    {
      switch (pTexture->wrapModeS)
      {
        case 2: m_CB_wrap_mode_s.SetCurSel(0); break;
        case 3: m_CB_wrap_mode_s.SetCurSel(1); break;
      }
      switch (pTexture->wrapModeT)
      {
        case 2: m_CB_wrap_mode_t.SetCurSel(0); break;
        case 3: m_CB_wrap_mode_t.SetCurSel(1); break;
      }
      m_CB_mag_filter.SetCurSel(pTexture->magFilter);
      m_CB_min_filter.SetCurSel(pTexture->minFilter);   
    }					    		

  GetParent()->SendMessage(WM_USER_DISPLAY,(long)m_pSel,0);
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

static char BASED_CODE szFilter[] = "FSH Files (*.fsh)|*.fsh|All Files (*.*)|*.*||";

void CDlg3DMMat::SaveTexture()
{
  CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return;

  try
  {
  	 CCellID Cell = m_Grid.GetFocusCell();
     if (Cell.row == -1) return;

     int iID      = m_Grid.GetItemData(Cell.row,2);
   
  	_entry		 *pEntry;  		
  	pEntry = m_pDoc->SearchFastInstance(iID,ENT_FSH,GRP_FSH);
    if (!pEntry)
      pEntry = m_pDoc->SearchFastInstance(iID,ENT_FSH,NULL);
   
  
    if (pEntry)
  	{
  		ULONG iSize;
  		unsigned char * pBuffer;
      pEntry->GetFile((char**)&pBuffer,&iSize);
  				      
      CXFileDialog Dlg(FALSE,"fsh",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
      if (Dlg.DoModal()==IDOK) 
      {                     
        CFile File;	
  		  File.Open(Dlg.GetPathName(),CFile::modeCreate|CFile::modeWrite);
  		  File.Write(pBuffer,iSize);
  		  File.Close();			
      }			
  	}  		
  }
  catch (...)
  {
    AfxMessageBox("An exception occured while saving the texture");
  }
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CDlg3DMMat::OnMenuReplaceTexture() 
{
  CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return;                                  
  
  CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;
  int iID      = m_Grid.GetItemData(Cell.row,2);                                 		
          
	_entry		 *pEntry;  		  	
	pEntry = m_pDoc->SearchFastInstance(iID,ENT_FSH,GRP_FSH,TRUE);
	if (pEntry)
	{      
      CXFileDialog Dlg(TRUE,"fsh",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
      if (Dlg.DoModal()==IDOK) 
      {        
        char * pBuffer;
        int    iSize;

        CFile File;	
			  File.Open(Dlg.GetPathName(),CFile::modeRead);
        iSize = File.GetLength();
        pBuffer = new char [iSize];
			  File.Read(pBuffer,iSize);
			  File.Close();			
        pSave->UpdateInput((unsigned char*)pBuffer,iSize,pEntry);
        delete []pBuffer;
        OnSelchangeFsh();
      }			
	}
  else
      AfxMessageBox("The texture is not in this  file");	
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CDlg3DMMat::DelTexture()
{
  CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return;                                  
  POSITION pos,oldPos;
  _s3d_block  *pBlock = NULL;
  int iX;
  
  CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;
  int iBlock      = m_Grid.GetItemData(Cell.row,0);                                 		
  int iMat        = m_Grid.GetItemData(Cell.row,1);                                 		
   
  BOOL bFound = FALSE;
  for (pos = m_aBlock.GetHeadPosition(),iX = 0; pos && !bFound;  iX++)
  {     
     pBlock = &m_aBlock.GetNext(pos);          
     bFound = (iX == iBlock);       
  }
  if (!bFound ||!pBlock) return;		
  if (AfxMessageBox("Are you sure ?",MB_YESNO) == IDYES)
  {
      if (pBlock->material_block.material.GetCount()==1)      
         pBlock->material_block.material.RemoveAll();              
      else
      {            
        oldPos = NULL;
        for (pos = pBlock->material_block.material.GetHeadPosition(),iX = 0,bFound = FALSE; pos && !bFound;  iX++)
        {     
          oldPos = pos;
          pBlock->material_block.material.GetNext(pos);          
          bFound = (iX == iMat);      
        }
        if (bFound && oldPos)
          pBlock->material_block.material.RemoveAt(oldPos);
      }
      SetBlocksT(*m_pS3D,iBlock,pBlock,4);

      Display();
      OnSelchangeFsh();  

      GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);
      GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,1);     
      Invalidate();
	}		
}
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CDlg3DMMat::OnChangeTGI() 
{
  CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return;                                  
  POSITION pos;
  _s3d_block  *pBlock = NULL;
  _s3d_material_elem *pTexture = NULL;
  _s3d_material_elem Texture;
  int iX;
  
  CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;
  int iBlock      = m_Grid.GetItemData(Cell.row,0);                                 		
  int iMat        = m_Grid.GetItemData(Cell.row,1);                                 		
  int iID         = m_Grid.GetItemData(Cell.row,2);                                 		
   
  BOOL bFound = FALSE;
  for (pos = m_aBlock.GetHeadPosition(),iX = 0; pos && !bFound;  iX++)
  {     
     pBlock = &m_aBlock.GetNext(pos);          
     bFound = (iX == iBlock);       
  }
  if (!bFound ||!pBlock) return;		
  
  for (pos = pBlock->material_block.material.GetHeadPosition(),iX = 0,bFound = FALSE; pos && !bFound;  iX++)
  {     
    pTexture = &pBlock->material_block.material.GetNext(pos);          
    bFound = (iX == iMat);       
  }   
  if (!bFound)
  {
    while (iX <= iMat)
    {
       Texture.id = 0;
       Texture.name.Empty();
       pBlock->material_block.material.AddTail(Texture);
       iX++;
    }
    pTexture = &pBlock->material_block.material.GetTail();
  }

  CDlgChangeInstance dlg(iID,pTexture->name);
  if (dlg.DoModal()==IDOK)
  {     
        pTexture->id = dlg.m_dwInstance;
        pTexture->name = dlg.m_csName;
  }  
  SetBlocksT(*m_pS3D,iBlock,pBlock,4);

  Display();
  OnSelchangeFsh(); 
  GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);
  GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,1);     
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CDlg3DMMat::OnMenuAddTextureExtFile() 
{	
  CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return;   
  
   POSITION pos;
  _s3d_block  *pBlock = NULL;
  _s3d_material_elem Texture;
  int iX;
  
   CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;
  int iBlock      = m_Grid.GetItemData(Cell.row,0);                                 		
  int iMat        = m_Grid.GetItemData(Cell.row,1);                                 		
   
  BOOL bFound = FALSE;
  for (pos = m_aBlock.GetHeadPosition(),iX = 0; pos && !bFound;  iX++)
  {     
     pBlock = &m_aBlock.GetNext(pos);          
     bFound = (iX == iBlock);       
  }
  if (!bFound ||!pBlock) return;	

  DWORD dwInstance = 0;
  CDlgChangeInstance dlg(0,"");
  if (dlg.DoModal()==IDOK)
  {
     CXFileDialog Dlg(TRUE,"fsh",NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
     if (Dlg.DoModal()==IDOK) 
     {     
       pSave->AddFile(Dlg.GetPathName(),NULL,TRUE,ENT_FSH,GRP_FSH,dwInstance,TRUE);
       
       Texture.id = dlg.m_dwInstance;
       Texture.name = dlg.m_csName;
       pBlock->material_block.material.AddTail(Texture);
       SetBlocksT(*m_pS3D,iBlock,pBlock,4);
                         
       pSave->ReIndex();
       GetParentFrame()->SendMessage(WM_USER_FILTER,1,0);	
     }
  }  
}
       
void CDlg3DMMat::OnMenuAddTexture()
{
  CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return;      
  
  _s3d_block Block;
  long lCount = GetBlocksCount(*m_pS3D,4);

  _s3d_material_elem Texture;
  Block.material_block.material.AddTail(Texture);  
 
  SetBlocksT(*m_pS3D,lCount,&Block,4);

   OnActivatePage(0);   
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

void CDlg3DMMat::OnContextMenu(CWnd* pWnd, CPoint point) 
{
	GetCursorPos(&point);   
  
	CMenu Menu;		
	Menu.LoadMenu(IDR_3DM_MATS);
	
  
	CMenu* popup = Menu.GetSubMenu(0);
  long lRet = popup->TrackPopupMenu(TPM_LEFTALIGN|TPM_RETURNCMD , point.x, point.y, this, NULL); 
  switch (lRet)
  {
    case ID_MENU_ADDTEXTURE : OnMenuAddTexture(); break;
    case ID_MENU_ADDTEXTURE_EXT : OnMenuAddTextureExtFile(); break;
    case ID_MENU_REPLACETEXTURE: OnMenuReplaceTexture(); break;
    case ID_MENU_SAVETEXTURE : SaveTexture(); break;    
    case ID_MENU_DELETETEXTURE : DelTexture(); break;
    case ID_MENU_CHANGETGI : OnChangeTGI(); break;    
    case ID_MENU_FILE_SYNC :
      {
            CSave	* pSave = m_pDoc->GetSave();		
          	if (!pSave) return;
                    	
            POSITION pos;

             CCellID Cell = m_Grid.GetFocusCell();
             if (Cell.row == -1) return;
             int iID      = m_Grid.GetItemData(Cell.row,2);                                 		
          	 _entry *pEntry = m_pDoc->SearchFastInstance(iID,ENT_FSH,GRP_FSH);
             if (!pEntry)
                 pEntry = m_pDoc->SearchFastInstance(iID,ENT_FSH,NULL);   
          	 if (pEntry)
             {
                pos = pSave->GetPos(pEntry);
                if (pos)
                {
                  CFrameWnd *pWnd = GetParentFrame();
		              pWnd->SendMessage(WM_USER_SELENTRY,1,(long)pos);		 
                }
              }            
      }
      break;
  }
}


void CDlg3DMMat::OnChanged() 
{	
   int iSel;
    CSave	* pSave = m_pDoc->GetSave();		
  	if (!pSave) return;                                  
    POSITION pos;
    _s3d_block  *pBlock = NULL;
    _s3d_material_elem *pTexture;
    int iX;
    
    CCellID Cell = m_Grid.GetFocusCell();
    if (Cell.row == -1) return;
    int iBlock      = m_Grid.GetItemData(Cell.row,0);                                 		
    int iMat        = m_Grid.GetItemData(Cell.row,1);                                 		
    int iID         = m_Grid.GetItemData(Cell.row,2);                                 		
     
    BOOL bFound = FALSE;
    for (pos = m_aBlock.GetHeadPosition(),iX = 0; pos && !bFound;  iX++)
    {     
       pBlock = &m_aBlock.GetNext(pos);          
       bFound = (iX == iBlock);       
    }
    if (!bFound ||!pBlock) return;		
    
    for (pos = pBlock->material_block.material.GetHeadPosition(),iX = 0,bFound = FALSE; pos && !bFound;  iX++)
    {     
      pTexture = &pBlock->material_block.material.GetNext(pos);          
      bFound = (iX == iMat);       
    }   
    if (bFound && pTexture)
    {
      pBlock->material_block.flags = 0;
   	  pBlock->material_block.flags |= m_CB_alpha_test.GetCheck()?0x01:0;
      pBlock->material_block.flags |= m_CB_depth_test.GetCheck()?0x02:0;
      pBlock->material_block.flags |= m_CB_backface.GetCheck()?0x08:0;
      pBlock->material_block.flags |= m_CB_framebuffer.GetCheck()?0x10:0;
      pBlock->material_block.flags |= m_CB_texturing.GetCheck()?0x20:0;
      
      iSel = m_CB_alpha_func.GetCurSel();
      if (iSel != LB_ERR)   pBlock->material_block.alphaFunc = m_CB_alpha_func.GetItemData(iSel);
      iSel = m_CB_depth_func.GetCurSel();
      if (iSel != LB_ERR)   pBlock->material_block.depthFunc = m_CB_depth_func.GetItemData(iSel);      

      iSel = m_CB_dest_blend.GetCurSel();
      if (iSel != LB_ERR)   pBlock->material_block.dstBlendFactor = m_CB_dest_blend.GetItemData(iSel);   
      iSel = m_CB_src_blend.GetCurSel();
      if (iSel != LB_ERR)   pBlock->material_block.srcBlendFactor = m_CB_src_blend.GetItemData(iSel);   

      iSel = m_CB_wrap_mode_s.GetCurSel();
      if (iSel != LB_ERR)   pTexture->wrapModeS = m_CB_wrap_mode_s.GetItemData(iSel);   
      iSel = m_CB_wrap_mode_t.GetCurSel();
      if (iSel != LB_ERR)   pTexture->wrapModeT = m_CB_wrap_mode_t.GetItemData(iSel);   

      iSel = m_CB_mag_filter.GetCurSel();
      if (iSel != LB_ERR)   pTexture->magFilter = m_CB_mag_filter.GetItemData(iSel);   
      iSel = m_CB_min_filter.GetCurSel();
      if (iSel != LB_ERR)   pTexture->minFilter = m_CB_min_filter.GetItemData(iSel);   
    } 
    SetBlocksT(*m_pS3D,iBlock,pBlock,4);

}

////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////
