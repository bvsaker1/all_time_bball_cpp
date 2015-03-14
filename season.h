// this is the season class header file

class Season {
public:
	Season(); // constructor

	void LoadSeasonTeams(HWND hwnd);
	void GetSeasonTeam();
	void GetSeasonGame();
	void AddGameToSeason();
	void AddGameToSeasonTeam();
	void LoadTeamGames(HWND hwnd, char *szTeam);

	// member variables
	BOOL m_bEnableSeason;
	char TeamName[256];
	char szMainDir[256];
	char Game[256];
};

