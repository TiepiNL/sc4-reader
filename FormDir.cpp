// FormDir.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "dlgprogress.h"
#include "FormDir.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormDir

IMPLEMENT_DYNCREATE(CFormDir, CFormView)

CFormDir::CFormDir()
	: CFormView(CFormDir::IDD)
{
	//{{AFX_DATA_INIT(CFormDir)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CFormDir::~CFormDir()
{
}

void CFormDir::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormDir)
	DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormDir, CFormView)
	//{{AFX_MSG_MAP(CFormDir)
	ON_WM_SIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFormDir message handlers

void CFormDir::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
	OnSize(0,m_iCX,m_iCY);
	
}

void CFormDir::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);
	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;
	
	if (m_Grid.m_hWnd)
		m_Grid.SetWindowPos(NULL,0,0,cx,cy,SWP_NOZORDER);		
}

/////////////////////////////////////////////////////////////////////////////
void  CFormDir::SetData(_entry *pData)
{
	m_pEntry = pData;

	char *pBuffer;
	ULONG  iSize;

	if (!pData) return;

  pData->GetRawFile(&pBuffer,&iSize);  
	Display(pBuffer,iSize);
}
  
/////////////////////////////////////////////////////////////////////////////
void CFormDir::Display(char *pBuffer, int iSize) 
{
  BOOL     bFound;
	CString  csNum;
  CString  csType,csGroup,csInstance,csUnknown;
  DWORD    dwType,dwGroup,dwInstance,dwUnknown;
  DWORD    dwHType,dwHGroup,dwHInstance;
  POSITION pos,oldPos;
  _entry   *pFile;
  _directory dirData,*pDirData;
  int      iY;

  CSave	* pSave = GetDocument()->GetSave();
	if (!pSave) return;
  
  int iBlock = iSize/16;

	m_Grid.DeleteAllItems();  
	m_Grid.SetColumnCount(5);
	m_Grid.SetRowCount(iBlock+1);
  m_Grid.SetFixedRowCount(1);
  
  m_Grid.SetItemText(0,0,"Num");
	m_Grid.SetItemText(0,1,"Type");
  m_Grid.SetItemText(0,2,"Group");
  m_Grid.SetItemText(0,3,"Instance");
  m_Grid.SetItemText(0,4,"Memory");
	

  CDlgProgress Dlg(iBlock,this);
  Dlg.OpenWindow();
  
  oldPos = NULL;
  m_aDir.RemoveAll();
  for (int iX = 0; iX < iBlock; iX++)
  {
    if (!ProgressCallBack((long)&Dlg,iX)) break;
    
    dwType     = *(long*)(pBuffer+iX*16);
    dwGroup    = *(long*)(pBuffer+iX*16+4);
    dwInstance = *(long*)(pBuffer+iX*16+8);
    dwUnknown  = *(long*)(pBuffer+iX*16+12);
    
    bFound = FALSE;
    if (oldPos)
    {
      for (pos = oldPos, iY = 0; pos && !bFound && iY<100; iY++)
      {
        oldPos      = pos;
        pFile       = &pSave->m_aEntries.GetNext(pos);
        dwHType     = *(long*)(pFile->buffer);
        dwHGroup    = *(long*)(pFile->buffer+4);
        dwHInstance = *(long*)(pFile->buffer+8);       
        bFound      = (dwType == dwHType && dwGroup == dwHGroup && dwInstance == dwHInstance);
      }
    }
    if (!bFound)
      for (pos = pSave->m_aEntries.GetHeadPosition(); pos && !bFound;)
      {
        oldPos      = pos;
        pFile       = &pSave->m_aEntries.GetNext(pos);
        dwHType     = *(long*)(pFile->buffer);
        dwHGroup    = *(long*)(pFile->buffer+4);
        dwHInstance = *(long*)(pFile->buffer+8);       
        bFound      = (dwType == dwHType && dwGroup == dwHGroup && dwInstance == dwHInstance);			   
      }
      
      dirData.order	= (bFound && pFile)?pFile->order:-1;
      dirData.type	= dwType;
      dirData.group	= dwGroup;
      dirData.instance= dwInstance;
      dirData.unknown = dwUnknown;
      dirData.entry		= (bFound)?pFile:0;
      m_aDir.AddTail(dirData);
  }
  


  for (pos = m_aDir.GetHeadPosition(),iX=0; pos; iX++)
  {
    oldPos = pos;
    pDirData = &m_aDir.GetNext(pos);    
    csNum.Format("%d",pDirData->order);
    csInstance.Format("0x%08X",pDirData->instance);
    csType.Format("0x%08X",pDirData->type);
    csGroup.Format("0x%08X",pDirData->group);            			    
    csUnknown.Format("%d",pDirData->unknown);  
         
    m_Grid.SetItemText(iX+1,0,csNum);
    m_Grid.SetItemText(iX+1,1,csType);
    m_Grid.SetItemText(iX+1,2,csGroup);
    m_Grid.SetItemText(iX+1,3,csInstance);
    m_Grid.SetItemText(iX+1,4,csUnknown);
  }	
  m_Grid.AutoSizeColumns();
  m_Grid.Invalidate();
}

