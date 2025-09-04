// Tab3DMPrim.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "s3d_ext.h"

#include "ReaderDoc.h"

#include "Tab3DMPrim.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTab3DMPrim dialog


CTab3DMPrim::CTab3DMPrim(long *pData, CWnd* pParent,CReaderDoc* pDoc)
	: CTabPageSSL(CTab3DMPrim::IDD,pParent)  
{
	//{{AFX_DATA_INIT(CTab3DMPrim)
	//}}AFX_DATA_INIT
  m_pDoc = pDoc;  
  m_pS3D = pData;
}


CTab3DMPrim::~CTab3DMPrim()
{  
}


void CTab3DMPrim::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTab3DMPrim)
	DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTab3DMPrim, CDialog)
	//{{AFX_MSG_MAP(CTab3DMPrim)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
  ON_NOTIFY(GVN_ENDLABELEDIT, FG_grid, OnGridEndEdit)
  ON_NOTIFY(NM_RCLICK, FG_grid, OnGridRClick)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTab3DMPrim message handlers
BOOL CTab3DMPrim::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();  
  m_BtnDataBase.SetGrid( &m_Grid);

  m_aBlock.RemoveAll();   
  _s3d_block Block;
  long lCount = GetBlocksCount(*m_pS3D,3);
  for (int iX = 0; iX < lCount; iX++)
  {
     GetBlocksT(*m_pS3D,iX,&Block,3);
     m_aBlock.AddTail(Block);
  }

  Display();  
  return TRUE;
}

void CTab3DMPrim::OnActivatePage (int nIndex) 
{ 
  m_aBlock.RemoveAll(); 
  _s3d_block Block;
  long lCount = GetBlocksCount(*m_pS3D,3);
  for (int iX = 0; iX < lCount; iX++)
  {
     GetBlocksT(*m_pS3D,iX,&Block,3);
     m_aBlock.AddTail(Block);
  }

  Display();
}



void CTab3DMPrim::OnSize(UINT nType, int cx, int cy) 
{
	CTabPageSSL::OnSize(nType, cx, cy);
	  
  if (m_Grid.m_hWnd)	 
  {
      m_Grid.SetWindowPos(NULL,0,0,cx,cy,SWP_NOMOVE|SWP_NOZORDER);	  		   
     m_Grid.ExpandColumnsToFit();
  }
}

void CTab3DMPrim::Display()
{
  CString			    csTmp;
	int             iLine;
  POSITION        pos,oldPos,oldPos2,pos2;
  int             iX,iY;

  m_Grid.DeleteAllItems();
  
  _s3d_block *pBlock;
  _s3d_primitive *pPrim;

  CStringArray strAryCombo;
  strAryCombo.Add( "triangles");
  strAryCombo.Add( "triangles strip");
  strAryCombo.Add( "triangle fan");
  strAryCombo.Add( "quads");
  strAryCombo.Add( "quad strip");


  m_Grid.SetColumnCount(4);
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetItemText(0,0, ""); 
  m_Grid.SetItemText(0,1, "type"); 
  m_Grid.SetItemText(0,2, "first vertex"); 
  m_Grid.SetItemText(0,3, "number of vertices");    
  m_Grid.SetItemData(0,0,0);
   
  m_Grid.SetRedraw(FALSE);
  iX = 0, iY = 0;
	for (pos = m_aBlock.GetHeadPosition(); pos; iX++)
  {  
    oldPos = pos;
    pBlock = &m_aBlock.GetNext(pos);    
	  csTmp.Format("%d",iX);
    iLine = m_Grid.InsertRow(csTmp);   

    for (pos2 = pBlock->primitive_blocks.GetHeadPosition(); pos2;)
    {       
      oldPos2 = pos2;
      pPrim = &pBlock->primitive_blocks.GetNext(pos2);
      switch (pPrim->type)
      {
        case 0 : csTmp = "triangles"; break;
        case 1 : csTmp = "triangles strip"; break;
        case 2 : csTmp = "triangle fan"; break;
        case 6 : csTmp = "quads"; break;
        case 7 : csTmp = "quad strip"; break;
        default : csTmp.Format("%d",pPrim->type);
      }      
      m_Grid.SetItemText(iLine,1,csTmp);
      m_Grid.SetCellType( iLine, 1, RUNTIME_CLASS(CGridBtnCellCombo) );
      CGridBtnCellCombo* pGridBtnCellCombo = (CGridBtnCellCombo*)m_Grid.GetCell( iLine, 1);
      pGridBtnCellCombo->SetComboStyle( CBS_DROPDOWN);
      pGridBtnCellCombo->SetComboString( strAryCombo);
      CGridBtnCell* pGridBtnCell = (CGridBtnCell*)m_Grid.GetCell( iLine, 1);
      pGridBtnCell->SetBtnDataBase( &m_BtnDataBase);

      csTmp.Format("%d",pPrim->first);
      m_Grid.SetItemText(iLine,2,csTmp);

      csTmp.Format("%d",pPrim->count);
      m_Grid.SetItemText(iLine,3,csTmp);
      
      m_Grid.SetItemData(iLine,3,iX); //Block
      m_Grid.SetItemData(iLine,2,(long)oldPos2);  
      m_Grid.SetItemData(iLine,1,(long)oldPos);       
    }      
	}

  m_Grid.ExpandColumnsToFit();  
  m_Grid.SetRedraw(TRUE);
  m_Grid.Invalidate();
}





void CTab3DMPrim::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult )
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;    
	*pResult = 0;
  
  POSITION pos;
  CString csTmp;
  _s3d_block *pBlock=NULL;
  _s3d_primitive *pPrim;
  if (pItem->iRow <= 0) return;
  long iBlock= m_Grid.GetItemData(pItem->iRow,3);
  
  pos= (POSITION)m_Grid.GetItemData(pItem->iRow,1);
  if (pos) 
  {
    pBlock = &m_aBlock.GetAt(pos);
    pos = (POSITION)m_Grid.GetItemData(pItem->iRow,2);
    if (pos)
       pPrim = &pBlock->primitive_blocks.GetAt(pos);

    pos =pBlock->primitive_blocks.GetHeadPosition(); 
  }
  
  if (pPrim && pBlock)
  {
       pPrim->first = atoi(m_Grid.GetItemText(pItem->iRow,2));
       pPrim->count = atoi(m_Grid.GetItemText(pItem->iRow,3));
       csTmp = m_Grid.GetItemText(pItem->iRow,1);
       if (csTmp == "triangles") pPrim->type = 0;
       if (csTmp == "triangles strip") pPrim->type = 1;
       if (csTmp == "triangle fan") pPrim->type = 2;
       if (csTmp == "quads") pPrim->type = 6;
       if (csTmp == "quad strip") pPrim->type = 7;       
       SetBlocksT(*m_pS3D,iBlock,pBlock,3);  
  }
} 

void CTab3DMPrim::OnGridRClick(NMHDR *pNotifyStruct, LRESULT* pResult )
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;  
	 
  CPoint point;
  GetCursorPos(&point);     
	CMenu Menu;		
	Menu.LoadMenu(IDR_3DM_PRIM);
	CMenu* popup = Menu.GetSubMenu(0);
  long lRet = popup->TrackPopupMenu(TPM_LEFTALIGN|TPM_RETURNCMD , point.x, point.y, this, NULL); 
  switch (lRet)
  {    
    case ID_MENU_ADDGROUP :  OnMenuAddGroup(); break;
    case ID_MENU_DELGROUP :  OnMenuDelGroup(); break;
    default: break;
  }  
	*pResult = 0;
} 


void CTab3DMPrim::OnMenuAddGroup()
{ 
  CSave	* pSave = m_pDoc->GetSave();		
	if (!pSave) return;      
  
  _s3d_block Block;
  long lCount = GetBlocksCount(*m_pS3D,3);

  _s3d_primitive Primitive;
  Primitive.type = 0;
  Primitive.first = 0;
  Primitive.count = 0;
  Block.primitive_blocks.AddTail(Primitive);  
 
  SetBlocksT(*m_pS3D,lCount,&Block,3);

  OnActivatePage(0);   
}

void CTab3DMPrim::OnMenuDelGroup()
{
  CSave	* pSave = m_pDoc->GetSave();		
  if (!pSave) return;
  
   CCellID Cell = m_Grid.GetFocusCell();
  if (Cell.row == -1) return;

  CString csTmp;
  long iBlock= m_Grid.GetItemData(Cell.row ,3);
    if (AfxMessageBox("Are you sure ?",MB_YESNO) == IDYES)
    {
      RemoveBlocksT(*m_pS3D,iBlock,3);    
      OnActivatePage(0);
    }   
}