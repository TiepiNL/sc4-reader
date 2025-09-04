// FormLev.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgProgress.h"

#include "FormLev.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormLev

IMPLEMENT_DYNCREATE(CFormLev, CFormView)

CFormLev::CFormLev()
	: CFormView(CFormLev::IDD)
{
	//{{AFX_DATA_INIT(CFormLev)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CFormLev::~CFormLev()
{
}

void CFormLev::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormLev)
	DDX_Control(pDX, FG_grid, m_Grid);             // associate the grid window with a C++ object
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormLev, CFormView)
	//{{AFX_MSG_MAP(CFormLev)
	ON_WM_SIZE()
	ON_BN_CLICKED(PB_apply, OnApply)
	//}}AFX_MSG_MAP
	ON_NOTIFY(GVN_ENDLABELEDIT, FG_grid, OnGridEndEdit)
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
// CFormLev message handlers
void CFormLev::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
	OnSize(0,m_iCX,m_iCY);
	
}

void CFormLev::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;
	
	if (m_Grid.m_hWnd)
		m_Grid.SetWindowPos(NULL,10,50,cx-20,cy-60,SWP_NOZORDER);		
}



/////////////////////////////////////////////////////////////////////////////


void  CFormLev::SetData(_entry *pData)
{	
	char *pBuffer;
	ULONG  iSize;

	m_pEntry = pData;
	if (!pData) return;

  pData->GetFile(&pBuffer,&iSize);	
	m_Data.DecodeLev(pBuffer,iSize);  
	Display();
}

/////////////////////////////////////////////////////////////////////////////

void CFormLev::Display()
{
  int   iColumn,iX, iY,iBlock,iRow;

   _lev_list *pList;
   _lev_elem Elem;
   POSITION  pos;
   
   m_Grid.DeleteAllItems();     
   for (pos = m_Data.elem.GetHeadPosition(),iBlock = 0; pos; iBlock++)
   {
	   pList = &m_Data.elem.GetNext(pos);
	   iColumn = m_Grid.GetColumnCount();
	   m_Grid.SetColumnCount(max(pList->list.GetSize(),iColumn));
	   iRow = m_Grid.GetRowCount()+1;
	   if (iBlock) iRow++;		   	   	   
	   m_Grid.SetRowCount(iRow);	   
	   
	   for (iX = 0; iX < pList->list.GetSize(); iX++)
	   {
		   Elem = pList->list.GetAt(iX);
		   m_Grid.SetItemText(iRow-1,iX, Elem.title);		// Title
		   m_Grid.SetItemBkColour(iRow-1,iX,RGB(31,102,182));
		   m_Grid.SetItemData(iRow-1,iX,1);
		   
		   int iA = max(m_Grid.GetRowCount(),Elem.value.GetSize()+iRow);
		   m_Grid.SetRowCount(max(m_Grid.GetRowCount(),Elem.value.GetSize()+iRow));

		   for (iY = 0; iY < Elem.value.GetSize(); iY++)		   			 
		   {
			 m_Grid.SetItemText(iY+iRow,iX, Elem.value.GetAt(iY));		// value		   
			 m_Grid.SetItemData(iY+iRow,iX,2);
		   }
	   }
   }
   m_Grid.AutoSize();
}

/////////////////////////////////////////////////////////////////////////////

void CFormLev::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
    NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;    	
	*pResult = 0;
}


void CFormLev::GetData()
{
   int  iColumn = m_Grid.GetColumnCount();
   int  iRow    = m_Grid.GetRowCount();
   int  iData;
   BOOL	bNewCol = TRUE;
   _lev_list	*pList;

   m_Data.elem.RemoveAll();
   for (int iY = 0; iY < iRow ; iY++)
   {
	 for (int iX = 0; iX < iColumn ; iX++)
	 {
	    iData = m_Grid.GetItemData(iY,iX);
		if (iData == 1) // col
		{
			_lev_elem elem;	
			elem.title = m_Grid.GetItemText(iY,iX);
			if (bNewCol) 
			{
				_lev_list aList;				
				m_Data.elem.AddTail(aList);
				bNewCol = FALSE;
			}			
						
			pList = &m_Data.elem.GetTail();			
			pList->list.Add(elem);
		}
		else if (iData == 2) // Data
		{
			bNewCol = TRUE;
			pList = &m_Data.elem.GetTail();		
			if (iX >= pList->list.GetSize())
			{
				_lev_elem elem;	
				pList->list.Add(elem);
			}
			_lev_elem elem;
			elem = pList->list.GetAt(iX);						
			elem.value.Add(m_Grid.GetItemText(iY,iX));
			pList->list.SetAt(iX,elem);			
		}
	 }
   }  
}

/////////////////////////////////////////////////////////////////////////////
void CFormLev::OnApply() 
{
	_entry* pData = m_pEntry;
	if (!pData) return;

	char *pInput;
	int  iSize;

	GetData();

	if (m_Data.EncodeLev(&pInput,&iSize))
	{
    pData->UpdateInput((unsigned char *)pInput,iSize);
	  delete []pInput;
	}		
}
