
#if !defined(AFX_COMMON_H__19776409_12B9_43A2_B72B_F3601E590F84__INCLUDED_)
#define AFX_COMMON_H__19776409_12B9_43A2_B72B_F3601E590F84__INCLUDED_


#define IsCTRLpressed()  ( (GetKeyState(VK_CONTROL) & (1 << (sizeof(SHORT)*8-1))) != 0 )

struct _copy_paste_entry
{
  int file;
  int entry_size;
  char * buffer;
  char * entry;  
};


struct _bld_prop
{
  DWORD    desc;
  CString  name;
  int      field;
  int      op;
  float    op_value;
  long     color;

  _bld_prop()
  {
    desc = 0;
    field = op = 0;
    op_value = 0.;
    color = RGB(255,255,255);
  }
};

typedef CList<_bld_prop,_bld_prop&> CBldPropList;

typedef CArray<GLuint,GLuint> CGLuintArray;


struct _img_lot_3d
{      
  _examplar_prop    *m_pProp;  
  long              m_a3D; 
  DWORD             m_dwDesc;
  BOOL              m_bShow;
  CString           m_csName;
  CGLuintArray      m_aGLuint;
  int               m_iType;      // 0 : N/A; 1 : ground; 2 : Anim; 3 : std s3d

  _img_lot_3d()
  {            
    m_dwDesc= 0;
    m_bShow = 1;
    m_csName = "un-named";
    m_pProp  = 0;
    m_a3D    = 0;
    m_iType  = 0;
  }  
  _img_lot_3d(const _img_lot_3d& other)
  {
    *this = other;
  }
  void operator =(const _img_lot_3d& other)
  {    
    m_pProp = other.m_pProp;
    m_a3D   = other.m_a3D;
    m_dwDesc= other.m_dwDesc;
    m_bShow = other.m_bShow;
    m_csName= other.m_csName;
    m_iType = other.m_iType;
    m_aGLuint.RemoveAll();
    for (int iX = 0; iX < other.m_aGLuint.GetSize(); iX++)
      m_aGLuint.Add(other.m_aGLuint.GetAt(iX));
  }

};

typedef CList<_img_lot_3d,_img_lot_3d&> CLot3DList;



#define SM_CXVIRTUALSCREEN      78
#define SM_CYVIRTUALSCREEN      79

#define COL_H_ENTRY     0
#define COL_H_COMPRESS  2
#define COL_H_FILESIZE  3
#define COL_H_LOCATION  4
#define COL_H_NUM       5
#define COL_H_TYPE      6
#define COL_H_GROUP     7
#define COL_H_INSTANCE  8

struct _column_header
{
  int  id;
  BOOL visible;
};
typedef CList<_column_header,_column_header&> CColHeaderList;

CString GetColHeader(int iType);


struct _fsh_bmp
{
    CMemRFile Bmp;
    CMemRFile Alpha;

    operator = (const _fsh_bmp& other)
    {
       int  iLength;
       void *pData;

       iLength = other.Bmp.GetLength();
       if (iLength)
       {
          pData   = malloc(iLength);
          ((CMemFile)other.Bmp).Write(pData,iLength);
          Bmp.Read(pData,iLength);
          free(pData);
       }

       iLength = other.Alpha.GetLength();
       if (iLength)
       {
          pData   = malloc(iLength);
          ((CMemFile)other.Alpha).Write(pData,iLength);
          Alpha.Read(pData,iLength);
          free(pData);
       }
    }
};

typedef CList<_fsh_bmp,_fsh_bmp&> CListFsh;

struct _sync_prop
{
  void     * pEx;
  DWORD      dwProp;
};

BOOL IsVehicule(_entry * pEntry);


#define STYLE_STD     1
#define STYLE_LEFT    2
#define STYLE_RIGHT   4
#define STYLE_TOP     8
#define STYLE_BOTTOM  16
#define STYLE_NOFILL  32


struct _preview_ui
{
  CString   clsid;
  CString   iid;
  CString   caption;
  CString   font;
  CRect     area;
  CRect     imagerect;
  CString   blttype;
  COLORREF  color;
  COLORREF  forecolor;
  COLORREF  bkgcolor;
  COLORREF  colorfontnormal;
  COLORREF  colorleft;
  COLORREF  colorright;
  COLORREF  colortop;
  COLORREF  colorbottom;
  int       align;
  int       style;
  CxImage   *img;
  BOOL      displayed;
  CString   edgeimage;
  _ui_legacy*pLegacy;

  _preview_ui()
  {
    color = forecolor = bkgcolor = colorfontnormal = 0;
    align = style = 0;
    img   = NULL;
    area.SetRectEmpty();
    imagerect.SetRectEmpty();
    displayed = 1;
    pLegacy = NULL;
    colorleft = colorright = colortop = colorbottom = 0;
  }
  ~_preview_ui()
  {   
  }
};
typedef CList<_preview_ui,_preview_ui&> CPreviewUIList;

class CUserScreen
{
  public:
    CUserScreen(LPCSTR szScreen,HWND hWnd); //,BOOL bWidth=1);
    ~CUserScreen();

    void      Resize(BOOL bOnlyMove = FALSE);

    HWND      m_hWnd;
    CString   m_csScreen;
    int       m_iWidth,m_iHeight; 
    int       m_iX,m_iY;    
};

CString StrToHex(CString szTxt);
CString HexToStr(CString szTxt);
CString StrToHex(LPCSTR szTxt, int iLength);
CString HexToStr(LPCSTR szTxt,int iLength);
CString GetItemInfo(_entry	*pData, long lCol);


void  RGBtoHLS(DWORD lRGBColor,WORD &H,WORD&L,WORD &S);
DWORD HLStoRGB(WORD hue, WORD lum,WORD sat);

#endif
