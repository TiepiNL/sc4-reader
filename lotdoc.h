#if !defined(AFX_LOT_DOC)
#define AFX_LOT_DOC


class CLotDoc
{
	public:
		CLotDoc();
		~CLotDoc();

  public:
    void Reset();
    void SetData(CReaderDoc *pDoc, _examplar *pEx);
    void BuildStruct();
    void InitGroundTexture(_examplar_prop *pProp,CLot3DList &aImg);
    void InitPropsTexture(_examplar_prop *pProp,CLot3DList &aImg,int iMode);
    void InitBuildingTexture(_examplar_prop *pProp);
    void Add3DTexture(_entry *pEntry,CGLuintArray& aGLuint);
    void AddTexture(char *pBuffer,DWORD iSize,char *pAlpha,DWORD iSizeAlpha,CGLuintArray&aGLuint);
    void AddTexture(CxImage* pImg, CxImage* pAlpha,GLuint* pGLuint,int iIdx);

    _img_lot_3d* FindLot3D(_examplar_prop *pProp);

  public:
    CLot3DList      m_aImg02,m_aImg00,m_aImg04,m_aImg01; 
    DWORD           m_dwSizeX,m_dwSizeY;
    int             m_iZoom;

    CReaderDoc      *m_pDoc;
    _examplar       *m_pEx;
};

#endif