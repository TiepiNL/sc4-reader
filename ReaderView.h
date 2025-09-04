// ReaderView.h : interface of the CReaderView class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_READERVIEW_H__8AF8F199_BA66_45A0_A29D_14126EB0B08F__INCLUDED_)
#define AFX_READERVIEW_H__8AF8F199_BA66_45A0_A29D_14126EB0B08F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000



class CReaderView : public CFormView
{
protected: // create from serialization only
	CReaderView();
	DECLARE_DYNCREATE(CReaderView)

public:
	//{{AFX_DATA(CReaderView)
	enum { IDD = IDD_READER_FORM };
	CEdit	m_ED_id_entry;	
	CListBase	m_LC_file;			
	//}}AFX_DATA

// Attributes
public:
	CReaderDoc* GetDocument() {return (CReaderDoc*)CView::GetDocument(); }		

// Operations
public:
  int   m_iSortAsc;
  int   m_iSortCol;  
  CRect m_rRefFile;
  BOOL  m_bPreview; 
  long  m_iOldSelected;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CReaderView)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnInitialUpdate(); // called first time after construct
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);	
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CReaderView();

	BOOL	  ShowInDecode(_entry* pData,_entry*pEntry);		
	_entry* GetSelectedEntry();
	void	  InsertFile(BOOL bCompressed);
  void    InsertFile(LPCSTR szFilename,BOOL bCompressed);
	void    MenuHexeditor(BOOL bDecoded);
  void    OnSaveHeader(BOOL bText);
  void    Copy();
  void    Paste();
  void    Goto();

protected:    
  void    DisplayItem(_entry	*pData, int iIdx);
  void    CreateColumns();

// Generated message map functions
protected:
	//{{AFX_MSG(CReaderView)
	afx_msg void OnCreateFile();  
	afx_msg void OnRemove();	
	afx_msg void OnItemChangedFile(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnColumnclickfile(NMHDR* pNMHDR, LRESULT* pResult);	
	afx_msg void OnSaveDecode();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnReIndex();
	afx_msg void OnCopyEntryId();
	afx_msg void OnPasteEntryId();
	afx_msg void OnCopyFileId();
	afx_msg void OnPasteFileId();
	afx_msg void OnRclickfile(NMHDR* pNMHDR, LRESULT* pResult);			
	afx_msg void OnMenuInsert();
	afx_msg void OnMenuInsertcompress();		
	afx_msg void OnOptionDisablePreview();
	afx_msg void OnUpdateOptionDisablePreview(CCmdUI* pCmdUI);	
	afx_msg void OnChangeDecode();
	afx_msg void OnApply();
	afx_msg void OnEdit();	
	afx_msg void OnMenuHexeditor();
	afx_msg void OnMenuHexeditorDecoded();
	afx_msg void OnMenuSaveHeader();
	afx_msg void OnMenuSaveHeaderTxt();
	afx_msg void OnMenuRecord();
	afx_msg void OnMenuDirectory();
	afx_msg void OnMenuTextview();
	afx_msg void OnDblclkfile(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnMenuClone();	
	afx_msg void OnMenuInsertBatch();
	afx_msg void OnEditCopy();
	afx_msg void OnEditPaste();
	afx_msg void OnMenuInsertTemplate();
	afx_msg void OnMenuGoto();
	afx_msg void OnMenuRecordGroup();
	afx_msg void OnMenuHexview();
	afx_msg void OnMenuPreview();
	afx_msg void OnMenuExportInformationSelFiles();
	afx_msg void OnMenuExportInformationAll();
	afx_msg void OnMenuGenInst();
	afx_msg void OnMenuGenGroup();
	afx_msg void OnItemChangingFile(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG

	LRESULT OnSelEntry(WPARAM,LPARAM);	
	LRESULT OnUserUpdate(WPARAM,LPARAM);
  LRESULT OnFileInfo(WPARAM,LPARAM);
  LRESULT OnHeaderRClick(WPARAM,LPARAM);
 
	

	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_READERVIEW_H__8AF8F199_BA66_45A0_A29D_14126EB0B08F__INCLUDED_)
