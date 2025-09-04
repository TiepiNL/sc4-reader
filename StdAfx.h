// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__4648D39D_7B83_446A_8CC3_F3528E2482EF__INCLUDED_)
#define AFX_STDAFX_H__4648D39D_7B83_446A_8CC3_F3528E2482EF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxdisp.h>        // MFC Automation classes
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <afxtempl.h>
#include "ListBase.h"
#include "memfile.h"
#include "autofont.h"
#include "ximage.h"
#include "sim019.h"
#include "XFileDialog.h"


#define WM_USER_FILTER			  WM_USER+1
#define WM_USER_FILEINFO		  WM_USER+2
#define WM_USER_IDXANALYSER		WM_USER+3
#define WM_USER_DIRINFO		    WM_USER+4
#define WM_USER_IDXEXANALYSER	WM_USER+5
#define WM_USER_IDXCHANALYSER	WM_USER+6
#define WM_USER_DATINFO		    WM_USER+7
#define WM_USER_SELENTRY		  WM_USER+8
#define WM_USER_FILTER_EX		  WM_USER+9
#define WM_USER_FOLDERPROP    WM_USER+10
#define WM_USER_SHOWPROP		  WM_USER+11
#define WM_USER_ANALYSE       WM_USER+12
#define WM_USER_RESET         WM_USER+13
#define WM_USER_DISPLAY       WM_USER+14
#define WM_USER_OPEN          WM_USER+15
#define WM_USER_VERIFY_SCR    WM_USER+16
#define WM_USER_GET_DATA      WM_USER+17
#define WM_USER_ADD_PROP      WM_USER+18
#define WM_USER_FILE_INFO     WM_USER+19
#define WM_USER_SWITCH_VIEW   WM_USER+20
#define WM_USER_LOTFRAME      WM_USER+21
#define WM_USER_LOTEXCL       WM_USER+22
#define WM_USER_SEARCH_IDX    WM_USER+23
#define WM_USER_TEXTURED      WM_USER+24
#define WM_USER_FILE_OPENED   WM_USER+25
#define WM_OUTBAR_NOTIFY	  	WM_USER+26
#define WM_USER_3DM_PAINT     WM_USER+27
#define WM_USER_CANEXIT       WM_USER+28
#define WM_USER_MODIFIED      WM_USER+29
#define WM_USER_VSCROLL       WM_USER+30
#define WM_USER_MODETWKEAKER  WM_USER+31
#define WM_USER_RCLICK        WM_USER+32
#define WM_USER_GETINFO       WM_USER+33
#define WM_USER_DEACTIVATE    WM_USER+34
#define WM_USER_ACTIVATE      WM_USER+35
#define WM_USER_APPLY         WM_USER+36
#define WM_USER_UI            WM_USER+37
#define WM_USER_NOINIDETECTED WM_USER+38


// CColourPopup messages
#define CPN_SELCHANGE        WM_USER + 1001        // Colour Picker Selection change
#define CPN_DROPDOWN         WM_USER + 1002        // Colour Picker drop down
#define CPN_CLOSEUP          WM_USER + 1003        // Colour Picker close up
#define CPN_SELENDOK         WM_USER + 1004        // Colour Picker end OK
#define CPN_SELENDCANCEL     WM_USER + 1005        // Colour Picker end (cancelled)


#include "GridBtnCell_src\GridBtnCellCombo.h"
#include "GridBtnCell_src\GridBtnCell.h"
#include "GridBtnCell_src\GridBtnCellColor.h"
#include "GridCtrl_src\gridctrl.h"
#include "GridTreeBtnCell_src\TreeColumn.h"
#include "GridTreeBtnCell_src\GridTreeCell.H"    


#include "HexEditCtrl.h"
#include <gl/gl.h>
#include <gl/glu.h>



//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__4648D39D_7B83_446A_8CC3_F3528E2482EF__INCLUDED_)
