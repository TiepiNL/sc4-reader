#include "stdafx.h"
#include "Reader.h" 



CMemRFile::CMemRFile(UINT nGrowBytes)
:CMemFile(nGrowBytes)
{
}


void CMemRFile::SetGrowBytes( UINT nGrowBytes )
{
  m_nGrowBytes = nGrowBytes;
}


void CMemRFile::Attach(BYTE* lpBuffer, UINT nBufferSize, UINT nGrowBytes)
{
  if (m_lpBuffer)
		Close();
  CMemFile::Attach(lpBuffer,nBufferSize,nGrowBytes);
  m_bAutoDelete = TRUE;
}