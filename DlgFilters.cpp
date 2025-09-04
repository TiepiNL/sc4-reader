//////////////////////////////////////////////////////////////////////
///////                                                        ///////
///////    Display Main Filter Dialog                          ///////
///////                                                        ///////
///////                                                        ///////
//////////////////////////////////////////////////////////////////////
// Resource ID : IDD_FILTERS
// DlgFilters.cpp : implementation file
//

#include "stdafx.h"
#include "Reader.h"
#include "resource.h"
#include "sim015.h"   
#include "ReaderDoc.h"
#include "ModDialog.h"
#include "DlgFilters.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNAMIC(CDlgFilters, CModDialog)

/////////////////////////////////////////////////////////////////////////////
// CDlgFilters dialog


CDlgFilters::CDlgFilters(CWnd* pParent /*=NULL*/)
	: CModDialog(CDlgFilters::IDD, WM_USER_FILTER, NULL, pParent)
{
	//{{AFX_DATA_INIT(CDlgFilters)
	m_CB_3dm = FALSE;
	m_CB_deloc = FALSE;
	m_CB_effect = FALSE;
	m_CB_keycfg = FALSE;
	m_CB_save_adv = FALSE;
	m_CB_save_mysim = FALSE;
	m_CB_save_ord = FALSE;
	m_CB_save_png = FALSE;
	m_CB_save_req = FALSE;
	m_CB_save_taxes = FALSE;
	m_CB_save_wild = FALSE;
	m_CB_u1 = FALSE;
	m_CB_u2 = FALSE;
	m_CB_u3 = FALSE;
	m_CB_dir = FALSE;
	m_CB_ini = FALSE;
	m_CB_ab = FALSE;
	//}}AFX_DATA_INIT
	m_bUncheck= TRUE;

  BOOL bCheck = 1;
  m_CB_3dm = bCheck;
	m_CB_cqzb = bCheck;
	m_CB_eqzb = bCheck;
	m_CB_jpg = bCheck;
	m_CB_na = bCheck;
	m_CB_png = bCheck;
	m_CB_path = bCheck;
	m_CB_fsh = bCheck;
	m_CB_unknown = bCheck;
	m_CB_wav = bCheck;
	m_CB_xa = bCheck;  
	m_CB_hit = bCheck;
	m_CB_bmp = bCheck;
	m_CB_wad = bCheck;	
	m_CB_lev = bCheck;
	m_CB_tdk = bCheck;
	m_CB_rul = bCheck;
	m_CB_ui = bCheck;
	m_CB_mco = bCheck;
	m_CB_f1b = bCheck; 
	m_CB_dbpf = bCheck;
	m_CB_lua = bCheck;
	m_CB_s1a = bCheck;
	m_CB_s1b = bCheck;		
  m_CB_ltext = bCheck;

  m_CB_deloc = bCheck;
	m_CB_effect = bCheck;
	m_CB_keycfg = bCheck;
	m_CB_save_adv = bCheck;
	m_CB_save_mysim = bCheck;
	m_CB_save_ord = bCheck;
	m_CB_save_png = bCheck;
	m_CB_save_req = bCheck;
	m_CB_save_taxes = bCheck;
	m_CB_save_wild = bCheck;
	m_CB_u1 = bCheck;
	m_CB_u2 = bCheck;
	m_CB_u3 = bCheck;
  m_CB_dir = bCheck;
  m_CB_ini = bCheck;
  m_CB_ab  = bCheck;
 
}


void CDlgFilters::DoDataExchange(CDataExchange* pDX)
{
	CModDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgFilters)
	DDX_Control(pDX, PB_uncheck, m_PB_uncheck);
	DDX_Check(pDX, CB_ltext, m_CB_ltext);
	DDX_Check(pDX, CB_s1b, m_CB_s1b);
	DDX_Check(pDX, CB_s1a, m_CB_s1a);
	DDX_Check(pDX, CB_lua, m_CB_lua);
	DDX_Check(pDX, CB_dbpf, m_CB_dbpf);
	DDX_Check(pDX, CB_mad, m_CB_wad);
	DDX_Check(pDX, CB_ui, m_CB_ui);
	DDX_Check(pDX, CB_tkd, m_CB_tdk);	
	DDX_Check(pDX, CB_rul, m_CB_rul);
	DDX_Check(pDX, CB_lev, m_CB_lev);
	DDX_Check(pDX, CB_f1b, m_CB_f1b);
	DDX_Check(pDX, CB_f1a, m_CB_mco);
	DDX_Check(pDX, CB_bmp, m_CB_bmp);	
	DDX_Check(pDX, CB_hit, m_CB_hit);
	DDX_Check(pDX, CB_unknown, m_CB_unknown);	
	DDX_Check(pDX, CB_na, m_CB_na);
	DDX_Check(pDX, CB_xa, m_CB_xa);
	DDX_Check(pDX, CB_wav, m_CB_wav);
	DDX_Check(pDX, CB_fsh, m_CB_fsh);
	DDX_Check(pDX, CB_png, m_CB_png);
	DDX_Check(pDX, CB_path, m_CB_path);
	DDX_Check(pDX, CB_jpg, m_CB_jpg);
	DDX_Check(pDX, CB_eqzb, m_CB_eqzb);
	DDX_Check(pDX, CB_cqzb, m_CB_cqzb);
	DDX_Check(pDX, CB_3dm, m_CB_3dm);
	DDX_Check(pDX, CB_deloc, m_CB_deloc);
	DDX_Check(pDX, CB_effect, m_CB_effect);
	DDX_Check(pDX, CB_keycfg, m_CB_keycfg);
	DDX_Check(pDX, CB_save_adv, m_CB_save_adv);
	DDX_Check(pDX, CB_save_mysim, m_CB_save_mysim);
	DDX_Check(pDX, CB_save_ord, m_CB_save_ord);
	DDX_Check(pDX, CB_save_png, m_CB_save_png);
	DDX_Check(pDX, CB_save_req, m_CB_save_req);
	DDX_Check(pDX, CB_save_taxes, m_CB_save_taxes);
	DDX_Check(pDX, CB_save_wild, m_CB_save_wild);
	DDX_Check(pDX, CB_u1, m_CB_u1);
	DDX_Check(pDX, CB_u2, m_CB_u2);
	DDX_Check(pDX, CB_u3, m_CB_u3);
	DDX_Check(pDX, CB_dir, m_CB_dir);
	DDX_Check(pDX, CB_ini, m_CB_ini);
	DDX_Check(pDX, CB_ab, m_CB_ab);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgFilters, CModDialog)
	//{{AFX_MSG_MAP(CDlgFilters)		
	ON_BN_CLICKED(PB_refresh_entries, OnRefreshEntries)
	ON_BN_CLICKED(PB_uncheck, OnUncheck)
	ON_BN_CLICKED(CB_hit, OnCBClic)
	ON_BN_CLICKED(CB_jpg, OnCBClic)
	ON_BN_CLICKED(CB_lev, OnCBClic)
	ON_BN_CLICKED(CB_ltext, OnCBClic)
	ON_BN_CLICKED(CB_lua, OnCBClic)
	ON_BN_CLICKED(CB_mad, OnCBClic)
	ON_BN_CLICKED(CB_na, OnCBClic)
	ON_BN_CLICKED(CB_path, OnCBClic)
	ON_BN_CLICKED(CB_png, OnCBClic)
	ON_BN_CLICKED(CB_rul, OnCBClic)
	ON_BN_CLICKED(CB_s1a, OnCBClic)
	ON_BN_CLICKED(CB_s1b, OnCBClic)
	ON_BN_CLICKED(CB_tkd, OnCBClic)
	ON_BN_CLICKED(CB_ui, OnCBClic)
	ON_BN_CLICKED(CB_unknown, OnCBClic)
	ON_BN_CLICKED(CB_wav, OnCBClic)
	ON_BN_CLICKED(CB_xa, OnCBClic)
	ON_BN_CLICKED(CB_3dm, OnCBClic)
	ON_BN_CLICKED(CB_bmp, OnCBClic)
	ON_BN_CLICKED(CB_cqzb, OnCBClic)
	ON_BN_CLICKED(CB_dbpf, OnCBClic)
	ON_BN_CLICKED(CB_eqzb, OnCBClic)
	ON_BN_CLICKED(CB_f1a, OnCBClic)
	ON_BN_CLICKED(CB_f1b, OnCBClic)
	ON_BN_CLICKED(CB_fsh, OnCBClic)
	ON_BN_CLICKED(CB_deloc, OnCBClic)
	ON_BN_CLICKED(CB_effect, OnCBClic)
	ON_BN_CLICKED(CB_keycfg, OnCBClic)
	ON_BN_CLICKED(CB_save_adv, OnCBClic)
	ON_BN_CLICKED(CB_save_mysim, OnCBClic)
	ON_BN_CLICKED(CB_save_ord, OnCBClic)
	ON_BN_CLICKED(CB_save_png, OnCBClic)
	ON_BN_CLICKED(CB_save_req, OnCBClic)
	ON_BN_CLICKED(CB_save_taxes, OnCBClic)
	ON_BN_CLICKED(CB_save_wild, OnCBClic)
	ON_BN_CLICKED(CB_u1, OnCBClic)
	ON_BN_CLICKED(CB_u2, OnCBClic)
	ON_BN_CLICKED(CB_u3, OnCBClic)
	ON_BN_CLICKED(CB_dir, OnCBClic)
	ON_BN_CLICKED(CB_ini, OnCBClic)
	ON_BN_CLICKED(CB_ab, OnCBClic)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgFilters message handlers

BOOL CDlgFilters::OnInitDialog() 
{
  m_bNoSize = TRUE;
	CModDialog::OnInitDialog();

	OnUncheck();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}



void CDlgFilters::OnRefreshEntries() 
{
	m_pParent->SendMessage(WM_USER_FILTER,1,0);	
}


BOOL CDlgFilters::IsChecked(long lFlag)
{	
	  switch (lFlag)
    {
      case FLG_3DM :  return m_CB_3dm;
      case FLG_CQZB:  return m_CB_cqzb;
    	case FLG_EQZB:  return m_CB_eqzb;
    	case FLG_JFIF:  return m_CB_jpg;
    	case FLG_NA:    return m_CB_na;
    	case FLG_PNG:   return m_CB_png;
    	case FLG_SC4PATH: return m_CB_path;
    	case FLG_FSH:   return m_CB_fsh;
    	case FLG_UNKNOWN: return m_CB_unknown;
    	case FLG_WAVE:  return m_CB_wav;
    	case FLG_XA:    return m_CB_xa;	
    	case FLG_HIT:   return m_CB_hit;
    	case FLG_MAD:   return m_CB_wad;
    	case FLG_BMP:   return m_CB_bmp;	
    	case FLG_LEV:   return m_CB_lev;
    	case FLG_TRK:   return m_CB_tdk;
    	case FLG_RUL:   return m_CB_rul;
    	case FLG_UI:    return m_CB_ui;
    	case FLG_MCO:   return m_CB_mco;
    	case FLG_F1B:   return m_CB_f1b;
    	case FLG_DBPF:  return m_CB_dbpf;
    	case FLG_LUA:   return m_CB_lua;
    	case FLG_HLS:   return m_CB_s1a;
    	case FLG_TLO:   return m_CB_s1b;
      case FLG_LTEXT: return m_CB_ltext;      
      case FLG_U1   : return m_CB_u1;
      case FLG_PRE_BMP: return m_CB_bmp || m_CB_png || m_CB_jpg || m_CB_fsh;
      case FLG_PRE_XA : return m_CB_xa;
      case FLG_EFF_DIR: return m_CB_effect;
      case FLG_U2:    return m_CB_u2;
      case FLG_LD:    return m_CB_u3;
      case FLG_SAVE_TAXES:  return m_CB_save_taxes;
      case FLG_SAVE_MYSIM:  return m_CB_save_mysim;
      case FLG_SAVE_ADV  :  return m_CB_save_adv;
      case FLG_SAVE_ORD  :  return m_CB_save_ord;
      case FLG_SAVE_PNG  :  return m_CB_save_png;
      case FLG_SAVE_WILD :  return m_CB_save_wild;
      case FLG_SAVE_REQ  :  return m_CB_save_req;
      case FLG_DELOC:       return m_CB_deloc;
      case FLG_KEYCFG    :  return m_CB_keycfg;        
      case FLG_DIR       :  return m_CB_dir;
      case FLG_INI       :  return m_CB_ini;
      case FLG_AB        :  return m_CB_ab;
      case FLG_AE        :  return m_CB_ab;

      default : return m_CB_unknown;
    }  
	return FALSE;
}

void CDlgFilters::OnUncheck() 
{
	BOOL bCheck = m_bUncheck;
	m_bUncheck  = !m_bUncheck;	
	m_PB_uncheck.SetWindowText(bCheck?"Uncheck all":"Check all");

	m_CB_3dm = bCheck;
	m_CB_cqzb = bCheck;
	m_CB_eqzb = bCheck;
	m_CB_jpg = bCheck;
	m_CB_na = bCheck;
	m_CB_png = bCheck;
	m_CB_path = bCheck;
	m_CB_fsh = bCheck;
	m_CB_unknown = bCheck;
	m_CB_wav = bCheck;
	m_CB_xa = bCheck;  
	m_CB_hit = bCheck;
	m_CB_bmp = bCheck;
	m_CB_wad = bCheck;	
	m_CB_lev = bCheck;
	m_CB_tdk = bCheck;
	m_CB_rul = bCheck;
	m_CB_ui = bCheck;
	m_CB_mco = bCheck;
	m_CB_f1b = bCheck; 
	m_CB_dbpf = bCheck;
	m_CB_lua = bCheck;
	m_CB_s1a = bCheck;
	m_CB_s1b = bCheck;		
  m_CB_ltext = bCheck;
  m_CB_dir   = bCheck;

  m_CB_deloc = bCheck;
	m_CB_effect = bCheck;
	m_CB_keycfg = bCheck;
	m_CB_save_adv = bCheck;
	m_CB_save_mysim = bCheck;
	m_CB_save_ord = bCheck;
	m_CB_save_png = bCheck;
	m_CB_save_req = bCheck;
	m_CB_save_taxes = bCheck;
	m_CB_save_wild = bCheck;
	m_CB_u1 = bCheck;
	m_CB_u2 = bCheck;
	m_CB_u3 = bCheck;
  m_CB_ini= bCheck;
  m_CB_ab = bCheck;

  UpdateData(FALSE);
}

void CDlgFilters::OnCBClic() 
{
	UpdateData(TRUE);	
}

void CDlgFilters::GetFilter(_profile_info* pProfile)
{
  if (m_hWnd)
     UpdateData(TRUE);

  int iIdx = 0;
  pProfile->filter[iIdx++] = m_CB_3dm;
	pProfile->filter[iIdx++] = m_CB_cqzb;
	pProfile->filter[iIdx++] = m_CB_eqzb;
	pProfile->filter[iIdx++] = m_CB_jpg;
	pProfile->filter[iIdx++] = m_CB_na;
	pProfile->filter[iIdx++] = m_CB_png;
	pProfile->filter[iIdx++] = m_CB_path;
	pProfile->filter[iIdx++] = m_CB_fsh;
	pProfile->filter[iIdx++] = m_CB_unknown;
	pProfile->filter[iIdx++] = m_CB_wav;
	pProfile->filter[iIdx++] = m_CB_xa;  
	pProfile->filter[iIdx++] = m_CB_hit;
	pProfile->filter[iIdx++] = m_CB_bmp;
	pProfile->filter[iIdx++] = m_CB_wad;	
	pProfile->filter[iIdx++] = m_CB_lev;
	pProfile->filter[iIdx++] = m_CB_tdk;
	pProfile->filter[iIdx++] = m_CB_rul;
	pProfile->filter[iIdx++] = m_CB_ui;
	pProfile->filter[iIdx++] = m_CB_mco;
	pProfile->filter[iIdx++] = m_CB_f1b; 
	pProfile->filter[iIdx++] = m_CB_dbpf;
	pProfile->filter[iIdx++] = m_CB_lua;
	pProfile->filter[iIdx++] = m_CB_s1a;
	pProfile->filter[iIdx++] = m_CB_s1b;		
  pProfile->filter[iIdx++] = m_CB_ltext;
  pProfile->filter[iIdx++] = m_CB_dir  ;

  pProfile->filter[iIdx++] = m_CB_deloc;
	pProfile->filter[iIdx++] = m_CB_effect;
	pProfile->filter[iIdx++] = m_CB_keycfg;
	pProfile->filter[iIdx++] = m_CB_save_adv;
	pProfile->filter[iIdx++] = m_CB_save_mysim;
	pProfile->filter[iIdx++] = m_CB_save_ord;
	pProfile->filter[iIdx++] = m_CB_save_png;
	pProfile->filter[iIdx++] = m_CB_save_req;
	pProfile->filter[iIdx++] = m_CB_save_taxes;
	pProfile->filter[iIdx++] = m_CB_save_wild;
	pProfile->filter[iIdx++] = m_CB_u1;
	pProfile->filter[iIdx++] = m_CB_u2;
	pProfile->filter[iIdx++] = m_CB_u3;
  pProfile->filter[iIdx++] = m_CB_ini;
  pProfile->filter[iIdx++] = m_CB_ab;

  CString csTmp;
  if (m_hWnd)
  {
    m_PB_uncheck.GetWindowText(csTmp);
    pProfile->allcheck = (csTmp == "Check all");
  }

}

void CDlgFilters::SetFilter(_profile_info* pProfile)
{
   int iIdx = 0;
   m_CB_3dm  =        pProfile->filter[iIdx++];
	 m_CB_cqzb  =       pProfile->filter[iIdx++];
	 m_CB_eqzb  =       pProfile->filter[iIdx++];
	 m_CB_jpg  =        pProfile->filter[iIdx++];
	 m_CB_na  =         pProfile->filter[iIdx++];
	 m_CB_png  =        pProfile->filter[iIdx++];
	 m_CB_path  =       pProfile->filter[iIdx++];
	 m_CB_fsh  =        pProfile->filter[iIdx++];
	 m_CB_unknown  =    pProfile->filter[iIdx++];
	 m_CB_wav  =        pProfile->filter[iIdx++];
	 m_CB_xa  =         pProfile->filter[iIdx++];
	 m_CB_hit  =        pProfile->filter[iIdx++];
	 m_CB_bmp  =        pProfile->filter[iIdx++];
	 m_CB_wad  = 	      pProfile->filter[iIdx++];
	 m_CB_lev  =        pProfile->filter[iIdx++];
	 m_CB_tdk  =        pProfile->filter[iIdx++];
	 m_CB_rul  =        pProfile->filter[iIdx++];
	 m_CB_ui  =         pProfile->filter[iIdx++];
	 m_CB_mco  =        pProfile->filter[iIdx++];
	 m_CB_f1b  =        pProfile->filter[iIdx++];
	 m_CB_dbpf  =       pProfile->filter[iIdx++];
	 m_CB_lua  =        pProfile->filter[iIdx++];
	 m_CB_s1a  =        pProfile->filter[iIdx++];
	 m_CB_s1b  = 		    pProfile->filter[iIdx++];
   m_CB_ltext  =      pProfile->filter[iIdx++];
   m_CB_dir    =      pProfile->filter[iIdx++];
                                              
   m_CB_deloc  =      pProfile->filter[iIdx++];
	 m_CB_effect  =     pProfile->filter[iIdx++];
	 m_CB_keycfg  =     pProfile->filter[iIdx++];
	 m_CB_save_adv  =   pProfile->filter[iIdx++];
	 m_CB_save_mysim  = pProfile->filter[iIdx++];
	 m_CB_save_ord  =   pProfile->filter[iIdx++];
	 m_CB_save_png  =   pProfile->filter[iIdx++];
	 m_CB_save_req  =   pProfile->filter[iIdx++];
	 m_CB_save_taxes  = pProfile->filter[iIdx++];
	 m_CB_save_wild  =  pProfile->filter[iIdx++];
	 m_CB_u1  =         pProfile->filter[iIdx++];
	 m_CB_u2  =         pProfile->filter[iIdx++];
	 m_CB_u3  =         pProfile->filter[iIdx++];
   m_CB_ini =         pProfile->filter[iIdx++];
   m_CB_ab  =         pProfile->filter[iIdx++];

   if (m_hWnd)
   {
     m_PB_uncheck.SetWindowText(!pProfile->allcheck?"Uncheck all":"Check all");
     m_bUncheck = pProfile->allcheck;
     UpdateData(FALSE);
   }
}
