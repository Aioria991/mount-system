[...]


#ifdef ENABLE_MOUNT_COSTUME
void CInputMain::ProcessMountCostumePacket(LPCHARACTER ch)
{
	ch->SendMountCostumeInfoPacket();
	ch->SendMountCostumeOpenPacket();
}
#endif

[...]

int CInputMain::Analyze(LPDESC d, BYTE bHeader, const char * c_pData)
{
	LPCHARACTER ch;

	[...]

	switch (bHeader)
	{
		[...]
			
#ifdef ENABLE_MOUNT_COSTUME
		case HEADER_CG_MOUNT_COSTUME:
			ProcessMountCostumePacket(ch);
			break;
#endif

		[...]
	}
	return (iExtraLen);
}

[...]