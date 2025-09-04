// TabEffS1.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "TabEffS1.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTabEffS1 dialog


CTabEffS1::CTabEffS1(CReaderDoc *pDoc,_effdir_s1 *pData,CWnd* pParent /*=NULL*/)
	: CTabPageSSL(CTabEffS1::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTabEffS1)
	//}}AFX_DATA_INIT
  m_pData    = pData;  
  m_pDoc     = pDoc;
}


void CTabEffS1::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTabEffS1)
	DDX_Control(pDX, LB_resource, m_LB_resource);
	DDX_Control(pDX, LB_x_axis, m_LB_x_axis);
	DDX_Control(pDX, LB_spin, m_LB_spin);
	DDX_Control(pDX, LB_size, m_LB_size);
	DDX_Control(pDX, LB_color, m_LB_color);
	DDX_Control(pDX, LB_brightness, m_LB_brightness);
	DDX_Control(pDX, ED_resource_key, m_ED_resource_key);
	//}}AFX_DATA_MAP
  DDX_Control(pDX, FG_grid, m_Grid);
}


BEGIN_MESSAGE_MAP(CTabEffS1, CTabPageSSL)
	//{{AFX_MSG_MAP(CTabEffS1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTabEffS1 message handlers

BOOL CTabEffS1::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();
	
   float   fValue;
  CString csTmp;
  long    lFormat;
  CRect   rWnd;
  _effdir_color_adj *pColor;

  m_Grid.GetClientRect(rWnd);
  int nWidth = rWnd.Width()/12;

  m_Grid.SetColumnCount(4);
  m_Grid.SetFixedRowCount(1);  
  m_Grid.SetRowCount(20);
  m_Grid.SetColumnWidth(0,nWidth*5);
  m_Grid.SetColumnWidth(1,nWidth*2);
  m_Grid.SetColumnWidth(2,nWidth*2);
  m_Grid.SetColumnWidth(3,nWidth*2);


  int iRow = 1;
  m_Grid.SetItemText(iRow++,0,"Effect Duration (min-max)");
  m_Grid.SetItemText(iRow++,0,"Loop");
  m_Grid.SetItemText(iRow++,0,"Time Delay (min-max)");
  m_Grid.SetItemText(iRow++,0,"X-Axis Push (min-max)");
  m_Grid.SetItemText(iRow++,0,"Y-Axis Push (min-max)");
  m_Grid.SetItemText(iRow++,0,"Z-Axis Push (min-max)");
  m_Grid.SetItemText(iRow++,0,"X-Axis Shift (min-max)");
  m_Grid.SetItemText(iRow++,0,"Y-Axis Shift (min-max)");
  m_Grid.SetItemText(iRow++,0,"Z-Axis Shift (min-max)");
  m_Grid.SetItemText(iRow++,0,"Initial Velocity (min-max)");
  m_Grid.SetItemText(iRow++,0,"Initial Size Variation %");
  m_Grid.SetItemText(iRow++,0,"Initial Spin Variation Max");
  m_Grid.SetItemText(iRow++,0,"Initial X-Axis Stretch Max");
  m_Grid.SetItemText(iRow++,0,"Initial Alpha Variation Max");
  m_Grid.SetItemText(iRow++,0,"Initial Color Variation % (RGB)");  
  m_Grid.SetRowCount(iRow);

  lFormat = MakeFloatFormat(0,0,1,0,5);

  m_Grid.SetItemTextFmt(1,1,"%f",m_pData->dur_min);   m_Grid.SetItemTextFmt(1,2,"%f",m_pData->dur_max);
  m_Grid.SetItemTextFmt(2,1,"%f",m_pData->loop);
  m_Grid.SetItemTextFmt(3,1,"%f",m_pData->delay_min);         m_Grid.SetItemTextFmt(3,2,"%f",m_pData->delay_max);   
  m_Grid.SetItemTextFmt(4,1,"%f",m_pData->x_axis_push_min);   m_Grid.SetItemTextFmt(4,2,"%f",m_pData->x_axis_push_max);
  m_Grid.SetItemTextFmt(5,1,"%f",m_pData->y_axis_push_min);   m_Grid.SetItemTextFmt(5,2,"%f",m_pData->y_axis_push_max);
  m_Grid.SetItemTextFmt(6,1,"%f",m_pData->z_axis_push_min);   m_Grid.SetItemTextFmt(6,2,"%f",m_pData->z_axis_push_max);
  m_Grid.SetItemTextFmt(7,1,"%f",m_pData->initial_x_axis_shift_min);   m_Grid.SetItemTextFmt(7,2,"%f",m_pData->initial_x_axis_shift_max);
  m_Grid.SetItemTextFmt(8,1,"%f",m_pData->initial_y_axis_shift_min);   m_Grid.SetItemTextFmt(8,2,"%f",m_pData->initial_y_axis_shift_max);
  m_Grid.SetItemTextFmt(9,1,"%f",m_pData->initial_z_axis_shift_min);  m_Grid.SetItemTextFmt(9,2,"%f",m_pData->initial_z_axis_shift_max);
  m_Grid.SetItemTextFmt(10,1,"%f",m_pData->initial_velocity_min);  m_Grid.SetItemTextFmt(10,2,"%f",m_pData->initial_velocity_max);
  m_Grid.SetItemTextFmt(11,1,"%f",m_pData->initial_size_variation_pc);
  m_Grid.SetItemTextFmt(12,1,"%f",m_pData->initial_spin_variation_max);
  m_Grid.SetItemTextFmt(13,1,"%f",m_pData->initial_x_axis_strectch_max);
  m_Grid.SetItemTextFmt(14,1,"%f",m_pData->initial_var_max);
  m_Grid.SetItemTextFmt(15,1,"%f",m_pData->initial_color_var_pc_r); 
  m_Grid.SetItemTextFmt(15,2,"%f",m_pData->initial_color_var_pc_g);
  m_Grid.SetItemTextFmt(15,3,"%f",m_pData->initial_color_var_pc_b);
 

  csTmp.Format("0x%08x",m_pData->resource_key);
	m_ED_resource_key.SetWindowText(csTmp);

  POSITION pos;
  m_LB_spin.ResetContent();
  for (pos = m_pData->spin_over_time_list.GetHeadPosition(); pos;)
  {
    fValue = m_pData->spin_over_time_list.GetNext(pos);
    csTmp  = ConvertFloatToString(fValue,lFormat);
    m_LB_spin.AddString(csTmp);
  }

  m_LB_size.ResetContent();
  for (pos = m_pData->size_over_time_list.GetHeadPosition(); pos;)
  {
    fValue = m_pData->size_over_time_list.GetNext(pos);
    csTmp  = ConvertFloatToString(fValue,lFormat);
    m_LB_size.AddString(csTmp);
  }

  m_LB_brightness.ResetContent();
  for (pos = m_pData->brightness_adj_over_time_list.GetHeadPosition(); pos;)
  {
    fValue = m_pData->brightness_adj_over_time_list.GetNext(pos);
    csTmp  = ConvertFloatToString(fValue,lFormat);
    m_LB_brightness.AddString(csTmp);
  }

   m_LB_color.ResetContent();
  for (pos = m_pData->color_adj_over_time_list.GetHeadPosition(); pos;)
  {
    pColor = &m_pData->color_adj_over_time_list.GetNext(pos);
    csTmp.Format("%s,%s,%s",ConvertFloatToString(pColor->red,lFormat),ConvertFloatToString(pColor->green,lFormat),ConvertFloatToString(pColor->blue,lFormat));
    m_LB_color.AddString(csTmp);
  }

   m_LB_x_axis.ResetContent();
  for (pos = m_pData->x_shrink_over_time_list.GetHeadPosition(); pos;)
  {
    fValue = m_pData->x_shrink_over_time_list.GetNext(pos);
    csTmp  = ConvertFloatToString(fValue,lFormat);
    m_LB_x_axis.AddString(csTmp);
  }

  m_LB_resource.ResetContent();
  for (pos = m_pData->resource_key_list.GetHeadPosition(); pos;)
  {
    csTmp.Format("0x%08x",m_pData->resource_key_list.GetNext(pos));    
    m_LB_resource.AddString(csTmp);
  }

	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
