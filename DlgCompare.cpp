//////////////////////////////////////////////////////////////////////
///////                                                        ///////
///////    Compare two dats & display the result               ///////
///////                                                        ///////
///////                                                        ///////
//////////////////////////////////////////////////////////////////////
// Resource ID : IDD_COMPARE
// DlgCompare.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "DlgCompare.h"
#include "DlgProgress.h"
#include "DlgHexCmp.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgCompare dialog


CDlgCompare::CDlgCompare(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgCompare::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgCompare)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pFile1 = NULL;
  m_pFile2 = NULL;
}

CDlgCompare::~CDlgCompare()
{
  if (m_pFile1) delete m_pFile1;
  if (m_pFile2) delete m_pFile2;
}

void CDlgCompare::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgCompare)
	DDX_Control(pDX, FC_text, m_FC_text);
	DDX_Control(pDX, FC_same, m_FC_same);
	DDX_Control(pDX, FC_size, m_FC_size);
	DDX_Control(pDX, ST_file1, m_ST_file1);
	DDX_Control(pDX, ST_file2, m_ST_file2);
  DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgCompare, CDialog)
	//{{AFX_MSG_MAP(CDlgCompare)
	ON_BN_CLICKED(PB_file1, OnFile1)
	ON_BN_CLICKED(PB_file2, OnFile2)
	ON_BN_CLICKED(PB_search, OnSearch)
	ON_BN_CLICKED(FC_same, OnRefresh)
	ON_BN_CLICKED(FC_size, OnRefresh)
	ON_BN_CLICKED(FC_text, OnRefresh)
	ON_BN_CLICKED(ED_viewdiff, OnViewDiff)
	//}}AFX_MSG_MAP
  ON_NOTIFY(NM_DBLCLK, FG_grid, OnGridDblClick)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgCompare message handlers

BOOL CDlgCompare::OnInitDialog() 
{
	CDialog::OnInitDialog();  
	
  m_Grid.SetRowCount(1);
  m_Grid.SetFixedRowCount(1);
  m_Grid.SetColumnCount(5);
  m_Grid.SetItemText(0,0,"Num");
  m_Grid.SetItemText(0,1,"Type");  
  m_Grid.SetItemText(0,2,"");
  m_Grid.SetItemText(0,3,"Type");
  m_Grid.SetItemText(0,4,"Num");

  m_FC_same.SetCheck(1);
  m_FC_size.SetCheck(1);
  m_FC_text.SetCheck(1);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

static char BASED_CODE szFilter[] = "DAT Files (*.dat)|*.dat|All Files (*.*)|*.*||";

void CDlgCompare::OnFile1() 
{
	CXFileDialog dlg(TRUE, "dat", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST,szFilter);
  if (dlg.DoModal()==IDOK)
  {
    m_csFile1 = dlg.GetPathName();
    m_ST_file1.SetWindowText(m_csFile1);
  }	
}

void CDlgCompare::OnFile2() 
{
	CXFileDialog dlg(TRUE, "dat", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST,szFilter);
	if (dlg.DoModal()==IDOK)
  {
    m_csFile2 = dlg.GetPathName();
    m_ST_file2.SetWindowText(m_csFile2);
  }	
}



void CDlgCompare::OnSearch() 
{  
  _entry     *pEntry,*pRef;
  POSITION    pos,oldPos,pos2;  	
  int         iX(0);
  BOOL        bFound;
  _option     Option;  
  _dlg_compare  *pCompare;
  
  if (m_pFile1) delete m_pFile1;
  if (m_pFile2) delete m_pFile2;
  m_pFile1 = NULL;
  m_pFile2 = NULL;
  if (!m_csFile1.IsEmpty())
    m_pFile1 = new CSave(m_csFile1,&Option);
  if (!m_csFile2.IsEmpty())
    m_pFile2 = new CSave(m_csFile2,&Option);

  if (m_pFile1) m_pFile1->Read();
  if (m_pFile2) m_pFile2->Read();

  m_aCompare.RemoveAll();
  if (m_pFile1)
  {
   CDlgProgress Dlg(m_pFile1->m_aEntries.GetCount(),this,"Adding File 1");
   Dlg.OpenWindow();
  
   for (pos = m_pFile1->m_aEntries.GetHeadPosition(),iX = 0; pos; iX++)
   {
     if (!ProgressCallBack((long)&Dlg,iX)) break;
    
     oldPos = pos;
     pEntry = &m_pFile1->m_aEntries.GetNext(pos);
     _dlg_compare Data(oldPos,NULL);       
     m_aCompare.AddTail(Data);   
   }
  }

  char *pBuffer1,*pBuffer2;
  ULONG   iSize1,iSize2;

  if (m_pFile2)
  {
     CDlgProgress Dlg(m_pFile2->m_aEntries.GetCount(),this,"Adding File 2");
     Dlg.OpenWindow();
  
     for (pos = m_pFile2->m_aEntries.GetHeadPosition(),iX=0; pos; iX++)
     {
           if (!ProgressCallBack((long)&Dlg,iX)) break;
    
           oldPos = pos;
           bFound = FALSE;
           pEntry = &m_pFile2->m_aEntries.GetNext(pos);

           if (m_pFile1)
             for (pos2 = m_aCompare.GetHeadPosition(); pos2 && !bFound; )
             {       
               pCompare = &m_aCompare.GetNext(pos2);
               if (pCompare->pos1)
               {
                  pRef   = &m_pFile1->m_aEntries.GetAt(pCompare->pos1);
                  bFound = (memcmp(pRef->buffer,pEntry->buffer,12)==0);   
               }
             }
           if (!bFound)
           {
              _dlg_compare Data(NULL,oldPos);       
              m_aCompare.AddTail(Data);
           }
           else if (pCompare && pRef)
           {
              pCompare->pos2 = oldPos;          
              pEntry->GetFile(&pBuffer1,&iSize1);    
              pRef->GetFile(&pBuffer2,&iSize2);

              if (iSize1 != iSize2)          
                pCompare->result = 1;
              else
              {
                int iRet = memcmp(pBuffer1,pBuffer2,iSize1);
                if (iRet == 0)                 
                   pCompare->result = 0;          
                else                  
                  pCompare->result = 2;          
              }
           }   
    }
  }
  
  OnRefresh();
}


////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
void CDlgCompare::OnRefresh() 
{
  BeginWaitCursor();
  m_Grid.SetRedraw(FALSE);
  m_Grid.DeleteNonFixedRows();
  m_Grid.SetRedraw(TRUE);
  EndWaitCursor();
  m_Grid.Invalidate();

  POSITION    pos,oldPos;
  CString     csOrder,csType,csGroup;
  char        *pBuffer1,*pBuffer2;
  _entry      *pEntry,*pRef;
  ULONG       iSize1,iSize2;
  int         iRow,iX;
  _dlg_compare *pCmp;
  CDlgProgress Dlg(m_aCompare.GetCount(),this,"Display");
  Dlg.OpenWindow();

  BOOL bSame = m_FC_same.GetCheck();
  BOOL bText = m_FC_text.GetCheck();
  BOOL bSize = m_FC_size.GetCheck();
  
  for (pos = m_aCompare.GetHeadPosition(),iX=0; pos; iX++)
  {
    if (!ProgressCallBack((long)&Dlg,iX)) break;
    
    oldPos = pos;
    pCmp   = &m_aCompare.GetNext(pos);
    pEntry = NULL;
    pRef   = NULL;
    if (pCmp->pos1)
      pEntry = &m_pFile1->m_aEntries.GetAt(pCmp->pos1);
    if (pCmp->pos2)
      pRef = &m_pFile2->m_aEntries.GetAt(pCmp->pos2);
        
    if (pCmp->result == 0 && !bSame) continue;
    if (pCmp->result == 1 && !bSize) continue;
    if (pCmp->result == 2 && !bText) continue;

    iRow    = m_Grid.InsertRow("");

    if (pEntry)
    {
      pEntry->GetFile(&pBuffer1,&iSize1);
      csOrder.Format("%d",pEntry->order);    
      csType  = GetPreview(pEntry->flag);
      csGroup = GetNameFromTypeID(pEntry->GetType());      
      m_Grid.SetItemText(iRow,0,csOrder);
      m_Grid.SetItemText(iRow,1,csType+CString(" ")+csGroup);
      m_Grid.SetItemData(iRow,0,(long)oldPos);
      m_Grid.SetItemBkColour(iRow,0,RGB(5,168,221));
      m_Grid.SetItemBkColour(iRow,1,RGB(5,168,221));
    }
    if (pRef)
    {
      pRef->GetFile(&pBuffer2,&iSize2);
      csOrder.Format("%d",pRef->order);    
      csType  = GetPreview(pRef->flag);
      csGroup = GetNameFromTypeID(pRef->GetType());      
      m_Grid.SetItemText(iRow,4,csOrder);
      m_Grid.SetItemText(iRow,3,csType+CString(" ")+csGroup);
      m_Grid.SetItemData(iRow,4,(long)oldPos);
      m_Grid.SetItemBkColour(iRow,3,RGB(5,168,221));
      m_Grid.SetItemBkColour(iRow,4,RGB(5,168,221));
    }
    
    switch (pCmp->result)          
    {
      case 0 :        
        m_Grid.SetItemBkColour(iRow,2,RGB(0,255,0));              
        m_Grid.SetItemText(iRow,2,"==");
        m_Grid.SetItemData(iRow,2,0);
        break;
      case 1:
        m_Grid.SetItemBkColour(iRow,2,RGB(255,0,0));              
        m_Grid.SetItemText(iRow,2,"size !=");
        m_Grid.SetItemData(iRow,2,1);
        break;
      case 2:      
        m_Grid.SetItemBkColour(iRow,2,RGB(255,255,0));              
        m_Grid.SetItemText(iRow,2,"text !=");
        m_Grid.SetItemData(iRow,2,2);
        break;      
    }
  }
  
  CRect rWnd;
  m_Grid.GetClientRect(rWnd);
  for (iX=0; iX<m_Grid.GetColumnCount(); iX++)
    m_Grid.SetColumnWidth(iX,rWnd.Width()/m_Grid.GetColumnCount());

   Invalidate();
}

/////////////////////////////////////////////////////////////////////////////  
void CDlgCompare::OnGridDblClick(NMHDR *pNotifyStruct, LRESULT* pResult)
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;    
 
  CCellRange CellRange = m_Grid.GetSelectedCellRange();
  if (CellRange.IsValid()) 
  {
     CCellID Cell = CellRange.GetTopLeft();
     POSITION pos = (POSITION)m_Grid.GetItemData(Cell.row,0);
     if (pos)
     {
       _entry       * pEntry = NULL ,*pRef = NULL;
       _dlg_compare * pCmp;
       pCmp = &m_aCompare.GetAt(pos);
       if (pCmp->pos1)
         pEntry = &m_pFile1->m_aEntries.GetAt(pCmp->pos1);
       if (pCmp->pos2)
         pRef = &m_pFile2->m_aEntries.GetAt(pCmp->pos2);    
    
       char *pData1,*pData2;
       ULONG iSize1, iSize2;
       if (pEntry)
         pEntry->GetFile(&pData1,&iSize1);
       if (pRef)
         pRef->GetFile(&pData2,&iSize2);
    
       CDlgHexCmp dlg(pData1,iSize1,pData2,iSize2);
       dlg.DoModal();
     }
  }


  *pResult = 0;
}


void CDlgCompare::OnViewDiff() 
{
  LRESULT result;
	OnGridDblClick(NULL,&result);
}
