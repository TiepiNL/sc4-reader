#if !defined(AFX_ANIM_H__E52DAEAB_8493_4341_8FD0_DE5A3CA9046B__INCLUDED_)
#define AFX_ANIM_H__E52DAEAB_8493_4341_8FD0_DE5A3CA9046B__INCLUDED_

#include "ximage.h"

struct _anim_bmplist
{
  CList<CxImage,CxImage&> bmplist;
  _f1b_elem                elem;

  _anim_bmplist()
  {
  }
  ~_anim_bmplist()
  {    
  }
  operator = (const _anim_bmplist&other)
  {
    elem = other.elem;
    Reset();
    for (POSITION pos = other.bmplist.GetHeadPosition(); pos;)
      bmplist.AddTail(other.bmplist.GetNext(pos));
  }
  void Reset()
  {
    bmplist.RemoveAll();
  }
};

typedef CList<_anim_bmplist,_anim_bmplist&> CAnimBmpList;

#define ANIM_LOADALL    0
#define ANIM_LOADLAST   1

class CAnimation
{
  public:
    _anim_info			         m_Anim;
    CAnimBmpList             m_BmpList;
    CListFsh                 m_FshList;       
    int                      m_iFrame;
    int                      m_iMode;
    int                      m_iLoad;

    POSITION                 m_ImgPos;
    _anim_bmplist            *m_AnimPos;

  protected:
    CBrush    m_Brush;
    CPen      m_Pen;

  public:
     CAnimation(_entry *pEntry,_anim_info &AnimData, int iMode, int iLoad = ANIM_LOADALL);     
     ~CAnimation();
         
     BOOL      BuildBmpList();
     void      SetMode(int iMode);

     void      SetAnim(POSITION pos);         
     CxImage  *GetImage(POSITION pos);     
     void      NextPos();
     void      ResetPos();
     void      Draw(HDC hDC,int x, int y, double dZoom);
     
     void      ExportGIF();
     

  protected:
     _fsh_bmp *GetPlane(int iPlane);
     void      FshBmpToCxImage(int iMode,_fsh_bmp *pFsh,CxImage ** pCxImg,CxImage ** pAlphaImg);
     BOOL      AddElem(_f1b_elem * pElem);
};

#endif