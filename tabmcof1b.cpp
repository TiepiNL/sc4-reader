// tabmcof1b.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "tabmcof1b.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTabMCOF1b dialog


CTabMCOF1b::CTabMCOF1b(DWORD dwInstance,CReaderDoc *pDoc,CWnd* pParent /*=NULL*/)
	: CTabPageSSL(CTabMCOF1b::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTabMCOF1b)
	//}}AFX_DATA_INIT
  m_dwInstance = dwInstance;
  m_pDoc       = pDoc;
}


void CTabMCOF1b::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTabMCOF1b)
	DDX_Control(pDX, ED_type, m_ED_type);
	DDX_Control(pDX, ED_u3, m_ED_u3);
	DDX_Control(pDX, ED_u2, m_ED_u2);
	DDX_Control(pDX, ED_u1, m_ED_u1);
	DDX_Control(pDX, BT_sync_f1b, m_BT_sync_f1b);
  DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTabMCOF1b, CTabPageSSL)
	//{{AFX_MSG_MAP(CTabMCOF1b)
	ON_WM_SIZE()
	ON_BN_CLICKED(BT_sync_f1b, OnSyncF1B)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTabMCOF1b message handlers

BOOL CTabMCOF1b::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();
	 
	m_pEntry = m_pDoc->GetSave()->FastSearchInstance(m_dwInstance,ENT_F1B,NULL);	
	if (m_pEntry)	
  {
    char *pBuffer;
	  ULONG  iSize;
    m_pEntry->GetRawFile(&pBuffer,&iSize);		

    m_Data.f1b_elem.RemoveAll();
   	m_Data.DecodeF1B(m_pEntry);  
    Display();
  } 

	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void  CTabMCOF1b::Display()
{
  CString csTmp;

	m_Grid.DeleteAllItems();  
	m_Grid.SetColumnCount(7);
  m_Grid.SetFixedRowCount(1);
	m_Grid.SetRowCount(m_Data.f1b_elem.GetSize()+1);
	
	m_Grid.SetItemText(0,0,"plane");
  m_Grid.SetItemText(0,1,"unknown");
  m_Grid.SetItemText(0,2,"file pos");
  m_Grid.SetItemText(0,3,"width");
  m_Grid.SetItemText(0,4,"height");
  m_Grid.SetItemText(0,5,"pos1");
  m_Grid.SetItemText(0,6,"pos2");
  for (int iX = 0; iX < 7; iX++)
	  m_Grid.SetItemBkColour(0,iX,RGB(31,102,182));
	  
  csTmp.Format("0x%08X",m_Data.f1b_type);
  m_ED_type.SetWindowText(csTmp);
  csTmp.Format("0x%08X",m_Data.unknown1);
  m_ED_u1.SetWindowText(csTmp);
  csTmp.Format("0x%08X",m_Data.unknown2);
  m_ED_u2.SetWindowText(csTmp);
  csTmp.Format("0x%08X",m_Data.unknown3);
  m_ED_u3.SetWindowText(csTmp);

  _f1b_elem *pElem;
	for (iX = 0; iX < m_Data.f1b_elem.GetSize(); iX++)
	{
    pElem = &m_Data.f1b_elem.GetAt(iX);
	  csTmp.Format("%d",pElem->plane);
	  m_Grid.SetItemText(iX+1,0,csTmp);
	  csTmp.Format("0x%08X",pElem->unknown1);
	  m_Grid.SetItemText(iX+1,1,csTmp);
    csTmp.Format("%d",pElem->file_pos);
	  m_Grid.SetItemText(iX+1,2,csTmp);
    csTmp.Format("%d",pElem->width);
	  m_Grid.SetItemText(iX+1,3,csTmp);
    csTmp.Format("%d",pElem->height);
	  m_Grid.SetItemText(iX+1,4,csTmp);
    csTmp.Format("%d",pElem->pos1);
	  m_Grid.SetItemText(iX+1,5,csTmp);
    csTmp.Format("%d",pElem->pos2);
	  m_Grid.SetItemText(iX+1,6,csTmp);
	}	
  m_Grid.ExpandColumnsToFit();
}

void CTabMCOF1b::OnSize(UINT nType, int cx, int cy) 
{
	CTabPageSSL::OnSize(nType, cx, cy);
	
 	if (m_Grid.m_hWnd)
  {
		m_Grid.SetWindowPos(NULL,0,0,cx,cy-60,SWP_NOMOVE|SWP_NOZORDER);		
    m_Grid.ExpandColumnsToFit();
  }
}

void CTabMCOF1b::OnSyncF1B() 
{
	_entry *pEntry = m_pDoc->GetSave()->FastSearchInstance(m_dwInstance,ENT_F1B,NULL);	
	if (pEntry)	
		GetParentFrame()->SendMessage(WM_USER_SELENTRY,1,(long)pEntry);	
	
}
