// Tab3DMVert.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "s3d_ext.h"
#include "Tab3DMVert.h"
#include "DlgPrev3DMAdd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#define V3F_C4UB       0x80000101
#define V3F_T2F        0x80004001
#define V3F_2T2F       0x80008001
#define V3F_C4UB_T2F   0x80004101
#define V3F_C4UB_2T2F  0x80008101

/////////////////////////////////////////////////////////////////////////////
// CTab3DMVert dialog


CTab3DMVert::CTab3DMVert(long *pS3D, CWnd* pParent,CReaderDoc*pDoc,_entry * pEntry)
	: CTabPageSSL(CTab3DMVert::IDD,pParent)
{
	//{{AFX_DATA_INIT(CTab3DMVert)
	//}}AFX_DATA_INIT
  	m_pDoc     = pDoc;
    m_pS3D     = pS3D;
    m_pEntry   = pEntry;    
}


void CTab3DMVert::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTab3DMVert)		
  DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTab3DMVert, CTabPageSSL)
	//{{AFX_MSG_MAP(CTab3DMVert)
	ON_WM_SIZE()			
	//}}AFX_MSG_MAP
  ON_NOTIFY(GVN_ENDLABELEDIT, FG_grid, OnGridEndEdit)
  ON_NOTIFY(NM_RCLICK, FG_grid, OnGridRClick)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTab3DMVert message handlers

BOOL CTab3DMVert::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();  

  _s3d_block  Block;
  long lCount = GetBlocksCount(*m_pS3D,1);
  for (int iX = 0; iX < lCount; iX++)
  {
     GetBlocksT(*m_pS3D,iX,&Block,1);
     m_aBlock.AddTail(Block);
  }

  Display();

  return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CTab3DMVert::OnActivatePage (int nIndex) 
{
   _s3d_block  Block;
   m_aBlock.RemoveAll();
  long lCount = GetBlocksCount(*m_pS3D,1);
  for (int iX = 0; iX < lCount; iX++)
  {
     GetBlocksT(*m_pS3D,iX,&Block,1);
     m_aBlock.AddTail(Block);
  }

  Display();
}



void CTab3DMVert::Display()
{
	CString			    csTmp;	
	POSITION        pos,oldPos;
  int             iLine,iBlockLine;
  DWORD           dwFormat = 0;

  _s3d_block  *pBlock;
  _s3d_vertex *pVert;
 
  m_Grid.DeleteAllItems();

  for (pos = m_aBlock.GetHeadPosition(); pos;)
  {
     pBlock = &m_aBlock.GetNext(pos);
     dwFormat = max(dwFormat,pBlock->vertex_format);
  }

  switch (dwFormat)
  {
    case V3F_C4UB: 
      m_Grid.SetColumnCount(8);
      m_Grid.SetFixedRowCount(1); 
      m_Grid.SetItemText(0,1, "x"); 
      m_Grid.SetItemText(0,2, "y"); 
      m_Grid.SetItemText(0,3, "z"); 
      m_Grid.SetItemText(0,4, "b"); 
      m_Grid.SetItemText(0,5, "g"); 
      m_Grid.SetItemText(0,6, "r"); 
      m_Grid.SetItemText(0,7, "a"); 
      break;
    case V3F_T2F:
      m_Grid.SetColumnCount(6);
      m_Grid.SetFixedRowCount(1); 
      m_Grid.SetItemText(0,1, "x"); 
      m_Grid.SetItemText(0,2, "y"); 
      m_Grid.SetItemText(0,3, "z"); 
      m_Grid.SetItemText(0,4, "u"); 
      m_Grid.SetItemText(0,5, "v"); 
      break;
    case V3F_2T2F:
      m_Grid.SetColumnCount(8);
      m_Grid.SetFixedRowCount(1); 
      m_Grid.SetItemText(0,1, "x"); 
      m_Grid.SetItemText(0,2, "y"); 
      m_Grid.SetItemText(0,3, "z"); 
      m_Grid.SetItemText(0,4, "u0"); 
      m_Grid.SetItemText(0,5, "v0"); 
      m_Grid.SetItemText(0,6, "u1"); 
      m_Grid.SetItemText(0,7, "v1"); 
      break;
    case V3F_C4UB_T2F:
      m_Grid.SetColumnCount(10);
      m_Grid.SetFixedRowCount(1); 
      m_Grid.SetItemText(0,1, "x"); 
      m_Grid.SetItemText(0,2, "y"); 
      m_Grid.SetItemText(0,3, "z"); 
      m_Grid.SetItemText(0,4, "b"); 
      m_Grid.SetItemText(0,5, "g"); 
      m_Grid.SetItemText(0,6, "r"); 
      m_Grid.SetItemText(0,7, "a");   
      m_Grid.SetItemText(0,8, "u"); 
      m_Grid.SetItemText(0,9, "v");                                      
      break;
    case V3F_C4UB_2T2F:
      m_Grid.SetColumnCount(12);
      m_Grid.SetFixedRowCount(1); 
      m_Grid.SetItemText(0,1, "x"); 
      m_Grid.SetItemText(0,2, "y"); 
      m_Grid.SetItemText(0,3, "z"); 
      m_Grid.SetItemText(0,4, "b"); 
      m_Grid.SetItemText(0,5, "g"); 
      m_Grid.SetItemText(0,6, "r"); 
      m_Grid.SetItemText(0,7, "a");   
      m_Grid.SetItemText(0,8, "u0"); 
      m_Grid.SetItemText(0,9, "v0"); 
      m_Grid.SetItemText(0,8, "u1"); 
      m_Grid.SetItemText(0,9, "v1"); 
      break;
    default:    
      AfxMessageBox("S3D Unexpected format");
      ASSERT(FALSE);
  }	    
  m_Grid.SetItemData(0,0,0);

  
  // ItemData
  // 0 : reserved (tree)
  // 1 : Block row in the grid
  // 2 : position in block list
  // 3 : Block number
  // 4 : 0 : block , 1 : data

	int iX = 0;
  m_Grid.SetRedraw(FALSE); 

  for (pos = m_aBlock.GetHeadPosition(),iX = 0; pos;  iX++)
  {
     oldPos = pos;
     pBlock = &m_aBlock.GetNext(pos);
     csTmp.Format("Group %d : %d (format : 0X%08x)",iX,pBlock->vertex_blocks.GetSize(),pBlock->vertex_format);
     iLine = m_Grid.InsertRow(csTmp);    

     m_Grid.SetItemData(iLine,1,iLine);    
     m_Grid.SetItemData(iLine,2,(long)oldPos);
     m_Grid.SetItemData(iLine,3,iX);
     m_Grid.SetItemData(iLine,4,0);
     m_Grid.SetItemBkColour(iLine,0,RGB(218,254,50));
     iBlockLine = iLine;
     iLine++;
               
     for (int iY = 0; iY < pBlock->vertex_blocks.GetSize(); iY++)
	   {
       iLine = m_Grid.InsertRow(csTmp);    
	  	 csTmp.Format("G %d / pt %d",iX,iY);     
       m_Grid.SetItemText(iLine,0,csTmp);            
       m_Grid.SetItemBkColour(iLine,0,RGB(31,102,182));
    
	  	 pVert = &pBlock->vertex_blocks.GetAt(iY);
       Display(iLine,pVert,pBlock->vertex_format);		        
       m_Grid.SetItemData(iLine,2,(long)oldPos);
       m_Grid.SetItemData(iLine,1,iBlockLine);
       m_Grid.SetItemData(iLine,3,iX);
       m_Grid.SetItemData(iLine,4,1);
	    }
  }


  CRect rRect;
  GetClientRect(rRect);
  m_Grid.SetColumnWidth(0,120);
  for (iX = 1; iX < m_Grid.GetColumnCount(); iX++)
      m_Grid.SetColumnWidth(iX,(rRect.Width()-150)/5);  
  
  int  iTopLevel = 0;
  long lCount = m_Grid.GetRowCount()-1;
  unsigned char *pTreeLevelAr = new unsigned char[lCount];
  ZeroMemory(pTreeLevelAr,lCount);  
  for (iX = 0; iX < lCount; iX++)
  {
     if (m_Grid.GetItemData(iX+1,4) == 0)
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
     if (m_Grid.GetItemData(iX+1,4) == 0)
     {
       m_TreeColumn.TreeDataCollapseAllSubLevels(iX+1);                 
       iB+=iInc;
     } 
     m_Grid.SetItemBkColour(iX+1,0,RGB(180,254,iB));
  }
  m_TreeColumn.TreeRefreshRows();
  m_Grid.SetRedraw(TRUE);
  m_Grid.Invalidate();
  delete []pTreeLevelAr;

}

void CTab3DMVert::Display(long iLine,_s3d_vertex *pVert, DWORD dwFormat)
{
  CString csTmp;

  csTmp.Format("%lf",pVert->x);
  m_Grid.SetItemText(iLine,1,csTmp);  
  m_Grid.SetItemBkColour(iLine,1,RGB(160,226,248));
			 
	csTmp.Format("%lf",pVert->y);
  m_Grid.SetItemText(iLine,2,csTmp);
  m_Grid.SetItemBkColour(iLine,2,RGB(160,226,248));
	
	csTmp.Format("%lf",pVert->z);
  m_Grid.SetItemText(iLine,3,csTmp);
  m_Grid.SetItemBkColour(iLine,3,RGB(160,226,248));
	
  switch (dwFormat)
  {
      case V3F_C4UB:
        csTmp.Format("%lf",pVert->b);      m_Grid.SetItemText(iLine,4,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(59,205,253));
        csTmp.Format("%lf",pVert->g);      m_Grid.SetItemText(iLine,5,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(59,205,253));
        csTmp.Format("%lf",pVert->r);      m_Grid.SetItemText(iLine,6,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(59,205,253));
        csTmp.Format("%lf",pVert->a);      m_Grid.SetItemText(iLine,7,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(59,205,253));
        break;
      case  V3F_T2F:
        csTmp.Format("%lf",pVert->u0);     m_Grid.SetItemText(iLine,4,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(59,205,253));
		    csTmp.Format("%lf",pVert->v0);     m_Grid.SetItemText(iLine,5,csTmp);      m_Grid.SetItemBkColour(iLine,5,RGB(59,205,253));
        break;
      case  V3F_2T2F:
        csTmp.Format("%lf",pVert->u0);     m_Grid.SetItemText(iLine,4,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(59,205,253));
		    csTmp.Format("%lf",pVert->v0);     m_Grid.SetItemText(iLine,5,csTmp);      m_Grid.SetItemBkColour(iLine,5,RGB(59,205,253));
        csTmp.Format("%lf",pVert->u1);     m_Grid.SetItemText(iLine,6,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(15,158,139));
		    csTmp.Format("%lf",pVert->v1);     m_Grid.SetItemText(iLine,7,csTmp);      m_Grid.SetItemBkColour(iLine,5,RGB(15,158,139));
        break; 
      case V3F_C4UB_T2F:
        csTmp.Format("%lf",pVert->b);      m_Grid.SetItemText(iLine,4,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(59,205,253));
        csTmp.Format("%lf",pVert->g);      m_Grid.SetItemText(iLine,5,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(59,205,253));
        csTmp.Format("%lf",pVert->r);      m_Grid.SetItemText(iLine,6,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(59,205,253));
        csTmp.Format("%lf",pVert->a);      m_Grid.SetItemText(iLine,7,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(59,205,253));
        csTmp.Format("%lf",pVert->u0);     m_Grid.SetItemText(iLine,8,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(15,158,139));
		    csTmp.Format("%lf",pVert->v0);     m_Grid.SetItemText(iLine,9,csTmp);      m_Grid.SetItemBkColour(iLine,5,RGB(15,158,139));
        break;
      case V3F_C4UB_2T2F:
        csTmp.Format("%lf",pVert->b);      m_Grid.SetItemText(iLine,4,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(59,205,253));
        csTmp.Format("%lf",pVert->g);      m_Grid.SetItemText(iLine,5,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(59,205,253));
        csTmp.Format("%lf",pVert->r);      m_Grid.SetItemText(iLine,6,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(59,205,253));
        csTmp.Format("%lf",pVert->a);      m_Grid.SetItemText(iLine,7,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(59,205,253));
        csTmp.Format("%lf",pVert->u0);     m_Grid.SetItemText(iLine,8,csTmp);      m_Grid.SetItemBkColour(iLine,4,RGB(15,158,139));
		    csTmp.Format("%lf",pVert->v0);     m_Grid.SetItemText(iLine,9,csTmp);      m_Grid.SetItemBkColour(iLine,5,RGB(15,158,139));
        csTmp.Format("%lf",pVert->u1);     m_Grid.SetItemText(iLine,10,csTmp);     m_Grid.SetItemBkColour(iLine,4,RGB(13,126,159));
		    csTmp.Format("%lf",pVert->v1);     m_Grid.SetItemText(iLine,11,csTmp);     m_Grid.SetItemBkColour(iLine,5,RGB(13,126,159));
        break;
  }
}



void CTab3DMVert::OnSize(UINT nType, int cx, int cy) 
{
	CTabPageSSL::OnSize(nType, cx, cy);
	
	if (m_Grid.m_hWnd)
	{		  
    m_Grid.SetWindowPos(NULL,0,0,cx,cy,SWP_NOMOVE|SWP_NOZORDER);	
    m_Grid.SetColumnWidth(0,120);
    for (int iX = 1; iX < m_Grid.GetColumnCount(); iX++)
      m_Grid.SetColumnWidth(iX,max((cx-150)/5,10));
	}	
}

void CTab3DMVert::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;    	
 	*pResult = 0;
 
  _s3d_block    *pBlock;  
  long           lData;
  CString        csTmp;
	int            iRow,iBlock;
  
  if (pItem->iRow <= 0) return;

  if (m_Grid.GetItemData(pItem->iRow,4) == 0) 
     return;  // Ligne de block : on ne peut rien modifier => exit    

  lData = m_Grid.GetItemData(pItem->iRow,2);
  if (!lData) return;
  pBlock = &m_aBlock.GetAt((POSITION)lData);

  iRow = m_Grid.GetItemData(pItem->iRow,1); // Ligne de block 
  iRow++;                                   // 1ere ligne de donnees

  pBlock->vertex_blocks.RemoveAll();
  lData = m_Grid.GetItemData(iRow,4);
  iBlock= m_Grid.GetItemData(iRow,3);
  while (lData)
  {    
    _s3d_vertex sqlData;
    csTmp = m_Grid.GetItemText(iRow,1);  sqlData.x = (float)atof(csTmp);
    csTmp = m_Grid.GetItemText(iRow,2);  sqlData.y = (float)atof(csTmp);
    csTmp = m_Grid.GetItemText(iRow,3);  sqlData.z = (float)atof(csTmp);
    switch (pBlock->vertex_format)
    {
      case V3F_C4UB:
        csTmp = m_Grid.GetItemText(iRow,4);  sqlData.b = (float)atof(csTmp);
        csTmp = m_Grid.GetItemText(iRow,5);  sqlData.g = (float)atof(csTmp);      
        csTmp = m_Grid.GetItemText(iRow,6);  sqlData.r = (float)atof(csTmp);
        csTmp = m_Grid.GetItemText(iRow,7);  sqlData.a = (float)atof(csTmp); 
        break;
      case V3F_2T2F:
        csTmp = m_Grid.GetItemText(iRow,4);  sqlData.u0 = (float)atof(csTmp);
        csTmp = m_Grid.GetItemText(iRow,5);  sqlData.v0 = (float)atof(csTmp);      
        csTmp = m_Grid.GetItemText(iRow,6);  sqlData.u1 = (float)atof(csTmp);
        csTmp = m_Grid.GetItemText(iRow,7);  sqlData.v1 = (float)atof(csTmp);      
        break;
      case V3F_C4UB_T2F:
        csTmp = m_Grid.GetItemText(iRow,4);  sqlData.b = (float)atof(csTmp);
        csTmp = m_Grid.GetItemText(iRow,5);  sqlData.g = (float)atof(csTmp);      
        csTmp = m_Grid.GetItemText(iRow,6);  sqlData.r = (float)atof(csTmp);
        csTmp = m_Grid.GetItemText(iRow,7);  sqlData.a = (float)atof(csTmp); 
        csTmp = m_Grid.GetItemText(iRow,8);  sqlData.u0 = (float)atof(csTmp);
        csTmp = m_Grid.GetItemText(iRow,9);  sqlData.v0 = (float)atof(csTmp);    
        break;
      case V3F_C4UB_2T2F:
        csTmp = m_Grid.GetItemText(iRow,4);  sqlData.b = (float)atof(csTmp);
        csTmp = m_Grid.GetItemText(iRow,5);  sqlData.g = (float)atof(csTmp);      
        csTmp = m_Grid.GetItemText(iRow,6);  sqlData.r = (float)atof(csTmp);
        csTmp = m_Grid.GetItemText(iRow,7);  sqlData.a = (float)atof(csTmp); 
        csTmp = m_Grid.GetItemText(iRow,8);  sqlData.u0 = (float)atof(csTmp);
        csTmp = m_Grid.GetItemText(iRow,9);  sqlData.v0 = (float)atof(csTmp);      
        csTmp = m_Grid.GetItemText(iRow,10);  sqlData.u1 = (float)atof(csTmp);
        csTmp = m_Grid.GetItemText(iRow,11);  sqlData.v1 = (float)atof(csTmp);      
        break;
       default:
       case V3F_T2F:
        csTmp = m_Grid.GetItemText(iRow,4);  sqlData.u0 = (float)atof(csTmp);
        csTmp = m_Grid.GetItemText(iRow,5);  sqlData.v0 = (float)atof(csTmp);      
        break;           

    }
    
    pBlock->vertex_blocks.Add(sqlData);
    lData = m_Grid.GetItemData(++iRow,4);
  }
  SetBlocksT(*m_pS3D,iBlock,pBlock,1);
 
  GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);
  GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,0);     
}

void CTab3DMVert::OnGridRClick(NMHDR *pNotifyStruct, LRESULT* pResult)
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;  
	 
  CPoint point;
  GetCursorPos(&point);     
	CMenu Menu;		
	Menu.LoadMenu(IDR_3DM_VERT);
	CMenu* popup = Menu.GetSubMenu(0);
  long lRet = popup->TrackPopupMenu(TPM_LEFTALIGN|TPM_RETURNCMD , point.x, point.y, this, NULL); 
  switch (lRet)
  {    
    case ID_MENU_ADDINDX :  OnMenuAddPoint(); break;
    case ID_MENU_ADDINDX_N :  OnMenuAddNPoint(); break;
    case ID_MENU_DELINDX :  OnMenuDelPoint(); break;
    case ID_MENU_ADDGROUP :  OnMenuAddGroup(); break;
    case ID_MENU_DELGROUP :  OnMenuDelGroup(); break;
    default: break;
  }  
	*pResult = 0;
} 

void CTab3DMVert::OnMenuAddNPoint()
{
  CSave	* pSave = m_pDoc->GetSave();		
  if (!pSave) return;

  CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;

  long lData,lBlock,iBlock;
  _s3d_block    *pBlock;  
  _s3d_vertex    Vertex;
  

  lBlock = m_Grid.GetItemData(Cell.row,1);
    
   iBlock= m_Grid.GetItemData(lBlock,3);
   lData = m_Grid.GetItemData(lBlock,2);
   if (!lData) return;

   CDlgPrev3DMAdd dlg;   
   if (dlg.DoModal()==IDCANCEL) return;


   pBlock = &m_aBlock.GetAt((POSITION)lData);   
   for (int iX = 0; iX < dlg.m_ED_number; iX++)
      pBlock->vertex_blocks.Add(Vertex);

   Cell.row = lBlock+pBlock->vertex_blocks.GetSize();
   Cell.col = 1;
   Display();
   m_Grid.GetFocus();

   SetBlocksT(*m_pS3D,iBlock,pBlock,1);
 

   m_TreeColumn.TreeDataExpandOneLevel(lBlock);                 
   m_TreeColumn.TreeRefreshRows();

   m_Grid.SetFocusCell(Cell);                      
   m_Grid.EnsureVisible(Cell);
   GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);  
   GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,0);     
}


void CTab3DMVert::OnMenuAddPoint()
{
  CSave	* pSave = m_pDoc->GetSave();		
  if (!pSave) return;

  CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;

  long lData,lBlock,iBlock;
  _s3d_block    *pBlock;  
  _s3d_vertex    Vertex;
  

  lBlock = m_Grid.GetItemData(Cell.row,1);
    
   iBlock= m_Grid.GetItemData(lBlock,3);
   lData = m_Grid.GetItemData(lBlock,2);
   if (!lData) return;
   pBlock = &m_aBlock.GetAt((POSITION)lData); 
  
   pBlock->vertex_blocks.Add(Vertex);
   Cell.row = lBlock+pBlock->vertex_blocks.GetSize();
   Cell.col = 1;
   Display();
   m_Grid.GetFocus();

   SetBlocksT(*m_pS3D,iBlock,pBlock,1);
 

   m_TreeColumn.TreeDataExpandOneLevel(lBlock);                 
   m_TreeColumn.TreeRefreshRows();

   m_Grid.SetFocusCell(Cell);                      
   m_Grid.EnsureVisible(Cell);
   GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);  
   GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,0);     
}


void CTab3DMVert::OnMenuDelPoint()
{
  CSave	* pSave = m_pDoc->GetSave();		
  if (!pSave) return;

   CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;

  long lData,lBlock,iBlock;
  _s3d_block    *pBlock;    
  

   if (m_Grid.GetItemData(Cell.row,4) == 0) 
     return;
   lBlock = m_Grid.GetItemData(Cell.row,1);  

   iBlock= m_Grid.GetItemData(lBlock,3);
   lData = m_Grid.GetItemData(lBlock,2);
   if (!lData) return;
   pBlock = &m_aBlock.GetAt((POSITION)lData); 
  
   pBlock->vertex_blocks.RemoveAt(Cell.row-lBlock-1);

   Display();
   m_Grid.GetFocus();

   SetBlocksT(*m_pS3D,iBlock,pBlock,1);
 

   m_TreeColumn.TreeDataExpandOneLevel(lBlock);                 
   m_TreeColumn.TreeRefreshRows();

   Cell.row--;
   m_Grid.SetFocusCell(Cell);                      
   m_Grid.EnsureVisible(Cell);
   GetParentFrame()->SendMessage(WM_USER_MODIFIED,1,0);
   GetParentFrame()->SendMessageToDescendants(WM_USER_3DM_PAINT,0,0);     
}

void CTab3DMVert::OnMenuAddGroup()
{ 
  CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return;      
  
  _s3d_block Block;
  Block.vertex_format = V3F_T2F;
  long lCount = GetBlocksCount(*m_pS3D,1);  
 
  SetBlocksT(*m_pS3D,lCount,&Block,1);

  OnActivatePage(0);   
}

void CTab3DMVert::OnMenuDelGroup()
{
  CSave	* pSave = m_pDoc->GetSave();		
  if (!pSave) return;
  
   CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;

  CString csTmp;
  long iBlock= m_Grid.GetItemData(Cell.row ,3);    
     
  if (AfxMessageBox("Are you sure ?",MB_YESNO) == IDYES)
  {
    RemoveBlocksT(*m_pS3D,iBlock,1);    
    OnActivatePage(0);
  }  
}