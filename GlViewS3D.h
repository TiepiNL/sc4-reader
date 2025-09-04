#include <gl/gl.h> 
#include <gl/glu.h>  
#include "GlView.h"
#include "s3d_ext.h"

extern float g_rx;
extern float g_rz;
extern float g_ry;
extern float g_posx;
extern float g_posy;
extern float g_posz;
extern float g_zoom;

class CGlViewS3D : public CGlView
{
  public:
	  CGlViewS3D(CWnd *pclWnd,CWnd *pParent,long* p3DM);

    int OnCreate();

    void InitTexture(CReaderDoc *pDoc,DWORD dwPrefGroup);
    void AddTexture(char *pBuffer,DWORD iSize,char *pAlpha,DWORD iSizeAlpha,int iIndex);

    void OnDraw();

    int  DrawGLScene(GLvoid);
    void DrawGLScene(int iSelected, BOOL bTextured, BOOL bColor, BOOL bOnlyWire,BOOL bWire);

    void ResetCoord();
    void SetSmooth();
    void SetFlat();  
    void GetBlock();

    long  *m_p3DM;   
    float m_maxX,m_maxY,m_minX,m_minY;
    float m_ry,m_rx,m_rz;
    float m_posx,m_posy,m_posz;
    float m_zoom;
    BOOL  m_bNight;
    BOOL  m_bOnlyWire;
    BOOL  m_bBoth;
    BOOL  m_bWire;
    BOOL  m_bTextured;
    BOOL  m_bGrid;
    BOOL  m_bColor;
    int   m_iSelected;
    int   m_iFrame;
    CWnd *m_pParent;
    BOOL  m_bUseMinMax;
    BOOL  m_bShowSelFace;
    BOOL  m_bGroup[80];

    _s3d_block_ex   m_BlockEx;    
};