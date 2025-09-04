# Microsoft Developer Studio Project File - Name="Reader" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=Reader - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "Reader.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "Reader.mak" CFG="Reader - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Reader - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "Reader - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "Reader - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "32"
# PROP Intermediate_Dir "32tmp"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /MD /W3 /GX /Zd /O2 /I "\Maxis\simcity\3dsftk\INC\win" /I "\Maxis\simcity\open_reader\32" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x40c /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x40c /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 3dsftk.lib opengl32.lib glu32.lib glaux.lib winmm.lib lib_release/jpeg.lib lib_release/zlib.lib lib_release/png.lib lib_release/cximage.lib or_dat.lib s3d.lib /nologo /subsystem:windows /map /machine:I386 /libpath:"\Maxis\simcity\3dsftk\LIB\win" /libpath:"\Maxis\simcity\open_reader\32"
# SUBTRACT LINK32 /debug
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=copy 32\*.exe ..\32	copy 32tmp\*.map ..\32
# End Special Build Tool

!ELSEIF  "$(CFG)" == "Reader - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "32d"
# PROP Intermediate_Dir "32dTmp"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Oy /I "..\3dsftk\INC\win" /I "..\32" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /FR /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x40c /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x40c /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 3dsftk.lib opengl32.lib glu32.lib glaux.lib winmm.lib lib_debug/jpeg.lib lib_debug/zlib.lib lib_debug/png.lib lib_debug/cximage.lib or_dat.lib s3d.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept /libpath:"..\3dsftk\LIB\win" /libpath:"..\32"
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=copy 32d\*.exe ..\32d
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "Reader - Win32 Release"
# Name "Reader - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Group "External"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\autoedit\AutoEdit.cpp
# End Source File
# Begin Source File

SOURCE=.\BCMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\BitmapDialog.cpp
# End Source File
# Begin Source File

SOURCE=.\BtnST.cpp
# End Source File
# Begin Source File

SOURCE=.\ee.cpp
# End Source File
# Begin Source File

SOURCE=.\fshtool.cpp
# End Source File
# Begin Source File

SOURCE=.\GfxOutBarCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\GfxSplitterWnd.cpp
# End Source File
# Begin Source File

SOURCE=.\GlView.cpp
# End Source File
# Begin Source File

SOURCE=.\hexeditctrl.cpp
# End Source File
# Begin Source File

SOURCE=.\hexeditctrl2.cpp
# End Source File
# Begin Source File

SOURCE=.\HtmlRichEditCtrlSSL.cpp
# End Source File
# Begin Source File

SOURCE=.\autoedit\InfoWnd.cpp
# End Source File
# Begin Source File

SOURCE=.\Markup.cpp
# End Source File
# Begin Source File

SOURCE=.\SoundBase.cpp
# End Source File
# Begin Source File

SOURCE=.\SoundOut.cpp
# End Source File
# Begin Source File

SOURCE=.\TabCtrlSSL.cpp
# End Source File
# Begin Source File

SOURCE=.\TabPageSSL.cpp
# End Source File
# Begin Source File

SOURCE=.\TreeListView.cpp
# End Source File
# End Group
# Begin Group "GridCtrl"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\GridBtnCell_src\BtnDataBase.cpp
# End Source File
# Begin Source File

SOURCE=.\ColourPopup.cpp
# End Source File
# Begin Source File

SOURCE=.\GridBtnCell_src\GridBtnCell.cpp
# End Source File
# Begin Source File

SOURCE=.\GridBtnCell_src\GridBtnCellBase.cpp
# End Source File
# Begin Source File

SOURCE=.\GridBtnCell_src\GridBtnCellColor.cpp
# End Source File
# Begin Source File

SOURCE=.\GridBtnCell_src\GridBtnCellCombo.cpp
# End Source File
# Begin Source File

SOURCE=.\GridCtrl_src\GridCell.cpp
# End Source File
# Begin Source File

SOURCE=.\GridCtrl_src\GridCellBase.cpp
# End Source File
# Begin Source File

SOURCE=.\GridCtrl_src\GridCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\GridCtrl_src\GridDropTarget.cpp
# End Source File
# Begin Source File

SOURCE=.\GridTreeBtnCell_src\GridTreeBtnCell.cpp
# End Source File
# Begin Source File

SOURCE=.\GridTreeBtnCell_src\GridTreeCell.cpp
# End Source File
# Begin Source File

SOURCE=.\GridTreeBtnCell_src\GridTreeCellBase.cpp
# End Source File
# Begin Source File

SOURCE=.\GridCtrl_src\InPlaceEdit.cpp
# End Source File
# Begin Source File

SOURCE=.\GridBtnCell_src\InPlaceList.cpp
# End Source File
# Begin Source File

SOURCE=.\GridCtrl_src\TitleTip.cpp
# End Source File
# Begin Source File

SOURCE=.\GridTreeBtnCell_src\TreeColumn.cpp
# End Source File
# End Group
# Begin Group "Form Preview"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\Dlg3DMMat.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgPrev3DMAdd.cpp
# End Source File
# Begin Source File

SOURCE=.\Form3DM.cpp
# End Source File
# Begin Source File

SOURCE=.\Form3DMPreview.cpp
# End Source File
# Begin Source File

SOURCE=.\FormAnim.cpp
# End Source File
# Begin Source File

SOURCE=.\FormAVP.cpp
# End Source File
# Begin Source File

SOURCE=.\FormDBPF.cpp
# End Source File
# Begin Source File

SOURCE=.\FormDir.cpp
# End Source File
# Begin Source File

SOURCE=.\FormEff.cpp
# End Source File
# Begin Source File

SOURCE=.\FormEffMain.cpp
# End Source File
# Begin Source File

SOURCE=.\FormEmpty.cpp
# End Source File
# Begin Source File

SOURCE=.\FormEx.cpp
# End Source File
# Begin Source File

SOURCE=.\FormHex.cpp
# End Source File
# Begin Source File

SOURCE=.\FormImg.cpp
# End Source File
# Begin Source File

SOURCE=.\FormLD.cpp
# End Source File
# Begin Source File

SOURCE=.\FormLev.cpp
# End Source File
# Begin Source File

SOURCE=.\FormLTxt.cpp
# End Source File
# Begin Source File

SOURCE=.\FormMCO.cpp
# End Source File
# Begin Source File

SOURCE=.\FormRichEdit.cpp
# End Source File
# Begin Source File

SOURCE=.\FormSound.cpp
# End Source File
# Begin Source File

SOURCE=.\FormText.cpp
# End Source File
# Begin Source File

SOURCE=.\FormTKD.cpp
# End Source File
# Begin Source File

SOURCE=.\FormUI.cpp
# End Source File
# Begin Source File

SOURCE=.\FormUIPrev.cpp
# End Source File
# Begin Source File

SOURCE=.\FormXim.cpp
# End Source File
# Begin Source File

SOURCE=.\Frame3D.cpp
# End Source File
# Begin Source File

SOURCE=.\FrameFastPreview.cpp
# End Source File
# Begin Source File

SOURCE=.\FrameUI.cpp
# End Source File
# Begin Source File

SOURCE=.\Tab3DMAnim.cpp
# End Source File
# Begin Source File

SOURCE=.\Tab3DMHex.cpp
# End Source File
# Begin Source File

SOURCE=.\Tab3DMHExCont.cpp
# End Source File
# Begin Source File

SOURCE=.\Tab3DMIndx.cpp
# End Source File
# Begin Source File

SOURCE=.\Tab3DMMat.cpp
# End Source File
# Begin Source File

SOURCE=.\Tab3DMPrim.cpp
# End Source File
# Begin Source File

SOURCE=.\Tab3DMProp.cpp
# End Source File
# Begin Source File

SOURCE=.\Tab3DMRegp.cpp
# End Source File
# Begin Source File

SOURCE=.\Tab3DMUV.cpp
# End Source File
# Begin Source File

SOURCE=.\Tab3DMVert.cpp
# End Source File
# Begin Source File

SOURCE=.\TabEffGen.cpp
# End Source File
# Begin Source File

SOURCE=.\TabEffS1.cpp
# End Source File
# Begin Source File

SOURCE=.\TabEffS12.cpp
# End Source File
# Begin Source File

SOURCE=.\TabEffS2.cpp
# End Source File
# Begin Source File

SOURCE=.\TabEffS5.cpp
# End Source File
# Begin Source File

SOURCE=.\TabMCOAnim.cpp
# End Source File
# Begin Source File

SOURCE=.\TabMCOF1b.cpp
# End Source File
# End Group
# Begin Group "Base Class"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\Buffer.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgProgress.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgScrollable.cpp
# End Source File
# Begin Source File

SOURCE=.\FormList.cpp
# End Source File
# Begin Source File

SOURCE=.\HexEdit.cpp
# End Source File
# Begin Source File

SOURCE=.\HexEditDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\HoverButton.cpp
# End Source File
# Begin Source File

SOURCE=.\ListBase.cpp
# End Source File
# Begin Source File

SOURCE=.\memfile.cpp
# End Source File
# Begin Source File

SOURCE=.\ModDialog.cpp
# End Source File
# Begin Source File

SOURCE=.\SoundFile.cpp
# End Source File
# Begin Source File

SOURCE=.\TrueColorToolBar.cpp
# End Source File
# End Group
# Begin Group "Dlg"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\DlgChangeInstance.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgChangeTriangle.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgChooseCohort.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgCohort.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgCompare.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgDatInfo.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgDirectory.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgEdit.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgFileInfo.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgFileType.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgFilters.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgFiltersEx.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgFind.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgFindEx.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgGoto.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgGroupPatch.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgHexCmp.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgIdxAnalyser.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgInsertBatch.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgListHeader.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgLotTexture.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgMerge.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgOption.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgPatchInfo.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgPluginsAnalyse.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgPropCount.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgPropEdit.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgProperties.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgPropFind.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgPropFindPCohort.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgPropFindValue.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgRecorder.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgTemplate.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgTGIEditor.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgTweakerOp.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgTweakerSetup.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUIProp.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgXmlGen.cpp
# End Source File
# End Group
# Begin Group "Lot"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\DlgLotTexPreview.cpp
# End Source File
# Begin Source File

SOURCE=.\FormLotElem.cpp
# End Source File
# Begin Source File

SOURCE=.\FormLotPreview.cpp
# End Source File
# Begin Source File

SOURCE=.\FormLotPreview3D.cpp
# End Source File
# Begin Source File

SOURCE=.\FormLotTab.cpp
# End Source File
# Begin Source File

SOURCE=.\FrameLot.cpp
# End Source File
# Begin Source File

SOURCE=.\lotdoc.cpp
# End Source File
# Begin Source File

SOURCE=.\TabLotList.cpp
# End Source File
# End Group
# Begin Group "Ex & Cohort Analyser"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\FormExemplar.cpp
# End Source File
# Begin Source File

SOURCE=.\FormExemplarTree.cpp
# End Source File
# Begin Source File

SOURCE=.\FormProperty.cpp
# End Source File
# Begin Source File

SOURCE=.\FrameExemplar.cpp
# End Source File
# End Group
# Begin Group "Properties Folder"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\FormFolderProp.cpp
# End Source File
# Begin Source File

SOURCE=.\FormPropertyFolder.cpp
# End Source File
# Begin Source File

SOURCE=.\FrameFolderProp.cpp
# End Source File
# End Group
# Begin Group "Navigator"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\FormNavTree.cpp
# End Source File
# Begin Source File

SOURCE=.\FrameNavigator.cpp
# End Source File
# End Group
# Begin Group "Building"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\DlgBuilding.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgBuilding3D.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgTweakerProp.cpp
# End Source File
# End Group
# Begin Group "PropertyView"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\TreePropertiesFrame.cpp
# End Source File
# Begin Source File

SOURCE=.\TreePropertiesView.cpp
# End Source File
# End Group
# Begin Group "XFileDlg"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\XFileDialog.cpp
# End Source File
# Begin Source File

SOURCE=.\XHistoryCombo.cpp
# End Source File
# End Group
# Begin Source File

SOURCE=.\anim.cpp
# End Source File
# Begin Source File

SOURCE=.\AutoFont.cpp
# End Source File
# Begin Source File

SOURCE=.\AutoRichEditCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\BaseSDI.cpp
# End Source File
# Begin Source File

SOURCE=.\common.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgClone.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgGenerator.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgXmlGenName.cpp
# End Source File
# Begin Source File

SOURCE=.\GlViewS3D.cpp
# End Source File
# Begin Source File

SOURCE=.\MainFrm.cpp
# End Source File
# Begin Source File

SOURCE=.\Reader.cpp
# End Source File
# Begin Source File

SOURCE=.\Reader.rc
# End Source File
# Begin Source File

SOURCE=.\ReaderDoc.cpp
# End Source File
# Begin Source File

SOURCE=.\ReaderView.cpp
# End Source File
# Begin Source File

SOURCE=.\ReaderViewMn.cpp
# End Source File
# Begin Source File

SOURCE=.\saveprofile.cpp
# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Group "External No. 1"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\autoedit\AutoEdit.h
# End Source File
# Begin Source File

SOURCE=.\BCMenu.h
# End Source File
# Begin Source File

SOURCE=.\BitmapDialog.h
# End Source File
# Begin Source File

SOURCE=.\BtnST.h
# End Source File
# Begin Source File

SOURCE=.\ee.h
# End Source File
# Begin Source File

SOURCE=.\fshtool.h
# End Source File
# Begin Source File

SOURCE=.\GfxOutBarCtrl.h
# End Source File
# Begin Source File

SOURCE=.\GfxSplitterWnd.h
# End Source File
# Begin Source File

SOURCE=.\GlView.h
# End Source File
# Begin Source File

SOURCE=.\hexeditctrl.h
# End Source File
# Begin Source File

SOURCE=.\hexeditctrl2.h
# End Source File
# Begin Source File

SOURCE=.\HtmlRichEditCtrlSSL.h
# End Source File
# Begin Source File

SOURCE=.\autoedit\InfoWnd.h
# End Source File
# Begin Source File

SOURCE=.\Markup.h
# End Source File
# Begin Source File

SOURCE=.\SoundBase.h
# End Source File
# Begin Source File

SOURCE=.\SoundOut.h
# End Source File
# Begin Source File

SOURCE=.\TabCtrlSSL.h
# End Source File
# Begin Source File

SOURCE=.\TabPageSSL.h
# End Source File
# Begin Source File

SOURCE=.\TreeListView.h
# End Source File
# End Group
# Begin Group "GridCtrl No. 1"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\GridBtnCell_src\BtnDataBase.h
# End Source File
# Begin Source File

SOURCE=.\GridCtrl_src\CellRange.h
# End Source File
# Begin Source File

SOURCE=.\ColourPopup.h
# End Source File
# Begin Source File

SOURCE=.\GridBtnCell_src\GridBtnCell.h
# End Source File
# Begin Source File

SOURCE=.\GridBtnCell_src\GridBtnCellBase.h
# End Source File
# Begin Source File

SOURCE=.\GridBtnCell_src\GridBtnCellColor.h
# End Source File
# Begin Source File

SOURCE=.\GridBtnCell_src\GridBtnCellCombo.h
# End Source File
# Begin Source File

SOURCE=.\GridCtrl_src\GridCell.h
# End Source File
# Begin Source File

SOURCE=.\GridCtrl_src\GridCellBase.h
# End Source File
# Begin Source File

SOURCE=.\GridCtrl_src\GridCtrl.h
# End Source File
# Begin Source File

SOURCE=.\GridCtrl_src\GridDropTarget.h
# End Source File
# Begin Source File

SOURCE=.\GridTreeBtnCell_src\GridTreeBtnCell.h
# End Source File
# Begin Source File

SOURCE=.\GridTreeBtnCell_src\GridTreeCell.h
# End Source File
# Begin Source File

SOURCE=.\GridTreeBtnCell_src\GridTreeCellBase.h
# End Source File
# Begin Source File

SOURCE=.\GridCtrl_src\InPlaceEdit.h
# End Source File
# Begin Source File

SOURCE=.\GridBtnCell_src\InPlaceList.h
# End Source File
# Begin Source File

SOURCE=.\GridCtrl_src\MemDC.h
# End Source File
# Begin Source File

SOURCE=.\GridCtrl_src\TitleTip.h
# End Source File
# Begin Source File

SOURCE=.\GridTreeBtnCell_src\TreeColumn.h
# End Source File
# End Group
# Begin Group "Form Preview No. 1"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\Dlg3DMMat.h
# End Source File
# Begin Source File

SOURCE=.\DlgPrev3DMAdd.h
# End Source File
# Begin Source File

SOURCE=.\Form3DM.h
# End Source File
# Begin Source File

SOURCE=.\Form3DMPreview.h
# End Source File
# Begin Source File

SOURCE=.\FormAnim.h
# End Source File
# Begin Source File

SOURCE=.\FormAVP.h
# End Source File
# Begin Source File

SOURCE=.\FormDBPF.h
# End Source File
# Begin Source File

SOURCE=.\FormDir.h
# End Source File
# Begin Source File

SOURCE=.\FormEmpty.h
# End Source File
# Begin Source File

SOURCE=.\FormEx.h
# End Source File
# Begin Source File

SOURCE=.\FormHex.h
# End Source File
# Begin Source File

SOURCE=.\FormImg.h
# End Source File
# Begin Source File

SOURCE=.\FormLD.h
# End Source File
# Begin Source File

SOURCE=.\FormLev.h
# End Source File
# Begin Source File

SOURCE=.\FormLTxt.h
# End Source File
# Begin Source File

SOURCE=.\FormMCO.h
# End Source File
# Begin Source File

SOURCE=.\FormRichEdit.h
# End Source File
# Begin Source File

SOURCE=.\FormSound.h
# End Source File
# Begin Source File

SOURCE=.\FormText.h
# End Source File
# Begin Source File

SOURCE=.\FormTKD.h
# End Source File
# Begin Source File

SOURCE=.\FormUI.h
# End Source File
# Begin Source File

SOURCE=.\FormUIPrev.h
# End Source File
# Begin Source File

SOURCE=.\FormXim.h
# End Source File
# Begin Source File

SOURCE=.\Frame3D.h
# End Source File
# Begin Source File

SOURCE=.\FrameFastPreview.h
# End Source File
# Begin Source File

SOURCE=.\FrameUI.h
# End Source File
# Begin Source File

SOURCE=.\Tab3DMAnim.h
# End Source File
# Begin Source File

SOURCE=.\Tab3DMHex.h
# End Source File
# Begin Source File

SOURCE=.\Tab3DMHExCont.h
# End Source File
# Begin Source File

SOURCE=.\Tab3DMIndx.h
# End Source File
# Begin Source File

SOURCE=.\Tab3DMMat.h
# End Source File
# Begin Source File

SOURCE=.\Tab3DMPrim.h
# End Source File
# Begin Source File

SOURCE=.\Tab3DMProp.h
# End Source File
# Begin Source File

SOURCE=.\Tab3DMRegp.h
# End Source File
# Begin Source File

SOURCE=.\Tab3DMUV.h
# End Source File
# Begin Source File

SOURCE=.\Tab3DMVert.h
# End Source File
# Begin Source File

SOURCE=.\TabMCOAnim.h
# End Source File
# Begin Source File

SOURCE=.\TabMCOF1b.h
# End Source File
# End Group
# Begin Group "Base Class No. 1"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\Buffer.h
# End Source File
# Begin Source File

SOURCE=.\DlgProgress.h
# End Source File
# Begin Source File

SOURCE=.\DlgScrollable.h
# End Source File
# Begin Source File

SOURCE=.\FormList.h
# End Source File
# Begin Source File

SOURCE=.\HexEdit.h
# End Source File
# Begin Source File

SOURCE=.\HexEditDlg.h
# End Source File
# Begin Source File

SOURCE=.\HoverButton.h
# End Source File
# Begin Source File

SOURCE=.\ListBase.h
# End Source File
# Begin Source File

SOURCE=.\memfile.h
# End Source File
# Begin Source File

SOURCE=.\ModDialog.h
# End Source File
# Begin Source File

SOURCE=.\SoundFile.h
# End Source File
# Begin Source File

SOURCE=.\TrueColorToolBar.h
# End Source File
# End Group
# Begin Group "Dlg No. 1"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\DlgChangeInstance.h
# End Source File
# Begin Source File

SOURCE=.\DlgChangeTriangle.h
# End Source File
# Begin Source File

SOURCE=.\DlgChooseCohort.h
# End Source File
# Begin Source File

SOURCE=.\DlgCohort.h
# End Source File
# Begin Source File

SOURCE=.\DlgCompare.h
# End Source File
# Begin Source File

SOURCE=.\DlgDatInfo.h
# End Source File
# Begin Source File

SOURCE=.\DlgDirectory.h
# End Source File
# Begin Source File

SOURCE=.\DlgEdit.h
# End Source File
# Begin Source File

SOURCE=.\DlgFileInfo.h
# End Source File
# Begin Source File

SOURCE=.\DlgFileType.h
# End Source File
# Begin Source File

SOURCE=.\DlgFilters.h
# End Source File
# Begin Source File

SOURCE=.\DlgFiltersEx.h
# End Source File
# Begin Source File

SOURCE=.\DlgFind.h
# End Source File
# Begin Source File

SOURCE=.\DlgGenerator.h
# End Source File
# Begin Source File

SOURCE=.\DlgGoto.h
# End Source File
# Begin Source File

SOURCE=.\DlgGroupPatch.h
# End Source File
# Begin Source File

SOURCE=.\DlgHexCmp.h
# End Source File
# Begin Source File

SOURCE=.\DlgIdxAnalyser.h
# End Source File
# Begin Source File

SOURCE=.\DlgInsertBatch.h
# End Source File
# Begin Source File

SOURCE=.\DlgListHeader.h
# End Source File
# Begin Source File

SOURCE=.\DlgLotTexture.h
# End Source File
# Begin Source File

SOURCE=.\DlgMerge.h
# End Source File
# Begin Source File

SOURCE=.\DlgOption.h
# End Source File
# Begin Source File

SOURCE=.\DlgPatchInfo.h
# End Source File
# Begin Source File

SOURCE=.\DlgPluginsAnalyse.h
# End Source File
# Begin Source File

SOURCE=.\DlgPropCount.h
# End Source File
# Begin Source File

SOURCE=.\DlgPropEdit.h
# End Source File
# Begin Source File

SOURCE=.\DlgProperties.h
# End Source File
# Begin Source File

SOURCE=.\DlgPropFind.h
# End Source File
# Begin Source File

SOURCE=.\DlgPropFindPCohort.h
# End Source File
# Begin Source File

SOURCE=.\DlgPropFindValue.h
# End Source File
# Begin Source File

SOURCE=.\DlgRecorder.h
# End Source File
# Begin Source File

SOURCE=.\DlgTemplate.h
# End Source File
# Begin Source File

SOURCE=.\DlgTweakerOp.h
# End Source File
# Begin Source File

SOURCE=.\DlgTweakerSetup.h
# End Source File
# Begin Source File

SOURCE=.\DlgUIProp.h
# End Source File
# Begin Source File

SOURCE=.\DlgXmlGen.h
# End Source File
# End Group
# Begin Group "Lot No. 1"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\DlgLotTexPreview.h
# End Source File
# Begin Source File

SOURCE=.\FormLotElem.h
# End Source File
# Begin Source File

SOURCE=.\FormLotPreview.h
# End Source File
# Begin Source File

SOURCE=.\FormLotPreview3D.h
# End Source File
# Begin Source File

SOURCE=.\FormLotTab.h
# End Source File
# Begin Source File

SOURCE=.\FrameLot.h
# End Source File
# Begin Source File

SOURCE=.\lotdoc.h
# End Source File
# Begin Source File

SOURCE=.\TabLotList.h
# End Source File
# End Group
# Begin Group "Ex & Cohort Analyser No. 1"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\FormExemplar.h
# End Source File
# Begin Source File

SOURCE=.\FormExemplarTree.h
# End Source File
# Begin Source File

SOURCE=.\FormProperty.h
# End Source File
# Begin Source File

SOURCE=.\FrameExemplar.h
# End Source File
# End Group
# Begin Group "Properties Folder No. 1"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\FormFolderProp.h
# End Source File
# Begin Source File

SOURCE=.\FormPropertyFolder.h
# End Source File
# Begin Source File

SOURCE=.\FrameFolderProp.h
# End Source File
# End Group
# Begin Group "Navigator No. 1"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\FormNavTree.h
# End Source File
# Begin Source File

SOURCE=.\FrameNavigator.h
# End Source File
# End Group
# Begin Group "Building No. 1"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\DlgBuilding.h
# End Source File
# Begin Source File

SOURCE=.\DlgBuilding3D.h
# End Source File
# Begin Source File

SOURCE=.\DlgTweakerProp.h
# End Source File
# End Group
# Begin Group "PropertyView No. 1"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\TreePropertiesFrame.h
# End Source File
# Begin Source File

SOURCE=.\TreePropertiesView.h
# End Source File
# End Group
# Begin Group "XFileDlg No. 1"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\XFileDialog.h
# End Source File
# Begin Source File

SOURCE=.\XHistoryCombo.h
# End Source File
# End Group
# Begin Source File

SOURCE=.\anim.h
# End Source File
# Begin Source File

SOURCE=.\AutoFont.h
# End Source File
# Begin Source File

SOURCE=.\AutoRichEditCtrl.h
# End Source File
# Begin Source File

SOURCE=.\BaseSDI.h
# End Source File
# Begin Source File

SOURCE=.\common.h
# End Source File
# Begin Source File

SOURCE=.\DlgClone.h
# End Source File
# Begin Source File

SOURCE=.\DlgFindEx.h
# End Source File
# Begin Source File

SOURCE=.\DlgTGIEditor.h
# End Source File
# Begin Source File

SOURCE=.\DlgXmlGenName.h
# End Source File
# Begin Source File

SOURCE=.\FormEff.h
# End Source File
# Begin Source File

SOURCE=.\FormEffMain.h
# End Source File
# Begin Source File

SOURCE=.\GlViewS3D.h
# End Source File
# Begin Source File

SOURCE=.\MainFrm.h
# End Source File
# Begin Source File

SOURCE=.\Reader.h
# End Source File
# Begin Source File

SOURCE=.\ReaderDoc.h
# End Source File
# Begin Source File

SOURCE=.\ReaderView.h
# End Source File
# Begin Source File

SOURCE=.\Resource.h
# End Source File
# Begin Source File

SOURCE=.\saveprofile.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# Begin Source File

SOURCE=.\TabEffGen.h
# End Source File
# Begin Source File

SOURCE=.\TabEffS1.h
# End Source File
# Begin Source File

SOURCE=.\TabEffS12.h
# End Source File
# Begin Source File

SOURCE=.\TabEffS2.h
# End Source File
# Begin Source File

SOURCE=.\TabEffS5.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\res\bg.gif
# End Source File
# Begin Source File

SOURCE=.\res\bmp00001.bmp
# End Source File
# Begin Source File

SOURCE=.\res\color.bmp
# End Source File
# Begin Source File

SOURCE=.\res\cpause.ico
# End Source File
# Begin Source File

SOURCE=.\res\cplay.ico
# End Source File
# Begin Source File

SOURCE=.\res\crewind.ico
# End Source File
# Begin Source File

SOURCE=.\res\cstop.ico
# End Source File
# Begin Source File

SOURCE=.\res\cur00001.cur
# End Source File
# Begin Source File

SOURCE=.\res\cur00002.cur
# End Source File
# Begin Source File

SOURCE=.\res\cursor1.cur
# End Source File
# Begin Source File

SOURCE=.\res\cursor2.cur
# End Source File
# Begin Source File

SOURCE=.\res\default_pos.ico
# End Source File
# Begin Source File

SOURCE=.\res\down.ico
# End Source File
# Begin Source File

SOURCE=.\res\dragging.cur
# End Source File
# Begin Source File

SOURCE=.\res\ex1.ico
# End Source File
# Begin Source File

SOURCE=.\res\ex2.ico
# End Source File
# Begin Source File

SOURCE=.\res\exempl.bmp
# End Source File
# Begin Source File

SOURCE=.\res\exemplar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\folder.bmp
# End Source File
# Begin Source File

SOURCE=.\res\folder.ico
# End Source File
# Begin Source File

SOURCE=.\res\forward.bmp
# End Source File
# Begin Source File

SOURCE=.\res\grid.ico
# End Source File
# Begin Source File

SOURCE=.\res\ico00001.ico
# End Source File
# Begin Source File

SOURCE=.\res\ico00002.ico
# End Source File
# Begin Source File

SOURCE=.\res\ico00003.ico
# End Source File
# Begin Source File

SOURCE=.\res\ico2col.ico
# End Source File
# Begin Source File

SOURCE=.\res\ico2row.ico
# End Source File
# Begin Source File

SOURCE=.\res\icon1.ico
# End Source File
# Begin Source File

SOURCE=.\res\icr_hand.cur
# End Source File
# Begin Source File

SOURCE=.\res\imageList.bmp
# End Source File
# Begin Source File

SOURCE=.\res\info.ico
# End Source File
# Begin Source File

SOURCE=.\left.bmp
# End Source File
# Begin Source File

SOURCE=.\res\left.bmp
# End Source File
# Begin Source File

SOURCE=.\res\listicon.bmp
# End Source File
# Begin Source File

SOURCE=.\res\logo.bmp
# End Source File
# Begin Source File

SOURCE=.\res\lot.ico
# End Source File
# Begin Source File

SOURCE=.\res\navigato.ico
# End Source File
# Begin Source File

SOURCE=.\res\night.ico
# End Source File
# Begin Source File

SOURCE=.\res\nodraggi.cur
# End Source File
# Begin Source File

SOURCE=.\res\pause1.ico
# End Source File
# Begin Source File

SOURCE=.\res\play.ico
# End Source File
# Begin Source File

SOURCE=.\res\play1.ico
# End Source File
# Begin Source File

SOURCE=.\res\preview.ico
# End Source File
# Begin Source File

SOURCE=.\res\Reader.ico
# End Source File
# Begin Source File

SOURCE=.\res\Reader.rc2
# End Source File
# Begin Source File

SOURCE=.\res\ReaderDoc.ico
# End Source File
# Begin Source File

SOURCE=.\res\record.ico
# End Source File
# Begin Source File

SOURCE=.\res\right.bmp
# End Source File
# Begin Source File

SOURCE=.\right.bmp
# End Source File
# Begin Source File

SOURCE=.\res\rotate.ico
# End Source File
# Begin Source File

SOURCE=.\res\showfaces.ico
# End Source File
# Begin Source File

SOURCE=.\res\side_app.bmp
# End Source File
# Begin Source File

SOURCE=.\res\side_blank.bmp
# End Source File
# Begin Source File

SOURCE=.\res\side_bmp.bmp
# End Source File
# Begin Source File

SOURCE=.\res\side_loc.bmp
# End Source File
# Begin Source File

SOURCE=.\res\side_mov.bmp
# End Source File
# Begin Source File

SOURCE=.\res\side_snd.bmp
# End Source File
# Begin Source File

SOURCE=.\res\side_user.bmp
# End Source File
# Begin Source File

SOURCE=.\res\sync.ico
# End Source File
# Begin Source File

SOURCE=.\res\toolb.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Toolbar.bmp
# End Source File
# Begin Source File

SOURCE=.\res\treeImageList.bmp
# End Source File
# Begin Source File

SOURCE=.\res\tweaker.bmp
# End Source File
# Begin Source File

SOURCE=.\res\ui.bmp
# End Source File
# Begin Source File

SOURCE=.\res\up.ico
# End Source File
# Begin Source File

SOURCE=.\res\zoom_m.ico
# End Source File
# Begin Source File

SOURCE=.\res\zoom_p.cur
# End Source File
# Begin Source File

SOURCE=.\res\zoom_p.ico
# End Source File
# Begin Source File

SOURCE=.\res\zoom_p1.cur
# End Source File
# Begin Source File

SOURCE=.\res\zoomin.ico
# End Source File
# Begin Source File

SOURCE=.\res\zoomout.ico
# End Source File
# End Group
# Begin Source File

SOURCE=.\ReadMe.txt
# End Source File
# Begin Source File

SOURCE=.\res\tweaker.rgn
# End Source File
# End Target
# End Project
