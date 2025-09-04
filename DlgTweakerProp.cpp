// DlgTweakerProp.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "common.h"
#include "DlgTweakerProp.h"
#include "TreePropertiesFrame.h"
#include "DlgTweakerOp.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgTweakerProp dialog


CDlgTweakerProp::CDlgTweakerProp(CBldPropList& aProp,CWnd* pParent /*=NULL*/)
	: CDialog(CDlgTweakerProp::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgTweakerProp)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_paProp = &aProp;
}


void CDlgTweakerProp::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgTweakerProp)		
  DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgTweakerProp, CDialog)
	//{{AFX_MSG_MAP(CDlgTweakerProp)
	ON_BN_CLICKED(BT_add, OnAdd)
	ON_BN_CLICKED(BT_remove, OnRemove)
	//}}AFX_MSG_MAP
  ON_NOTIFY(NM_CLICK, FG_grid, OnGridClick)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgTweakerProp message handlers

BOOL CDlgTweakerProp::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
  CRect rect;
	m_Grid.GetClientRect(&rect);
	int nColIntervalI = (rect.Width()-GetSystemMetrics(SM_CXVSCROLL))/20;   

  m_BtnDataBase.SetGrid( &m_Grid);

  m_Grid.SetColumnCount(5);
  m_Grid.SetRowCount(1);
  m_Grid.SetFixedRowCount(1);

  m_Grid.SetItemText(0,0,"Desc");
  m_Grid.SetItemText(0,1,"Name");
  m_Grid.SetItemText(0,2,"Field/Op");
  m_Grid.SetItemText(0,3,"Color");

  m_Grid.SetColumnWidth(0, nColIntervalI*4);
  m_Grid.SetColumnWidth(1, nColIntervalI*10);
  m_Grid.SetColumnWidth(2, nColIntervalI*2);
  m_Grid.SetColumnWidth(3, nColIntervalI*2);
  m_Grid.SetColumnWidth(4, nColIntervalI*2-1);


  _bld_prop *pProp;
  int        iRow;  
  POSITION   oldPos,pos;

  for (pos = m_paProp->GetHeadPosition(); pos;)  
  {
    oldPos= pos;
    pProp = &m_paProp->GetNext(pos);
    iRow  = m_Grid.InsertRow("");
    DisplayRow(iRow,pProp,oldPos);  
  }  
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgTweakerProp::DisplayRow(int iRow,_bld_prop *pProp,POSITION pos)
{
   CRect rect;
 	 m_Grid.GetClientRect(&rect);
	 int nColIntervalI = (rect.Width()-GetSystemMetrics(SM_CXVSCROLL))/20;   

   CGridBtnCell* pGridBtnCell;

   m_Grid.SetItemTextFmt(iRow,0,"0x%08X",pProp->desc);
   m_Grid.SetItemText(iRow,1,pProp->name);    
   m_Grid.SetItemData(iRow,0,(long)pos);
   m_Grid.SetItemData(iRow,1,pProp->desc);   
   m_Grid.SetItemState(iRow,0, m_Grid.GetItemState(iRow,0) | GVIS_READONLY);
   m_Grid.SetItemBkColour(iRow,0,RGB(192,192,192));
   
   m_Grid.SetCellType(iRow,2, RUNTIME_CLASS(CGridBtnCell));            
   pGridBtnCell = (CGridBtnCell*)m_Grid.GetCell( iRow, 2);
   pGridBtnCell->SetBtnDataBase( &m_BtnDataBase);
   pGridBtnCell->SetupBtns(0,DFC_BUTTON,DFCS_BUTTONPUSH,CGridBtnCellBase::CTL_ALIGN_CENTER, nColIntervalI*2,FALSE,"Click");       

   m_Grid.SetCellType(iRow,3, RUNTIME_CLASS(CGridBtnCellColor));            
   pGridBtnCell = (CGridBtnCell*)m_Grid.GetCell( iRow, 3);
   pGridBtnCell->SetBtnDataBase( &m_BtnDataBase);
   pGridBtnCell->SetupBtns(0,DFC_BUTTON,DFCS_BUTTONPUSH,CGridBtnCellBase::CTL_ALIGN_CENTER, nColIntervalI*2,FALSE,"");
   pGridBtnCell->SetBackClr(pProp->color);    
       
   m_Grid.SetCellType(iRow,4, RUNTIME_CLASS(CGridBtnCell));            
   pGridBtnCell = (CGridBtnCell*)m_Grid.GetCell( iRow, 4);
   pGridBtnCell->SetBtnDataBase( &m_BtnDataBase);
   pGridBtnCell->SetupBtns(0,DFC_BUTTON,DFCS_BUTTONPUSH,CGridBtnCellBase::CTL_ALIGN_CENTER, nColIntervalI*2-1,FALSE,"?");        

   m_Grid.SetItemData(iRow,2,(long)pos);
}

void CDlgTweakerProp::OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult)
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
  if (pItem->iRow < 0)
        return;

  int nRow = pItem->iRow;
  int nCol = pItem->iColumn;

  CGridBtnCell* pGridBtnCell;

  if (nCol == 4)
  {
    pGridBtnCell = (CGridBtnCell*)m_Grid.GetCell( nRow, nCol);
    if (pGridBtnCell)        
    {
       _bld_prop *pProp;
       DWORD      dwID;
       POSITION pos = (POSITION)m_Grid.GetItemData(nRow,0);       
       pProp = &m_paProp->GetAt(pos);

       if (!pGridBtnCell->IsKindOf(RUNTIME_CLASS(CGridBtnCell)))
          return;
       
       CTreePropertiesFrame * pFrame = new CTreePropertiesFrame(this);
       pFrame->Show();
       pFrame->SetSelectMenu();
       if (pProp)
         pFrame->Select(pProp->desc);       
       dwID = pFrame->DoModal(this);    
       if (dwID)
       {
         _property_name* pPropSel = GetPropertyFromDesc(dwID);
         if (pPropSel)
         {
            pProp->desc = pPropSel->id;
            pProp->name = pPropSel->name;
            
            m_Grid.SetItemTextFmt(nRow,0,"0x%08X",pProp->desc);
            m_Grid.SetItemText(nRow,1,pProp->name);    
            m_Grid.SetItemData(nRow,1,pProp->desc);
            m_Grid.Invalidate();
         }
       }
    }            
  }
  if (nCol == 2)
  {
    pGridBtnCell = (CGridBtnCell*)m_Grid.GetCell( nRow, nCol);
    if (pGridBtnCell)        
    {
       _bld_prop *pProp;
       POSITION pos = (POSITION)m_Grid.GetItemData(nRow,0);       
       pProp = &m_paProp->GetAt(pos);       
       CDlgTweakerOp dlg(pProp);
       if (dlg.DoModal()==IDOK)
       {         
       }
    }
  }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void CDlgTweakerProp::OnAdd() 
{
  POSITION pos;
  CCellRange CellRange = m_Grid.GetSelectedCellRange();
  CCellID  Cell = CellRange.GetTopLeft();
  if (Cell.IsValid())
  {
    pos = (POSITION)m_Grid.GetItemData(Cell.row,0);
    int iRow = m_Grid.InsertRow("",Cell.row);	
    m_Grid.Invalidate();

    _bld_prop Prop,*pProp;
    pos   = m_paProp->InsertBefore(pos,Prop);
    pProp = &m_paProp->GetAt(pos);
    DisplayRow(iRow,pProp,pos);
  }
  else
  {
    int iRow = m_Grid.InsertRow("",-1);	
    m_Grid.Invalidate();

    _bld_prop Prop,*pProp;
    pos   = m_paProp->AddTail(Prop);
    pProp = &m_paProp->GetAt(pos);
    DisplayRow(iRow,pProp,pos);
  }
}

void CDlgTweakerProp::OnRemove() 
{
	CCellRange CellRange = m_Grid.GetSelectedCellRange();
  CCellID  Cell = CellRange.GetTopLeft();
  if (Cell.IsValid())
  {
    POSITION pos = (POSITION)m_Grid.GetItemData(Cell.row,0);
    m_paProp->RemoveAt(pos);
    m_Grid.DeleteRow(Cell.row);
    m_Grid.Invalidate();
  }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void CDlgTweakerProp::OnOK() 
{
  int iRow = m_Grid.GetRowCount();
  
  _bld_prop  *pProp;
  _bld_prop  Prop;
  DWORD      dwDesc;
  CString    csTxt;
  CGridBtnCell* pGridBtnCell;

  for (int iX = 1;iX < iRow; iX++)
  {
    POSITION pos = (POSITION)m_Grid.GetItemData(iX,0);       
    pProp = &m_paProp->GetAt(pos);    
    dwDesc = m_Grid.GetItemData(iX,1);
    Prop.desc = dwDesc;
    Prop.name = m_Grid.GetItemText(iX,1);    
    pGridBtnCell = (CGridBtnCell*)m_Grid.GetCell( iX, 3);
    if (pGridBtnCell)
      Prop.color = pGridBtnCell->GetBackClr();          
  }
	
	CDialog::OnOK();
}

