// Tab3DMAnim.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "s3d_ext.h"
#include "Tab3DMAnim.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTab3DMAnim dialog


CTab3DMAnim::CTab3DMAnim(long *pS3D, CWnd* pParent,CReaderDoc*pDoc,_entry * pEntry)
	: CTabPageSSL(CTab3DMAnim::IDD,pParent)
{
	//{{AFX_DATA_INIT(CTab3DMAnim)
	//}}AFX_DATA_INIT
	m_pDoc     = pDoc;
  m_pS3D     = pS3D;
  m_pEntry   = pEntry;    
}


void CTab3DMAnim::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTab3DMAnim)
	DDX_Control(pDX, ED_rate, m_ED_rate);
	DDX_Control(pDX, ED_displacement, m_ED_displacement);
	DDX_Control(pDX, CB_mode, m_CB_mode);
	DDX_Control(pDX, ED_frame, m_ED_frame);	
  DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTab3DMAnim, CTabPageSSL)
	//{{AFX_MSG_MAP(CTab3DMAnim)
  ON_WM_SIZE()			
	ON_WM_CONTEXTMENU()
	ON_CBN_SELCHANGE(CB_mode, OnChanged)
	ON_EN_KILLFOCUS(ED_rate, OnChanged)
  ON_EN_KILLFOCUS(ED_displacement, OnChanged)
	ON_EN_KILLFOCUS(ED_frame, OnKillfocusframe)
	//}}AFX_MSG_MAP
  ON_NOTIFY(GVN_ENDLABELEDIT, FG_grid, OnGridEndEdit)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTab3DMAnim message handlers

BOOL CTab3DMAnim::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();
 
  GetAnim(*m_pS3D,&Info);

  m_CB_mode.SetItemData(m_CB_mode.AddString("ping-pong"),1);
  m_CB_mode.SetItemData(m_CB_mode.AddString("one-shot"),2);
  m_CB_mode.SetItemData(m_CB_mode.AddString("loop"),3);

  Display();
  
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CTab3DMAnim::OnActivatePage (int nIndex) 
{
   GetAnim(*m_pS3D,&Info);
   Display();
}

void CTab3DMAnim::Display()
{
	CString			    csTmp;	
  int             iRow;
  POSITION        pos,oldPos,pos2,oldPos2;
 
	m_Grid.DeleteAllItems();  

	
  csTmp.Format("%d",Info.frameCount);
  m_ED_frame.SetWindowText(csTmp);
  csTmp.Format("%d",Info.frameRate);
  m_ED_rate.SetWindowText(csTmp);
  m_CB_mode.SetCurSel(Info.animMode-1);

  long lFormat = MakeFloatFormat(0,0,1,0,4);
  csTmp = ConvertFloatToString(Info.displacement,lFormat);
  m_ED_displacement.SetWindowText(csTmp);
  
  m_Grid.SetColumnCount(6);
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetItemText(0,0, "Name"); 
  m_Grid.SetItemText(0,1, "Flags"); 
  m_Grid.SetItemText(0,2, "vertex block"); 
  m_Grid.SetItemText(0,3, "index block"); 
  m_Grid.SetItemText(0,4, "prim block"); 
  m_Grid.SetItemText(0,5, "mat block"); 
  m_Grid.SetItemData(0,0,0);
	
  _s3d_animation_mesh *pMesh;
  _s3d_animation_mesh_frame *pFrame;
	for (pos = Info.meshes.GetHeadPosition(); pos;)
  {
      oldPos = pos;
      pMesh = &Info.meshes.GetNext(pos);
      iRow  = m_Grid.InsertRow(pMesh->name);       
      m_Grid.SetItemTextFmt(iRow,1,"0x%x",pMesh->flags);
      m_Grid.SetItemData(iRow,0,0);      
      m_Grid.SetItemData(iRow,1,(long)oldPos);      
      m_Grid.SetItemData(iRow,2,0);         
      for (int iX = 2; iX <6;iX++)
        m_Grid.SetItemState(iRow,iX, m_Grid.GetItemState(iRow,iX) | GVIS_READONLY);  

      for (pos2 = pMesh->frames.GetHeadPosition(); pos2;)
      {
        oldPos2 = pos2;
        iRow  = m_Grid.InsertRow("");       
        pFrame = &pMesh->frames.GetNext(pos2);
        m_Grid.SetItemTextFmt(iRow,2,"%d",pFrame->vertBlock);
        m_Grid.SetItemTextFmt(iRow,3,"%d",pFrame->indexBlock);
        m_Grid.SetItemTextFmt(iRow,4,"%d",pFrame->primBlock);
        m_Grid.SetItemTextFmt(iRow,5,"%d",pFrame->materialBlock);
        m_Grid.SetItemData(iRow,0,1);
        m_Grid.SetItemData(iRow,1,(long)oldPos);      
        m_Grid.SetItemData(iRow,2,(long)oldPos2); 
        m_Grid.SetItemState(iRow,0, m_Grid.GetItemState(iRow,0) | GVIS_READONLY);  
        m_Grid.SetItemState(iRow,1, m_Grid.GetItemState(iRow,1) | GVIS_READONLY);  
      }
  }    	
  m_Grid.ExpandColumnsToFit();

  int  iTopLevel = 0;
  long lCount = m_Grid.GetRowCount()-1;
  unsigned char *pTreeLevelAr = new unsigned char[lCount];
  ZeroMemory(pTreeLevelAr,lCount);  
  for (int iX = 0; iX < lCount; iX++)
  {
     if (m_Grid.GetItemData(iX+1,0) == 0)
     {
       iTopLevel++;
       *(unsigned char*)(pTreeLevelAr+iX) = 1;
     }
     else 
       *(unsigned char*)(pTreeLevelAr+iX) = 2;
  }
  m_TreeColumn.TreeSetup( &m_Grid,0,lCount,1,pTreeLevelAr,TRUE,FALSE);  
  m_TreeColumn.SetTreeLineColor(RGB(31,102,182));  
  
  int iInc = 255/max(iTopLevel,1);
  int iB=-iInc;  
  for (iX = 0; iX < lCount; iX++)
  {                                                      
     if (m_Grid.GetItemData(iX+1,0) == 0)
     {
       m_TreeColumn.TreeDataCollapseAllSubLevels(iX+1);                 
       iB+=iInc;
     }     
     m_Grid.SetItemBkColour(iX+1,0,RGB(2,iB,222));
  }
  m_TreeColumn.TreeRefreshRows();
  delete []pTreeLevelAr;

}

void CTab3DMAnim::OnSize(UINT nType, int cx, int cy) 
{
	CTabPageSSL::OnSize(nType, cx, cy);

	if (m_Grid.m_hWnd)
	{		
    m_Grid.SetWindowPos(NULL,0,0,cx,cy-70,SWP_NOMOVE|SWP_NOZORDER);	               
    m_Grid.ExpandColumnsToFit();
	}	
}

void CTab3DMAnim::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;    	
  *pResult = 0;
  CString csTmp;

  if (pItem->iRow <= 0) return;
  
  CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;

  int      iType   = m_Grid.GetItemData(Cell.row,0);
  POSITION posMesh = (POSITION)m_Grid.GetItemData(Cell.row,1);
  POSITION posFrame= (POSITION)m_Grid.GetItemData(Cell.row,2); 
  if (!posMesh) return;

  _s3d_animation_mesh *pMesh;    
  pMesh = &Info.meshes.GetAt(posMesh);
       
  if (!posFrame && iType == 0)
  {
     csTmp = m_Grid.GetItemText(Cell.row,0);
     pMesh->name = csTmp;
     csTmp = m_Grid.GetItemText(Cell.row,1);
     pMesh->flags = TextToDWORD(csTmp);
  }
  else
  {
     _s3d_animation_mesh_frame *pFrame;
     pFrame= &pMesh->frames.GetAt(posFrame);
           
     csTmp = m_Grid.GetItemText(Cell.row,2);
     pFrame->vertBlock = atoi(csTmp);
     csTmp = m_Grid.GetItemText(Cell.row,3);
     pFrame->indexBlock = atoi(csTmp);
     csTmp = m_Grid.GetItemText(Cell.row,4);
     pFrame->primBlock = atoi(csTmp);
     csTmp = m_Grid.GetItemText(Cell.row,5);
     pFrame->materialBlock = atoi(csTmp);
     
  }
  SetAnim(*m_pS3D,&Info);
  GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);
  GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,1); 
}


void CTab3DMAnim::OnContextMenu(CWnd* pWnd, CPoint point) 
{
	GetCursorPos(&point);   
  
	CMenu Menu;		
	Menu.LoadMenu(IDR_3DM_ANIM);
	
  
	CMenu* popup = Menu.GetSubMenu(0);
  long lRet = popup->TrackPopupMenu(TPM_LEFTALIGN|TPM_RETURNCMD , point.x, point.y, this, NULL); 
  switch (lRet)
  {
    case ID_MENU_ADDANIM : AddAnim(); break;        
    case ID_MENU_DELETEANIM : DeleteAnim(); break;    
    case ID_MENU_ADDGROUP :  OnMenuAddGroup(); break;
    case ID_MENU_DELGROUP :  OnMenuDelGroup(); break;
  }	
}

void CTab3DMAnim::AddAnim()
{
  CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;

  POSITION posMesh = (POSITION)m_Grid.GetItemData(Cell.row,1);
  if (!posMesh) return;

  _s3d_animation_mesh *pMesh;
  _s3d_animation_mesh_frame Frame;
	
  pMesh = &Info.meshes.GetAt(posMesh);
  pMesh->frames.AddTail(Frame);
  Display();
}

void CTab3DMAnim::DeleteAnim()
{
   CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;

  POSITION posMesh = (POSITION)m_Grid.GetItemData(Cell.row,1);
  POSITION posFrame= (POSITION)m_Grid.GetItemData(Cell.row,2); 
  if (!posMesh || !posFrame) return;

  _s3d_animation_mesh *pMesh;

  if (AfxMessageBox("Are you sure ?",MB_YESNO) == IDYES)
  {		
    pMesh = &Info.meshes.GetAt(posMesh);
    pMesh->frames.RemoveAt(posFrame);
    Display();
	}	
}

void CTab3DMAnim::OnChanged() 
{
  CString csTmp;
  m_ED_rate.GetWindowText(csTmp);	
  Info.frameRate = atoi(csTmp);
  int iSel = m_CB_mode.GetCurSel();
  if (iSel != LB_ERR) Info.animMode = m_CB_mode.GetItemData(iSel);
  m_ED_displacement.GetWindowText(csTmp);	
  Info.displacement = atoi(csTmp);
  SetAnim(*m_pS3D,&Info);
}
            
void CTab3DMAnim::OnMenuAddGroup()
{ 
  CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return;      
  
  _s3d_animation_mesh Mesh;
  _s3d_animation_mesh_frame Frame;
  Mesh.frames.AddTail(Frame);
  Info.meshes.AddTail(Mesh);
  SetAnim(*m_pS3D,&Info);
  OnActivatePage(0);   
  GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);
  GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,0); 
}

void CTab3DMAnim::OnMenuDelGroup()
{
  CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;

  POSITION posMesh = (POSITION)m_Grid.GetItemData(Cell.row,1);  
  if (!posMesh) return;

  if (AfxMessageBox("Are you sure ?",MB_YESNO) == IDYES)
  {
    Info.meshes.RemoveAt(posMesh);
    SetAnim(*m_pS3D,&Info);
    OnActivatePage(0);   
    GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);
    GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,0); 
  }  
}

void CTab3DMAnim::OnKillfocusframe() 
{
  CString csTmp;
  m_ED_frame.GetWindowText(csTmp);	
  Info.frameCount = atoi(csTmp);
  
  _s3d_animation_mesh *pMesh;    
  for (POSITION pos = Info.meshes.GetHeadPosition(); pos;)
  {      
      pMesh = &Info.meshes.GetNext(pos);
      if (pMesh->frames.GetCount() < Info.frameCount)
      {
        _s3d_animation_mesh_frame Frame;
        while (pMesh->frames.GetCount() < Info.frameCount)  pMesh->frames.AddTail(Frame);
      }
      if (pMesh->frames.GetCount() > Info.frameCount)
      {
        while (pMesh->frames.GetCount() > Info.frameCount)  pMesh->frames.RemoveTail();
      }      
  }
  SetAnim(*m_pS3D,&Info);
  OnActivatePage(0);   
  GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);
  GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,0); 
}
