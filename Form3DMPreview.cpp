// Form3DMPreview.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "DlgProgress.h"
#include "Form3DMPreview.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CForm3DMPreview

IMPLEMENT_DYNCREATE(CForm3DMPreview, CFormView)

CForm3DMPreview::CForm3DMPreview()
	: CFormView(CForm3DMPreview::IDD)
{
	//{{AFX_DATA_INIT(CForm3DMPreview)
	//}}AFX_DATA_INIT
  m_pclGlView = NULL;
  m_pData     = NULL;
  m_pDoc      = NULL;  
  m_iSelected = 0;
  m_bRotate   = FALSE;      
}

CForm3DMPreview::~CForm3DMPreview()
{  
  if (m_pclGlView)
  {
    m_pclGlView->OnDestroy();
    delete m_pclGlView;
  }
}

void CForm3DMPreview::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CForm3DMPreview)
	DDX_Control(pDX, BT_stop, m_BT_stop);
	DDX_Control(pDX, BT_play, m_BT_play);
	DDX_Control(pDX, BT_pause, m_BT_pause);
	DDX_Control(pDX, BT_night, m_BT_night);
	DDX_Control(pDX, BT_showfaces, m_BT_showfaces);
	DDX_Control(pDX, BT_rotate, m_BT_rotate);
	DDX_Control(pDX, BT_def_pos, m_BT_def_pos);
	DDX_Control(pDX, LC_group, m_LC_group);
	DDX_Control(pDX, BT_zoomp, m_BT_zoomp);
	DDX_Control(pDX, BT_zoomm, m_BT_zoomm);	
  DDX_Control(pDX, BT_grid, m_BT_grid);	
	DDX_Control(pDX, RB_wireframe, m_RB_wireframe);
  DDX_Control(pDX, RB_textured, m_RB_textured);  
  DDX_Control(pDX, RB_both, m_RB_both);    
	DDX_Control(pDX, ST_frame, m_ST_frame);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CForm3DMPreview, CFormView)
	//{{AFX_MSG_MAP(CForm3DMPreview)
	ON_WM_SIZE()
	ON_WM_RBUTTONDOWN()
	ON_COMMAND(ID_MENU_ZOOM_M, OnMenuZoomM)
	ON_COMMAND(ID_MENU_ZOOM_P, OnMenuZoomP)
	ON_COMMAND(ID_MENU_WIREFRAME, OnMenuWireframe)
	ON_COMMAND(ID_MENU_SMOOTH, OnMenuSmooth)
	ON_COMMAND(ID_MENU_FLAT, OnMenuFlat)
	ON_COMMAND(ID_MENU_TEXTURED, OnMenuTextured)
	ON_COMMAND(ID_MENU_COLOR, OnMenuColor)	
	ON_BN_CLICKED(RB_wireframe, OnWireframe)
	ON_BN_CLICKED(RB_textured, OnTextured)
	ON_BN_CLICKED(BT_zoomm, OnZoomMinus)
	ON_BN_CLICKED(BT_zoomp, OnZoomPlus)
	ON_WM_DESTROY()
	ON_BN_CLICKED(RB_both, OnBoth)
	ON_BN_CLICKED(BT_def_pos, OnDefPos)
	ON_BN_CLICKED(BT_rotate, OnRotate)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEWHEEL()
	ON_WM_MOUSEMOVE()
	ON_WM_SETCURSOR()
	ON_NOTIFY(LVN_ITEMCHANGED, LC_group, OnItemchangedgroup)
	ON_BN_CLICKED(BT_grid, OnGrid)
	ON_BN_CLICKED(BT_showfaces, OnShowFaces)
	ON_BN_CLICKED(BT_night, OnNight)
	ON_BN_CLICKED(BT_stop, OnStop)
	ON_BN_CLICKED(BT_play, OnPlay)
	ON_BN_CLICKED(BT_pause, OnPause)
	ON_WM_PAINT()	
	ON_WM_TIMER()
	//}}AFX_MSG_MAP
  ON_MESSAGE(WM_USER_TEXTURED, OnClicTextured)
  ON_MESSAGE(WM_USER_3DM_PAINT,On3DMPaint)
END_MESSAGE_MAP()

void CForm3DMPreview::SetData(long* pData, CReaderDoc *pDoc,BOOL bOnlyWire)
{  
  m_pData     = pData;
  m_pDoc      = pDoc;  
  m_iSelected = 0;
  
   KillTimer(1001);	  

  if (m_pclGlView)
  {
    m_pclGlView->OnDestroy();
    delete m_pclGlView;
    m_pclGlView = NULL;
  }

  CWnd *pWnd = (bOnlyWire)?this:(CWnd*)&m_ST_frame;
  m_pclGlView = new CGlViewS3D(pWnd,this,m_pData);
  m_pclGlView->OnCreate();  
  m_pclGlView->m_bOnlyWire = bOnlyWire;     
  //m_pclGlView->m_bUseMinMax = TRUE;
  m_pclGlView->m_bGrid      = TRUE;

  if (pDoc->m_aSaveLight.GetCount())
  {
     m_pclGlView->m_bWire     = m_RB_wireframe.GetCheck();    
     m_pclGlView->m_bTextured = m_RB_textured.GetCheck(); 
     m_pclGlView->m_bColor = FALSE;  
     m_pclGlView->m_bBoth   = m_RB_both.GetCheck();
  }
  else
  {
     m_pclGlView->m_bTextured = FALSE;
     m_pclGlView->m_bColor = FALSE;
     m_pclGlView->m_bWire = TRUE;  
  }  
  if (bOnlyWire)
  {
    m_RB_wireframe.ShowWindow(SW_HIDE);
    m_RB_textured.ShowWindow(SW_HIDE);
    m_BT_zoomp.ShowWindow(SW_HIDE);
    m_BT_zoomm.ShowWindow(SW_HIDE);      
    m_ST_frame.ShowWindow(SW_HIDE);
    m_LC_group.ShowWindow(SW_HIDE);
    m_RB_both.ShowWindow(SW_HIDE);
    m_BT_def_pos.ShowWindow(SW_HIDE);
    m_BT_rotate.ShowWindow(SW_HIDE);
    m_BT_grid.ShowWindow(SW_HIDE);
    m_BT_showfaces.ShowWindow(SW_HIDE);
    m_BT_night.ShowWindow(SW_HIDE);
     m_pclGlView->m_bShowSelFace  = TRUE;
  }
  else
  {
    m_RB_wireframe.SetCheck(m_pclGlView->m_bWire && !m_pclGlView->m_bBoth);
    m_RB_textured.SetCheck(m_pclGlView->m_bTextured && !m_pclGlView->m_bBoth);
    m_RB_both.SetCheck(m_pclGlView->m_bBoth);
    ListView_SetExtendedListViewStyle(m_LC_group.m_hWnd,LVS_EX_CHECKBOXES);  
  }

  if (!bOnlyWire)
    InitTexture();  
 	

  Invalidate();
}

void CForm3DMPreview::OnDestroy() 
{
  KillTimer(1001);	  
  if (m_pclGlView)
  {
    m_pclGlView->OnDestroy();
    delete m_pclGlView;
  }
  m_pclGlView = NULL;

	CFormView::OnDestroy();		
}


/////////////////////////////////////////////////////////////////////////////
// CForm3DMPreview message handlers

void CForm3DMPreview::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();

  CRect rRect;
  m_LC_group.GetClientRect(rRect);
  m_LC_group.InsertColumn(0,"Group");
  m_LC_group.SetColumnWidth(0,rRect.Width());

	m_BT_zoomp.SetTooltipText("Zoom in");
	m_BT_zoomp.SetIcon(IDI_zoom_p,NULL);

	m_BT_zoomm.SetTooltipText("Zoom out");
	m_BT_zoomm.SetIcon(IDI_zoom_m,NULL);

	m_BT_def_pos.SetTooltipText("Default position");
	m_BT_def_pos.SetIcon(IDI_def_pos,NULL); 

	m_BT_rotate.SetTooltipText("Rotate");
	m_BT_rotate.SetIcon(IDI_rotate,NULL);   

	m_BT_grid.SetTooltipText("Show grid");
	m_BT_grid.SetIcon(IDI_grid,NULL);   

  m_BT_showfaces.SetTooltipText("Show faces");
	m_BT_showfaces.SetIcon(IDI_showfaces,NULL);   

  m_BT_night.SetTooltipText("Day/Night");
  m_BT_night.SetIcon(IDI_night,NULL);

  m_BT_play.SetTooltipText("Play");
  m_BT_play.SetIcon(IDI_play,NULL);
  m_BT_pause.SetTooltipText("Pause");
  m_BT_pause.SetIcon(IDI_pause,NULL);
  m_BT_stop.SetTooltipText("Stop");
  m_BT_stop.SetIcon(IDI_stop,NULL);
  m_BT_pause.EnableWindow(FALSE);
  m_BT_stop.EnableWindow(FALSE);

  m_RB_wireframe.SetCheck(FALSE);
  m_RB_textured.SetCheck(TRUE);
  m_RB_both.SetCheck(FALSE);
}
  
/////////////////////////////////////////////////////////////////////////////
void CForm3DMPreview::InitTexture()
{          
  m_pclGlView->InitTexture(m_pDoc,0);
  
  CString csTmp;
  m_LC_group.DeleteAllItems();

  _s3d_animation Info;
  GetAnim(*m_pData,&Info);

  BOOL bAnim = FALSE;
  int iX = 0;
  POSITION posAnim,posFrame;
  _s3d_animation_mesh *pMeshes;
  _s3d_animation_mesh_frame *pFrame;
  for (posAnim =  Info.meshes.GetHeadPosition(); posAnim;)
  {
      pMeshes = &Info.meshes.GetNext(posAnim);
      for (posFrame = pMeshes->frames.GetHeadPosition(); posFrame;)
      {        
         pFrame = &pMeshes->frames.GetNext(posFrame);
         if (posFrame) bAnim = TRUE;  // more than one frame
         posFrame = NULL;
         csTmp.Format("%d",iX);
         m_LC_group.InsertItem(iX,csTmp);
         m_LC_group.SetCheck(iX,1);
         iX++;
      }
  }
  m_BT_stop.EnableWindow(FALSE);
  m_BT_play.EnableWindow(bAnim);
  m_BT_pause.EnableWindow(FALSE);
}

/////////////////////////////////////////////////////////////////////////////


void CForm3DMPreview::OnSize(UINT nType, int cx, int cy) 
{
	CFormView::OnSize(nType, cx, cy);		 

  SetScrollSizes(MM_TEXT, CSize(cx, cy));

  if (m_ST_frame.m_hWnd)  
  {
    CRect rWnd;
    m_ST_frame.GetWindowRect(rWnd);
    ScreenToClient(rWnd);
    m_ST_frame.SetWindowPos(NULL,0,0,cx-rWnd.left,cy,SWP_NOMOVE | SWP_NOZORDER);      
  }
}



     

BOOL CForm3DMPreview::PreTranslateMessage(MSG* pMsg) 
{
  if (pMsg->message == WM_KEYDOWN)
  {         
    if (pMsg->wParam == VK_LEFT)
      m_pclGlView->m_ry-=1.5;	
    if (pMsg->wParam == VK_RIGHT)
      m_pclGlView->m_ry+=1.5;	
    if (pMsg->wParam == VK_UP)
      m_pclGlView->m_rx-=1;	
    if (pMsg->wParam == VK_DOWN)
      m_pclGlView->m_rx+=1;	
    if (pMsg->wParam == VK_HOME)
      m_pclGlView->m_rz+=1;
    if (pMsg->wParam == VK_END)
      m_pclGlView->m_rz-=1;
    if (pMsg->wParam == VK_ADD)
      m_pclGlView->m_zoom*=1.1f;	
    if (pMsg->wParam == VK_SUBTRACT)
      m_pclGlView->m_zoom/=1.1f;	
    if (GetKeyState(VK_SHIFT) & 0x8000)
    {
      if (pMsg->wParam == VK_LEFT)
        m_pclGlView->m_posx-=0.02f;	
      if (pMsg->wParam == VK_RIGHT)
        m_pclGlView->m_posx+=0.02f;	
      if (pMsg->wParam == VK_UP)
        m_pclGlView->m_posy-=0.02f;	
      if (pMsg->wParam == VK_DOWN)
        m_pclGlView->m_posy+=0.02f;	

      if (pMsg->wParam == VK_HOME)
        m_pclGlView->m_posz+=0.02f;	
      if (pMsg->wParam == VK_END)
        m_pclGlView->m_posz-=0.02f;	      
    }

    g_rx =  m_pclGlView->m_rx;
    g_ry =  m_pclGlView->m_ry;
    g_rz =  m_pclGlView->m_rz;
    g_zoom =  m_pclGlView->m_zoom;
    g_posx =  m_pclGlView->m_posx;
    g_posy =  m_pclGlView->m_posy;
    g_posz =  m_pclGlView->m_posz;

    OnDraw(NULL);
    return TRUE;
  }

  
	return CFormView::PreTranslateMessage(pMsg);
}

void CForm3DMPreview::OnRButtonDown(UINT nFlags, CPoint point) 
{	

	GetCursorPos(&point); 

  CString csTmp;
   long lCount = GetBlocksCount(*m_pData);
   
	CMenu Menu;		
	Menu.LoadMenu(IDR_3DM);
	
  CMenu  Part; 
  Part.CreatePopupMenu();
  for (DWORD iX = 0; iX < lCount; iX++)
  {
    csTmp.Format("%d",iX);
    Part.AppendMenu(MF_STRING|(m_pclGlView->m_bGroup[iX]==1)?MF_CHECKED:MF_UNCHECKED,40000+iX,csTmp);
  }

	CMenu* popup = Menu.GetSubMenu(0);
  popup->CheckMenuItem(ID_MENU_WIREFRAME,MF_BYCOMMAND| (m_pclGlView->m_bWire)?MF_CHECKED:MF_UNCHECKED);
  popup->CheckMenuItem(ID_MENU_TEXTURED,MF_BYCOMMAND| (m_pclGlView->m_bTextured)?MF_CHECKED:MF_UNCHECKED);   
  popup->CheckMenuItem(ID_MENU_COLOR,MF_BYCOMMAND| (m_pclGlView->m_bColor)?MF_CHECKED:MF_UNCHECKED);   

  popup->EnableMenuItem(ID_MENU_FLAT,MF_BYCOMMAND| (m_pclGlView->m_bColor)?MF_ENABLED:MF_GRAYED);   
  popup->EnableMenuItem(ID_MENU_SMOOTH,MF_BYCOMMAND| (m_pclGlView->m_bColor)?MF_ENABLED:MF_GRAYED);   
  
  popup->AppendMenu(MF_SEPARATOR,0,(LPCSTR)NULL);
  popup->AppendMenu(MF_POPUP,(long)Part.m_hMenu,"Groups");
	long lRet = popup->TrackPopupMenu(TPM_LEFTALIGN|TPM_RETURNCMD , point.x, point.y, this, NULL); 
  switch (lRet)
  {
    case ID_MENU_ZOOM_M : OnMenuZoomM(); break;
    case ID_MENU_ZOOM_P : OnMenuZoomP(); break;
    case ID_MENU_WIREFRAME: OnMenuWireframe(); break;
    case ID_MENU_SMOOTH: OnMenuSmooth(); break;
    case ID_MENU_FLAT: OnMenuFlat(); break;
    case ID_MENU_TEXTURED: OnMenuTextured(); break;
    case ID_MENU_COLOR: OnMenuColor(); break;    
    case ID_MENU_SIDE_DEFAULT: OnMenuSide(0); break;    
    default:
      if (lRet>=40000 && lRet <40020)      
      {
        m_pclGlView->m_bGroup[lRet-40000] = !m_pclGlView->m_bGroup[lRet-40000];
        OnDraw(NULL);
      }
      break;
  }
		
	CFormView::OnRButtonDown(nFlags, point);
}

void CForm3DMPreview::OnMenuZoomM() 
{
  m_pclGlView->m_zoom -=0.04f;  
  OnDraw(NULL);
	
}

void CForm3DMPreview::OnMenuZoomP() 
{	
  m_pclGlView->m_zoom +=0.04f;
  OnDraw(NULL);
}

void CForm3DMPreview::OnMenuWireframe() 
{
  m_RB_both.SetCheck(0);
  m_RB_wireframe.SetCheck(1);    
  m_RB_textured.SetCheck(0);    
  OnDraw(NULL);
}

void CForm3DMPreview::OnMenuSmooth() 
{
		m_pclGlView->SetSmooth();
    OnDraw(NULL);	
}

void CForm3DMPreview::OnMenuFlat() 
{
		m_pclGlView->SetFlat();
    OnDraw(NULL);	
}

LRESULT CForm3DMPreview::OnClicTextured(WPARAM wParam, LPARAM lParam)
{
  OnMenuTextured();
  return 1;
}


void CForm3DMPreview::OnMenuTextured() 
{   	 
   m_RB_both.SetCheck(0);
   m_RB_wireframe.SetCheck(0);    
   m_RB_textured.SetCheck(1); 
   OnDraw(NULL);
}

void CForm3DMPreview::OnMenuColor() 
{
  m_pclGlView->m_bColor = !m_pclGlView->m_bColor;
  OnDraw(NULL);
}

void CForm3DMPreview::OnMenuSide(int iSide)
{
  switch (iSide)
  {
   case 0:
      m_pclGlView->ResetCoord();     
      break;               
  }  
  OnDraw(NULL);
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CForm3DMPreview::OnWireframe() 
{  
  OnDraw(NULL);
}

void CForm3DMPreview::OnTextured() 
{
  OnDraw(NULL);	
}

void CForm3DMPreview::OnBoth() 
{
 OnDraw(NULL);	
}


/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void CForm3DMPreview::OnZoomMinus() 
{
	 m_pclGlView->m_zoom/=1.1f;	
   OnDraw(NULL);
}

void CForm3DMPreview::OnZoomPlus() 
{
	m_pclGlView->m_zoom*=1.1f;	
  OnDraw(NULL);
}

LRESULT CForm3DMPreview::On3DMPaint(WPARAM wParam, LPARAM lParam)
{  
  try
  {
    if (lParam == 1)  InitTexture();  
  }
  catch(...)
  {
    AfxMessageBox("Init Texture On3DMPaint failed");
  }
  try
  {  
    if (m_pclGlView) m_pclGlView->GetBlock(); 
  }
  catch(...)
  {
    AfxMessageBox("m_pclGlView->GetBlock() On3DMPaint failed");
  }
  m_iSelected = wParam;
  try
  {
    OnDraw(NULL);
  }  
  catch(...)
  {
    CString csTmp;
    csTmp.Format("OnDraw %d On3DMPaint failed",m_iSelected);
    AfxMessageBox(csTmp);
  }

  return 1;
}


void CForm3DMPreview::OnDraw(CDC* pDC) 
{
  if (!m_pclGlView) return;

  m_pclGlView->m_bBoth     = m_RB_both.GetCheck();
  m_pclGlView->m_bWire     = m_RB_wireframe.GetCheck();    
  m_pclGlView->m_bTextured = m_RB_textured.GetCheck();  

  m_pclGlView->m_iSelected = m_iSelected;    

  m_pclGlView->OnDraw();  
}


void CForm3DMPreview::OnDefPos() 
{
	 OnMenuSide(0);
}

void CForm3DMPreview::OnRotate() 
{
	 m_bRotate = m_BT_rotate.GetCheck();	   
}

void CForm3DMPreview::OnGrid() 
{
  m_pclGlView->m_bGrid = !m_pclGlView->m_bGrid;
  OnDraw(NULL);
}

void CForm3DMPreview::OnShowFaces() 
{
   m_pclGlView->m_bShowSelFace = m_BT_showfaces.GetCheck();
   OnDraw(NULL);	
}


////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
void CForm3DMPreview::OnLButtonDown(UINT nFlags, CPoint point) 
{	
  if (m_bRotate)
  {
    m_ptInitPos = point;
    m_rInitY    = m_pclGlView->m_ry;
    m_rInitX    = m_pclGlView->m_rx;
  }
	CFormView::OnLButtonDown(nFlags, point);
}

void CForm3DMPreview::OnLButtonUp(UINT nFlags, CPoint point) 
{	
  if (m_bRotate)  
    m_ptInitPos = CPoint(-1,-1);    
  
	CFormView::OnLButtonUp(nFlags, point);
}

BOOL CForm3DMPreview::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt) 
{	
  m_pclGlView->m_zoom += (zDelta/120)*0.08f; 
  OnDraw(NULL);

	return CFormView::OnMouseWheel(nFlags, zDelta, pt);
}

void CForm3DMPreview::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (m_bRotate && (nFlags & MK_LBUTTON))
  {
      if (m_ptInitPos != CPoint(-1,-1))
      {
         CPoint pt = m_ptInitPos-point;
         m_pclGlView->m_ry = (m_rInitY + pt.x/5);
         m_pclGlView->m_rx = (m_rInitX + pt.y/5);
         OnDraw(NULL);
      }
  }	
	CFormView::OnMouseMove(nFlags, point);
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
BOOL CForm3DMPreview::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
  if (m_bRotate)
  {
    SetCursor(::LoadCursor(AfxGetInstanceHandle(),MAKEINTRESOURCE(IDC_ROTATE)));
    return TRUE;
  }	

	return CFormView::OnSetCursor(pWnd, nHitTest, message);
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
void CForm3DMPreview::OnItemchangedgroup(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	
  *pResult = 0;

  if (pNMListView->uOldState == 0 && pNMListView->uNewState == 0)
		return;	// No change

  BOOL bPrevState = (BOOL)(((pNMListView->uOldState & 
				LVIS_STATEIMAGEMASK)>>12)-1);   // Old check box state
	if (bPrevState < 0)	// On startup there's no previous state 
		bPrevState = 0; // so assign as false (unchecked)

	// New check box state
	BOOL bChecked=(BOOL)(((pNMListView->uNewState & LVIS_STATEIMAGEMASK)>>12)-1);   
	if (bChecked < 0) // On non-checkbox notifications assume false
		bChecked = 0; 

  if (bPrevState == bChecked) // No change in check box
		return;  

  if (pNMListView->iItem>=0 && pNMListView->iItem<80)  
  {     
     m_pclGlView->m_bGroup[pNMListView->iItem] = bChecked;
     OnDraw(NULL);
  }	  
}



void CForm3DMPreview::OnNight() 
{
	if (m_pclGlView)
  {
     m_pclGlView->m_bNight = m_BT_night.GetCheck();	
     m_pclGlView->InitTexture(m_pDoc,0);
     OnDraw(NULL);
  }
}

void CForm3DMPreview::OnStop() 
{	
  KillTimer(1001);
	m_BT_play.EnableWindow(TRUE);
  m_BT_stop.EnableWindow(FALSE);
  m_BT_pause.EnableWindow(FALSE); 
  m_pclGlView->m_iFrame = 0;
   m_pclGlView->OnDraw();

}

void CForm3DMPreview::OnPlay() 
{	
  _s3d_animation Info;
  GetAnim(*m_pData,&Info);
                                      
  m_pclGlView->m_iFrame = 0;
  SetTimer(1001,1000/Info.frameRate,NULL);
  m_BT_play.EnableWindow(FALSE);
  m_BT_stop.EnableWindow(TRUE);
  m_BT_pause.EnableWindow(TRUE);
}

void CForm3DMPreview::OnPause() 
{	
  if (!m_BT_pause.GetCheck())
  {
    _s3d_animation Info;
    GetAnim(*m_pData,&Info);
    SetTimer(1001,1000/Info.frameRate,NULL);
  }
  else
  {
    KillTimer(1001);	  
  }
}

void CForm3DMPreview::OnTimer(UINT nIDEvent) 
{
	if (nIDEvent == 1001)
  {
    m_pclGlView->m_iFrame++;     
    m_pclGlView->OnDraw();
  }
	CFormView::OnTimer(nIDEvent);
}
