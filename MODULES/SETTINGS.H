/******************************************************************************\
# H - SETTINGS                                   #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/11/27 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - MIT       :: Update - 2026/12/01 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/
/******************************************************************************\
|* __________________________________________________________________________ *|
|*|                                 SETTINGS                                 |*|
|*|__________________________________________________________________________|*|
|*|             ________                                                     |*|
|*| WHAT THE SETTINGS TAB CHANGES, KEPT FOR THE WINDOWS USER IN              |*|
|*| HKEY_CURRENT_USER\SOFTWARE\MAXIMUM TENSION\USRMNGR. A VALUE THAT IS NOT  |*|
|*| THERE IS ITS DEFAULT: GLASS ON, DIALOGS IN WINDOWS OF THEIR OWN, UPDATES |*|
|*| ON, THE LANGUAGE OF WINDOWS. IT ALSO KEEPS WHERE THE WINDOW WAS AND HOW  |*|
|*| BIG, SO IT OPENS THE SAME WAY NEXT TIME.                                 |*|
|*|__________________________________________________________________________|*|
|*'..........................................................................'*|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| SETTINGS_LOAD();                                                    : *|
|* : 3| SETTINGS_SET("glass", "0");                                         : *|
|* : 4| SETTINGS_SET("language", "tr");                                     : *|
|* : 5| SETTINGS_JSON(&JSON);                                               : *|
|* : 6| SETTINGS_WINDOW_RESTORE(HWND, 800, 500);                            : *|
|* : 7| SETTINGS_WINDOW_SAVE(HWND);                                         : *|
|* : 8|                                                                     : *|
|* :                                                                        : *|
|* '........................................................................' *|
\******************************************************************************/

#ifndef SETTINGS_H
#define SETTINGS_H 202611 /* VERSION */

/* **************************** [v] INCLUDES [v] **************************** */
#include "COMMON.H"
/******* """"""""""
 * typedef		S_JSON;
 * static void	JSON_OBJECT_BEGIN(S_JSON *);
 * static void	JSON_OBJECT_END(S_JSON *);
 * static void	JSON_KEY(S_JSON *, const char *);
 * static void	JSON_BOOL(S_JSON *, int);
 * static void	JSON_STRING(S_JSON *, const char *);
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* ***************************** [v] STATE [v] ****************************** */
#define LOCALMACRO__KEY L"Software\\Maximum Tension\\USRMNGR"

typedef struct S_SETTINGS
{
	int		GLASS; /* THE COMPOSITOR'S GLASS BEHIND THE FRAME */
	int		POPUPS; /* DIALOGS IN WINDOWS OF THEIR OWN */
	int		UPDATES; /* LOOK FOR A NEW VERSION AT START */
	char	LANGUAGE[8]; /* "" (WINDOWS' LANGUAGE), "en" OR "tr" */
}	S_SETTINGS;

static S_SETTINGS	G_SETTINGS = { 1, 1, 1, "" };
/* ***************************** [^] STATE [^] ****************************** */

/* **************************** [v] REGISTRY [v] **************************** */
/* A DWORD VALUE, OR FALLBACK WHEN IT IS NOT THERE */
static int
	LOCALFUNCTION__SETTINGS_NUMBER(HKEY KEY, const WCHAR *NAME, int FALLBACK)
{
	DWORD	VALUE;
	DWORD	TYPE;
	DWORD	SIZE;

	SIZE = sizeof(VALUE);

	if (
		(
			RegQueryValueExW(
				KEY, NAME, NULL, &TYPE, (BYTE *)&VALUE, &SIZE
			) != ERROR_SUCCESS
		) ||
		(TYPE != REG_DWORD)
	)
		return (FALLBACK);

	return (VALUE != 0);
}

/* "en" OR "tr" ONLY: ANYTHING ELSE IS WINDOWS' LANGUAGE ("") */
static void
	LOCALFUNCTION__SETTINGS_LANGUAGE(char *LANGUAGE, const char *TEXT)
{
	LANGUAGE[0] = '\0';

	if ((strcmp(TEXT, "en") == 0) || (strcmp(TEXT, "tr") == 0))
		snprintf(LANGUAGE, 8, "%s", TEXT);
}

static void
	SETTINGS_LOAD(void)
{
	HKEY	KEY;
	WCHAR	WIDE[8];
	char	TEXT[8];
	DWORD	TYPE;
	DWORD	SIZE;

	if (
		RegOpenKeyExW(
			HKEY_CURRENT_USER, LOCALMACRO__KEY, 0, KEY_READ, &KEY
		) != ERROR_SUCCESS
	)
		return ;

	G_SETTINGS.GLASS = LOCALFUNCTION__SETTINGS_NUMBER(KEY, L"Glass", 1);
	G_SETTINGS.POPUPS = LOCALFUNCTION__SETTINGS_NUMBER(KEY, L"Popups", 1);
	G_SETTINGS.UPDATES = LOCALFUNCTION__SETTINGS_NUMBER(KEY, L"Updates", 1);
	SIZE = sizeof(WIDE) - sizeof(WCHAR);
	memset(WIDE, 0, sizeof(WIDE));

	if (
		(
			RegQueryValueExW(
				KEY, L"Language", NULL, &TYPE, (BYTE *)WIDE, &SIZE
			) == ERROR_SUCCESS
		) &&
		(TYPE == REG_SZ)
	)
	{
		WideCharToMultiByte(
			CP_UTF8,
			0,
			WIDE,
			-1,
			TEXT,
			sizeof(TEXT),
			NULL,
			NULL
		);
		TEXT[sizeof(TEXT) - 1] = '\0';
		LOCALFUNCTION__SETTINGS_LANGUAGE(G_SETTINGS.LANGUAGE, TEXT);
	}

	RegCloseKey(KEY);
}

/* SAVES ONE VALUE. 0 = ITS KEY COULD NOT BE WRITTEN */
static int
	LOCALFUNCTION__SETTINGS_SAVE(
		const WCHAR *NAME,
		DWORD TYPE,
		const void *DATA,
		DWORD SIZE
	)
{
	HKEY	KEY;
	LONG	STATUS;

	if (
		RegCreateKeyExW(
			HKEY_CURRENT_USER,
			LOCALMACRO__KEY,
			0,
			NULL,
			0,
			KEY_SET_VALUE,
			NULL,
			&KEY,
			NULL
		) != ERROR_SUCCESS
	)
		return (0);

	STATUS = RegSetValueExW(KEY, NAME, 0, TYPE, (const BYTE *)DATA, SIZE);
	RegCloseKey(KEY);
	return (STATUS == ERROR_SUCCESS);
}
/* **************************** [^] REGISTRY [^] **************************** */

/* ****************************** [v] API [v] ******************************* */
/*
# NAME: "glass", "popups", "updates" (VALUE "1" OR "0") OR "language" ("",
# "en", "tr"). 1 = SAVED, 0 = AN UNKNOWN NAME OR THE REGISTRY SAID NO
*/
static int
	SETTINGS_SET(const char *NAME, const char *VALUE)
{
	DWORD	NUMBER;
	WCHAR	WIDE[8];
	int		INDEX;

	NUMBER = (strcmp(VALUE, "0") != 0);

	if (strcmp(NAME, "glass") == 0)
	{
		G_SETTINGS.GLASS = (int)NUMBER;
		return (LOCALFUNCTION__SETTINGS_SAVE(
			L"Glass",
			REG_DWORD,
			&NUMBER,
			sizeof(NUMBER)
		));
	}

	if (strcmp(NAME, "popups") == 0)
	{
		G_SETTINGS.POPUPS = (int)NUMBER;
		return (LOCALFUNCTION__SETTINGS_SAVE(
			L"Popups",
			REG_DWORD,
			&NUMBER,
			sizeof(NUMBER)
		));
	}

	if (strcmp(NAME, "updates") == 0)
	{
		G_SETTINGS.UPDATES = (int)NUMBER;
		return (LOCALFUNCTION__SETTINGS_SAVE(
			L"Updates",
			REG_DWORD,
			&NUMBER,
			sizeof(NUMBER)
		));
	}

	if (strcmp(NAME, "language") != 0)
		return (0);

	LOCALFUNCTION__SETTINGS_LANGUAGE(G_SETTINGS.LANGUAGE, VALUE);

	for (INDEX = 0; G_SETTINGS.LANGUAGE[INDEX] != '\0'; INDEX++)
		WIDE[INDEX] = (WCHAR)G_SETTINGS.LANGUAGE[INDEX];

	WIDE[INDEX] = L'\0';
	return (LOCALFUNCTION__SETTINGS_SAVE(
		L"Language",
		REG_SZ,
		WIDE,
		(DWORD)((INDEX + 1) * sizeof(WCHAR))
	));
}

/* {"glass":..,"popups":..,"updates":..,"language":"","windows":"tr"} */
static void
	SETTINGS_JSON(S_JSON *JSON)
{
	JSON_OBJECT_BEGIN(JSON);
	JSON_KEY(JSON, "glass");
	JSON_BOOL(JSON, G_SETTINGS.GLASS);
	JSON_KEY(JSON, "popups");
	JSON_BOOL(JSON, G_SETTINGS.POPUPS);
	JSON_KEY(JSON, "updates");
	JSON_BOOL(JSON, G_SETTINGS.UPDATES);
	JSON_KEY(JSON, "language");
	JSON_STRING(JSON, G_SETTINGS.LANGUAGE);
	/* WINDOWS' OWN LANGUAGE, FOR "AUTOMATIC" */
	JSON_KEY(JSON, "windows");

	if (PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_TURKISH)
		JSON_STRING(JSON, "tr");
	else
		JSON_STRING(JSON, "en");

	JSON_OBJECT_END(JSON);
}
/* ****************************** [^] API [^] ******************************* */

/* *********************** [v] THE WINDOW'S PLACE [v] *********************** */
/*
# "Window" (REG_BINARY): LEFT, TOP, RIGHT, BOTTOM OF THE NORMAL (NOT
# MAXIMIZED) WINDOW, AS GetWindowPlacement GIVES THEM, AND 1 WHEN IT WAS
# MAXIMIZED. SAVED AFTER EVERY MOVE OR RESIZE AND WHEN IT CLOSES.
*/
static void
	SETTINGS_WINDOW_SAVE(HWND WINDOW)
{
	WINDOWPLACEMENT	PLACE;
	LONG			VALUES[5];

	PLACE.length = sizeof(PLACE);

	if ((WINDOW == NULL) || !GetWindowPlacement(WINDOW, &PLACE))
		return ;

	VALUES[0] = PLACE.rcNormalPosition.left;
	VALUES[1] = PLACE.rcNormalPosition.top;
	VALUES[2] = PLACE.rcNormalPosition.right;
	VALUES[3] = PLACE.rcNormalPosition.bottom;
	VALUES[4] = (PLACE.showCmd == SW_SHOWMAXIMIZED);

	if (
		(PLACE.showCmd == SW_SHOWMINIMIZED) &&
		(PLACE.flags & WPF_RESTORETOMAXIMIZED)
	)
		VALUES[4] = 1; /* MINIMIZED FROM MAXIMIZED: COMES BACK MAXIMIZED */

	LOCALFUNCTION__SETTINGS_SAVE(L"Window", REG_BINARY, VALUES, sizeof(VALUES));
}

/*
# PUTS THE WINDOW WHERE IT WAS LAST TIME. NO SAVED PLACE: IT STAYS AS IT IS.
# NEVER SMALLER THAN THE PAGE NEEDS, AND A PLACE ON A SCREEN THAT IS GONE
# (A SECOND MONITOR UNPLUGGED) KEEPS THE SIZE BUT MOVES TO THE MAIN SCREEN.
*/
static void
	SETTINGS_WINDOW_RESTORE(HWND WINDOW, int MIN_WIDTH, int MIN_HEIGHT)
{
	WINDOWPLACEMENT	PLACE;
	MONITORINFO		SCREEN;
	HMONITOR		MONITOR;
	LONG			VALUES[5];
	HKEY			KEY;
	DWORD			TYPE;
	DWORD			SIZE;
	LONG			WIDTH;
	LONG			HEIGHT;

	if (
		RegOpenKeyExW(
			HKEY_CURRENT_USER, LOCALMACRO__KEY, 0, KEY_READ, &KEY
		) != ERROR_SUCCESS
	)
		return ;

	SIZE = sizeof(VALUES);
	TYPE = REG_NONE;

	if (
		(
			RegQueryValueExW(
				KEY, L"Window", NULL, &TYPE, (BYTE *)VALUES, &SIZE
			) != ERROR_SUCCESS
		) ||
		(TYPE != REG_BINARY) ||
		(SIZE != sizeof(VALUES))
	)
		SIZE = 0;

	RegCloseKey(KEY);
	PLACE.length = sizeof(PLACE);

	if ((SIZE == 0) || !GetWindowPlacement(WINDOW, &PLACE))
		return ;

	WIDTH = VALUES[2] - VALUES[0];
	HEIGHT = VALUES[3] - VALUES[1];

	if (WIDTH < MIN_WIDTH)
		WIDTH = MIN_WIDTH;

	if (HEIGHT < MIN_HEIGHT)
		HEIGHT = MIN_HEIGHT;

	PLACE.rcNormalPosition.left = VALUES[0];
	PLACE.rcNormalPosition.top = VALUES[1];
	PLACE.rcNormalPosition.right = VALUES[0] + WIDTH;
	PLACE.rcNormalPosition.bottom = VALUES[1] + HEIGHT;

	if (MonitorFromRect(&PLACE.rcNormalPosition, MONITOR_DEFAULTTONULL) == NULL)
	{
		MONITOR = MonitorFromWindow(WINDOW, MONITOR_DEFAULTTOPRIMARY);
		SCREEN.cbSize = sizeof(SCREEN);

		if (!GetMonitorInfoW(MONITOR, &SCREEN))
			return ;

		PLACE.rcNormalPosition.left = SCREEN.rcWork.left +
			(SCREEN.rcWork.right - SCREEN.rcWork.left - WIDTH) / 2;
		PLACE.rcNormalPosition.top = SCREEN.rcWork.top +
			(SCREEN.rcWork.bottom - SCREEN.rcWork.top - HEIGHT) / 2;
		PLACE.rcNormalPosition.right = PLACE.rcNormalPosition.left + WIDTH;
		PLACE.rcNormalPosition.bottom = PLACE.rcNormalPosition.top + HEIGHT;
	}

	PLACE.flags = 0;
	PLACE.showCmd = SW_SHOWNORMAL;

	if (VALUES[4])
		PLACE.showCmd = SW_SHOWMAXIMIZED;

	SetWindowPlacement(WINDOW, &PLACE);
}
/* *********************** [^] THE WINDOW'S PLACE [^] *********************** */

#endif /* !SETTINGS_H */
