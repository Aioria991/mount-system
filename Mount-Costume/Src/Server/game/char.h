[...]

typedef struct character_point
{
	[...]
	int				iRandomSP;
	
#ifdef ENABLE_MOUNT_COSTUME
	int				mount_costume_vnum;
	int				mount_costume_bonus;
	int				mount_costume_bonus_value;
#endif

	int				stamina;

	BYTE			skill_group;
} CHARACTER_POINT;

[...]

class CHARACTER : public CEntity, public CFSM, public CHorseRider
{
	[...]

	public:
		CHARACTER();
		virtual ~CHARACTER();

		[...]

#ifdef ENABLE_MOUNT_COSTUME
		void			SendMountCostumeOpenPacket();
		void			SendMountCostumeInfoPacket();
		int				GetMountCostumeVnum() {return m_points.mount_costume_vnum; }
		void			SetMountCostumeVnum(int mount_vnum) {m_points.mount_costume_vnum = mount_vnum; }
		int				GetMountCostumeBonus() {return m_points.mount_costume_bonus; }
		void			SetMountCostumeBonus(int bonus_vnum) {m_points.mount_costume_bonus = bonus_vnum; }
		int				GetMountCostumeBonusValue() {return m_points.mount_costume_bonus_value; }
		void			SetMountCostumeBonusValue(int bonus_value) {m_points.mount_costume_bonus_value = bonus_value; }
#endif

		[...]

		virtual	bool		StartRiding();
		virtual	bool		StopRiding();

#ifndef ENABLE_MOUNT_COSTUME
		virtual	DWORD		GetMyHorseVnum() const;
#else
		virtual	DWORD		GetMyHorseVnum();
#endif
		
		[...]
		
	[...]
		
}