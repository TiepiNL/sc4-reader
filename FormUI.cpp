// FormUI.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgProgress.h"
#include "common.h"
#include "FormUI.h"
#include "FormUIPrev.h"
#include "moddialog.h"
#include "dlgUIProp.h"
#include "frameui.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFormUI      
struct _col_prop
{
  LPCSTR prop;
  int    col;
  int    group;
};

#define G_GEN     0
#define G_WND     1
#define G_TXT     2
#define G_BTN     3
#define G_WND_FLG 4
#define G_GRID    5

_col_prop ColProp[] = 
{
  {"clsid",                     0 , G_GEN},  
  {"iid",                       0 , G_GEN},
  {"  ",                        0 , G_GEN},
  {"id",                        0 , G_GEN},
  {"area",                      0 , G_GEN},
  {"caption",                   0 , G_GEN},
  {"fillcolor",                 0 , G_WND},  
  {"transparent",               0 , G_WND},
  {"image",                     0 , G_WND},  
  {"fill",                      0 , G_WND},
  {"style",                     0 , G_WND},  
  {"align",                     0 , G_WND},
  {"gutters",                   0 , G_WND},  
  {"imagerect",                 0 , G_WND},  
  {"transparentbkg",            0 , G_WND},  
  {"edgeimage",                 0 , G_WND}, 
  {"blttype",                   0 , G_WND},
  {"showcaption",               0 , G_BTN},  
  {"autosize",                  0 , G_BTN},
  {"wrapcaption",               0 , G_BTN},
  {"shiftcaption",              0 , G_BTN},
  {"tips",                      0 , G_BTN},
  {"tiptext",                   0 , G_BTN},
  {"tipsdelay",                 0 , G_BTN},
  {"tipstimeout",               0 , G_BTN},
  {"toggle",                    0 , G_BTN},
  {"triggerondown",             0 , G_BTN},
  {"btnclicksnd",               0 , G_BTN},
  {"colorfontnormal",           0 , G_BTN},
  {"colorfontdisabled",         0 , G_BTN},
  {"colorfonthilited",          0 , G_BTN},
  {"colorfontnormalbkg",        0 , G_BTN},
  {"colorfontdisabledbkg",      0 , G_BTN},
  {"colorfonthilitedbkg",       0 , G_BTN},  
  {"font",                      0 , G_TXT},    
  {"notify",                    0 , G_TXT},
  {"wrapped",                   0 , G_TXT},
  {"opaque",                    0 , G_TXT}, 
  {"textoffsets",               0 , G_TXT},      
  {"winflag_visible",           0 , G_WND_FLG},
  {"winflag_enabled",           0 , G_WND_FLG},
  {"winflag_moveable",          0 , G_WND_FLG},
  {"winflag_sizeable",          0 , G_WND_FLG},
  {"winflag_sortable",          0 , G_WND_FLG},  
  {"winflag_pbuff",             0 , G_WND_FLG},
  {"winflag_pbufftrans",        0 , G_WND_FLG},
  {"winflag_pbufferase",        0 , G_WND_FLG},
  {"winflag_pbuffvid",          0 , G_WND_FLG},
  {"winflag_alphablend",        0 , G_WND_FLG},
  {"winflag_acceptfocus",       0 , G_WND_FLG},
  {"winflag_mousetrans",        0 , G_WND_FLG},
  {"winflag_ignoremouse",       0 , G_WND_FLG},    
  {"selrule",                   0 , G_GRID},    
  {"maxselcount",               0 , G_GRID},    
  {"olinecolor",                0 , G_GRID},    
  {"dcolwidth",                 0 , G_GRID},    
  {"drowheight",                0 , G_GRID},    
  {"colhdrsz",                  0 , G_GRID},    
  {"rowhdrsz",                  0 , G_GRID},    
  {"fnone",                     0 , G_GRID},    
  {"fedit",                     0 , G_GRID},    
  {"fhscroll",                  0 , G_GRID},    
  {"fvscroll",                  0 , G_GRID},    
  {"fcolheading",               0 , G_GRID},    
  {"frowheading",               0 , G_GRID},    
  {"fcolgrid",                  0 , G_GRID},    
  {"frowgrid",                  0 , G_GRID},    
  {"finsmode",                  0 , G_GRID},    
  {"fopqbkgnd",                 0 , G_GRID},    
  {"fdoutline",                 0 , G_GRID},    
  {"fdgridoutline",             0 , G_GRID},    
  {"fcellwrap",                 0 , G_GRID},    
  {"fallownosel",               0 , G_GRID},    
  {"ffixcolcnt",                0 , G_GRID},    
  {"ffixrowcnt",                0 , G_GRID},    
  {"fdpastlastcol",             0 , G_GRID},    
  {"fdpastlastrow",             0 , G_GRID},    
  {"fcelloverlap",              0 , G_GRID},    
  {"fdrpdnmenu",                0 , G_GRID},    
  {"fhlcelldata",               0 , G_GRID},    
  {"fdefault",                  0 , G_GRID},    
  {"fall",                      0 , G_GRID},    
  {"colgridclr",                0 , G_GRID},    
  {"rowgridclr",                0 , G_GRID},    
  {"wingridcol",                0 , G_GRID},    
  {"fdefault",                  0 , G_GRID},      
  {0},
};

IMPLEMENT_DYNCREATE(CFormUI, CFormView)

CFormUI::CFormUI()
	: CFormView(CFormUI::IDD)
{
	//{{AFX_DATA_INIT(CFormUI)
	//}}AFX_DATA_INIT
	m_iCX = m_iCY = 0;
  m_pUIProp = NULL;

  int iCol = 0;
  while (ColProp[iCol].prop)
  {
    ColProp[iCol].col = iCol;
    iCol++;
  }    
}

CFormUI::~CFormUI()
{
  if (m_pUIProp) delete (CDlgUIProp*)m_pUIProp;
}

void CFormUI::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFormUI)	
  DDX_Control(pDX, FG_grid, m_Grid);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFormUI, CFormView)
	//{{AFX_MSG_MAP(CFormUI)	
	ON_WM_SIZE()
	ON_WM_DESTROY()	
	ON_WM_HSCROLL()
	ON_WM_VSCROLL()
  ON_WM_ERASEBKGND()
	//}}AFX_MSG_MAP
  ON_NOTIFY(NM_RCLICK, FG_grid, OnGridRButton)
  ON_NOTIFY(NM_DBLCLK, FG_grid, OnGridDblClick)
  ON_NOTIFY(NM_CLICK, FG_grid, OnGridClick)
  ON_NOTIFY(GVN_SELCHANGING, FG_grid, OnGridSelchanging)  
  ON_MESSAGE(WM_USER_UI, OnChangedUI)
  ON_MESSAGE(WM_USER_CANEXIT, OnCanExit)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CFormUI message handlers

void CFormUI::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
  m_pUIProp = new CDlgUIProp(this);

  m_BtnDataBase.SetGrid( &m_Grid);

	OnSize(0,m_iCX,m_iCY);
}

void CFormUI::OnDestroy() 
{
  _preview_ui *pData;
  for (POSITION pos = m_aPreview.GetHeadPosition(); pos;)
  {
    pData = &m_aPreview.GetNext(pos);
    if (pData->img) delete pData->img;
  }
  
  if (m_pUIProp)	
    ((CDlgUIProp*)m_pUIProp)->DestroyWindow();

	CFormView::OnDestroy();  
}

void CFormUI::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);	
	SetScrollSizes(MM_TEXT, CSize(cx, cy));
	m_iCX = cx;
	m_iCY = cy;

	if (m_Grid.m_hWnd)
		m_Grid.SetWindowPos(NULL,0,0,cx,cy,SWP_NOMOVE|SWP_NOZORDER);						  
}


/////////////////////////////////////////////////////////////////////////////
// CFormUI message handlers
void  CFormUI::SetData(CReaderDoc *pDoc,_entry *pData,LPVOID pFormUIPrev)
{
	m_pEntry = pData;
  m_pDoc   = pDoc;
		
	if (!pData) return;

  m_bModified = FALSE;

	char *pBuffer;
	ULONG   iSize;		

  m_pFormUIPrev = pFormUIPrev;
  
  _preview_ui *pPreview;
  for (POSITION pos = m_aPreview.GetHeadPosition(); pos;)
  {
    pPreview = &m_aPreview.GetNext(pos);
    if (pPreview->img) delete pPreview->img;
  }  
  m_aPreview.RemoveAll();
	
  pData->GetFile(&pBuffer,&iSize);  

  UIParse.DeleteParse(&UIParse.m_Legacy);  
  UIParse.m_Legacy.legacy_list.RemoveAll();  
  UIParse.Parse(pBuffer);
	RefreshColumn();  
  OnPreview();
  ((CFormUIPrev*)m_pFormUIPrev)->SetData(pDoc,&m_aPreview);
}

void CFormUI::Save()
{
  CSave	* pSave = m_pDoc->GetSave();	 
	if (!pSave) return;	

	_entry* pData = m_pEntry;
	if (!pData) return;

  CString csOutput;

	UIParse.Encode(csOutput);
  pSave->UpdateInput((unsigned char*)(LPCSTR)csOutput,csOutput.GetLength(),m_pEntry);       
  m_bModified = FALSE;  
}

LRESULT CFormUI::OnCanExit(WPARAM wParam, LPARAM lParam)
{
  return (m_bModified)?2:0;  
}

/////////////////////////////////////////////////////////////////////////////
int GetNbLine(_ui_legacy* pUILegacy)
{
  _ui_legacy *pLegacy;
  int iSize = (pUILegacy->root)?0:1;

  if (pUILegacy->legacy_list.GetCount())
  {    
    if (pUILegacy->legacy_list.GetCount()) iSize++;
    for (POSITION pos = pUILegacy->legacy_list.GetHeadPosition(); pos;)
    {
      pLegacy = (_ui_legacy*)pUILegacy->legacy_list.GetNext(pos);
      iSize += GetNbLine(pLegacy);
    }
  }
  return iSize;
}

void SetTreeLevelArray(_ui_legacy* pUILegacy,unsigned char * pArray,int iLevel)
{
  _ui_legacy *pLegacy;  
    
   *(unsigned char*)(pArray+pUILegacy->line-1) = iLevel;       

  if (pUILegacy->legacy_list.GetCount())
  {   
    if (!pUILegacy->root)
        *(unsigned char*)(pArray+pUILegacy->line+1-1) = ++iLevel;        
    for (POSITION pos = pUILegacy->legacy_list.GetHeadPosition(); pos;)
    {
      pLegacy = (_ui_legacy*)pUILegacy->legacy_list.GetNext(pos);      
      SetTreeLevelArray(pLegacy,pArray,iLevel+1);
    }
  }
}

void CFormUI::DisplayLine(_ui_legacy* pUILegacy)
{
  int   iCol = 0;
  BOOL  bFound;
  _ui_prop   *pProp;

  for (POSITION pos = pUILegacy->prop_list.GetHeadPosition(); pos;)
  {
    pProp = &pUILegacy->prop_list.GetNext(pos);
   
    iCol   = 0;
    bFound = FALSE;
    while (ColProp[iCol].prop && !bFound)
    {
      if (ColProp[iCol].prop == pProp->prop && ColProp[iCol].col != -1)
      {
        bFound = TRUE;
        m_Grid.SetItemText(pUILegacy->line,ColProp[iCol].col,pProp->value);           
      }
      iCol++;
    }
  }
}


void CFormUI::FillGrid(_ui_legacy* pUILegacy)
{
  _ui_legacy *pLegacy;    
  POSITION   pos;  
  CGridBtnCell* pGridBtnCell;
  GV_ITEM   Item;

  
  m_Grid.SetItemData(pUILegacy->line,1,(long)pUILegacy);
  m_Grid.SetItemText(pUILegacy->line,0,(pUILegacy->root)?"ROOT":"LEGACY");        
  DisplayLine(pUILegacy);  
  m_Grid.SetCellType(pUILegacy->line,ColProp[2].col, RUNTIME_CLASS(CGridBtnCell));            
  pGridBtnCell = (CGridBtnCell*)m_Grid.GetCell(pUILegacy->line,ColProp[2].col);
  pGridBtnCell->SetBtnDataBase( &m_BtnDataBase);
  pGridBtnCell->SetupBtns(0,DFC_BUTTON,DFCS_BUTTONCHECK|DFCS_CHECKED,CGridBtnCellBase::CTL_ALIGN_CENTER, 15,FALSE,NULL);           


  if (pUILegacy->legacy_list.GetCount())
  {   
    if (!pUILegacy->root)
      m_Grid.SetItemText(pUILegacy->line+1,0,"CHILDREN");        

    for (pos = pUILegacy->legacy_list.GetHeadPosition(); pos;)
    {
      pLegacy = (_ui_legacy*)pUILegacy->legacy_list.GetNext(pos);      
      FillGrid(pLegacy);
    }
  }
}

void CFormUI::Display()
{ 
  int iX, iCol ,iColVisible;
  int iLine = GetNbLine(&UIParse.m_Legacy);
  unsigned char *pTreeLevelAr = new unsigned char[iLine];
  ZeroMemory(pTreeLevelAr,iLine);  
  SetTreeLevelArray(&UIParse.m_Legacy,(pTreeLevelAr),1);    
  
  for (iCol = 0,iColVisible = 0; ;iCol++)  
  {
    if (ColProp[iCol].prop==NULL) break;  
    if (ColProp[iCol].col != -1) iColVisible++;
  }

  m_Grid.DeleteAllItems();
  m_Grid.SetEditable(FALSE);
  m_Grid.SetColumnCount(iColVisible);  
  m_Grid.SetRowCount(1);

  for (iX = 0; iX < iCol ;iX++)   
  {
    if (ColProp[iX].prop && ColProp[iX].col != -1)    
      m_Grid.SetItemText(0,ColProp[iX].col,ColProp[iX].prop);    
  }
  
  m_TreeColumn.TreeSetup( &m_Grid,0,iLine,1,pTreeLevelAr,TRUE,FALSE);
  m_TreeColumn.SetTreeLineColor( RGB( 0, 0, 0xFF) );  

  for (iX = 0; iX<iLine+1;iX++)
    m_Grid.SetItemData(iX,1,0);
  
	FillGrid(&UIParse.m_Legacy);
  delete []pTreeLevelAr;
}

/////////////////////////////////////////////////////////////////////////////  
void CFormUI::OnGridRButton(NMHDR *pNotifyStruct, LRESULT* pResult)
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;    

 	CPoint point;
	GetCursorPos(&point); 
	CMenu Menu;		
	Menu.LoadMenu(IDR_UI_PROP);

  *pResult = 0;
	
	CMenu* popup = Menu.GetSubMenu(0);
	long lRet = popup->TrackPopupMenu(TPM_LEFTALIGN|TPM_RETURNCMD, point.x, point.y, this, NULL); 
  switch (lRet)
  {
    case ID_MENU_UI_PROP:
      {
        _ui_legacy *pLine = (_ui_legacy*)m_Grid.GetItemData(pItem->iRow,1);
        if (pLine)
          OnShowProperty(pLine);        
      }
      break;
    /*case ID_MENU_UI_CUT:
      {
        BOOL bSameLevel = TRUE;
        int  iLevel = -1;
        int  iX;
        _ui_legacy *pLine;

        CCellRange Range = m_Grid.GetCellRange();
        if (Range.IsValid())
        {
          iX = Range.GetMinCol();
          pLine = (_ui_legacy*)m_Grid.GetItemData(iX,1);
          if (pLine)
            iLevel = pLine->level;        
          
          for (; iX < Range.GetMaxRow() && bSameLevel; iX++)
          {
            pLine = (_ui_legacy*)m_Grid.GetItemData(iX,1);
            bSameLevel = pLine->level == iLevel;
          }
          if (!bSameLevel)
          {
            AfxMessageBox("You have to select properties with the same level");
            return;
          }
          
          for (; iX < Range.GetMaxRow() && bSameLevel; iX++)
          {
            pLine = (_ui_legacy*)m_Grid.GetItemData(iX,1);
            bSameLevel = pLine->level == iLevel;
          }
        }

        _ui_legacy *pLine = (_ui_legacy*)m_Grid.GetItemData(pItem->iRow,1);
        if (pLine)
          OnShowProperty(pLine);        
      }
      break;  */

  }
		

 
}

/////////////////////////////////////////////////////////////////////////////  
void CFormUI::OnGridDblClick(NMHDR *pNotifyStruct, LRESULT* pResult)
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;    
 
  _ui_legacy *pLine = (_ui_legacy*)m_Grid.GetItemData(pItem->iRow,1);
  if (pLine)
    OnShowProperty(pLine);          	

  *pResult = 0;
}

void CFormUI::OnGridSelchanging(NMHDR *pNotifyStruct, LRESULT* pResult)
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;    
   
  _ui_legacy *pLine = (_ui_legacy*)m_Grid.GetItemData(pItem->iRow,1);
  if (pLine && m_pUIProp)
    ((CDlgUIProp*)m_pUIProp)->Refresh(pLine);

  *pResult = 0;
}

LRESULT CFormUI::OnChangedUI(WPARAM wParam, LPARAM lParam)
{  
  m_bModified = TRUE;
  DisplayLine(((CDlgUIProp*)m_pUIProp)->m_pLine);
  return 1;
}

/////////////////////////////////////////////////////////////////////////////  
void CFormUI::OnGridClick(NMHDR *pNotifyStruct, LRESULT* pResult)
{
  NM_GRIDVIEW* pItem = (NM_GRIDVIEW*) pNotifyStruct;
  if (pItem->iRow < 0)
        return;

  int nRow = pItem->iRow;
  int nCol = pItem->iColumn;

  CGridBtnCell* pGridBtnCell;
  CGridCellBase* pCell;

  if (nCol == ColProp[2].col)
  {    
    pCell = (CGridBtnCell*)m_Grid.GetCell( nRow, nCol);
    if (pCell && pCell->IsKindOf(RUNTIME_CLASS(CGridBtnCell)))        
    {
        pGridBtnCell = (CGridBtnCell*)pCell;
        UINT uiState = pGridBtnCell->GetDrawCtlState( 0);                
        _ui_legacy *pLine = (_ui_legacy*)m_Grid.GetItemData(pItem->iRow,1);
        if (pLine)
        {
          _preview_ui *pPreview;
          for (POSITION pos = m_aPreview.GetHeadPosition(); pos;)
          {
            pPreview = &m_aPreview.GetNext(pos);
            if (pPreview->pLegacy == pLine)
            {
              pPreview->displayed = (uiState & DFCS_CHECKED)==DFCS_CHECKED;             
              ((CFormUIPrev*)m_pFormUIPrev)->Invalidate();
              break;
            }
          }          
        }       
    }            
  } 
}

/////////////////////////////////////////////////////////////////////////////  
void CFormUI::OnShowProperty(_ui_legacy* pLine)
{   
  if (m_pUIProp)
  {    
    ((CDlgUIProp*)m_pUIProp)->Show();
    ((CDlgUIProp*)m_pUIProp)->Refresh(pLine);
  }
}

/////////////////////////////////////////////////////////////////////////////  
/////////////////////////////////////////////////////////////////////////////  
CRect TextToCRect(CString csTmp)
{
  CRect rArea;
  int   iPos,iT(0),iL(0),iB(0),iR(0);
  if (csTmp.GetLength()>=9)
  {
    if (csTmp[0] == '(') csTmp = csTmp.Right(csTmp.GetLength()-1);
    if (csTmp[csTmp.GetLength()-1] == ')') csTmp = csTmp.Left(csTmp.GetLength()-1);    
    iPos = csTmp.Find(",");
    if (iPos != -1)
    {
      iL    = atoi(csTmp.Left(iPos));
      csTmp = csTmp.Right(csTmp.GetLength()-iPos-1);
      iPos = csTmp.Find(",");
      if (iPos != -1)
      {
        iT    = atoi(csTmp.Left(iPos));
        csTmp = csTmp.Right(csTmp.GetLength()-iPos-1);
        iPos = csTmp.Find(",");
        if (iPos != -1)
        {
          iR    = atoi(csTmp.Left(iPos));
          csTmp = csTmp.Right(csTmp.GetLength()-iPos-1);
          iB    = atoi(csTmp);
          rArea = CRect(iL,iT,iR,iB);
        }
      }
    }    
  }
  return rArea;
}

/////////////////////////////////////////////////////////////////////////////  
/////////////////////////////////////////////////////////////////////////////  
COLORREF TextToColor(CString csTmp)
{
  COLORREF rColor;
  int   iPos,iG(0),iB(0),iR(0);
  if (csTmp.GetLength()>=7)
  {
    if (csTmp[0] == '(') csTmp = csTmp.Right(csTmp.GetLength()-1);
    if (csTmp[csTmp.GetLength()-1] == ')') csTmp = csTmp.Left(csTmp.GetLength()-1);    
    iPos = csTmp.Find(",");
    if (iPos != -1)
    {
      iR    = atoi(csTmp.Left(iPos));
      csTmp = csTmp.Right(csTmp.GetLength()-iPos-1);
      iPos = csTmp.Find(",");
      if (iPos != -1)
      {
        iG    = atoi(csTmp.Left(iPos));
        csTmp = csTmp.Right(csTmp.GetLength()-iPos-1);
        iB    = atoi(csTmp);
        rColor= RGB(iR,iG,iB);
      }
    }    
  }
  return rColor;
}

/////////////////////////////////////////////////////////////////////////////  
/////////////////////////////////////////////////////////////////////////////  
CxImage* TextToCxImage(CReaderDoc *pDoc,CString csTmp)
{
  CxImage *pImg=NULL;
  int   iPos;
  DWORD iG(0),iI(0);
  if (csTmp.GetLength()>=5)
  {
    if (csTmp[0] == '{') csTmp = csTmp.Right(csTmp.GetLength()-1);
    if (csTmp[csTmp.GetLength()-1] == '}') csTmp = csTmp.Left(csTmp.GetLength()-1);    
    iPos = csTmp.Find(",");
    if (iPos != -1)
    {
      iG    = TextToDWORD(CString("0x")+csTmp.Left(iPos));
      csTmp = csTmp.Right(csTmp.GetLength()-iPos-1);
      iI    =  TextToDWORD(CString("0x")+csTmp);
      _entry *pEntry = pDoc->SearchFastInstance(iI,ENT_PNG,iG,FALSE);
      if (pEntry)
      {
         char *pBuffer;
         ULONG iSize;     
         pEntry->GetFile(&pBuffer,&iSize);   
         pImg = new CxImage((BYTE*)pBuffer,iSize,CXIMAGE_FORMAT_PNG);  
         RGBQUAD rTrans; rTrans.rgbBlue = 255; rTrans.rgbGreen = 0; rTrans.rgbRed = 255;         
         rTrans = pImg->GetPixelColor(0,0);         
         pImg->SetTransIndex(0);
         pImg->SetTransColor(rTrans);                
      }
    }    
  }
  return pImg;
}

CxImage* EdgeCxImage(CxImage* pImgSrc, CRect rRect)
{
  
  CxImage *pImg=NULL;
  if (!pImgSrc) return NULL;
  
  pImg = new CxImage(rRect.Width(),rRect.Height(),24,CXIMAGE_FORMAT_PNG);  
  pImg->SetPalette(pImgSrc->GetPalette(),pImgSrc->GetNumColors());
	pImg->SetTransIndex(pImgSrc->GetTransIndex());
	pImg->SetTransColor(pImgSrc->GetTransColor());

  BYTE* pDest = (BYTE*)pImg->GetBits();
	BYTE* pSrc = (BYTE*)pImgSrc->GetBits();

  int iSWidth   = pImgSrc->GetWidth();
  int iSHeight  = pImgSrc->GetHeight();
  int iDWidth   = rRect.Width();
  int iDHeight  = rRect.Height();  
  int iDEff     = pImg->GetEffWidth();
  int iSEff     = pImgSrc->GetEffWidth();
  int iSSize    = pImgSrc->GetSize();
  int iDSize    = pImg->GetSize();
  int iY,iX,iZ;
 
  int iNbCopyX    = (iDWidth)/(iSWidth/3);
  int iNbCopyY    = (iDHeight)/(iSHeight/3);

  int iOffsetS,iOffsetD;

  if (iSWidth == iDWidth &&  iSHeight == iDHeight) 
  {
    delete pImg;
    return pImgSrc;
  }
     
  // interieur
  for (iY = 1; iY < iNbCopyY; iY++)
  {
    for (iX = 1; iX < iNbCopyX; iX++)
    {  
      for (iZ = 0; iZ < (iSHeight/3); iZ++) 
      {       
        iOffsetD = ((iY*(iSHeight/3))*iDEff)+(iX*(iSWidth/3)*3)+(iZ*iDEff);
        iOffsetS = ((iSHeight/3)*iSEff)+((iSWidth/3)*3)+(iZ*iSEff);
        memcpy(pDest+iOffsetD,pSrc+iOffsetS,(iSWidth/3)*3);       
      }
    }    
  }  

  // bord Vertical
  for (iY = 1; iY < iNbCopyY; iY++)
  {
    for (iZ = 0; iZ < (iSHeight/3); iZ++)        
    {
      iOffsetD = ((iY*(iSHeight/3))*iDEff)+(iZ*iDEff);
      iOffsetS = ((iSHeight/3)*iSEff)+(iZ*iSEff);
      memcpy(pDest+iOffsetD,pSrc+iOffsetS,(iSWidth/3)*3);  

      iOffsetD = ((iY*(iSHeight/3))*iDEff)+(iZ*iDEff)+(iDWidth*3-(iSWidth/3)*3);
      iOffsetS = ((iSHeight/3)*iSEff)+(iZ*iSEff)+(iSWidth*3-(iSWidth/3)*3);
      memcpy(pDest+iOffsetD,pSrc+iOffsetS,(iSWidth/3)*3);        
    }
  }
   
  // bord horizontal
  for (iX = 1; iX < iNbCopyX; iX++)
  {
    for (iZ = 0; iZ < (iSHeight/3); iZ++)        
    {
      iOffsetD = (iX*(iSWidth/3)*3)+(iZ*iDEff);
      iOffsetS = (iSWidth/3)*3+(iZ*iSEff);
      memcpy(pDest+iOffsetD,pSrc+iOffsetS,(iSWidth/3)*3);  
      
      iOffsetS = (iSEff*iSHeight)-((iSHeight/3)*iSEff)+(iSWidth/3)*3+(iZ*iSEff);
      iOffsetD = (iDEff*iDHeight)+(iZ*iDEff)-((iSHeight/3)*iDEff)+(iX*(iSWidth/3)*3);
      memcpy(pDest+iOffsetD,pSrc+iOffsetS,(iSWidth/3)*3);              
    }
  } 
    
  // Coin
  for (iY = 0; iY < (iSHeight/3); iY++)        
  {
    iOffsetD = iY*iDEff;
    iOffsetS = iY*iSEff;
    memcpy(pDest+iOffsetD,pSrc+iOffsetS,(iSWidth/3)*3);       

    iOffsetD = (iY*iDEff)+(iDWidth*3-(iSWidth/3)*3);
    iOffsetS = (iY*iSEff)+(iSWidth*3-(iSWidth/3)*3);
    memcpy(pDest+iOffsetD,pSrc+iOffsetS,(iSWidth/3)*3);       

    iOffsetD = iDHeight*iDEff-(iSHeight/3)*iDEff+(iY*iDEff);
    iOffsetS = iSHeight*iSEff-(iSHeight/3)*iSEff+(iY*iSEff);
    memcpy(pDest+iOffsetD,pSrc+iOffsetS,(iSWidth/3)*3);       

    iOffsetD = iDHeight*iDEff-(iSHeight/3)*iDEff+(iY*iDEff)+(iDWidth*3-(iSWidth/3)*3);
    iOffsetS = iSHeight*iSEff-(iSHeight/3)*iSEff+(iY*iSEff)+(iSWidth*3-(iSWidth/3)*3);   
    memcpy(pDest+iOffsetD,pSrc+iOffsetS,(iSWidth/3)*3);       
  }
  
  delete pImgSrc;
  return pImg;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void CFormUI::BuildPreviewLegacy(_ui_legacy* pUILegacy,_preview_ui* pParent)
{
  _ui_legacy  *pLegacy;  
  _ui_prop    *pProp;
  POSITION    pos;
  _preview_ui *pData = NULL;
  
   _preview_ui Data;
  for (pos = pUILegacy->prop_list.GetHeadPosition(); pos;)
  {
    pProp = &pUILegacy->prop_list.GetNext(pos);              
    if (pProp->prop == "clsid")
      Data.clsid = pProp->value;
    if (pProp->prop == "iid")
      Data.iid = pProp->value;
    if (pProp->prop == "font")
      Data.font = pProp->value;
    if (pProp->prop == "blttype")
      Data.blttype = pProp->value;
    if (pProp->prop == "caption")
      if (pProp->value.GetLength()>=2)
         Data.caption = pProp->value.Mid(1,pProp->value.GetLength()-2);
    if (pProp->prop == "area")                
      Data.area = TextToCRect(pProp->value);       
    if (pProp->prop == "fillcolor")                
      Data.color = TextToColor(pProp->value);       
    if (pProp->prop == "forecolor")                
      Data.forecolor = TextToColor(pProp->value);       
    if (pProp->prop == "colorfontnormal")                
      Data.colorfontnormal = TextToColor(pProp->value);       
    if (pProp->prop == "bkgcolor")                
      Data.bkgcolor = TextToColor(pProp->value);       
    if (pProp->prop == "colorleft")                
      Data.colorleft = TextToColor(pProp->value);       
    if (pProp->prop == "colorright")                
      Data.colorright = TextToColor(pProp->value);       
    if (pProp->prop == "colortop")                
      Data.colortop = TextToColor(pProp->value);       
    if (pProp->prop == "colorbottom")                
      Data.colorbottom = TextToColor(pProp->value);  
    /*if (pProp->prop == "edgeimage")
    {
      Data.edgeimage = pProp->value;
      if (Data.edgeimage == "yes")
      {
        CRect rArea = pParent->area;
        rArea.top = Data.area.top;
        rArea.bottom = Data.area.bottom;
        Data.img = EdgeCxImage(Data.img,rArea);
      }
    }   */
    if (pProp->prop == "image")    
    {
      BOOL bButton = (Data.iid=="IGZWinBtn");
      Data.img = TextToCxImage(m_pDoc,pProp->value);   
      if (bButton && Data.img)      
      {
         Data.img->Crop(Data.img->GetWidth()/4,0,Data.img->GetWidth()/2,Data.img->GetHeight());             
         Data.img = EdgeCxImage(Data.img,Data.area);
      }
    }    
    if (pProp->prop == "imagerect")
    {
       Data.imagerect = TextToCRect(pProp->value);                                
    }
    if (pProp->prop == "align")                
    {
      if (pProp->value.Find("left")!=-1)
        Data.align = DT_LEFT;
      else if (pProp->value.Find("right")!=-1)
        Data.align = DT_RIGHT;
      else if (pProp->value.Find("center")!=-1)
        Data.align = DT_CENTER|DT_VCENTER;
    }
    if (pProp->prop == "style")
    {
      if (pProp->value.Find("standard")!=-1)
        Data.style |= STYLE_STD;
      if (pProp->value.Find("left")!=-1)
        Data.style |= STYLE_LEFT;
      if (pProp->value.Find("right")!=-1)
        Data.style |= STYLE_RIGHT;
      if (pProp->value.Find("top")!=-1)
        Data.style |= STYLE_TOP;
      if (pProp->value.Find("bottom")!=-1)
        Data.style |= STYLE_BOTTOM;
      if (pProp->value.Find("nofill")!=-1)
        Data.style |= STYLE_NOFILL;
    }
  }   

  if (Data.img && !Data.imagerect.IsRectEmpty())
  {    
    Data.img->Crop(Data.imagerect);
  }  

  if (pUILegacy->prop_list.GetCount())
  {
    if (pParent)
      Data.area.OffsetRect(pParent->area.left,pParent->area.top);

    if (Data.blttype == "edge")
      Data.img = EdgeCxImage(Data.img,Data.area);

    Data.pLegacy = pUILegacy;
    m_aPreview.AddTail(Data);     
    pData = &m_aPreview.GetTail();
  }
  
  if (pUILegacy->legacy_list.GetCount())
  {    
    for (pos = pUILegacy->legacy_list.GetHeadPosition(); pos;)
    {
      pLegacy = (_ui_legacy*)pUILegacy->legacy_list.GetNext(pos);      
      BuildPreviewLegacy(pLegacy,pData);
    }
  }
}

void CFormUI::OnPreview() 
{
  _preview_ui *pData;
  CPoint ptArea(6000,6000);
  for (POSITION pos = m_aPreview.GetHeadPosition(); pos;)
  {
    pData = &m_aPreview.GetNext(pos);
    if (pData->img) delete pData->img;
  }
  m_aPreview.RemoveAll();
  BuildPreviewLegacy(&UIParse.m_Legacy,NULL);
  
  for (pos = m_aPreview.GetHeadPosition(); pos;)
  {
    pData = &m_aPreview.GetNext(pos);
    ptArea.x = min(pData->area.left,ptArea.x);
    ptArea.y = min(pData->area.top,ptArea.y);      
  }
  for (pos = m_aPreview.GetHeadPosition(); pos;)
  {
    pData = &m_aPreview.GetNext(pos);
    pData->area.OffsetRect(-ptArea.x,-ptArea.y);
  }
  Invalidate();
}

void CFormUI::RefreshColumn()
{
  CFrameUI * pFrame = (CFrameUI*)GetParentFrame();
  
  int iCol = 0 , iColVisible = 0; 
  for (iCol = 0; ;iCol++)  
  {      
      if (ColProp[iCol].prop==NULL) break;  
      if (ColProp[iCol].group == G_GRID)    ColProp[iCol].col = (!pFrame->m_bUIGrid)?-1:iColVisible++;
      else if (ColProp[iCol].group == G_WND_FLG) ColProp[iCol].col = (!pFrame->m_bUIFlg)?-1:iColVisible++;
      else if (ColProp[iCol].group == G_BTN)     ColProp[iCol].col = (!pFrame->m_bUIBtn)?-1:iColVisible++;
      else if (ColProp[iCol].group == G_TXT)     ColProp[iCol].col = (!pFrame->m_bUITxt)?-1:iColVisible++;
      else if (ColProp[iCol].group == G_WND)     ColProp[iCol].col = (!pFrame->m_bUIWnd)?-1:iColVisible++;      
      else ColProp[iCol].col = iColVisible++;
  }
  Display();
}

