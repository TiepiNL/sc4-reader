// DlgUIProp.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "sim019.h"
#include "moddialog.h"
#include "DlgUIProp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgUIProp dialog

IMPLEMENT_DYNAMIC(CDlgUIProp, CModDialog)



CDlgUIProp::CDlgUIProp(CWnd* pParent /*=NULL*/)
	: CModDialog(CDlgUIProp::IDD,WM_USER_FILEINFO,NULL,pParent)
{
	//{{AFX_DATA_INIT(CDlgUIProp)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pLine   = NULL;
  m_pParent = pParent;
}


void CDlgUIProp::DoDataExchange(CDataExchange* pDX)
{
	CModDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgUIProp)
  DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgUIProp, CModDialog)
	//{{AFX_MSG_MAP(CDlgUIProp)
	ON_WM_SIZE()
	ON_BN_CLICKED(PB_remove, OnRemove)
	ON_BN_CLICKED(PB_add, OnAdd)
	ON_BN_CLICKED(PB_insert, OnInsertBefore)
	//}}AFX_MSG_MAP
    ON_NOTIFY(GVN_ENDLABELEDIT, FG_grid, OnGridEndEdit)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgUIProp message handlers

BOOL CDlgUIProp::OnInitDialog() 
{
	CModDialog::OnInitDialog();
	
  m_Grid.SetColumnCount(2);
  m_Grid.SetRowCount(1);
  m_Grid.SetFixedRowCount(1);
  m_Grid.SetItemText(0,0,"Property");
  m_Grid.SetItemText(0,1,"Value");

  Display();
  
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgUIProp::OnSize(UINT nType, int cx, int cy) 
{
	CModDialog::OnSize(nType, cx, cy);
		
}

void CDlgUIProp::Refresh(_ui_legacy *pLine)
{  
  if (m_Grid.m_hWnd)
  {
    m_pLine = pLine;  
    Display();
  }
}

void CDlgUIProp::Display()
{
  int iRow = 1;
  POSITION pos,oldPos;
  _ui_prop *pProp;

	m_Grid.DeleteNonFixedRows();  
  if (m_pLine)
  {
    m_Grid.SetRowCount(m_pLine->prop_list.GetCount()+1);
    for (pos = m_pLine->prop_list.GetHeadPosition(),iRow = 1; pos; iRow++)
    {
      oldPos= pos;
      pProp = &m_pLine->prop_list.GetNext(pos);
      m_Grid.SetItemText(iRow,0,pProp->prop);
      m_Grid.SetItemText(iRow,1,pProp->value);
      m_Grid.SetItemData(iRow,0,(long)oldPos);
    }    
    m_Grid.ExpandColumnsToFit();	
  }
}

/////////////////////////////////////////////////////////////
void CDlgUIProp::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;    	
	int  iItem;	
  _ui_prop *pProp;
  POSITION pos;
	
	if (pItem)
	{					
		iItem	  = pItem->iRow;
    pos     = (POSITION)m_Grid.GetItemData(iItem,0);		
    if (pos)
    {
      pProp   = &m_pLine->prop_list.GetAt(pos);		
      if (pProp)
      {
		    pProp->value = m_Grid.GetItemText(iItem,1);    
        if (m_pParent) m_pParent->SendMessage(WM_USER_UI,2,0);
      }
    }
	}
	
	*pResult = TRUE;      
}

/////////////////////////////////////////////////////////////
void CDlgUIProp::OnRemove() 
{
  CCellRange CellRange = m_Grid.GetSelectedCellRange();
  if (CellRange.IsValid()) 
  {     
     POSITION pos;
     CCellID Cell = CellRange.GetTopLeft();
     pos          = (POSITION)m_Grid.GetItemData(Cell.row,0);		
     if (!pos) return;

     m_pLine->prop_list.RemoveAt(pos);          
     Display();
     Cell.row = min(m_Grid.GetRowCount()-1,Cell.row);
     m_Grid.SetSelectedRange(Cell.row,Cell.col,Cell.row,Cell.col);
     m_Grid.EnsureVisible(Cell);
  }
}

void CDlgUIProp::OnAdd() 
{
  _ui_prop Prop;
	m_pLine->prop_list.AddTail(Prop); 
  Display();  
  m_Grid.SetSelectedRange(m_Grid.GetRowCount()-1,0,m_Grid.GetRowCount()-1,0);
  m_Grid.EnsureVisible(m_Grid.GetRowCount()-1,0);
}

void CDlgUIProp::OnInsertBefore() 
{
	CCellRange CellRange = m_Grid.GetSelectedCellRange();
  if (CellRange.IsValid()) 
  {     
     _ui_prop Prop;
     POSITION pos;
     CCellID Cell = CellRange.GetTopLeft();
     pos          = (POSITION)m_Grid.GetItemData(Cell.row,0);		
     if (!pos) return;

     m_pLine->prop_list.InsertBefore(pos,Prop);          
     Display();     
     m_Grid.SetSelectedRange(Cell.row,Cell.col,Cell.row,Cell.col);
     m_Grid.EnsureVisible(Cell);

  }
}
