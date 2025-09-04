// ReaderDoc.h : interface of the CReaderDoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_READERDOC_H__B44F056A_8F2F_499E_916C_09E949B302D6__INCLUDED_)
#define AFX_READERDOC_H__B44F056A_8F2F_499E_916C_09E949B302D6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "saveprofile.h"
#include "common.h"


class CReaderDoc : public CDocument
{
protected: // create from serialization only
	CReaderDoc();
	DECLARE_DYNCREATE(CReaderDoc)

// Attributes
public:	
	CLocalDat		        * m_pLocalDat;	
  _examplar_file        m_aPropFolder;
  CExamplarFileList     m_aPropFiles;
  CExamplarPropList     m_aSelectedProp;
  CSaveProfileList      m_aLoadedSave;
  CSaveProfileList      m_aSaveLight;
  CSaveProfileList      m_aPlugins;
  CSaveLight            m_BuildingTweak;
  CSaveLight            m_BuildingTweakPlugins;
  CSaveProfile          m_VirtualDat;
  CDWordArray           m_aOverlay;
  CColHeaderList        m_aColHeader;

	_option   m_Option;
	CString   m_csPath;  
  BOOL      m_bLoadAllExamplar;
  BOOL      m_bRushHour;
  BOOL      m_bTweakerMode;

// Operations
public:	
  _entry *SearchFastInstance(DWORD dwInstance, DWORD lType, DWORD lGroup,BOOL bLocalOnly = FALSE,DWORD lExcludeGroup = 0);  

  void    SavePropFolder(_examplar_file *paPropFolder);
  void    LoadPropFolder(_examplar_file *paPropFolder,LPCSTR szFilename=NULL);
  void    RescanPropFolder();  
  void    LoadAllExamplar();
  BOOL    FillAnimInfo(DWORD dwInstance, _anim_info & Data);
  void    SearchOverlayTexture(int iMode);
  void    AddColumnHeader();
  void    WriteColumns();
  void    ReadColumns();

  
  //CSave*  GetSave();
  //void    SetSave(CSave* pSave);
  void          SetProfile(CSaveProfile* pProfile);
  CSaveProfile *GetProfile();
  CSave*        GetSimcity1();
  CSave*        GetSave();
  void          CreateVirtualDat();
  
  BOOL    IsUserSave();
  void    CloseSave();
  BOOL    AddGroupPatch(CSave *pSave, _entry* pEntry,BOOL bMsg);

  virtual BOOL DoSave(LPCTSTR lpszPathName, BOOL bReplace = TRUE);
          virtual CView* GetNextView(POSITION& rPosition) const;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CReaderDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
	virtual BOOL OnSaveDocument(LPCTSTR lpszPathName);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CReaderDoc();

  void ReadINI();
	void WriteINI();	

  CSaveProfile     * m_pProfile;    

// Generated message map functions
protected:
	//{{AFX_MSG(CReaderDoc)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_READERDOC_H__B44F056A_8F2F_499E_916C_09E949B302D6__INCLUDED_)
