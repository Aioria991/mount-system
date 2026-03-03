static const int MountCostumeData[][3] = {
	{20201, 50056, 5},
	{20202, 50056, 10},
	{20204, 50056, 20},
	{20208, 50056, 50},
	{20212, 50056, 120},
	{20207, 50056, 150},
	{20211, 50056, 200},
};

static const int MountCostumeBonusData[][4] = {
	{1, 500, 50056, 1},
	{2, 500, 50056, 1},
	{3, 10, 50056, 1},
	{4, 10, 50056, 1},
	{5, 10, 50056, 1},
	{6, 10, 50056, 1},
	{7, 10, 50056, 1},
	{8, 10, 50056, 1},	
};

class CMountCostume : public singleton<CMountCostume>
{
	public:
		CMountCostume();
		
		bool	IsCostumeMountVnum(int mount_vnum);
		void	ApplyMountVnum(LPCHARACTER ch, int idx);
		void	ApplyMountBonus(LPCHARACTER ch, int idx);
		
	private:
		bool	RemoveItemFromCharacter(LPCHARACTER ch, int vnum, int count);
		
};