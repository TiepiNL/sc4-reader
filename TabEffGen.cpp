// TabEffGen.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "ReaderDoc.h"
#include "TabEffGen.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTabEffGen dialog


CTabEffGen::CTabEffGen(_effdir *pData,int iSection,CWnd* pParent /*=NULL*/)
	: CTabPageSSL(CTabEffGen::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTabEffGen)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
  m_pData    = pData;
  m_iSection = iSection;
  m_bShowList = FALSE;
}


void CTabEffGen::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTabEffGen)
	DDX_Control(pDX, CB_list, m_CB_list);
	//}}AFX_DATA_MAP
  DDX_Control(pDX, FG_grid, m_Grid);
}


BEGIN_MESSAGE_MAP(CTabEffGen, CTabPageSSL)
	//{{AFX_MSG_MAP(CTabEffGen)
	ON_WM_SIZE()
	ON_BN_CLICKED(CB_list, OnShowList)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTabEffGen message handlers

BOOL CTabEffGen::OnInitDialog() 
{
	CTabPageSSL::OnInitDialog();
	
	
  Display();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CTabEffGen::OnActivatePage (int nIndex) 
{   
   Display();
}


void CTabEffGen::OnSize(UINT nType, int cx, int cy) 
{
	CTabPageSSL::OnSize(nType, cx, cy);
	if (m_Grid.m_hWnd)
	{		
    m_Grid.SetWindowPos(NULL,0,0,cx,cy-70,SWP_NOMOVE|SWP_NOZORDER);	                   
	}		
}



void CTabEffGen::Display()
{
  m_Grid.SetRowCount(1);
  switch (m_iSection)
  {
    case 1 : DisplaySection1();
             break;
    case 2 : DisplaySection2();
             break;
    case 3 : DisplaySection3();
             break;
    case 4 : DisplaySection4();
             break;
    case 5 : DisplaySection5();
             break;
    case 6 : DisplaySection6();
             break;
    case 7 : DisplaySection7();
             break;
    case 8 : DisplaySection8();
             break;
    case 9 : DisplaySection9();
             break;
    case 10 : DisplaySection10();
             break;
    case 11 : DisplaySection11();
             break;
    case 12 : DisplaySection12();
             break;
    case 13 : DisplaySection13();
             break;
    case 14 : DisplaySection14();
             break;
    case 15 : DisplaySection15();
             break;


  }
}

void CTabEffGen::DisplaySection1()
{
  m_Grid.SetColumnCount(140);  
  m_Grid.SetFixedRowCount(1);   

  POSITION pos,oldPos,pos2;
  int      iY,iX,iMaxY,iY2,iCol,iRow;
  _effdir_s1 *pS1;
    

   iX = 1;
   m_Grid.SetItemText(0,iX++,"file_pos");
   m_Grid.SetItemText(0,iX++,"u1");
   m_Grid.SetItemText(0,iX++,"u2");
   m_Grid.SetItemText(0,iX++,"u3");
   m_Grid.SetItemText(0,iX++,"dur_min");   
   m_Grid.SetItemText(0,iX++,"dur_max");                     
   m_Grid.SetItemText(0,iX++,"high_detail");                 
   m_Grid.SetItemText(0,iX++,"loop");                        
   m_Grid.SetItemText(0,iX++,"u4");                          
   m_Grid.SetItemText(0,iX++,"u5");                          
   m_Grid.SetItemText(0,iX++,"u6");                          
   m_Grid.SetItemText(0,iX++,"delay_min");                   
   m_Grid.SetItemText(0,iX++,"delay_max");                   
   m_Grid.SetItemText(0,iX++,"x_axis_push_min");             
   m_Grid.SetItemText(0,iX++,"z_axis_push_min");             
   m_Grid.SetItemText(0,iX++,"y_axis_push_min");             
   m_Grid.SetItemText(0,iX++,"x_axis_push_max");             
   m_Grid.SetItemText(0,iX++,"z_axis_push_max");             
   m_Grid.SetItemText(0,iX++,"y_axis_push_max");             
   m_Grid.SetItemText(0,iX++,"initial_velocity_min");        
   m_Grid.SetItemText(0,iX++,"initial_velocity_max");        
   m_Grid.SetItemText(0,iX++,"initial_x_axis_shift_min");    
   m_Grid.SetItemText(0,iX++,"initial_z_axis_shift_min");    
   m_Grid.SetItemText(0,iX++,"initial_y_axis_shift_min");    
   m_Grid.SetItemText(0,iX++,"initial_x_axis_shift_max");    
   m_Grid.SetItemText(0,iX++,"initial_z_axis_shift_max");    
   m_Grid.SetItemText(0,iX++,"initial_y_axis_shift_max");    
   m_Grid.SetItemText(0,iX++,"initial_size_variation_pc");   
   m_Grid.SetItemText(0,iX++,"initial_x_axis_strectch_max"); 
   m_Grid.SetItemText(0,iX++,"initial_spin_variation_max");  
   m_Grid.SetItemText(0,iX++,"u7");                        
   m_Grid.SetItemText(0,iX++,"initial_var_max");           
   m_Grid.SetItemText(0,iX++,"initial_color_var_pc_r");    
   m_Grid.SetItemText(0,iX++,"initial_color_var_pc_g");    
   m_Grid.SetItemText(0,iX++,"initial_color_var_pc_b");    
   m_Grid.SetItemText(0,iX++,"u8_rep");                    
   m_Grid.SetItemText(0,iX++,"u8");                    
   m_Grid.SetItemText(0,iX++,"color_adj_over_time_rep");
   m_Grid.SetItemText(0,iX++,"red");                    
   m_Grid.SetItemText(0,iX++,"green");                    
   m_Grid.SetItemText(0,iX++,"blue");                    
   m_Grid.SetItemText(0,iX++,"brightness_adj_over_time_rep");
   m_Grid.SetItemText(0,iX++,"brightness");
   m_Grid.SetItemText(0,iX++,"size_over_time_rep");
   m_Grid.SetItemText(0,iX++,"size");
   m_Grid.SetItemText(0,iX++,"x_shrink_over_time_rep");
   m_Grid.SetItemText(0,iX++,"x_shrink");
   m_Grid.SetItemText(0,iX++,"spin_over_time_rep");
   m_Grid.SetItemText(0,iX++,"spin");
   m_Grid.SetItemText(0,iX++,"resource_key");
   m_Grid.SetItemText(0,iX++,"u9");
   m_Grid.SetItemText(0,iX++,"u10");
   m_Grid.SetItemText(0,iX++,"direction_travel_blur");  
   m_Grid.SetItemText(0,iX++,"x_force");                
   m_Grid.SetItemText(0,iX++,"z_force");                
   m_Grid.SetItemText(0,iX++,"y_force");                
   m_Grid.SetItemText(0,iX++,"carry");                  
   m_Grid.SetItemText(0,iX++,"u11");                    
   m_Grid.SetItemText(0,iX++,"u12");                    
   m_Grid.SetItemText(0,iX++,"u13");                    
   m_Grid.SetItemText(0,iX++,"u14");                    
   m_Grid.SetItemText(0,iX++,"u15");                                                           
   m_Grid.SetItemText(0,iX++,"spiral_travel_pattern_max");
   m_Grid.SetItemText(0,iX++,"u16_rep");
   m_Grid.SetItemText(0,iX++,"u16.u1");
   m_Grid.SetItemText(0,iX++,"u17");       
   m_Grid.SetItemText(0,iX++,"u18");       
   m_Grid.SetItemText(0,iX++,"u19");       
   m_Grid.SetItemText(0,iX++,"u20");       
   m_Grid.SetItemText(0,iX++,"u21");       
   m_Grid.SetItemText(0,iX++,"u22");       
   m_Grid.SetItemText(0,iX++,"u23_rep");   
   m_Grid.SetItemText(0,iX++,"u23");
   m_Grid.SetItemText(0,iX++,"u24"); 
   m_Grid.SetItemText(0,iX++,"u25"); 
   m_Grid.SetItemText(0,iX++,"u26"); 
   m_Grid.SetItemText(0,iX++,"u27"); 
   m_Grid.SetItemText(0,iX++,"u28");
   m_Grid.SetItemText(0,iX++,"u29");
   m_Grid.SetItemText(0,iX++,"u30");
   m_Grid.SetItemText(0,iX++,"u31");
   m_Grid.SetItemText(0,iX++,"u32");
   m_Grid.SetItemText(0,iX++,"u33");
   m_Grid.SetItemText(0,iX++,"u34_str");
   m_Grid.SetItemText(0,iX++,"u35");
   m_Grid.SetItemText(0,iX++,"u36");
   m_Grid.SetItemText(0,iX++,"u37");
   m_Grid.SetItemText(0,iX++,"u38");
   m_Grid.SetItemText(0,iX++,"u39");
   m_Grid.SetItemText(0,iX++,"u40");
   m_Grid.SetItemText(0,iX++,"u41");
   m_Grid.SetItemText(0,iX++,"u42");
   m_Grid.SetItemText(0,iX++,"u43");
   m_Grid.SetItemText(0,iX++,"u44");
   m_Grid.SetItemText(0,iX++,"u45");
   m_Grid.SetItemText(0,iX++,"u46");
   m_Grid.SetItemText(0,iX++,"u47");    
   m_Grid.SetItemText(0,iX++,"u48");    
   m_Grid.SetItemText(0,iX++,"u49_rep");
   m_Grid.SetItemText(0,iX++,"u49");
   m_Grid.SetItemText(0,iX++,"u50");    
   m_Grid.SetItemText(0,iX++,"u51");    
   m_Grid.SetItemText(0,iX++,"coord_syst_mvt_rep");    
   m_Grid.SetItemText(0,iX++,"coord.x1");
   m_Grid.SetItemText(0,iX++,"coord.y1");
   m_Grid.SetItemText(0,iX++,"coord.z1");
   m_Grid.SetItemText(0,iX++,"coord.x2");
   m_Grid.SetItemText(0,iX++,"coord.y2");
   m_Grid.SetItemText(0,iX++,"coord.z2");   
   m_Grid.SetItemText(0,iX++,"coord.seq_num1");
   m_Grid.SetItemText(0,iX++,"coord.seq_num2");   
   m_Grid.SetItemText(0,iX++,"u52");    
   m_Grid.SetItemText(0,iX++,"u53_rep");    
   m_Grid.SetItemText(0,iX++,"u53.str");
   m_Grid.SetItemText(0,iX++,"u53.u1");
   m_Grid.SetItemText(0,iX++,"u54");    
   m_Grid.SetItemText(0,iX++,"u55");    
   m_Grid.SetItemText(0,iX++,"resource_key_rep");    
   m_Grid.SetItemText(0,iX++,"resource_key");
   m_Grid.SetItemText(0,iX++,"u56");    
   m_Grid.SetItemText(0,iX++,"u57");    
   m_Grid.SetItemText(0,iX++,"u58_rep");    
   m_Grid.SetItemText(0,iX++,"u58");
   m_Grid.SetItemText(0,iX++,"eoe");   
   iCol = iX;
   m_Grid.SetColumnCount(iCol);  


  for (pos = m_pData->s1.GetHeadPosition(),iRow=0; pos;iRow++)
  {
    oldPos = pos;
    iX  = 0;
    pS1 = &m_pData->s1.GetNext(pos);
    iY = m_Grid.InsertRow("");    

    iMaxY = max(pS1->u8_rep,pS1->color_adj_over_time_rep);    
    iMaxY = max(iMaxY,pS1->brightness_adj_over_time_rep);
    iMaxY = max(iMaxY,pS1->size_over_time_rep);
    iMaxY = max(iMaxY,pS1->x_shrink_over_time_rep);
    iMaxY = max(iMaxY,pS1->spin_over_time_rep);
    iMaxY = max(iMaxY,pS1->u16_rep);
    iMaxY = max(iMaxY,pS1->u23_rep);
    iMaxY = max(iMaxY,pS1->u49_rep);
    iMaxY = max(iMaxY,pS1->coord_syst_mvt_rep);
    iMaxY = max(iMaxY,pS1->u53_rep);
    iMaxY = max(iMaxY,pS1->resource_key_rep);
    iMaxY = max(iMaxY,pS1->u58_rep);    
    if (m_bShowList)
      m_Grid.SetRowCount(m_Grid.GetRowCount()+iMaxY);
          
    if (m_bShowList)
    for (int iColor = iY; iColor< m_Grid.GetRowCount(); iColor++)
      for (iY2 = 0; iY2<iCol; iY2++) 
        m_Grid.SetItemBkColour(iColor,iY2,(iRow%2)?RGB(255,255,255):RGB(0,255,255));
    

    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",iRow);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS1->file_pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->u1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->u2);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u3);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->dur_min);                     
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->dur_max);                     
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->high_detail);                 
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->loop);                        
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u4);                          
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u5);                          
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u6);                          
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->delay_min);                   
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->delay_max);                   
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->x_axis_push_min);             
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->z_axis_push_min);             
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->y_axis_push_min);             
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->x_axis_push_max);             
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->z_axis_push_max);             
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->y_axis_push_max);             
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->initial_velocity_min);        
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->initial_velocity_max);        
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->initial_x_axis_shift_min);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->initial_z_axis_shift_min);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->initial_y_axis_shift_min);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->initial_x_axis_shift_max);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->initial_z_axis_shift_max);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->initial_y_axis_shift_max);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->initial_size_variation_pc);   
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->initial_x_axis_strectch_max); 
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->initial_spin_variation_max);  
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u7);                        
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->initial_var_max);           
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->initial_color_var_pc_r);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->initial_color_var_pc_g);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->initial_color_var_pc_b);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->u8_rep);  
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS1->u8_list.GetHeadPosition(); pos2; iY2++)               
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%f",pS1->u8_list.GetNext(pos2));
    iX+= 1;  
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->color_adj_over_time_rep);
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS1->color_adj_over_time_list.GetHeadPosition(); pos2;iY2++)               
    {
      _effdir_color_adj *pColor = &pS1->color_adj_over_time_list.GetNext(pos2);
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%f",pColor->red);
      m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%f",pColor->green);
      m_Grid.SetItemTextFmtNZ(iY2,iX+2,"%f",pColor->blue);
    } 
    iX+= 3;  
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->brightness_adj_over_time_rep);
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS1->brightness_adj_over_time_list.GetHeadPosition(); pos2;iY2++)               
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%f",pS1->brightness_adj_over_time_list.GetNext(pos2));
    iX+= 1;  
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->size_over_time_rep);
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS1->size_over_time_list.GetHeadPosition(); pos2;iY2++)               
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%f",pS1->size_over_time_list.GetNext(pos2));
    iX+= 1;      
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->x_shrink_over_time_rep);
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS1->x_shrink_over_time_list.GetHeadPosition(); pos2;iY2++)               
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%f",pS1->x_shrink_over_time_list.GetNext(pos2));
    iX+= 1;      
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->spin_over_time_rep);
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS1->spin_over_time_list.GetHeadPosition(); pos2;iY2++)               
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%f",pS1->spin_over_time_list.GetNext(pos2));
    iX+= 1;      
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->resource_key);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->u9);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->u10);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->direction_travel_blur);  
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->x_force);                
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->z_force);                
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->y_force);                
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->carry);                  
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u11);                    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u12);                    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u13);                    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->u14);                    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u15);                                                           
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->spiral_travel_pattern_max);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->u16_rep);
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS1->u16_list.GetHeadPosition(); pos2;iY2++)               
    {
      _effdir_u1 *pU1 = &pS1->u16_list.GetNext(pos2);
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%s",StrToHex(pU1->u1,28));
    }
    iX+= 1;   
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u17);       
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u18);       
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u19);       
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u20);       
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u21);       
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->u22);       
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->u23_rep); 
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS1->u23_list.GetHeadPosition(); pos2;iY2++)               
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%f",pS1->u23_list.GetNext(pos2));
    iX+= 1;   
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u24); 
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u25); 
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u26); 
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u27); 
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->u28);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u29);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u30);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u31);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u32);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u33);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%s",pS1->u34_str);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u35);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u36);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u37);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u38);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u39);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u40);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u41);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u42);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u43);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u44);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u45);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u46);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u47);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u48);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->u49_rep);
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS1->u49_list.GetHeadPosition(); pos2;iY2++)               
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%f",pS1->u49_list.GetNext(pos2));
    iX+= 1;   
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u50);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u51);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->coord_syst_mvt_rep);  
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS1->coord_syst_mvt_list.GetHeadPosition(); pos2;iY2++)               
    {
      _coord_syst_mvt *pCoord = &pS1->coord_syst_mvt_list.GetNext(pos2);
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%f",pCoord->x1);
      m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%f",pCoord->y1);
      m_Grid.SetItemTextFmtNZ(iY2,iX+2,"%f",pCoord->z1);
      m_Grid.SetItemTextFmtNZ(iY2,iX+3,"%f",pCoord->x2);
      m_Grid.SetItemTextFmtNZ(iY2,iX+4,"%f",pCoord->y2);
      m_Grid.SetItemTextFmtNZ(iY2,iX+5,"%f",pCoord->z2);
      m_Grid.SetItemTextFmtNZ(iY2,iX+6,"%f",pCoord->seq_num1);
      m_Grid.SetItemTextFmtNZ(iY2,iX+7,"%f",pCoord->seq_num2);
    }
    iX+= 8; 
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u52);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->u53_rep); 
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS1->u53_list.GetHeadPosition(); pos2;iY2++)               
    {
      _effdir_u2 *pU2 = &pS1->u53_list.GetNext(pos2);
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%s",pU2->str);
      m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%f",pU2->u1);      
    }
    iX+= 2; 

    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u54);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u55);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->resource_key_rep);  
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS1->resource_key_list.GetHeadPosition(); pos2;iY2++)               
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%x",pS1->resource_key_list.GetNext(pos2));
    iX+= 1;   

    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u56);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u57);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS1->u58_rep);  
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS1->u58_list.GetHeadPosition(); pos2;iY2++)               
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%f",pS1->u58_list.GetNext(pos2));
    iX+= 1;   

    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS1->u59);                                              
  }  


}


void CTabEffGen::DisplaySection2()
{
  m_Grid.SetColumnCount(100);  
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetRowCount(1+m_pData->s2.GetCount());

  POSITION pos,oldPos;
  int      iY,iX;
  _effdir_s2 *pS2;
   
  iX = 1;
  m_Grid.SetItemText(0,iX++,"file_pos");
  m_Grid.SetItemText(0,iX++,"u1");   
  m_Grid.SetItemText(0,iX++,"resource_key");
  m_Grid.SetItemText(0,iX++,"inverse_flg");
  m_Grid.SetItemText(0,iX++,"repeat_flg");
  m_Grid.SetItemText(0,iX++,"speed");
  m_Grid.SetItemText(0,iX++,"initial_intensity_var");
  m_Grid.SetItemText(0,iX++,"initial_size_var");
  m_Grid.SetItemText(0,iX++,"u2");
  m_Grid.SetItemText(0,iX++,"u3");
  m_Grid.SetItemText(0,iX++,"u4");
  m_Grid.SetItemText(0,iX++,"u5");
  m_Grid.SetColumnCount(iX); 
  

  for (pos = m_pData->s2.GetHeadPosition(),iY=1; pos; iY++)
  {
    oldPos = pos;
    iX  = 0;
    pS2 = &m_pData->s2.GetNext(pos);   
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",iY-1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS2->file_pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS2->u1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS2->resource_key);

    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS2->inverse_flg);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS2->repeat_flg);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS2->speed);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS2->initial_intensity_var);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS2->initial_size_var);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS2->u2);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS2->u3);                             
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS2->u4);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS2->u5);                             
  }  
}   

void CTabEffGen::DisplaySection3()
{
  m_Grid.SetColumnCount(100);  
  m_Grid.SetFixedRowCount(1);   

  POSITION pos,oldPos,pos2;
  int      iY,iX,iRow,iY2,iMaxY,iCol;
  _effdir_s3 *pS3;
   
   iX = 1;
   m_Grid.SetItemText(0,iX++,"file_pos");
   m_Grid.SetItemText(0,iX++,"u1");
   m_Grid.SetItemText(0,iX++,"u2");   
   m_Grid.SetItemText(0,iX++,"u3_rep");
   m_Grid.SetItemText(0,iX++,"u3");
   m_Grid.SetItemText(0,iX++,"u4_rep");
   m_Grid.SetItemText(0,iX++,"u4");
   m_Grid.SetItemText(0,iX++,"u5");
   m_Grid.SetItemText(0,iX++,"u6");
   iCol = iX;
   m_Grid.SetColumnCount(iCol);
   
   
  for (pos = m_pData->s3.GetHeadPosition(),iRow=0; pos; iRow++)
  {
    oldPos = pos;
    iX  = 0;
    pS3 = &m_pData->s3.GetNext(pos);
    iY = m_Grid.InsertRow(""); 

    iMaxY = max(pS3->u3_rep,pS3->u4_rep);    
    if (m_bShowList)
    m_Grid.SetRowCount(m_Grid.GetRowCount()+iMaxY);

    if (m_bShowList)
    for (int iColor = iY; iColor< m_Grid.GetRowCount(); iColor++)
      for (iY2 = 0; iY2<iCol; iY2++) 
        m_Grid.SetItemBkColour(iColor,iY2,(iRow%2)?RGB(255,255,255):RGB(0,255,255));

    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",iRow);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS3->file_pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS3->u1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS3->u2);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS3->u3_rep); 
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS3->u3_list.GetHeadPosition(); pos2; iY2++)               
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%0f",pS3->u3_list.GetNext(pos2));
    iX+= 1;  
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS3->u4_rep);
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS3->u4_list.GetHeadPosition(); pos2; iY2++)               
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%f",pS3->u4_list.GetNext(pos2));
    iX+= 1;  
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS3->u5);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS3->u6);    
  }  
}

void CTabEffGen::DisplaySection4()
{
  m_Grid.SetColumnCount(20);  
  m_Grid.SetFixedRowCount(1);   

  POSITION pos,oldPos,pos2;
  int      iY,iX,iRow,iY2,iMaxY,iCol;
  _effdir_s4 *pS4;
   
   iX = 1;
   m_Grid.SetItemText(0,iX++,"file_pos");
   m_Grid.SetItemText(0,iX++,"u1_rep");      
   m_Grid.SetItemText(0,iX++,"u1.u1");
   m_Grid.SetItemText(0,iX++,"u1.u2");
   m_Grid.SetItemText(0,iX++,"u1.u3");
   m_Grid.SetItemText(0,iX++,"u2_rep");
   m_Grid.SetItemText(0,iX++,"u2");
   m_Grid.SetItemText(0,iX++,"u3");
   iCol = iX;
   m_Grid.SetColumnCount(iCol);
   
   
   for (pos = m_pData->s4.GetHeadPosition(),iRow=0; pos; iRow++)
  {
    oldPos = pos;
    iX  = 0;
    pS4 = &m_pData->s4.GetNext(pos);
    iY = m_Grid.InsertRow(""); 

    iMaxY = max(pS4->u1_rep,pS4->u2_rep);    
    if (m_bShowList)
    m_Grid.SetRowCount(m_Grid.GetRowCount()+iMaxY);

    if (m_bShowList)
    for (int iColor = iY; iColor< m_Grid.GetRowCount(); iColor++)
      for (iY2 = 0; iY2<iCol; iY2++) 
        m_Grid.SetItemBkColour(iColor,iY2,(iRow%2)?RGB(255,255,255):RGB(0,255,255));

    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",iY-1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS4->file_pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS4->u1_rep);
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS4->u1_list.GetHeadPosition(); pos2; iY2++)               
    {
      _effdir_u3 *pU3;
      pU3 = &pS4->u1_list.GetNext(pos2);
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%f",pU3->u1);
      m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%f",pU3->u2);
      m_Grid.SetItemTextFmtNZ(iY2,iX+2,"%f",pU3->u3);      
    }
    iX+= 3;      
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS4->u2_rep); 
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS4->u2_list.GetHeadPosition(); pos2; iY2++)               
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%f",pS4->u2_list.GetNext(pos2));
    iX+= 1;  
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS4->u3);    
  }  
}


void CTabEffGen::DisplaySection5()
{
  m_Grid.SetColumnCount(20);  
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetRowCount(1+m_pData->s5.GetCount());

  POSITION pos,oldPos;
  int      iY,iX;
  _effdir_s5 *pS5;
   
  iX = 1;
  m_Grid.SetItemText(0,iX++,"file_pos");
   m_Grid.SetItemText(0,iX++,"u1");
   m_Grid.SetItemText(0,iX++,"u2");
   m_Grid.SetItemText(0,iX++,"resource_key");
   m_Grid.SetItemText(0,iX++,"u3");
   m_Grid.SetItemText(0,iX++,"u4");
   m_Grid.SetItemText(0,iX++,"u3b");
   m_Grid.SetItemText(0,iX++,"u5");
   m_Grid.SetItemText(0,iX++,"u6");
   m_Grid.SetItemText(0,iX++,"u7");
   m_Grid.SetItemText(0,iX++,"u8");
   m_Grid.SetItemText(0,iX++,"u9");
   m_Grid.SetColumnCount(iX);

   
   
  for (pos = m_pData->s5.GetHeadPosition(),iY=1; pos; iY++)
  {
    oldPos = pos;
    iX  = 0;
    pS5 = &m_pData->s5.GetNext(pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",iY-1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS5->file_pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS5->u1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS5->u2);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS5->resource_key);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS5->u3);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS5->u4);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%s",StrToHex(pS5->u3b,5));    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS5->u5);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS5->u6);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS5->u7);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS5->u8);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS5->u9);
                                 
  }  
}



         
void CTabEffGen::DisplaySection6()
{
  m_Grid.SetColumnCount(20);  
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetRowCount(1+m_pData->s6.GetCount());

  POSITION pos,oldPos;
  int      iY,iX;
  _effdir_s6 *pS6;
   
  iX = 1;
  m_Grid.SetItemText(0,iX++,"file_pos");
   m_Grid.SetItemText(0,iX++,"u1");
   m_Grid.SetItemText(0,iX++,"str");
   m_Grid.SetItemText(0,iX++,"type_id");
   m_Grid.SetColumnCount(iX);
   
   
     for (pos = m_pData->s6.GetHeadPosition(),iY=1; pos; iY++)
  {
    oldPos = pos;
    iX  = 0;
    pS6 = &m_pData->s6.GetNext(pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",iY-1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS6->file_pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS6->u1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%s",pS6->str);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS6->type_id);
                                 
  }  
}

void CTabEffGen::DisplaySection7()
{
  m_Grid.SetColumnCount(20);  
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetRowCount(1+m_pData->s7.GetCount());

  POSITION pos,oldPos;
  int      iY,iX;
  _effdir_s7 *pS7;
   
  iX = 1;
  m_Grid.SetItemText(0,iX++,"file_pos");
   m_Grid.SetItemText(0,iX++,"u1");
   m_Grid.SetItemText(0,iX++,"u2");   
   m_Grid.SetItemText(0,iX++,"u3");
   m_Grid.SetItemText(0,iX++,"u4");
   m_Grid.SetItemText(0,iX++,"u5");
   m_Grid.SetItemText(0,iX++,"u5b");
   m_Grid.SetItemText(0,iX++,"u6");
   m_Grid.SetItemText(0,iX++,"u7");
   m_Grid.SetItemText(0,iX++,"u8");
   m_Grid.SetItemText(0,iX++,"u9");
   m_Grid.SetItemText(0,iX++,"u10");
   m_Grid.SetItemText(0,iX++,"u11");
   m_Grid.SetItemText(0,iX++,"u12");
   m_Grid.SetColumnCount(iX);

   
       
    char cVal[4];     

     for (pos = m_pData->s7.GetHeadPosition(),iY=1; pos; iY++)
  {
    oldPos = pos;
    iX  = 0;
    pS7 = &m_pData->s7.GetNext(pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",iY-1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS7->file_pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%s",StrToHex(pS7->u1,22));
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS7->u2);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS7->u3);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS7->u4);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS7->u5);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS7->u5b);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS7->u6);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f", pS7->u7);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS7->u8);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS7->u9);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS7->u10);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS7->u11);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS7->u12);                                     
  }  
}

void CTabEffGen::DisplaySection8()
{
  m_Grid.SetColumnCount(10);  
  m_Grid.SetFixedRowCount(1);   

  POSITION pos,oldPos,pos2;
  int      iY,iX,iRow,iY2,iMaxY,iCol;
  _effdir_s8 *pS8;
   
   iX = 1;
   m_Grid.SetItemText(0,iX++,"file_pos");
   m_Grid.SetItemText(0,iX++,"u1");   
   m_Grid.SetItemText(0,iX++,"u2_rep");   
   m_Grid.SetItemText(0,iX++,"u2.u1");
   m_Grid.SetItemText(0,iX++,"u2.u2");
   m_Grid.SetItemText(0,iX++,"u2.str");
   m_Grid.SetItemText(0,iX++,"u3");
   iCol = iX;
   m_Grid.SetColumnCount(iCol);
   
   
   for (pos = m_pData->s8.GetHeadPosition(),iRow=0; pos; iRow++)
  {
    oldPos = pos;
    iX  = 0;
    pS8 = &m_pData->s8.GetNext(pos);
    iY = m_Grid.InsertRow(""); 

    iMaxY = pS8->u2_rep;    
    if (m_bShowList)
    m_Grid.SetRowCount(m_Grid.GetRowCount()+iMaxY);

    if (m_bShowList)
    for (int iColor = iY; iColor< m_Grid.GetRowCount(); iColor++)
      for (iY2 = 0; iY2<iCol; iY2++) 
        m_Grid.SetItemBkColour(iColor,iY2,(iRow%2)?RGB(255,255,255):RGB(0,255,255));

    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",iRow);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS8->file_pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS8->u1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS8->u2_rep);
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS8->u2_list.GetHeadPosition(); pos2;iY2++)               
    {
      _effdir_u4 *pU4 = &pS8->u2_list.GetNext(pos2);
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%f",pU4->u1);      
      m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%f",pU4->u2);      
      m_Grid.SetItemTextFmtNZ(iY2,iX+2,"%s",pU4->str);      
    }
    iX+= 3;     
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS8->u3);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS8->u3);    
  }  
}

void CTabEffGen::DisplaySection9()
{
  m_Grid.SetColumnCount(13);  
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetRowCount(1+m_pData->s9.GetCount());

  POSITION pos,oldPos;
  int      iY,iX;
  _effdir_s9 *pS9;
   
  iX = 1;
  m_Grid.SetItemText(0,iX++,"file_pos");
   m_Grid.SetItemText(0,iX++,"u1");
   m_Grid.SetItemText(0,iX++,"resource_key");   
   m_Grid.SetItemText(0,iX++,"u2");
   m_Grid.SetItemText(0,iX++,"u3");
   m_Grid.SetColumnCount(iX);
   
     for (pos = m_pData->s9.GetHeadPosition(),iY=1; pos; iY++)
  {
    oldPos = pos;
    iX  = 0;
    pS9 = &m_pData->s9.GetNext(pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",iY-1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS9->file_pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%s",StrToHex(pS9->u1,6));
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS9->resource_key);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS9->u2);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS9->u3);                                    
  }  
}

void CTabEffGen::DisplaySection10()
{
  m_Grid.SetColumnCount(5);  
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetRowCount(1+m_pData->s10.GetCount());

  POSITION pos,oldPos;
  int      iY,iX;
  _effdir_s10 *pS10;
   
  iX = 1;
  m_Grid.SetItemText(0,iX++,"file_pos");
   m_Grid.SetItemText(0,iX++,"u1");   
   m_Grid.SetItemText(0,iX++,"u2");
   m_Grid.SetItemText(0,iX++,"u3");
   m_Grid.SetColumnCount(iX);

   
     for (pos = m_pData->s10.GetHeadPosition(),iY=1; pos; iY++)
  {
    oldPos = pos;
    iX  = 0;
    pS10 = &m_pData->s10.GetNext(pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",iY-1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS10->file_pos);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS10->u1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS10->u2);    
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS10->u3);                                    
  }  
}



void CTabEffGen::DisplaySection11()
{
  m_Grid.SetColumnCount(25);  
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetRowCount(1+m_pData->s11.GetCount());

  POSITION pos,oldPos;
  int      iY,iX;
  _effdir_s11 *pS11;
   
  iX = 1;
  m_Grid.SetItemText(0,iX++,"file_pos");
  m_Grid.SetItemText(0,iX++,"u1");
  m_Grid.SetItemText(0,iX++,"str");
  m_Grid.SetItemText(0,iX++,"u2");
  m_Grid.SetItemText(0,iX++,"u3");
  m_Grid.SetItemText(0,iX++,"u4");
  m_Grid.SetItemText(0,iX++,"u5");
  m_Grid.SetItemText(0,iX++,"u6");
  m_Grid.SetItemText(0,iX++,"u7");
  m_Grid.SetItemText(0,iX++,"u8");
  m_Grid.SetItemText(0,iX++,"u9 ");   
  m_Grid.SetColumnCount(iX);

   
  for (pos = m_pData->s11.GetHeadPosition(),iY=1; pos; iY++)
  {
    oldPos = pos;
    iX  = 0;
    pS11 = &m_pData->s11.GetNext(pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",iY-1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS11->file_pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS11->u1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%s",pS11->str);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS11->u2);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS11->u3);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS11->u4);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS11->u5);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS11->u6);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS11->u7);                                 
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS11->u8);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%f",pS11->u9);
   }  
}

void CTabEffGen::DisplaySection12()
{
  m_Grid.SetColumnCount(50);  
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetRowCount(1);

  POSITION pos,oldPos,pos2;
  int      iY,iX,iY2,iY3,iRow,nCol;
  _effdir_s12 *pS12;
  _effdir_prim_indx *pPrim;
  _effdir_sec_indx  *pSec;
  
 iX = 1;
 m_Grid.SetItemText(0,iX++,"file_pos");
  m_Grid.SetItemText(0,iX++,"u1");
  m_Grid.SetItemText(0,iX++,"u2");
  m_Grid.SetItemText(0,iX++,"prim_indx_rep");
  m_Grid.SetItemText(0,iX++,"prim_indx.str");
  m_Grid.SetItemText(0,iX++,"prim_indx.indx_flg");
  m_Grid.SetItemText(0,iX++,"prim_indx.indx_key");
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u1");      
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u2");      
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u3a");      
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u3b");      
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u4");      
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u5");      
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u6");      
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u7");      
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u8");      
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u9");   
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.x_shift");      
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.z_shift");      
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.y_shift");      
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u10");   
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u12");   
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u13");   
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u14");   
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u15");
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u16");  
  m_Grid.SetItemTextFmtNZ(0,iX++,"prim_indx.u17");      
  m_Grid.SetItemText(0,iX++,"sec_indx_rep"); 
  m_Grid.SetItemText(0,iX++,"sec_indx.u1"); 
  m_Grid.SetItemText(0,iX++,"sec_indx.str"); 
  m_Grid.SetItemText(0,iX++,"sec_indx.u2"); 
  m_Grid.SetItemText(0,iX++,"sec_indx.index_key");   
  m_Grid.SetItemText(0,iX++,"u3");
  m_Grid.SetItemText(0,iX++,"u4");
  m_Grid.SetItemText(0,iX++,"u5");
  m_Grid.SetItemText(0,iX++,"u6");
  m_Grid.SetColumnCount(iX);
  nCol = iX;
   
  for (pos = m_pData->s12.GetHeadPosition(),iRow=0; pos; iRow++)
  {
    oldPos = pos;
    iX  = 0;
    iY = m_Grid.InsertRow("");    
    pS12 = &m_pData->s12.GetNext(pos);    

    iY3 = max(pS12->prim_indx_rep,pS12->sec_indx_rep);
    if (m_bShowList)
    m_Grid.SetRowCount(m_Grid.GetRowCount()+iY3);

    if (m_bShowList)
    for (int iColor = iY; iColor< m_Grid.GetRowCount(); iColor++)
      for (iY2 = 0; iY2<nCol; iY2++) 
        m_Grid.SetItemBkColour(iColor,iY2,(iRow%2)?RGB(255,255,255):RGB(0,255,255));

    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",iRow);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS12->file_pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS12->u1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS12->u2);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS12->prim_indx_rep);
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS12->prim_indx_list.GetHeadPosition(); pos2;)
    {     
      pPrim = &pS12->prim_indx_list.GetNext(pos2);      
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%s",pPrim->str);
      
      switch (pPrim->indx_flg)
      {
        case 0: m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%d    %s",pPrim->indx_flg,"Section #1"); break;
        case 1: m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%d    %s",pPrim->indx_flg,"Section #2"); break;
        case 2: m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%d    %s",pPrim->indx_flg,"Redirection - String Points to an entry in section #13"); break;
        case 3: m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%d    %s",pPrim->indx_flg,"Section #4"); break;
        case 4: m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%d    %s",pPrim->indx_flg,"Section #6"); break;
        case 5: m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%d    %s",pPrim->indx_flg,"Section #7"); break;
        case 6: m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%d    %s",pPrim->indx_flg,"Section #8"); break;
        case 7: m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%d    %s",pPrim->indx_flg,"Section #9"); break;
        case 8: m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%d    %s",pPrim->indx_flg,"Section #10"); break;
        case 10: m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%d    %s",pPrim->indx_flg,"Section #11"); break;
        default:
          m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%d",pPrim->indx_flg);
      }
      m_Grid.SetItemTextFmtNZ(iY2,iX+2,"%d",pPrim->indx_key);      
      
      m_Grid.SetItemTextFmtNZ(iY2,iX+3,"%f",pPrim->u1);      
      m_Grid.SetItemTextFmtNZ(iY2,iX+4,"%f",pPrim->u2);      
      m_Grid.SetItemTextFmtNZ(iY2,iX+5,"%08x",pPrim->u3a);      
      m_Grid.SetItemTextFmtNZ(iY2,iX+6,"%08x",pPrim->u3b);            
      m_Grid.SetItemTextFmtNZ(iY2,iX+7,"%f",pPrim->u4);      
      m_Grid.SetItemTextFmtNZ(iY2,iX+8,"%f",pPrim->u5);      
      m_Grid.SetItemTextFmtNZ(iY2,iX+9,"%f",pPrim->u6);      
      m_Grid.SetItemTextFmtNZ(iY2,iX+10,"%f",pPrim->u7);      
      m_Grid.SetItemTextFmtNZ(iY2,iX+11,"%f",pPrim->u8);      
      m_Grid.SetItemTextFmtNZ(iY2,iX+12,"%f",pPrim->u9);   
      m_Grid.SetItemTextFmtNZ(iY2,iX+13,"%f",pPrim->x_shift);      
      m_Grid.SetItemTextFmtNZ(iY2,iX+14,"%f",pPrim->z_shift);      
      m_Grid.SetItemTextFmtNZ(iY2,iX+15,"%f",pPrim->y_shift);      
      m_Grid.SetItemTextFmtNZ(iY2,iX+16,"%f",pPrim->u10);   
      m_Grid.SetItemTextFmtNZ(iY2,iX+17,"%f",pPrim->u12);   
      m_Grid.SetItemTextFmtNZ(iY2,iX+18,"%f",pPrim->u13);   
      m_Grid.SetItemTextFmtNZ(iY2,iX+19,"%f",pPrim->u14);   
      m_Grid.SetItemTextFmtNZ(iY2,iX+20,"%f",pPrim->u15);         
      m_Grid.SetItemTextFmtNZ(iY2,iX+21,"%04x",pPrim->random);         
      m_Grid.SetItemTextFmtNZ(iY2,iX+22,"%04x",pPrim->random_chance);         
      iY2++;
    }
    iX+=23;
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS12->sec_indx_rep);
    iY2 = iY+1;
    if (m_bShowList)
    for (pos2 = pS12->sec_indx_list.GetHeadPosition(); pos2;)
    {
      pSec = &pS12->sec_indx_list.GetNext(pos2);
      m_Grid.SetItemTextFmtNZ(iY2,iX+0,"%x",pSec->u1);
      m_Grid.SetItemTextFmtNZ(iY2,iX+1,"%s",pSec->str);
      m_Grid.SetItemTextFmtNZ(iY2,iX+2,"%x",pSec->u2);
      m_Grid.SetItemTextFmtNZ(iY2,iX+3,"%x",pSec->indx_key);      
      iY2++;
    }
    iX+=4;

    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS12->u3);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS12->u4);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS12->u5);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS12->u6);                                     
   }  
}


void CTabEffGen::DisplaySection13()
{
 m_Grid.SetColumnCount(10);  
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetRowCount(1+m_pData->s13.GetCount());

  POSITION pos,oldPos;
  int      iY,iX;
  _effdir_s13 *pS13;
   
  iX = 1;   
  m_Grid.SetItemText(0,iX++,"file_pos");
  m_Grid.SetItemText(0,iX++,"str");
  m_Grid.SetItemText(0,iX++,"index_key");
  m_Grid.SetColumnCount(iX);
   
   
     for (pos = m_pData->s13.GetHeadPosition(),iY=1; pos; iY++)
  {
    oldPos = pos;
    iX  = 0;
    pS13 = &m_pData->s13.GetNext(pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",iY-1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS13->file_pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%s",pS13->str);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS13->indx_key);
                                 
  }  

}


void CTabEffGen::DisplaySection14()
{
 m_Grid.SetColumnCount(10);  
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetRowCount(1+m_pData->s14.GetCount());

  POSITION pos,oldPos;
  int      iY,iX;
  _effdir_s14 *pS14;
   
  iX = 1;   
  m_Grid.SetItemText(0,iX++,"file_pos");
  m_Grid.SetItemText(0,iX++,"str");
  m_Grid.SetItemText(0,iX++,"group_prop");
  m_Grid.SetItemText(0,iX++,"instance_prop");
  m_Grid.SetColumnCount(iX);
   
   
     for (pos = m_pData->s14.GetHeadPosition(),iY=1; pos; iY++)
  {
    oldPos = pos;
    iX  = 0;
    pS14 = &m_pData->s14.GetNext(pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",iY-1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS14->file_pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%s",pS14->str);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS14->group_prop);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS14->instance_prop);
                                 
  }  

}

void CTabEffGen::DisplaySection15()
{
 m_Grid.SetColumnCount(10);  
  m_Grid.SetFixedRowCount(1); 
  m_Grid.SetRowCount(1+m_pData->s15.GetCount());

  POSITION pos,oldPos;
  int      iY,iX;
  _effdir_s15 *pS15;
   
  iX = 1;   
  m_Grid.SetItemText(0,iX++,"file_pos");
  m_Grid.SetItemText(0,iX++,"instance_prop");
  m_Grid.SetItemText(0,iX++,"str");    
  m_Grid.SetColumnCount(iX);
   
   
     for (pos = m_pData->s15.GetHeadPosition(),iY=1; pos; iY++)
  {
    oldPos = pos;
    iX  = 0;
    pS15 = &m_pData->s15.GetNext(pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",iY-1);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%d",pS15->file_pos);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%x",pS15->instance_prop);
    m_Grid.SetItemTextFmtNZ(iY,iX++,"%s",pS15->str);                                         
  }  

}

void CTabEffGen::OnShowList() 
{
	m_bShowList = m_CB_list.GetCheck();
  Display();
}
