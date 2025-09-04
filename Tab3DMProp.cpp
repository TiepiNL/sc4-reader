// Tab3DMProp.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "s3d_ext.h"
#include "ReaderDoc.h"


#include "Tab3DMProp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTab3DMProp dialog


CTab3DMProp::CTab3DMProp(long *pData, CWnd* pParent,CReaderDoc* pDoc)
	: CTabPageSSL(CTab3DMProp::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTab3DMProp)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pDoc = pDoc;  
  m_pS3D = pData;
}

CTab3DMProp::~CTab3DMProp()
{  
}


void CTab3DMProp::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTab3DMProp)
	 DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTab3DMProp, CTabPageSSL)
	//{{AFX_MSG_MAP(CTab3DMProp)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
  ON_NOTIFY(GVN_ENDLABELEDIT, FG_grid, OnGridEndEdit)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTab3DMProp message handlers
BOOL CTab3DMProp::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();    
  _s3d_properties  Block;
  long lCount = GetBlocksCount(*m_pS3D,6);
  for (int iX = 0; iX < lCount; iX++)
  {
     GetBlocksP(*m_pS3D,iX,&Block);
     m_aBlock.AddTail(Block);
  }
  Display();
  

  return TRUE;
}

void CTab3DMProp::OnActivatePage (int nIndex) 
{  
  m_aBlock.RemoveAll();
  _s3d_properties  Block;
  long lCount = GetBlocksCount(*m_pS3D,6);
  for (int iX = 0; iX < lCount; iX++)
  {
     GetBlocksP(*m_pS3D,iX,&Block);
     m_aBlock.AddTail(Block);
  }

  Display();
}



void CTab3DMProp::Display()
{
  CString			    csTmp;
	int             iRow,iIndx;
  POSITION        pos,oldPos;
  _s3d_properties *pProp;

  m_Grid.DeleteAllItems();

  m_Grid.SetColumnCount(4);
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetItemText(0,0, "Block"); 
  m_Grid.SetItemText(0,1, "meshIndex"); 
  m_Grid.SetItemText(0,2, "frameNumber"); 
  m_Grid.SetItemText(0,3, "keyName");     
  m_Grid.SetItemText(0,3, "valueName");       
  m_Grid.SetItemData(0,0,0);

  for (pos = m_aBlock.GetHeadPosition(),iIndx=0; pos;iIndx++)
  {
    oldPos = pos;
    pProp = &m_aBlock.GetNext(pos);
    csTmp.Format("%d");
    iRow = m_Grid.InsertRow(csTmp);    
    m_Grid.SetItemTextFmt(iRow,1,"%d",pProp->meshIndex);
    m_Grid.SetItemTextFmt(iRow,2,"%d",pProp->frameNumber);
    m_Grid.SetItemTextFmt(iRow,3,"%s",pProp->keyName);
    m_Grid.SetItemTextFmt(iRow,4,"%s",pProp->valueName);
    m_Grid.SetItemData(iRow,0,(long)oldPos);
    m_Grid.SetItemData(iRow,1,iIndx);
  }
  m_Grid.ExpandColumnsToFit();
}

void CTab3DMProp::OnSize(UINT nType, int cx, int cy) 
{
	CTabPageSSL::OnSize(nType, cx, cy);
	  
  if (m_Grid.m_hWnd)	 
  {
     m_Grid.SetWindowPos(NULL,0,0,cx,cy,SWP_NOMOVE|SWP_NOZORDER);    		   
     m_Grid.ExpandColumnsToFit();
  }
}

void CTab3DMProp::OnGridEndEdit(NMHDR *pNotifyStruct, LRESULT* pResult)
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;    	
  *pResult = 0;

  CString csTmp;

  if (pItem->iRow <= 0) return;
  POSITION pos = (POSITION)m_Grid.GetItemData(pItem->iRow,0);
  int      iIndx = m_Grid.GetItemData(pItem->iRow,1);
  if (!pos) return;

  _s3d_properties *pProp = &m_aBlock.GetAt(pos);
  csTmp = m_Grid.GetItemText(pItem->iRow,1);  pProp->meshIndex = atoi(csTmp);
  csTmp = m_Grid.GetItemText(pItem->iRow,2);  pProp->frameNumber = atoi(csTmp);
  csTmp = m_Grid.GetItemText(pItem->iRow,3);  pProp->keyName = csTmp;
  csTmp = m_Grid.GetItemText(pItem->iRow,4);  pProp->valueName = csTmp;
  SetBlocksP(*m_pS3D, iIndx,pProp);
}