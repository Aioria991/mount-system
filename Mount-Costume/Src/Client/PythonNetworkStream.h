[...]

class CPythonNetworkStream : public CNetworkStream, public CSingleton<CPythonNetworkStream>
{
	[...]

	public:
		CPythonNetworkStream();
		virtual ~CPythonNetworkStream();

		[...]
		
#ifdef ENABLE_MOUNT_COSTUME
		bool RecvMountCostumePacket();
		bool RecvMountCostumeInfoPacket();
		bool CallMountCostumePacket();
#endif

		[...]
		
	[...]
};
