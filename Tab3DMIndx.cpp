// Tab3DMIndx.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "s3d_ext.h"
#include "ReaderDoc.h"

#include "Tab3DMIndx.h"

#include "DlgChangeTriangle.h"
#include "DlgPrev3DMAdd.h"

	

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTab3DMIndx dialog


CTab3DMIndx::CTab3DMIndx(long *pData, CWnd* pParent,CReaderDoc* pDoc)
	: CTabPageSSL(CTab3DMIndx::IDD,pParent)  
{
	//{{AFX_DATA_INIT(CTab3DMIndx)
	//}}AFX_DATA_INIT  
  m_pDoc = pDoc;  
  m_pS3D = pData;
}

CTab3DMIndx::~CTab3DMIndx()
{  
}


void CTab3DMIndx::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTab3DMIndx)		
  DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTab3DMIndx, CTabPageSSL)
	//{{AFX_MSG_MAP(CTab3DMIndx)
	ON_WM_SIZE()
	ON_WM_PAINT()	
	ON_WM_RBUTTONDOWN()
	//}}AFX_MSG_MAP
  ON_NOTIFY(GVN_SELCHANGED, FG_grid, OnGridSelChanged)
  ON_NOTIFY(GVN_ENDLABELEDIT, FG_grid, OnGridEndEdit)
  ON_NOTIFY(NM_RCLICK, FG_grid, OnGridRClick)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTab3DMIndx message handlers

BOOL CTab3DMIndx::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();    
  _s3d_block  Block;
  long lCount = GetBlocksCount(*m_pS3D,2);
  for (int iX = 0; iX < lCount; iX++)
  {
     GetBlocksT(*m_pS3D,iX,&Block,2);
     m_aBlock.AddTail(Block);
  }
  Display();
  

  return TRUE;
}


void CTab3DMIndx::OnActivatePage (int nIndex) 
{
  _s3d_block  Block; 
  m_aBlock.RemoveAll();
  long lCount = GetBlocksCount(*m_pS3D,2);
  for (int iX = 0; iX < lCount; iX++)
  {
     GetBlocksT(*m_pS3D,iX,&Block,2);
     m_aBlock.AddTail(Block);
  }
  Display();
}


void CTab3DMIndx::Display()
{
  CString			    csTmp;
	int             iLine,iBlockLine,iX;
  POSITION        pos,oldPos;

  m_Grid.DeleteAllItems();
  m_Grid.SetRedraw(FALSE);
    
  WORD t1,t2,t3;
  _s3d_block  *pBlock;

  m_Grid.SetColumnCount(4);
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetItemText(0,1, "t1"); 
  m_Grid.SetItemText(0,2, "t2"); 
  m_Grid.SetItemText(0,3, "t3");     
  m_Grid.SetItemData(0,0,0);
	    
  for (pos = m_aBlock.GetHeadPosition(),iX = 0; pos;  iX++)
  {                 
    oldPos = pos;
    pBlock = &m_aBlock.GetNext(pos);

	  csTmp.Format("Group %d : %d",iX,pBlock->indices.GetSize()/3);
    iLine = m_Grid.InsertRow(csTmp);    
    m_Grid.SetItemData(iLine,0,0);
    m_Grid.SetItemData(iLine,1,iLine);    
    m_Grid.SetItemData(iLine,2,(long)oldPos);    
    m_Grid.SetItemData(iLine,3,iX);
    m_Grid.SetItemBkColour(iLine,0,RGB(218,254,50));
    iBlockLine = iLine;

	  for (int iY = 0; iY < pBlock->indices.GetSize()/3; iY++)
	  {
		 csTmp.Format("G %d / %d",iX,iY);
     iLine = m_Grid.InsertRow(" ");    
     m_Grid.SetItemText(iLine,0,csTmp);		 
     m_Grid.SetItemData(iLine,0,1);
     m_Grid.SetItemData(iLine,1,iBlockLine);    
     m_Grid.SetItemData(iLine,2,(long)oldPos);
     m_Grid.SetItemData(iLine,3,iX);
     m_Grid.SetItemBkColour(iLine,0,RGB(31,102,182));

		 t1 = pBlock->indices.GetAt(iY*3);
     t2 = pBlock->indices.GetAt(iY*3+1);
     t3 = pBlock->indices.GetAt(iY*3+2);
		 csTmp.Format("%d",t1);
     m_Grid.SetItemText(iLine,1,csTmp);			 
		 csTmp.Format("%d",t2);
		 m_Grid.SetItemText(iLine,2,csTmp);			 
     csTmp.Format("%d",t3);
		 m_Grid.SetItemText(iLine,3,csTmp);			 
     m_Grid.SetItemBkColour(iLine,1,RGB(160,226,248));
     m_Grid.SetItemBkColour(iLine,2,RGB(160,226,248));
     m_Grid.SetItemBkColour(iLine,3,RGB(160,226,248));
	  }
	}
  m_Grid.ExpandColumnsToFit();  

  int  iTopLevel = 0; 
  long lCount = m_Grid.GetRowCount()-1;
  unsigned char *pTreeLevelAr = new unsigned char[lCount];
  ZeroMemory(pTreeLevelAr,lCount);  
  for (iX = 0; iX < lCount; iX++)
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
  int iG=-iInc;
  for (iX = 0; iX < lCount; iX++)
  {         
     if (m_Grid.GetItemData(iX+1,0) == 0)
     {
       m_TreeColumn.TreeDataCollapseAllSubLevels(iX+1);                 
       iG+=iInc;
     } 
     m_Grid.SetItemBkColour(iX+1,0,RGB(216,iG,0));   
  }
  m_TreeColumn.TreeRefreshRows();
  delete []pTreeLevelAr;
  m_Grid.SetRedraw(TRUE);
  m_Grid.Invalidate();
  
}


void CTab3DMIndx::OnSize(UINT nType, int cx, int cy) 
{
	CTabPageSSL::OnSize(nType, cx, cy);
	  
  if (m_Grid.m_hWnd)	 
  {
     m_Grid.SetWindowPos(NULL,0,0,cx,cy,SWP_NOMOVE|SWP_NOZORDER);    		   
     m_Grid.ExpandColumnsToFit();
  }
}

void CTab3DMIndx::OnGridSelChanged(NMHDR *pNotifyStruct, LRESULT* pResult )
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;  
  *pResult = 0;
	   
  if (!pItem || pItem->iRow <= 0) return;
  long iBlock= m_Grid.GetItemData(pItem->iRow,3);
  long iRow = m_Grid.GetItemData(pItem->iRow,1); // Ligne de block 
  long lData = (iBlock+1)*10000+(pItem->iRow-iRow);
  
  CFrameWnd *pParent = GetParentFrame();
  try
  {
    if (pParent)
      pParent->SendMessageToDescendants(WM_USER_3DM_PAINT,lData,0);       
  }
  catch(...)
  {
    AfxMessageBox("SendMessageToDescendants WM_USER_3DM_PAINT failed");
  }
} 

void CTab3DMIndx::OnGridRClick(NMHDR *pNotifyStruct, LRESULT* pResult )
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;  
	 
  CPoint point;
  GetCursorPos(&point);     
	CMenu Menu;		
	Menu.LoadMenu(IDR_3DM_INDX);
	CMenu* popup = Menu.GetSubMenu(0);
  long lRet = popup->TrackPopupMenu(TPM_LEFTALIGN|TPM_RETURNCMD , point.x, point.y, this, NULL); 
  switch (lRet)
  {    
    case ID_MENU_ADDINDX :  OnMenuAddTriangle(); break;
    case ID_MENU_ADDINDX_N: OnMenuAddNTriangle(); break;
    case ID_MENU_DELINDX :  OnMenuDelTriangle(); break;
    case ID_MENU_ADDGROUP :  OnMenuAddGroup(); break;
    case ID_MENU_DELGROUP :  OnMenuDelGroup(); break;
    default: break;
  }  
	*pResult = 0;
} 


void CTab3DMIndx::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;    	
  *pResult = 0;
 
  _s3d_block    *pBlock;  
  long           lData;
  CString        csTmp;
	int            iRow,iBlock;  
  WORD           wIndice;
   
  if (pItem->iRow <= 0) return;

  if (m_Grid.GetItemData(pItem->iRow,0) == 0) 
     return;  // Ligne de block : on ne peut rien modifier => exit    

  lData = m_Grid.GetItemData(pItem->iRow,2);
  if (!lData) return;
  pBlock = &m_aBlock.GetAt((POSITION)lData);

  iRow = m_Grid.GetItemData(pItem->iRow,1); // Ligne de block 
  iRow++;                                   // 1ere ligne de donnees

  pBlock->indices.RemoveAll();
  lData = m_Grid.GetItemData(iRow,0);
  iBlock= m_Grid.GetItemData(iRow,3);
  while (lData)
  { 
    csTmp = m_Grid.GetItemText(iRow,1);  wIndice = atoi(csTmp);    pBlock->indices.Add(wIndice);
    csTmp = m_Grid.GetItemText(iRow,2);  wIndice = atoi(csTmp);    pBlock->indices.Add(wIndice);
    csTmp = m_Grid.GetItemText(iRow,3);  wIndice = atoi(csTmp);    pBlock->indices.Add(wIndice);
    lData = m_Grid.GetItemData(++iRow,0);    
  }
  SetBlocksT(*m_pS3D,iBlock,pBlock,2);
  GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);   
   
  GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,0);     	
}


void CTab3DMIndx::OnMenuAddNTriangle()
{
  CSave	* pSave = m_pDoc->GetSave();		
  if (!pSave) return;
  
  CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;

  long lData,lBlock,iBlock;
  _s3d_block    *pBlock;  
  
   lBlock = m_Grid.GetItemData(Cell.row,1);
    
   iBlock= m_Grid.GetItemData(lBlock,3);
   lData = m_Grid.GetItemData(lBlock,2);
   if (!lData) return;

   CDlgPrev3DMAdd dlg;   
   if (dlg.DoModal()==IDCANCEL) return;

   pBlock = &m_aBlock.GetAt((POSITION)lData); 
   for (int iX = 0; iX < dlg.m_ED_number; iX++)
   {
    pBlock->indices.Add(0);
    pBlock->indices.Add(0);
    pBlock->indices.Add(0);
   }

   Cell.row = lBlock+pBlock->vertex_blocks.GetSize();
   Cell.col = 1;
   Display();
   m_Grid.GetFocus();

   SetBlocksT(*m_pS3D,iBlock,pBlock,2);
 

   m_TreeColumn.TreeDataExpandOneLevel(lBlock);                 
   m_TreeColumn.TreeRefreshRows();

   m_Grid.SetFocusCell(Cell);                      
   m_Grid.EnsureVisible(Cell);
   GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);  
   GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,0);    
}


void CTab3DMIndx::OnMenuAddTriangle()
{
  CSave	* pSave = m_pDoc->GetSave();		
  if (!pSave) return;
  
  CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;

  long lData,lBlock,iBlock;
  _s3d_block    *pBlock;  
  
   lBlock = m_Grid.GetItemData(Cell.row,1);
    
   iBlock= m_Grid.GetItemData(lBlock,3);
   lData = m_Grid.GetItemData(lBlock,2);
   if (!lData) return;
   pBlock = &m_aBlock.GetAt((POSITION)lData); 
   pBlock->indices.Add(0);
   pBlock->indices.Add(0);
   pBlock->indices.Add(0);

   Cell.row = lBlock+pBlock->vertex_blocks.GetSize();
   Cell.col = 1;
   Display();
   m_Grid.GetFocus();

   SetBlocksT(*m_pS3D,iBlock,pBlock,2);
 

   m_TreeColumn.TreeDataExpandOneLevel(lBlock);                 
   m_TreeColumn.TreeRefreshRows();

   m_Grid.SetFocusCell(Cell);                      
   m_Grid.EnsureVisible(Cell);
   GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);  
   GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,0);    
}


void CTab3DMIndx::OnMenuDelTriangle()
{
  CSave	* pSave = m_pDoc->GetSave();		
  if (!pSave) return;
  
    CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;

  long lData,lBlock,iBlock;
  _s3d_block    *pBlock;  

  if (m_Grid.GetItemData(Cell.row,0) == 0) 
     return;        
  lBlock = m_Grid.GetItemData(Cell.row,1);  
  iBlock= m_Grid.GetItemData(lBlock,3);
   lData = m_Grid.GetItemData(lBlock,2);
   if (!lData) return;
  pBlock = &m_aBlock.GetAt((POSITION)lData); 

  pBlock->indices.RemoveAt((Cell.row-lBlock-1)*3+2);
  pBlock->indices.RemoveAt((Cell.row-lBlock-1)*3+1);
  pBlock->indices.RemoveAt((Cell.row-lBlock-1)*3);

  Display();
   m_Grid.GetFocus();

   SetBlocksT(*m_pS3D,iBlock,pBlock,2);
 

   m_TreeColumn.TreeDataExpandOneLevel(lBlock);                 
   m_TreeColumn.TreeRefreshRows();

   Cell.row--;
   m_Grid.SetFocusCell(Cell);                      
   m_Grid.EnsureVisible(Cell);
   GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);
   GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,0); 
}


void CTab3DMIndx::OnMenuAddGroup()
{ 
  CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return;      
  
  _s3d_block Block;
  long lCount = GetBlocksCount(*m_pS3D,2);  
 
  SetBlocksT(*m_pS3D,lCount,&Block,2);

  OnActivatePage(0);   
}

void CTab3DMIndx::OnMenuDelGroup()
{
  CSave	* pSave = m_pDoc->GetSave();		
  if (!pSave) return;
  
   CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;

  CString csTmp;
  long iBlock= m_Grid.GetItemData(Cell.row ,3);    
     
  if (AfxMessageBox("Are you sure ?",MB_YESNO) == IDYES)
  {
    RemoveBlocksT(*m_pS3D,iBlock,2);    
    OnActivatePage(0);
  }  
}