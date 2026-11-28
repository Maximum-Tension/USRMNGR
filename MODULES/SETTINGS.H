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
# : License - MIT       :: Update - 2026/11/27 : #    ::::!!!1!!1!!!1!!!::     #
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
|*| ON, THE LANGUAGE OF WINDOWS.                                             |*|
|*|__________________________________________________________________________|*|
|*'..........................................................................'*|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| SETTINGS_LOAD();                                                    : *|
|* : 3| SETTINGS_SET("glass", "0");                                         : *|
|* : 4| SETTINGS_SET("language", "tr");                                     : *|
|* : 5| SETTINGS_JSON(&JSON);                                               : *|
|* : 6|                                                                     : *|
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

#endif /* !SETTINGS_H */
