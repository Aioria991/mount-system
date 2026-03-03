[...]

class CInputMain : public CInputProcessor
{
	[...]

	protected:
		[...]
#ifdef ENABLE_MOUNT_COSTUME
		void		ProcessMountCostumePacket(LPCHARACTER ch);
#endif

		[...]

};

[...]