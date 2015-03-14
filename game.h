// this is the game class header file
#include "..\\..\\builddb\\BballDB.h"
#include <commdlg.h>

#define ON_FIRST	1
#define ON_SECOND	2
#define ON_THIRD	4	
#define BASES_LOADED 7
#define BASE_AVG	260
#define BASE_ERA	400
#define BUNT		1 
#define STEAL		2
#define SQUEEZE		3
#define INTENTIONAL_WALK	1
#define INFIELD_IN			2
#define OPENFILE_TYPE		0
#define SAVEFILE_TYPE		1
#define MAX_PITCHERS		40

#define HIT_TWEEK(ab,h) ((h<10)&&(ab>500)? h+256 : h)

#if 1
#define HOMERUN		0
#define	TRIPLE		1
#define	DOUBLE		2
#define	SINGLE		3
#define	WALK		4
#define STRIKEOUT	5
#define	FLYOUT		6
#define	GROUNDOUT	7
#endif

#define IP_BIT		1
#define K_BIT		2
#define BB_BIT		4
#define ER_BIT		8
#define H_BIT		16

struct TEAM_STATS {
	int runs;
	int hits;
};

struct RHE {
	int runs;
	int hits;
	int errs;
};

struct Pos {
	PLAYER *Pitcher;
	PLAYER *Catcher;
	PLAYER *First;
	PLAYER *Second;
	PLAYER *Short;
	PLAYER *Third;
	PLAYER *Outfield1;
	PLAYER *Outfield2;
	PLAYER *Outfield3;
	PLAYER *DHitter;
};

// note it may be better to store all of this information in a file
// ie player sort# and the above stats for each at bat

class Game {
public:
	Game(); // constructor
	//~Game();

	// member variables
	TEAM *Team1;
	TEAM *Team2;
	PLAYER *Lineup1[10];
	PLAYER *Lineup2[10];
	PCT		PctLineup1[9];
	PCT		PctLineup2[9];
	PCT     *PctLineup;
	PLAYER *ERA1[MAX_PITCHERS];
	PLAYER *ERA2[MAX_PITCHERS];
	PLAYER *GameStats1[10];  // will need to allocate at beginning of game
	PLAYER *GameStats2[10];
	PLAYER *PitcherOfRecord1;
	PLAYER *PitcherOfRecord2;
	PLAYER *PitcherStats;
	PLAYER **GameStats;
	PLAYER **Lineup;
	struct Pos *Pos;
	struct Pos Pos1;
	struct Pos Pos2;

	int    hitter1;
	int    hitter2;
	int	   hitter;
	int inning;
	int outs;
	int *score;
	int score1;
	int score2;
	int inning_runs;
	int *hits;
	int hits1;
	int hits2;
	int *errs;
	int errs1;
	int errs2;
	int score_inn1[9];
	int score_inn2[9];
	int dh;
	int pinch_hitter;

	//USED_PLAYERS usedPlayers;
	int onBase; // 1st, 2nd and 3rd
	int oldOnBase; // 1st, 2nd and 3rd
	PLAYER *onBaseQueue[3];
	PLAYER *onBasePitcherQueue[3];
	BOOL bRunnersAdvance;
	BOOL bGameRecorded;
	HWND hwnd;
	HINSTANCE hInstance;
	HWND hwndScoreboard;
	HWND hwndGraphic;
	HWND hwndOuts;
	HWND hwndInning;
	HWND hwndRuns;
	HWND hwndHits;
	HWND hwndErrs;
	HWND hwndFrame;
	char szMessageBoard[10000];
	int  displayTeam;

	// member functions
    void CalculatePct(int iTeamNum, PLAYER *pitcher);
	void AdjustPct(PCT *pctPlayer, int action);
	RHE  AtBat(PLAYER *player, PCT *pctPlayer);
	int  Inning(int hitter);
	void PlayBall(HWND dlgHwnd);
	void LogAtBat(char *Name, char *Action, int runs, char *LastAction);
	void LogInfo(char *szInfo, BOOL bNew=0);
	void InningCheck(void);
	void EndInningSwitch(void);
	void SetPitcherStats(PLAYER *pitcher);
	void SetHitterStats(PLAYER *pitcher);
	void SetLineup(PLAYER *GameStats[]);
	int  Sacrifice();
	void Steal();
	int  Squeeze();
	int Intentional_BB();
	void Infield_In();
	void SetBasesBMP(HDC hdc);
	void DrawBitmap(HDC hdc, int ID);
	void InitGameStats(BOOL bName);
	void FreeGameStats(void);
	void HighlightBatter(int hitter);
	void UnHighlightBatter(int hitter);
	void HighlightTeam(void);
	void PutRunnerInQueue(PLAYER *hitter);
	PLAYER *PullRunnerFromQueue(void);
	PLAYER *PullPitcherFromQueue(void);
	void UpdateRunnerRuns(int runs, int errors=0);
	void Save(char *szFileName);
	BOOL Load(char *szFileName);
	char *NameFile(HWND hwnd, int type, char *szBuffer);
	void InitializeScoreboard(void);
	void ResetGame();
	void ReinitializeGame();
	void EndGame();
	void BuildGameLog();
	void TeamLog(char *teamName, PLAYER *stats[], PLAYER *pitcherOfRecord, BOOL bWon ); 
	BOOL LoadGameLog(HWND hwnd);
	void ResetPositions();
	BOOL GameOver(BOOL bEndGame);
	void UpdatePitcherStats (int fields, PLAYER *pitcher);
	void InitGame(HWND dlgHwnd);
	PLAYER *GetRunner(int base);
	void WriteGameStats(char *szINI, PLAYER *gstats[]);
	void SetPitcherOfRecord(PLAYER *pitcher, int runs);
	PLAYER *Game::getCurrentRunner(int runner);
	void CheckForcedPitchingChange(PLAYER *gameStats, PLAYER *seasonStats);
	bool NumDefensePitchersGameAvailable();
	void SortERA(TEAM *tmpTeam);
	void SortAVG(TEAM *tmpTeam);
};
