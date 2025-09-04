//////////////////////////////////////////////////////////////////////
///////                                                        ///////
///////    Display Exemplar Filter Dialog                      ///////
///////                                                        ///////
///////                                                        ///////
//////////////////////////////////////////////////////////////////////
// Resource ID : IDD_FILTERS_EX
// DlgFiltersEx.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "resource.h"
#include "sim015.h"   
#include "ReaderDoc.h"
#include "ModDialog.h"
#include "DlgFiltersEx.h"             

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNAMIC(CDlgFiltersEx, CModDialog)

/////////////////////////////////////////////////////////////////////////////
// CDlgFiltersEx dialog


CDlgFiltersEx::CDlgFiltersEx(CWnd* pParent /*=NULL*/)
	: CModDialog(CDlgFiltersEx::IDD, WM_USER_FILTER_EX, NULL, pParent)
{
	//{{AFX_DATA_INIT(CDlgFiltersEx)
	//}}AFX_DATA_INIT
	m_bUncheck= TRUE;
  m_bUncheck2 = TRUE;
	m_lFilter = FLG_ALL;
  for (int iX = 0; iX < 255; iX++)
    m_lType[iX] = 1;    
}


void CDlgFiltersEx::DoDataExchange(CDataExchange* pDX)
{
	CModDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgFiltersEx)
	DDX_Control(pDX, CB_2a, m_CB_2a);
	DDX_Control(pDX, CB_0B, m_CB_0B);
	DDX_Control(pDX, PB_uncheck2, m_PB_uncheck2);
	DDX_Control(pDX, CB_2b, m_CB_2b);
	DDX_Control(pDX, CB_28, m_CB_28);
	DDX_Control(pDX, CB_27, m_CB_27);
	DDX_Control(pDX, CB_25, m_CB_25);
	DDX_Control(pDX, CB_24, m_CB_24);
	DDX_Control(pDX, CB_23, m_CB_23);
	DDX_Control(pDX, CB_22, m_CB_22);
	DDX_Control(pDX, CB_21, m_CB_21);
	DDX_Control(pDX, CB_20, m_CB_20);
	DDX_Control(pDX, CB_1F, m_CB_1F);
	DDX_Control(pDX, CB_1E, m_CB_1E);
	DDX_Control(pDX, CB_18, m_CB_18);
	DDX_Control(pDX, CB_17, m_CB_17);
	DDX_Control(pDX, CB_16, m_CB_16);
	DDX_Control(pDX, CB_15a, m_CB_15);
	DDX_Control(pDX, CB_13a, m_CB_13);
	DDX_Control(pDX, CB_11a, m_CB_11);
	DDX_Control(pDX, CB_10a, m_CB_10);
	DDX_Control(pDX, CB_0F, m_CB_0F);
	DDX_Control(pDX, CB_0E, m_CB_0E);
	DDX_Control(pDX, CB_0D, m_CB_0D);
	DDX_Control(pDX, CB_0C, m_CB_0C);
	DDX_Control(pDX, CB_0A, m_CB_0A);
	DDX_Control(pDX, CB_08, m_CB_08);
	DDX_Control(pDX, CB_07, m_CB_07);
	DDX_Control(pDX, CB_06, m_CB_06);
	DDX_Control(pDX, CB_05, m_CB_05);
	DDX_Control(pDX, CB_04, m_CB_04);
	DDX_Control(pDX, CB_03, m_CB_03);
	DDX_Control(pDX, CB_02, m_CB_02);
	DDX_Control(pDX, CB_01, m_CB_01);
	DDX_Control(pDX, CB_00, m_CB_00);
	DDX_Control(pDX, CB_udriveit, m_CB_udriveit);
	DDX_Control(pDX, CB_ui, m_CB_ui);
	DDX_Control(pDX, CB_simulator, m_CB_simulator);
	DDX_Control(pDX, CB_object, m_CB_object);
	DDX_Control(pDX, CB_crime, m_CB_crime);
	DDX_Control(pDX, CB_general, m_CB_general);
	DDX_Control(pDX, CB_terraform, m_CB_terraform);
	DDX_Control(pDX, CB_disasters, m_CB_disasters);
	DDX_Control(pDX, CB_civic, m_CB_civic);
	DDX_Control(pDX, CB_flora, m_CB_flora);
	DDX_Control(pDX, CB_effect, m_CB_effect);
	DDX_Control(pDX, CB_datav, m_CB_datav);
	DDX_Control(pDX, CB_other, m_CB_other);
	DDX_Control(pDX, CB_veh, m_CB_veh);
	DDX_Control(pDX, CB_street, m_CB_street);
	DDX_Control(pDX, CB_ord, m_CB_ord);
	DDX_Control(pDX, CB_rw, m_CB_rw);
	DDX_Control(pDX, CB_uw, m_CB_uw);
	DDX_Control(pDX, CB_ut, m_CB_ut);
	DDX_Control(pDX, CB_up, m_CB_up);
	DDX_Control(pDX, CB_pz, m_CB_pz);
	DDX_Control(pDX, CB_lm, m_CB_lm);
	DDX_Control(pDX, CB_cs, m_CB_cs);
	DDX_Control(pDX, CB_ccs, m_CB_ccs);
	DDX_Control(pDX, CB_cccs, m_CB_cccs);
	DDX_Control(pDX, CB_all, m_CB_all);
	DDX_Control(pDX, PB_uncheck, m_PB_uncheck);
	DDX_Control(pDX, CB_rrr, m_CB_rrr);
	DDX_Control(pDX, CB_rr, m_CB_rr);
	DDX_Control(pDX, CB_r, m_CB_r);
	DDX_Control(pDX, CB_iii, m_CB_iii);
	DDX_Control(pDX, CB_ii, m_CB_ii);
	DDX_Control(pDX, CB_i, m_CB_i);
	DDX_Control(pDX, CB_ccc, m_CB_ccc);
	DDX_Control(pDX, CB_cc, m_CB_cc);
	DDX_Control(pDX, CB_c, m_CB_c);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgFiltersEx, CModDialog)
	//{{AFX_MSG_MAP(CDlgFiltersEx)
	ON_BN_CLICKED(PB_uncheck, OnUncheck)
	ON_BN_CLICKED(PB_refresh_entries, OnRefresh)
	ON_BN_CLICKED(PB_uncheck2, OnUncheck2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgFiltersEx message handlers

BOOL CDlgFiltersEx::OnInitDialog() 
{
  m_bNoSize = TRUE;
	CModDialog::OnInitDialog();

	OnUncheck();
  OnUncheck2();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgFiltersEx::OnUncheck() 
{
	BOOL bCheck = m_bUncheck;
	m_bUncheck  = !m_bUncheck;	
	m_PB_uncheck.SetWindowText(bCheck?"Uncheck all":"Check all");

	m_CB_all.SetCheck(bCheck);
	m_CB_r.SetCheck(bCheck);
	m_CB_rr.SetCheck(bCheck);
	m_CB_rrr.SetCheck(bCheck);
	m_CB_c.SetCheck(bCheck);
	m_CB_cc.SetCheck(bCheck);
	m_CB_ccc.SetCheck(bCheck);
	m_CB_i.SetCheck(bCheck);
	m_CB_ii.SetCheck(bCheck);
	m_CB_iii.SetCheck(bCheck);
	m_CB_cs.SetCheck(bCheck);
	m_CB_ccs.SetCheck(bCheck);
	m_CB_cccs.SetCheck(bCheck);	
	m_CB_pz.SetCheck(bCheck);
	m_CB_up.SetCheck(bCheck);
	m_CB_uw.SetCheck(bCheck);
	m_CB_lm.SetCheck(bCheck);
	m_CB_ut.SetCheck(bCheck);
  m_CB_rw.SetCheck(bCheck);
  m_CB_ord.SetCheck(bCheck);
  m_CB_street.SetCheck(bCheck);
  m_CB_veh.SetCheck(bCheck);
  m_CB_other.SetCheck(bCheck);
  m_CB_flora.SetCheck(bCheck);
  m_CB_effect.SetCheck(bCheck);
  m_CB_datav.SetCheck(bCheck);
  m_CB_civic.SetCheck(bCheck);
  m_CB_disasters.SetCheck(bCheck);
  m_CB_terraform.SetCheck(bCheck);
  m_CB_general.SetCheck(bCheck);

  m_CB_ui.SetCheck(bCheck);
  m_CB_crime.SetCheck(bCheck);
  m_CB_simulator.SetCheck(bCheck);
  m_CB_object.SetCheck(bCheck);
  m_CB_udriveit.SetCheck(bCheck);
}

void CDlgFiltersEx::OnUncheck2() 
{
	BOOL bCheck = m_bUncheck2;
	m_bUncheck2  = !m_bUncheck2;	
	m_PB_uncheck2.SetWindowText(bCheck?"Uncheck all":"Check all");
	
  m_CB_2b.SetCheck(bCheck);
  m_CB_2a.SetCheck(bCheck);
  m_CB_28.SetCheck(bCheck);
  m_CB_27.SetCheck(bCheck);
  m_CB_25.SetCheck(bCheck);
  m_CB_24.SetCheck(bCheck);
  m_CB_23.SetCheck(bCheck);
  m_CB_22.SetCheck(bCheck);
  m_CB_21.SetCheck(bCheck);
  m_CB_20.SetCheck(bCheck);
  m_CB_1F.SetCheck(bCheck);
  m_CB_1E.SetCheck(bCheck);
  m_CB_18.SetCheck(bCheck);
  m_CB_17.SetCheck(bCheck);
  m_CB_16.SetCheck(bCheck);
  m_CB_15.SetCheck(bCheck);
  m_CB_13.SetCheck(bCheck);
  m_CB_11.SetCheck(bCheck);
  m_CB_10.SetCheck(bCheck);
  m_CB_0F.SetCheck(bCheck);
  m_CB_0E.SetCheck(bCheck);
  m_CB_0D.SetCheck(bCheck);
  m_CB_0C.SetCheck(bCheck);
  m_CB_0B.SetCheck(bCheck);
  m_CB_0A.SetCheck(bCheck);
  m_CB_08.SetCheck(bCheck);
  m_CB_07.SetCheck(bCheck);
  m_CB_06.SetCheck(bCheck);
  m_CB_05.SetCheck(bCheck);
  m_CB_04.SetCheck(bCheck);
  m_CB_03.SetCheck(bCheck);
  m_CB_02.SetCheck(bCheck);
  m_CB_01.SetCheck(bCheck);
  m_CB_00.SetCheck(bCheck);
}


void CDlgFiltersEx::OnRefresh() 
{
	m_pParent->SendMessage(WM_USER_FILTER_EX,1,0);		
}


_int64 CDlgFiltersEx::GetFilter()
{	
	if (m_hWnd) OnFilter();
	return m_lFilter;
}

BOOL CDlgFiltersEx::IsType(int iType)
{	
	if (m_hWnd) OnFilter();
  if (iType < 255) return m_lType[iType];
	return 0;
}

void CDlgFiltersEx::OnFilter() 
{	
	m_lFilter = 0;
	m_lFilter |= (m_CB_r.GetCheck())?FL_EX_R:0;
	m_lFilter |= (m_CB_rr.GetCheck())?FL_EX_RR:0;
	m_lFilter |= (m_CB_rrr.GetCheck())?FL_EX_RRR:0;
	m_lFilter |= (m_CB_cc.GetCheck())?FL_EX_CC:0;
	m_lFilter |= (m_CB_ccc.GetCheck())?FL_EX_CCC:0;
	m_lFilter |= (m_CB_i.GetCheck())?FL_EX_ID|FL_EX_IR:0;
	m_lFilter |= (m_CB_ii.GetCheck())?FL_EX_IM:0;
	m_lFilter |= (m_CB_iii.GetCheck())?FL_EX_IH:0;
	m_lFilter |= (m_CB_cs.GetCheck())?FL_EX_CS:0;
	m_lFilter |= (m_CB_ccs.GetCheck())?FL_EX_CCS:0;
	m_lFilter |= (m_CB_cccs.GetCheck())?FL_EX_CCCS:0;
	m_lFilter |= (m_CB_pz.GetCheck())?FL_EX_PZ:0;
	m_lFilter |= (m_CB_up.GetCheck())?FL_EX_UP:0;
	m_lFilter |= (m_CB_uw.GetCheck())?FL_EX_UW:0;
	m_lFilter |= (m_CB_lm.GetCheck())?FL_EX_LM:0;
	m_lFilter |= (m_CB_ut.GetCheck())?FL_EX_UT:0;
  m_lFilter |= (m_CB_rw.GetCheck())?FL_EX_RW:0;
  m_lFilter |= (m_CB_ord.GetCheck())?FL_EX_ORD:0;
  m_lFilter |= (m_CB_street.GetCheck())?FL_EX_STREET:0;
  m_lFilter |= (m_CB_veh.GetCheck())?FL_EX_VEH:0;
  m_lFilter |= (m_CB_other.GetCheck())?FL_EX_OTHER:0;	
  m_lFilter |= (m_CB_flora.GetCheck())?FL_EX_FLORA:0;
  m_lFilter |= (m_CB_effect.GetCheck())?FL_EX_EFFECT:0;
  m_lFilter |= (m_CB_datav.GetCheck())?FL_EX_DATAV:0;
  m_lFilter |= (m_CB_civic.GetCheck())?FL_EX_CV:0;
  m_lFilter |= (m_CB_disasters.GetCheck())?FL_EX_DISASTER:0;
  m_lFilter |= (m_CB_terraform.GetCheck())?FL_EX_TERRA:0;
  m_lFilter |= (m_CB_general.GetCheck())?FL_EX_GENERAL:0;

  m_lFilter |= (m_CB_ui.GetCheck())?FL_EX_UI:0;
  m_lFilter |= (m_CB_crime.GetCheck())?FL_EX_CRIME:0;
  m_lFilter |= (m_CB_simulator.GetCheck())?FL_EX_SIMULATOR:0;
  m_lFilter |= (m_CB_object.GetCheck())?FL_EX_OBJECT:0;
  m_lFilter |= (m_CB_udriveit.GetCheck())?FL_EX_UDRIVEIT:0;

	m_lFilter |= (m_CB_all.GetCheck())?FLG_ALL:0;
    
  m_lType[0x2b] = (m_CB_2b.GetCheck())?1:0;
  m_lType[0x2a] = (m_CB_2a.GetCheck())?1:0;
  m_lType[0x28] = (m_CB_28.GetCheck())?1:0;
  m_lType[0x27] = (m_CB_27.GetCheck())?1:0;
  m_lType[0x25] = (m_CB_25.GetCheck())?1:0;   
  m_lType[0x24] = (m_CB_24.GetCheck())?1:0;   
  m_lType[0x23] = (m_CB_23.GetCheck())?1:0;   
  m_lType[0x22] = (m_CB_22.GetCheck())?1:0;   
  m_lType[0x21] = (m_CB_21.GetCheck())?1:0;   
  m_lType[0x20] = (m_CB_20.GetCheck())?1:0;   
	m_lType[0x1F] = (m_CB_1F.GetCheck())?1:0;   
	m_lType[0x1E] = (m_CB_1E.GetCheck())?1:0;   
  m_lType[0x18] = (m_CB_18.GetCheck())?1:0;   
	m_lType[0x17] = (m_CB_17.GetCheck())?1:0;   
	m_lType[0x16] = (m_CB_16.GetCheck())?1:0;   
  m_lType[0x15] = (m_CB_15.GetCheck())?1:0;   
	m_lType[0x13] = (m_CB_13.GetCheck())?1:0;   
	m_lType[0x11] = (m_CB_11.GetCheck())?1:0;   
  m_lType[0x10] = (m_CB_10.GetCheck())?1:0;   
	m_lType[0x0F] = (m_CB_0F.GetCheck())?1:0;   
	m_lType[0x0E] = (m_CB_0E.GetCheck())?1:0;   
  m_lType[0x0D] = (m_CB_0D.GetCheck())?1:0;   
	m_lType[0x0C] = (m_CB_0C.GetCheck())?1:0;   
  m_lType[0x0B] = (m_CB_0B.GetCheck())?1:0;   
	m_lType[0x0A] = (m_CB_0A.GetCheck())?1:0;   
  m_lType[0x08] = (m_CB_08.GetCheck())?1:0;   
	m_lType[0x07] = (m_CB_07.GetCheck())?1:0;   
	m_lType[0x06] = (m_CB_06.GetCheck())?1:0;   
  m_lType[0x05] = (m_CB_05.GetCheck())?1:0;   
	m_lType[0x04] = (m_CB_04.GetCheck())?1:0;   
	m_lType[0x03] = (m_CB_03.GetCheck())?1:0;   
  m_lType[0x02] = (m_CB_02.GetCheck())?1:0;   
	m_lType[0x01] = (m_CB_01.GetCheck())?1:0;   
	m_lType[0x00] = (m_CB_00.GetCheck())?1:0;     

}                         

