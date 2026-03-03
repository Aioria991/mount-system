[...]

void CPythonNetworkStream::GamePhase()
{
	[...]

    while (ret)
	{
		[...]

		switch (header)
		{
			[...]
#ifdef ENABLE_MOUNT_COSTUME
			case HEADER_GC_MOUNT_COSTUME:
				ret = RecvMountCostumePacket();
				break;		
			case HEADER_GC_MOUNT_COSTUME_INFO:
				ret = RecvMountCostumeInfoPacket();
				break;					
#endif
			[...]

			default:
				ret = RecvDefaultPacket(header);
				break;
		}
		[...]
	}
}

[...]

#ifdef ENABLE_MOUNT_COSTUME
bool CPythonNetworkStream::RecvMountCostumePacket()
{
	TPacketGCMountCostume MountCostumeGC;

	if (!Recv(sizeof(TPacketGCMountCostume), &MountCostumeGC))
	{
		Tracen("Recv MountCostumeGC Packet Error");
		return false;
	}
	
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_MountCostume", Py_BuildValue("()"));

	return true;
}

bool CPythonNetworkStream::RecvMountCostumeInfoPacket()
{
	TPacketGCMountCostumeInfo MountCostumeInfoGC;

	if (!Recv(sizeof(TPacketGCMountCostumeInfo), &MountCostumeInfoGC))
	{
		Tracen("Recv MountCostumeInfoGC Packet Error");
		return false;
	}
	
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_MountCostumeInfo", Py_BuildValue("(iii)", MountCostumeInfoGC.current_mount_vnum, MountCostumeInfoGC.current_mount_bonus_vnum, MountCostumeInfoGC.current_mount_bonus_value));

	return true;
}


bool CPythonNetworkStream::CallMountCostumePacket()
{
	TPacketCGMountCostume MountCostumeCG;
	MountCostumeCG.header = HEADER_CG_MOUNT_COSTUME;

	if (!Send(sizeof(MountCostumeCG), &MountCostumeCG))
		return false;

	return SendSequence();
}

#endif

[...]