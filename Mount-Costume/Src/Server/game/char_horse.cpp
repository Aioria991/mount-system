[...]

bool CHARACTER::StartRiding()
{
	[...]
	
#ifdef ENABLE_MOUNT_COSTUME
	if (GetMountCostumeVnum() == int(dwMountVnum))
	{
		BYTE applyOn = aApplyInfo[GetMountCostumeBonus()].bPointType;
		long value = GetMountCostumeBonusValue();
			
		RemoveAffect(AFFECT_MOUNT_BONUS);
		AddAffect(AFFECT_MOUNT_BONUS, applyOn, value, AFF_NONE, INFINITE_AFFECT_DURATION, 0, false);
	}
#endif

	HorseSummon(false);

	[...]
}

[...]

bool CHARACTER::StopRiding()
{
#ifdef ENABLE_MOUNT_COSTUME
	RemoveAffect(AFFECT_MOUNT_BONUS);
#endif
	if (CHorseRider::StopRiding())
	{
		
		[,,,]

		return true;
	}

	return false;
}

[...]

#ifndef ENABLE_MOUNT_COSTUME
DWORD CHARACTER::GetMyHorseVnum() const
#else
DWORD CHARACTER::GetMyHorseVnum()
#endif
{
#ifdef ENABLE_MOUNT_COSTUME
	if(GetMountCostumeVnum() > 0)
		return GetMountCostumeVnum();
#endif

	int delta = 0;

	[...]
}

[...]