// BaseSDI.h: interface for the CBaseSDI class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BASESDI_H__C57BFF27_2A6F_49DD_9FB8_2FD99D1114D7__INCLUDED_)
#define AFX_BASESDI_H__C57BFF27_2A6F_49DD_9FB8_2FD99D1114D7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CBaseSDI : public CSingleDocTemplate  
{
public:
	CBaseSDI( UINT nIDResource, CRuntimeClass* pDocClass, CRuntimeClass* pFrameClass, CRuntimeClass* pViewClass );
	virtual ~CBaseSDI();

  virtual BOOL GetDocString(CString& rString,
		enum DocStringIndex index) const; // get one of the info strings

  	virtual Confidence MatchDocType(LPCTSTR lpszPathName,
					CDocument*& rpDocMatch);

};

#endif // !defined(AFX_BASESDI_H__C57BFF27_2A6F_49DD_9FB8_2FD99D1114D7__INCLUDED_)
