
class CMemRFile : public CMemFile
{
	public:
		CMemRFile( UINT nGrowBytes = 50000 );

		void SetGrowBytes( UINT nGrowBytes );
    void Attach(BYTE* lpBuffer, UINT nBufferSize, UINT nGrowBytes = 0);
};