//CAutoFont class implementation
#include "stdafx.h"
#include "reader.h"
#include "AutoFont.h"


_font_def FontDef[]=
{
  {"PuckCity",            "Arial",  1, 0, 0, 0,  16},
  {"PUckDate",            "Arial",  0, 0, 0, 0,  11},
  {"PUckTimeRollOver",    "Arial",  0, 0, 0, 0,  11},
  {"NewsHeader",          "Arial",  1, 0, 0, 0,  14},
  {"NewsBody",            "Arial",  0, 1, 0, 0,  14},
  {"NewsBodyUnderline",   "Arial",  0, 1, 1, 0,  14},
  {"MessageHeader",       "Arial",  1, 0, 0, 0,  16},
  {"MessageBody",         "Arial",  0, 0, 0, 0,  14},
  {"MessageBodyUnderline","Arial",  0, 0, 1, 0,  14},
  {"MayorRCI",            "Arial",  1, 0, 0, 0,  16},
  {"MayorMRating",        "Arial",  1, 0, 0, 0,  14},
  {"MayorPop",            "Arial",  0, 0, 0, 0,  13},
  {"MayorFunds",          "Arial",  0, 0, 0, 0,  13},
  {"MayorNeedsHeader",    "Arial",  1, 0, 0, 0,  16},
  {"MayorNeedsBars",      "Arial",  1, 0, 0, 0,  16},
  {"BdgtSummaryCurrentBal",   "Arial",  0, 0, 0, 0,  17},
  {"BdgtSummaryIO",           "Arial",  0, 1, 0, 0,  14},
  {"BdgtSummaryMoEndCash",    "Arial",  0, 0, 0, 0,  16},
  {"BdgtSummaryMoYrly",       "Arial",  1, 0, 0, 0,  15},
  {"BdgtLedgerHeader",        "Arial",  1, 0, 0, 0,  14},
  {"BdgtLedgerLineLite",      "Arial",  0, 1, 0, 0,  14},
  {"BdgtLedgerLineLiteUnder", "Arial",  0, 1, 1, 0,  14},
  {"BdgtLedgerLineHeavy",     "Arial",  0, 0, 0, 0,  14},
  {"BdgtPopupHeader",         "Arial",  1, 0, 0, 0,  16},
  {"BdgtPopupBody",           "Arial",  0, 1, 0, 0,  14},
  {"DataInsetHeader",         "Arial",  1, 0, 0, 0,  16},
  {"DataInsetLegend",         "Arial",  0, 1, 0, 0,  13},
  {"GraphInsetHeader",        "Arial",  1, 0, 0, 0,  16},
  {"GraphInsetLegend",        "Arial",  0, 1, 0, 0,  13},
  {"GenHeader",               "Arial",  1, 0, 0, 0,  18},
  {"GenBodyMedium",           "Arial",  0, 0, 0, 0,  13},
  {"GenBodyLight",            "Arial",  0, 1, 0, 0,  13},
  {"GenButton",               "Arial",  0, 0, 0, 0,  16},
  {"GenSubHeader",            "Arial",  1, 0, 0, 0,  16},
  {"MySimCatalogNameBox",     "Arial",  1, 0, 0, 0,  14},
  {"MySimProfileLabel",       "Arial",  0, 1, 0, 0,  13},
  {"MySimProfileData",        "Arial",  0, 0, 0, 0,  13},
  {"MySimPageNum",            "Arial",  0, 0, 0, 0,  16},
  {"RegionShowInfoCityName4x4",   "Arial",  1, 0, 0, 0,  18},
  {"RegionShowInfoMayorName4x4",  "Arial",  1, 0, 0, 0,  18},
  {"RegionShowInfoCityName2x2",   "Arial",  1, 0, 0, 0,  16},
  {"RegionShowInfoMayorName2x2",  "Arial",  1, 0, 0, 0,  16},
  {"RegionShowInfoCityName1x1",   "Arial",  1, 0, 0, 0,  14},
  {"RegionShowInfoMayorName1x1",  "Arial",  1, 0, 0, 0,  14},
  {"RegionLauncherCityName",      "Arial",  1, 0, 0, 0,  16},
  {"RegionLauncherMayorName",     "Arial",  0, 0, 0, 0,  14},
  {"RegionLauncherPop",           "Arial",  0, 0, 0, 0,  13},
  {"RegionLauncherFunds",         "Arial",  0, 0, 0, 0,  14},
  {"RegionLauncherMR",            "Arial",  0, 0, 0, 0,  14},
  {"RegionRegionName",            "Arial",  1, 0, 0, 0,  18},
  {"RegionPopulation",            "Arial",  0, 0, 0, 0,  13},
  {"RegionLabel",                 "Arial",  1, 0, 0, 0,  15},
  {"LoadScreenTitle",         "Arial",  1, 0, 0, 0,  32},
  {"LoadScreenGoofyMessage",  "Arial",  1, 0, 0, 0,  21},
  {"Signpost",                "Arial",  1, 0, 0, 0,  24},
  {"Label",                   "Arial",  1, 0, 0, 0,  24},
  {"Default",                 "Arial",  0, 1, 0, 0,  13},
  {"WindowTitle",             "Arial",  1, 0, 0, 0,  19},
  {"ButtonLabel",             "Arial",  0, 1, 0, 0,  13},
  {"CheckBoxLabel",           "Arial",  0, 1, 0, 0,  13},
  {"MenuItem",                "Arial",  0, 1, 0, 0,  13},
  {"ListBoxItem",             "Arial",  0, 1, 0, 0,  13},
  {"ToolTip",                 "Arial",  0, 1, 0, 0,  13},
  {"ToolTipTitle",            "Arial",  1, 0, 0, 0,  14},
  {"Body",                    "Arial",  0, 1, 0, 0,  13},
  {"Heading1",                "Arial",  1, 0, 0, 0,  21},
  {"Heading2",                "Arial",  1, 0, 0, 0,  19},
  {"Heading3",                "Arial",  1, 0, 0, 0,  17},
  {"Heading4",                "Arial",  1, 0, 0, 0,  15},
  {"Heading5",                "Arial",  1, 0, 0, 0,  13},
  {"QueryTipTitle",           "Arial",  1, 0, 0, 0,  15},
  {"LedgerHeader",            "Arial",  1, 0, 0, 0,  13},
  {"LedgerBody",              "Arial",  0, 1, 0, 0,  13},
  {"ChartLabel",              "Arial",  0, 1, 0, 0,  13},
  {"ChartTickText",           "Arial",  0, 1, 0, 0,  10},
  {"Legend",                  "Arial",  1, 0, 0, 0,  13},
  {"Advisor",                 "Arial",  0, 0, 0, 0,  13},
  {"PuckIndicator",           "Arial",  0, 1, 0, 0,  13},
  {"PanelLabel",              "Arial",  0, 1, 0, 0,  13},
  {"AdvisorNewsTitle",        "Arial",  1, 0, 0, 0,  14},
  {"AdvisorName",             "Arial",  1, 0, 0, 0,  13},
  {"AdvisorHeadline",         "Arial",  0, 0, 0, 0,  14},
  {"AdvisorNewsBody",         "Arial",  0, 1, 0, 0,  13},
  {"Symbols",                 "Symbol", 0, 0, 0, 0,  13},
  {"SnapshotTaker",           "Arial MT",  0, 0, 0, 0,  14},
  {"Plain",                   "Arial MT",  0, 0, 0, 0,  13},
  {"PlainSmall",              "Arial MT",  0, 0, 0, 0,  12},
  {"main9",                   "Arial MT",  0, 0, 0, 0,  12},
  {0}
};

CArray<_font,_font&> FontArray;
CAutoFont* GetAutoFont(LPCSTR lpszAlias)
{
  CArray<_font,_font&>* pArrayFont = &((CReaderApp*)AfxGetApp())->m_FontArray;
	for (int iX=0;iX<pArrayFont->GetSize();iX++)
		if (pArrayFont->GetAt(iX).csAlias==lpszAlias)
			return pArrayFont->GetAt(iX).pAutoFont;
    
  _font	Font;	
  iX = 0;
  while (FontDef[iX].csFacename!=0)
  {    
    if (strcmp(FontDef[iX].csAlias,lpszAlias)==0)
    {
      Font.csFacename = FontDef[iX].csFacename;
      Font.bBold      = FontDef[iX].bBold;
      Font.bItalic    = FontDef[iX].bItalic;
      Font.bUnderline = FontDef[iX].bUnderline;
      Font.bStrikeOut = FontDef[iX].bStrikeOut;
      Font.lSize      = FontDef[iX].lSize;
      break;
    }
    iX++;
  }
  
  if (FontDef[iX].csFacename==0)
  { 
    Font.lSize = -Font.lSize;
  }


  Font.lSize = -Font.lSize;
  Font.csAlias = lpszAlias;	
	Font.pAutoFont = new CAutoFont(&Font);		
	pArrayFont->Add(Font);
	return Font.pAutoFont;
}

CAutoFont* GetAutoFont(LPCSTR csFacename,BOOL Bold,BOOL Italic,BOOL Underline,BOOL StrikeOut,long Size)
{
	_font* pFont;
  CArray<_font,_font&>* pArrayFont = &((CReaderApp*)AfxGetApp())->m_FontArray;
	for (int iX=0;iX<pArrayFont->GetSize();iX++)
	{	
	    pFont = &pArrayFont->GetAt(iX);
	    if (pFont->csFacename==csFacename && pFont->lSize==Size && pFont->bItalic==Italic &&
		    pFont->bUnderline==Underline  && pFont->bStrikeOut==StrikeOut && pFont->bBold==Bold)
		    return pFont->pAutoFont;	
    }
	
	_font	Font;					  
	Font.csFacename= csFacename;
	Font.lSize=Size;			
	Font.bItalic=Italic;
	Font.bUnderline=Underline;
	Font.bStrikeOut=StrikeOut;
	Font.bBold=Bold;	
	Font.pAutoFont = new CAutoFont(&Font);
	pArrayFont->Add(Font);
	return Font.pAutoFont;
}

CAutoFont::CAutoFont()
{
	lf.lfHeight=-12;
	lf.lfWidth=0;
	lf.lfEscapement=0;
	lf.lfOrientation=0;
	lf.lfWeight=FW_NORMAL;
	lf.lfItalic=0;
	lf.lfUnderline=0;
	lf.lfStrikeOut=0;
	lf.lfCharSet=ANSI_CHARSET;
	lf.lfOutPrecision=OUT_DEFAULT_PRECIS;
	lf.lfClipPrecision=CLIP_DEFAULT_PRECIS;
	lf.lfQuality=PROOF_QUALITY;
	lf.lfPitchAndFamily=VARIABLE_PITCH | FF_ROMAN;
	strcpy(lf.lfFaceName, (LPCTSTR)"MS Sans Serif");

	CreateFontIndirect(&lf);

	fontColor=0;
	hDC=NULL;
}

CAutoFont::CAutoFont(CString facename)
{
	lf.lfHeight=8;
	lf.lfWidth=0;
	lf.lfEscapement=0;
	lf.lfOrientation=0;                                   
	lf.lfWeight=FW_NORMAL;
	lf.lfItalic=0;
	lf.lfUnderline=0;
	lf.lfStrikeOut=0;
	lf.lfCharSet=ANSI_CHARSET;
	lf.lfOutPrecision=OUT_DEFAULT_PRECIS;
	lf.lfClipPrecision=CLIP_DEFAULT_PRECIS;
	lf.lfQuality=PROOF_QUALITY;
	lf.lfPitchAndFamily=VARIABLE_PITCH | FF_ROMAN;
	strcpy(lf.lfFaceName, (LPCTSTR)facename);

	CreateFontIndirect(&lf);

	fontColor=0;
	hDC=NULL;
}

CAutoFont::CAutoFont(LOGFONT& logfont)
{
	lf=logfont;
	CreateFontIndirect(&lf);

	fontColor=0;
	hDC=NULL;
}

CAutoFont::CAutoFont(CFont font)
{
	HFONT hFont=(HFONT)font;
	Attach((HFONT)hFont);

	GetLogFont(&lf);

	fontColor=0;
	hDC=NULL;
}

CAutoFont::CAutoFont(_font* font)
{
	memset(&lf, 0, sizeof(LOGFONT));  
	lf.lfHeight=font->lSize;
	lf.lfWidth=0;
	lf.lfEscapement=0;
	lf.lfOrientation=0;
	lf.lfWeight=(font->bBold)?FW_BOLD:FW_NORMAL;
	lf.lfItalic=font->bItalic;
	lf.lfUnderline=font->bUnderline;
	lf.lfStrikeOut=font->bStrikeOut;
	lf.lfCharSet=ANSI_CHARSET;
	lf.lfOutPrecision=OUT_DEFAULT_PRECIS;
	lf.lfClipPrecision=CLIP_DEFAULT_PRECIS;
	lf.lfQuality=PROOF_QUALITY;
	lf.lfPitchAndFamily=VARIABLE_PITCH | FF_ROMAN;	
	strcpy(lf.lfFaceName, (LPCTSTR)font->csFacename);

	CreateFontIndirect(&lf);		   
													   
	fontColor=0;	
	hDC=NULL;
}


CAutoFont::~CAutoFont()
{
}

LONG CAutoFont::SetHeight(LONG height)
{
	LONG l=lf.lfHeight;

	DeleteObject();
	lf.lfHeight=height;
	CreateFontIndirect(&lf);

	return l;
}

LONG CAutoFont::SetHeightA(LONG height)
{
	LONG l=lf.lfHeight;

	DeleteObject();
	if (height>0)
		height=0-height;
	lf.lfHeight=height;
	CreateFontIndirect(&lf);

	return l;
}

LONG CAutoFont::SetWidth(LONG width)
{
	LONG l=lf.lfWidth;

	DeleteObject();
	lf.lfWidth=width;
	CreateFontIndirect(&lf);

	return l;
}

LONG CAutoFont::SetEscapement(LONG esc)
{
	LONG l=lf.lfEscapement;

	DeleteObject();
	lf.lfEscapement=esc;
	CreateFontIndirect(&lf);

	return l;
}

LONG CAutoFont::SetOrientation(LONG or)
{
	LONG l=lf.lfOrientation;

	DeleteObject();
	lf.lfOrientation=or;
	CreateFontIndirect(&lf);

	return l;
}

LONG CAutoFont::SetWeight(LONG weight)
{
	LONG l=lf.lfWeight;

	DeleteObject();
	lf.lfWeight=weight;
	CreateFontIndirect(&lf);

	return l;
}

BYTE CAutoFont::SetCharset(BYTE charset)
{
	BYTE b=lf.lfCharSet;

	DeleteObject();
	lf.lfCharSet=charset;
	CreateFontIndirect(&lf);

	return b;
}

BYTE CAutoFont::SetOutPrecision(BYTE op)
{
	BYTE b=lf.lfOutPrecision;

	DeleteObject();
	lf.lfOutPrecision=op;
	CreateFontIndirect(&lf);

	return b;
}

BYTE CAutoFont::SetClipPrecision(BYTE cp)
{
	BYTE b=lf.lfClipPrecision;

	DeleteObject();
	lf.lfClipPrecision=cp;
	CreateFontIndirect(&lf);

	return b;
}

BYTE CAutoFont::SetQuality(BYTE qual)
{
	BYTE b=lf.lfQuality;

	DeleteObject();
	lf.lfQuality=qual;
	CreateFontIndirect(&lf);

	return b;
}

BYTE CAutoFont::SetPitchAndFamily(BYTE paf)
{
	BYTE b=lf.lfPitchAndFamily;

	DeleteObject();
	lf.lfPitchAndFamily=paf;
	CreateFontIndirect(&lf);

	return b;
}

CString CAutoFont::SetFaceName(CString facename)
{
	CString str=lf.lfFaceName;

	DeleteObject();
	strcpy(lf.lfFaceName, (LPCTSTR)facename);
	CreateFontIndirect(&lf);

	return str;
}

LPCTSTR CAutoFont::SetFaceName(LPCTSTR facename)
{
	LPCTSTR str=lf.lfFaceName;

	DeleteObject();
	strcpy(lf.lfFaceName, facename);
	CreateFontIndirect(&lf);

	return str;
}

BOOL CAutoFont::SetBold(BOOL B)
{
	BOOL b;

	if (B)
		b=SetWeight(FW_BOLD);
	else
		b=SetWeight(FW_NORMAL);

	if (b >= FW_MEDIUM)
		return TRUE;
	else
		return FALSE;
}

BOOL CAutoFont::SetItalic(BOOL i)
{
	BOOL b=(BOOL)lf.lfItalic;

	DeleteObject();
	lf.lfItalic=i;
	CreateFontIndirect(&lf);

	return b;
}

BOOL CAutoFont::SetUnderline(BOOL u)
{
	BOOL b=(BOOL)lf.lfUnderline;

	DeleteObject();
	lf.lfUnderline=u;
	CreateFontIndirect(&lf);

	return b;
}

BOOL CAutoFont::SetStrikeOut(BOOL s)
{
	BOOL b=(BOOL)lf.lfStrikeOut;

	DeleteObject();
	lf.lfStrikeOut=s;
	CreateFontIndirect(&lf);

	return b;
}

void CAutoFont::SetLogFont(LOGFONT& logfont)
{
	lf=logfont;
	DeleteObject();
	CreateFontIndirect(&lf);
}

LONG CAutoFont::GetHeight()
{
	return lf.lfHeight;
}

LONG CAutoFont::GetWidth()
{
	return lf.lfWidth;
}

LONG CAutoFont::GetEscapement()
{
	return lf.lfEscapement;
}

LONG CAutoFont::GetOrientation()
{
	return lf.lfEscapement;
}

LONG CAutoFont::GetWeight()
{
	return lf.lfWeight;
}

BYTE CAutoFont::GetCharset()
{
	return lf.lfCharSet;
}

BYTE CAutoFont::GetOutPrecision()
{
	return lf.lfOutPrecision;
}

BYTE CAutoFont::GetClipPrecision()
{
	return lf.lfClipPrecision;
}

BYTE CAutoFont::GetQuality()
{
	return lf.lfQuality;
}

BYTE CAutoFont::GetPitchAndFamily()
{
	return lf.lfPitchAndFamily;
}

LPCTSTR CAutoFont::GetFaceName()
{
	return lf.lfFaceName;
}

BOOL CAutoFont::GetBold()
{
	return lf.lfWeight >= FW_MEDIUM ? TRUE : FALSE;
}

BOOL CAutoFont::GetItalic()
{
	return (BOOL)lf.lfItalic;
}

BOOL CAutoFont::GetUnderline()
{
	return (BOOL)lf.lfUnderline;
}

BOOL CAutoFont::GetStrikeOut()
{
	return (BOOL)lf.lfStrikeOut;
}

CString CAutoFont::ContractFont()
{
	CString str, color;

	str.Format("%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%s",
		lf.lfHeight,
		lf.lfWidth,
		lf.lfEscapement,
		lf.lfOrientation,
		lf.lfWeight,
		lf.lfItalic,
		lf.lfUnderline,
		lf.lfStrikeOut,
		lf.lfCharSet,
		lf.lfOutPrecision,
		lf.lfClipPrecision,
		lf.lfQuality,
		lf.lfPitchAndFamily,
		lf.lfFaceName);
	color.Format("%u", fontColor);
	str+=",";
	str+=color;

	return str;
}

void CAutoFont::ExtractFont(CString& str)
{
	lf.lfHeight=atol((LPCTSTR)GetToken(str, ","));
	lf.lfWidth=atol((LPCTSTR)GetToken(str, ","));
	lf.lfEscapement=atol((LPCTSTR)GetToken(str, ","));
	lf.lfOrientation=atol((LPCTSTR)GetToken(str, ","));
	lf.lfWeight=atol((LPCTSTR)GetToken(str, ","));
	lf.lfItalic=atoi((LPCTSTR)GetToken(str, ","));
	lf.lfUnderline=atoi((LPCTSTR)GetToken(str, ","));
	lf.lfStrikeOut=atoi((LPCTSTR)GetToken(str, ","));
	lf.lfCharSet=atoi((LPCTSTR)GetToken(str, ","));
	lf.lfOutPrecision=atoi((LPCTSTR)GetToken(str, ","));
	lf.lfClipPrecision=atoi((LPCTSTR)GetToken(str, ","));
	lf.lfQuality=atoi((LPCTSTR)GetToken(str, ","));
	lf.lfPitchAndFamily=atoi((LPCTSTR)GetToken(str, ","));
	strcpy(lf.lfFaceName, (LPCTSTR)GetToken(str, ","));

	DeleteObject();
	CreateFontIndirect(&lf);

	fontColor=atol((LPCTSTR)str);
}

CString CAutoFont::GetToken(CString& str, LPCTSTR c)
{
	int pos;
	CString token;

	pos=str.Find(c);
	token=str.Left(pos);
	str=str.Mid(pos+1);

	return token;
}

void CAutoFont::GetFontFromDialog(CFont *f, DWORD *color,
				CDC *pPrinterDC, CWnd *pParentWnd)
{
	LOGFONT tlf;
	if (f==NULL)
		tlf=lf;
	else
		f->GetLogFont(&tlf);

	CFontDialog dlg(&tlf, CF_EFFECTS | CF_SCREENFONTS,
		pPrinterDC, pParentWnd);
	dlg.m_cf.rgbColors=fontColor;
	
	if (dlg.DoModal()==IDOK)
	{
		dlg.GetCurrentFont(&lf);
		DeleteObject();
		CreateFontIndirect(&lf);
		f=(CFont *)this;
		color=&dlg.m_cf.rgbColors;
		SetFontColor(dlg.m_cf.rgbColors);
	}
}

void CAutoFont::SetFontColor(COLORREF color)
{
	fontColor=color;
	if (hDC!=NULL)
		::SetTextColor(hDC, color);
}

COLORREF CAutoFont::GetFontColor()
{
	return fontColor;
}

void CAutoFont::SetDC(HDC dc)
{
	hDC=dc;
}