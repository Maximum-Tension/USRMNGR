/******************************************************************************\
# H - LOGS                                       #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/11/27 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - MIT       :: Update - 2026/12/14 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/
/******************************************************************************\
|* __________________________________________________________________________ *|
|*|                                   LOGS                                   |*|
|*|__________________________________________________________________________|*|
|*|             ________                                                     |*|
|*| WHO DID WHAT. THREE SOURCES, READ TOGETHER, NEWEST FIRST: - USRMNGR'S    |*|
|*| OWN LOG: EVERY CHANGE MADE WITH THIS PROGRAM, ONE JSON LINE IN           |*|
|*| %ProgramData%\USRMNGR\Logs\USRMNGR.log (THE FOLDER IS A SETTING): WHEN,  |*|
|*| WHICH WINDOWS USER, WHICH COMMAND, ON WHAT. NEVER A PASSWORD. WHEN IT IS |*|
|*| BIGGER THAN ITS LIMIT IT BECOMES USRMNGR.old.log AND A NEW ONE STARTS.   |*|
|*| ONLY ADMINISTRATORS CAN CHANGE THE FOLDER. - WINDOWS' SECURITY LOG, WHAT |*|
|*| WINDOWS' AUDITING RECORDS ONCE IT IS ON: SIGN-INS AND FAILED ONES (4624, |*|
|*| 4625, 4647, 4740), ACCOUNT AND GROUP CHANGES (4720 TO 4781), SHARES      |*|
|*| OPENED FROM OTHER COMPUTERS AND SHARES CHANGED (5140 TO 5144) AND FILES  |*|
|*| CHANGED, DELETED OR OPENED IN THE SHARED FOLDERS (4663, WITH THE         |*|
|*| COMPUTER THEY CAME FROM, FROM ITS 4624). - INWAY'S EVENTS IN THE         |*|
|*| APPLICATION LOG (SOURCE "INWAY", 1000 TO 1007): WHO CONTROLLED THIS PC   |*|
|*| FROM WHICH COMPUTER, WRONG CODES, BANS AND REFUSED ADDRESSES. NO         |*|
|*| ADMINISTRATOR IS NEEDED FOR THESE. THE SETTINGS TURN WINDOWS' AUDIT      |*|
|*| POLICY ON OR OFF, PUT THE AUDIT ENTRY ON EVERY SHARED FOLDER (FOR PEOPLE |*|
|*| ONLY: SERVICES ARE NOT RECORDED), AND SET THE SECURITY LOG'S SIZE, PLACE |*|
|*| AND WHAT HAPPENS WHEN IT IS FULL. ALL OF IT NEEDS THE ADMINISTRATOR      |*|
|*| HELPER. wevtapi.dll IS LOADED HERE, SO MAKE.bat NEEDS NO NEW LIBRARY.    |*|
|*|__________________________________________________________________________|*|
|*'..........................................................................'*|
|* :                                                                        : *|
|* :  v [PAGE (JAVASCRIPT)]                                                 : *|
|* : 1|                                                                     : *|
|* : 2| await usrmngr.call("logs.read", { kinds: ["usrmngr", "files"],      : *|
|* : 3|     since: Date.now() - 86400000, before: 0, limit: 300, text: ""   : *|
|* : 4| await usrmngr.call("logs.settings", {});                            : *|
|* : 5| await usrmngr.call("logs.configure", { actions: true, files: "chan  : *|
|* : 6|     signins: true, accounts: true, shares: true, max_mb: 10,        : *|
|* : 7|     security_mb: 128, archive: false });                            : *|
|* : 8| await usrmngr.call("logs.ignore", { kind: "who",                    : *|
|* : 9|     value: "NT SERVICE\\MSSQLSERVER" });                            : *|
|* :10| await usrmngr.call("logs.export", { path: "D:\\Security.evtx" });   : *|
|* :11|                                                                     : *|
|* :                                                                        : *|
|* '........................................................................' *|
\******************************************************************************/

#ifndef LOGS_H
#define LOGS_H 202612 /* VERSION */

/* **************************** [v] INCLUDES [v] **************************** */
#include "COMMON.H"
/******* """"""""""
 * typedef struct S_JSON	S_JSON;
 * static void				JSON_INIT(S_JSON *);
 * static void				JSON_FREE(S_JSON *);
 * static void				JSON_RAW(S_JSON *, const char *);
 * static void				JSON_OBJECT_BEGIN(S_JSON *);
 * static void				JSON_OBJECT_END(S_JSON *);
 * static void				JSON_ARRAY_BEGIN(S_JSON *);
 * static void				JSON_ARRAY_END(S_JSON *);
 * static void				JSON_KEY(S_JSON *, const char *);
 * static void				JSON_STRING(S_JSON *, const char *);
 * static void				JSON_WSTRING(S_JSON *, const WCHAR *);
 * static void				JSON_INT(S_JSON *, long long);
 * static void				JSON_BOOL(S_JSON *, int);
 * static const char		*JSON_TEXT(S_JSON *);
 * static int				FAIL(char *, size_t, const char *, DWORD);
 * static int				FAIL_TEXT(char *, size_t, const char *);
 * static const char		*ARG_STRING(wv_value *, const char *);
 * static WCHAR				*ARG_WIDE(wv_value *, const char *);
 * static int				ARG_HAS(wv_value *, const char *);
 * static int				ARG_BOOL(wv_value *, const char *, int);
 * static long				ARG_INT(wv_value *, const char *, long);
 * static int				PROCESS_IS_ELEVATED(void);
 * static const char		*TEXT_OR(const char *, const char *);
 * static const WCHAR		*WTEXT_OR(const WCHAR *, const WCHAR *);
 * static char				*WIDE_TO_UTF8(const WCHAR *);
 * static WCHAR				*UTF8_TO_WIDE(const char *);
 * static void				ERROR_TEXT(DWORD, char *, size_t);
 */
#include <lm.h>
/******* """"""
 * NET_API_STATUS	NetShareEnum(
 * 	LMSTR, DWORD, LPBYTE *, DWORD, LPDWORD, LPDWORD, LPDWORD
 * );
 */
#include <aclapi.h>
/******* """"""""""
 * DWORD	GetNamedSecurityInfoW(
 * 	LPCWSTR,
 * 	SE_OBJECT_TYPE,
 * 	SECURITY_INFORMATION,
 * 	PSID *,
 * 	PSID *,
 * 	PACL *,
 * 	PACL *,
 * 	PSECURITY_DESCRIPTOR *
 * );
 * DWORD	SetNamedSecurityInfoW(
 * 	LPWSTR, SE_OBJECT_TYPE, SECURITY_INFORMATION, PSID, PSID, PACL, PACL
 * );
 */
#include <sddl.h>
/******* """"""""
 * BOOL	ConvertStringSecurityDescriptorToSecurityDescriptorW(
 * 	LPCWSTR, DWORD, PSECURITY_DESCRIPTOR *, PULONG
 * );
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* **************************** [v] SETTINGS [v] **************************** */
#ifndef STYPE_MASK /* NOT IN EVERY MINGW */
#define STYPE_MASK 0X000000FF
#endif /* !STYPE_MASK */

/*
# WINDOWS VISTA'S EVENT LOG AND AUDIT POLICY, DEFINED HERE: OLDER MINGW
# HEADERS HIDE winevt.h AND THE AUDIT TYPES BEHIND _WIN32_WINNT, AND THEIR
# IMPORT LIBRARIES MAY NOT HAVE THE FUNCTIONS. THEY ARE ALL CALLED THROUGH
# GetProcAddress, SO THE EXE STILL STARTS ON ANY WINDOWS. THE NUMBERS ARE
# THOSE OF winevt.h AND ntsecapi.h.
*/
#define LOCALMACRO__EVT_QUERY_CHANNEL 0X0001 /* LOCALMACRO__EVT_QUERY_CHANNEL */
#define LOCALMACRO__EVT_QUERY_REVERSE 0X0200 /* LOCALMACRO__EVT_QUERY_REVERSE */
#define LOCALMACRO__EVT_RENDER_XML 1 /* LOCALMACRO__EVT_RENDER_XML */
#define LOCALMACRO__EVT_EXPORT_CHANNEL \
	0X0001 /* LOCALMACRO__EVT_EXPORT_CHANNEL */
#define LOCALMACRO__EVT_RETENTION 6 /* EvtChannelLoggingConfig... */
#define LOCALMACRO__EVT_AUTO_BACKUP 7
#define LOCALMACRO__EVT_MAX_SIZE 8
#define LOCALMACRO__EVT_FILE_PATH 9
#define LOCALMACRO__EVT_TYPE_STRING 1 /* EvtVarType... */
#define LOCALMACRO__EVT_TYPE_UINT64 10
#define LOCALMACRO__EVT_TYPE_BOOLEAN 13
#define LOCALMACRO__AUDIT_SUCCESS 1 /* LOCALMACRO__AUDIT_SUCCESS */
#define LOCALMACRO__AUDIT_FAILURE 2 /* POLICY_AUDIT_EVENT_FAILURE */
#define LOCALMACRO__AUDIT_NONE 4 /* POLICY_AUDIT_EVENT_NONE */

typedef HANDLE T_EVT; /* T_EVT */

/* S_EVT_VALUE: ONE VALUE, ITS COUNT AND ITS TYPE */
typedef struct S_EVT_VALUE
{
	union
	{
		BOOL		BOOLEAN_VALUE;
		ULONGLONG	NUMBER;
		LPCWSTR		TEXT;
	}	DATA;
	DWORD	COUNT;
	DWORD	TYPE;
}	S_EVT_VALUE;

/* AUDIT_POLICY_INFORMATION */
typedef struct S_AUDIT
{
	GUID	SUBCATEGORY;
	ULONG	FLAGS;
	GUID	CATEGORY;
}	S_AUDIT;

#define LOCALMACRO__LOGS_KEY L"SOFTWARE\\Maximum Tension\\USRMNGR\\Logs"
#define LOCALMACRO__LOGS_LINE 8192

/* ONE AUDIT ENTRY ON A SHARED FOLDER, FOR EVERYONE, ITS SUCCESSES ONLY */
#define LOCALMACRO__MASK_CHANGES 0X000D0046 /* DELETE, WRITE, ACL, OWNER */
#define LOCALMACRO__MASK_OPENS 0X000D0047 /* THE SAME AND READ */

typedef struct S_LOGS
{
	int		ACTIONS; /* USRMNGR'S OWN LOG */
	int		MAX_MB; /* OF USRMNGR.log BEFORE IT BECOMES USRMNGR.old.log */
	int		FILES; /* 0 OFF, 1 CHANGES AND DELETES, 2 ALSO OPENED FILES */
	WCHAR	FOLDER[MAX_PATH];
}	S_LOGS;

static void
	LOCALFUNCTION__LOGS_DEFAULT_FOLDER(WCHAR *FOLDER)
{
	if (
		ExpandEnvironmentStringsW(
			L"%ProgramData%\\USRMNGR\\Logs", FOLDER, MAX_PATH
		) == 0
	)
		lstrcpyW(FOLDER, L"C:\\ProgramData\\USRMNGR\\Logs");
}

/* HKLM, THE SAME FOR EVERY USER. A MISSING VALUE IS ITS DEFAULT */
static void
	LOCALFUNCTION__LOGS_LOAD(S_LOGS *LOGS)
{
	HKEY	KEY;
	DWORD	VALUE;
	DWORD	SIZE;
	DWORD	TYPE;

	LOGS->ACTIONS = 1;
	LOGS->MAX_MB = 10;
	LOGS->FILES = 0;
	LOCALFUNCTION__LOGS_DEFAULT_FOLDER(LOGS->FOLDER);

	if (
		RegOpenKeyExW(
			HKEY_LOCAL_MACHINE,
			LOCALMACRO__LOGS_KEY,
			0,
			KEY_READ | KEY_WOW64_64KEY,
			&KEY
		) != ERROR_SUCCESS
	)
		return ;

	SIZE = sizeof(VALUE);

	if (
		RegQueryValueExW(
			KEY, L"Actions", NULL, &TYPE, (BYTE *)&VALUE, &SIZE
		) == ERROR_SUCCESS
	)
		LOGS->ACTIONS = (VALUE != 0);

	SIZE = sizeof(VALUE);

	if (
		(
			RegQueryValueExW(
				KEY, L"MaxMB", NULL, &TYPE, (BYTE *)&VALUE, &SIZE
			) == ERROR_SUCCESS
		) &&
		(VALUE >= 1) &&
		(VALUE <= 1024)
	)
		LOGS->MAX_MB = (int)VALUE;

	SIZE = sizeof(VALUE);

	if (
		(
			RegQueryValueExW(
				KEY, L"Files", NULL, &TYPE, (BYTE *)&VALUE, &SIZE
			) == ERROR_SUCCESS
		) &&
		(VALUE <= 2)
	)
		LOGS->FILES = (int)VALUE;

	SIZE = sizeof(LOGS->FOLDER) - sizeof(WCHAR);

	if (
		(
			RegQueryValueExW(
				KEY, L"Folder", NULL, &TYPE, (BYTE *)LOGS->FOLDER, &SIZE
			) != ERROR_SUCCESS
		) ||
		(TYPE != REG_SZ) ||
		(SIZE < 6)
	)
		LOCALFUNCTION__LOGS_DEFAULT_FOLDER(LOGS->FOLDER);
	else
		LOGS->FOLDER[SIZE / sizeof(WCHAR)] = L'\0';

	RegCloseKey(KEY);
}

static LONG
	LOCALFUNCTION__LOGS_SAVE(const S_LOGS *LOGS)
{
	HKEY	KEY;
	DWORD	VALUE;
	LONG	STATUS;

	STATUS = RegCreateKeyExW(
		HKEY_LOCAL_MACHINE,
		LOCALMACRO__LOGS_KEY,
		0,
		NULL,
		0,
		KEY_SET_VALUE | KEY_WOW64_64KEY,
		NULL,
		&KEY,
		NULL
	);

	if (STATUS != ERROR_SUCCESS)
		return (STATUS);

	VALUE = (DWORD)LOGS->ACTIONS;
	RegSetValueExW(
		KEY,
		L"Actions",
		0,
		REG_DWORD,
		(BYTE *)&VALUE,
		sizeof(VALUE)
	);
	VALUE = (DWORD)LOGS->MAX_MB;
	RegSetValueExW(KEY, L"MaxMB", 0, REG_DWORD, (BYTE *)&VALUE, sizeof(VALUE));
	VALUE = (DWORD)LOGS->FILES;
	RegSetValueExW(KEY, L"Files", 0, REG_DWORD, (BYTE *)&VALUE, sizeof(VALUE));
	STATUS = RegSetValueExW(
		KEY,
		L"Folder",
		0,
		REG_SZ,
		(BYTE *)LOGS->FOLDER,
		(DWORD)((lstrlenW(LOGS->FOLDER) + 1) * sizeof(WCHAR))
	);
	RegCloseKey(KEY);
	return (STATUS);
}

/* "PC\user" OF THIS PROCESS (THE HELPER: THE ADMINISTRATOR WHO STARTED IT) */
static void
	LOGS_ME(WCHAR *DEST, DWORD SIZE)
{
	WCHAR			USER[256];
	WCHAR			DOMAIN_NAME[256];
	BYTE			BUFFER[256];
	HANDLE			TOKEN;
	DWORD			LENGTH;
	DWORD			USER_SIZE;
	DWORD			DOMAIN_SIZE;
	SID_NAME_USE	USE;

	lstrcpynW(DEST, L"?", (int)SIZE);

	if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &TOKEN))
		return ;

	USER_SIZE = 256;
	DOMAIN_SIZE = 256;
	LENGTH = 0;

	if (!GetTokenInformation(TOKEN, TokenUser, BUFFER, sizeof(BUFFER), &LENGTH))
		LENGTH = 0;

	if (
		(LENGTH > 0) &&
		LookupAccountSidW(
			NULL,
			((TOKEN_USER *)BUFFER)->User.Sid,
			USER,
			&USER_SIZE,
			DOMAIN_NAME,
			&DOMAIN_SIZE,
			&USE
		)
	)
		_snwprintf(DEST, SIZE, L"%s\\%s", DOMAIN_NAME, USER);

	DEST[SIZE - 1] = L'\0';
	CloseHandle(TOKEN);
}
/* **************************** [^] SETTINGS [^] **************************** */

/* ************************ [v] THE IGNORE LIST [v] ************************* */
/*
# ACCOUNTS, FOLDERS, COMPUTERS AND KINDS OF EVENTS WHOSE ENTRIES ARE NEVER
# SHOWN AND NEVER WRITTEN INTO USRMNGR.log. "Ignore" (REG_MULTI_SZ) IN THE
# LOGS KEY, ONE "w:ACCOUNT", "p:FOLDER", "c:COMPUTER" OR "e:EVENT" A LINE. AN
# IGNORED FOLDER IS ALSO CUT OFF FROM THE AUDIT ENTRY ABOVE IT, SO WINDOWS
# STOPS RECORDING IT. AN EVENT IS "ID", "ID:CODE" (ITS SubStatus, OR Status
# WITHOUT ONE: WHY A SIGN-IN FAILED) AND "@COMPUTER" AT THE END FOR ONLY
# THAT COMPUTER'S: "4625:0xc0000064@DESKTOP-E20DR3F".
*/
#define LOCALMACRO__IGNORE_MAX 200

typedef struct S_IGNORE
{
	char	KIND; /* 'w' AN ACCOUNT, 'p' A FOLDER, 'c' A COMPUTER, 'e' EVENT */
	WCHAR	VALUE[MAX_PATH];
}	S_IGNORE;

typedef struct S_IGNORES
{
	int			COUNT;
	S_IGNORE	ITEMS[LOCALMACRO__IGNORE_MAX];
}	S_IGNORES;

/* "who" -> 'w', "path" -> 'p', "pc" -> 'c', "event" -> 'e'; ELSE 0 */
static char
	LOCALFUNCTION__IGNORE_KIND(const char *NAME)
{
	if (NAME == NULL)
		return (0);

	if (strcmp(NAME, "who") == 0)
		return ('w');

	if (strcmp(NAME, "path") == 0)
		return ('p');

	if (strcmp(NAME, "pc") == 0)
		return ('c');

	if (strcmp(NAME, "event") == 0)
		return ('e');

	return (0);
}

static const char *
	LOCALFUNCTION__IGNORE_NAME(char KIND)
{
	if (KIND == 'w')
		return ("who");

	if (KIND == 'p')
		return ("path");

	if (KIND == 'e')
		return ("event");

	return ("pc");
}

/* A NEW LIST (free() IT), EMPTY WHEN THERE IS NONE. NULL = OUT OF MEMORY */
static S_IGNORES *
	LOCALFUNCTION__IGNORE_LOAD(void)
{
	S_IGNORES	*LIST;
	WCHAR		*TEXT;
	WCHAR		*AT;
	HKEY		KEY;
	DWORD		SIZE;
	DWORD		TYPE;

	LIST = (S_IGNORES *)calloc(1, sizeof(S_IGNORES));

	if (
		(LIST == NULL) ||
		(
			RegOpenKeyExW(
				HKEY_LOCAL_MACHINE,
				LOCALMACRO__LOGS_KEY,
				0,
				KEY_READ | KEY_WOW64_64KEY,
				&KEY
			) != ERROR_SUCCESS
		)
	)
		return (LIST);

	SIZE = 0;
	TEXT = NULL;

	if (
		(
			RegQueryValueExW(
				KEY, L"Ignore", NULL, &TYPE, NULL, &SIZE
			) == ERROR_SUCCESS
		) &&
		(TYPE == REG_MULTI_SZ) &&
		(SIZE > 0)
	)
		TEXT = (WCHAR *)calloc(1, SIZE + 2 * sizeof(WCHAR));

	if (
		(TEXT != NULL) &&
		(
			RegQueryValueExW(
				KEY, L"Ignore", NULL, &TYPE, (BYTE *)TEXT, &SIZE
			) == ERROR_SUCCESS
		)
	)
	{
		for (AT = TEXT;
			 (*AT != L'\0') && (LIST->COUNT < LOCALMACRO__IGNORE_MAX);
			 AT += lstrlenW(AT) + 1)
		{
			if (
				(lstrlenW(AT) < 3) ||
				(AT[1] != L':') ||
				(
					(AT[0] != L'w') &&
					(AT[0] != L'p') &&
					(AT[0] != L'c') &&
					(AT[0] != L'e')
				)
			)
				continue ;

			LIST->ITEMS[LIST->COUNT].KIND = (char)AT[0];
			lstrcpynW(LIST->ITEMS[LIST->COUNT].VALUE, AT + 2, MAX_PATH);
			LIST->COUNT++;
		}
	}

	free(TEXT);
	RegCloseKey(KEY);
	return (LIST);
}

static LONG
	LOCALFUNCTION__IGNORE_SAVE(const S_IGNORES *LIST)
{
	WCHAR	*TEXT;
	WCHAR	*AT;
	HKEY	KEY;
	LONG	STATUS;
	int		INDEX;

	TEXT = (WCHAR *)
		calloc((size_t)LIST->COUNT * (MAX_PATH + 3) + 2, sizeof(WCHAR));

	if (TEXT == NULL)
		return (ERROR_NOT_ENOUGH_MEMORY);

	AT = TEXT;

	for (INDEX = 0; INDEX < LIST->COUNT; INDEX++)
		AT += wsprintfW(
				  AT,
				  L"%c:%s",
				  LIST->ITEMS[INDEX].KIND,
				  LIST->ITEMS[INDEX].VALUE
			  ) +
			1;

	*AT++ = L'\0';
	STATUS = RegCreateKeyExW(
		HKEY_LOCAL_MACHINE,
		LOCALMACRO__LOGS_KEY,
		0,
		NULL,
		0,
		KEY_SET_VALUE | KEY_WOW64_64KEY,
		NULL,
		&KEY,
		NULL
	);

	if (STATUS == ERROR_SUCCESS)
	{
		STATUS = RegSetValueExW(
			KEY,
			L"Ignore",
			0,
			REG_MULTI_SZ,
			(BYTE *)TEXT,
			(DWORD)((AT - TEXT) * sizeof(WCHAR))
		);
		RegCloseKey(KEY);
	}

	free(TEXT);
	return (STATUS);
}

/*
# 1 WHEN TEXT IS IGNORED AS THIS KIND. AN ACCOUNT MATCHES "PC\NAME" AND
# "NAME" WITHOUT CASE; A FOLDER MATCHES ITSELF AND EVERYTHING IN IT.
*/
static int
	LOCALFUNCTION__IGNORE_TEXT(
		const S_IGNORES *LIST,
		char KIND,
		const WCHAR *TEXT
	)
{
	const WCHAR	*RULE;
	const WCHAR	*NAME;
	int			LENGTH;
	int			INDEX;

	if ((LIST == NULL) || (TEXT == NULL) || (TEXT[0] == L'\0'))
		return (0);

	NAME = wcsrchr(TEXT, L'\\');

	for (INDEX = 0; INDEX < LIST->COUNT; INDEX++)
	{
		RULE = LIST->ITEMS[INDEX].VALUE;

		if (LIST->ITEMS[INDEX].KIND != KIND)
			continue ;

		if ((KIND != 'p') && (lstrcmpiW(RULE, TEXT) == 0))
			return (1);

		if (
			(KIND == 'w') &&
			(NAME != NULL) &&
			(wcschr(RULE, L'\\') == NULL) &&
			(lstrcmpiW(RULE, NAME + 1) == 0)
		)
			return (1);

		LENGTH = lstrlenW(RULE);

		if (
			(KIND != 'p') ||
			(LENGTH == 0) ||
			(_wcsnicmp(TEXT, RULE, (size_t)LENGTH) != 0)
		)
			continue ;

		/* THE FOLDER ITSELF, OR SOMETHING IN IT ("D:\A" IS NOT "D:\AB") */
		if ((TEXT[LENGTH] == L'\0') || (TEXT[LENGTH] == L'\\'))
			return (1);

		if (RULE[LENGTH - 1] == L'\\')
			return (1);
	}

	return (0);
}

/* THE SAME FOR A UTF-8 STRING OF A PARSED ROW ("\??\D:\X" -> "D:\X") */
static int
	LOCALFUNCTION__IGNORE_VALUE(
		const S_IGNORES *LIST,
		char KIND,
		wv_value *VALUE
	)
{
	WCHAR	*WIDE;
	WCHAR	*AT;
	int		FOUND;

	if (wv_string(VALUE) == NULL)
		return (0);

	WIDE = UTF8_TO_WIDE(wv_string(VALUE));
	AT = WIDE;

	if ((AT != NULL) && (wcsncmp(AT, L"\\??\\", 4) == 0))
		AT += 4;

	FOUND = LOCALFUNCTION__IGNORE_TEXT(LIST, KIND, AT);
	free(WIDE);
	return (FOUND);
}

/* "DOMAIN\NAME" OF TWO FIELDS OF AN EVENT'S DATA, CHECKED AS AN ACCOUNT */
static int
	LOCALFUNCTION__IGNORE_ACCOUNT(
		const S_IGNORES *LIST,
		wv_value *DATA,
		const char *DOMAIN_KEY,
		const char *NAME_KEY
	)
{
	const char	*DOMAIN_NAME;
	const char	*NAME;
	char		*TEXT;
	WCHAR		*WIDE;
	int			FOUND;

	DOMAIN_NAME = wv_string(wv_get(DATA, DOMAIN_KEY));
	NAME = wv_string(wv_get(DATA, NAME_KEY));

	if ((NAME == NULL) || (NAME[0] == '\0'))
		return (0);

	TEXT = (char *)malloc(strlen(NAME) + 2 + strlen(TEXT_OR(DOMAIN_NAME, "")));

	if (TEXT == NULL)
		return (0);

	strcpy(TEXT, NAME);

	if ((DOMAIN_NAME != NULL) && (DOMAIN_NAME[0] != '\0'))
		sprintf(TEXT, "%s\\%s", DOMAIN_NAME, NAME);

	WIDE = UTF8_TO_WIDE(TEXT);
	FOUND = LOCALFUNCTION__IGNORE_TEXT(LIST, 'w', WIDE);
	free(WIDE);
	free(TEXT);
	return (FOUND);
}

/* A LINE OF USRMNGR.log: {"t","pc","by","cmd","what":{"path",...}} */
static int
	LOCALFUNCTION__IGNORE_ENTRY(const S_IGNORES *LIST, wv_value *ENTRY)
{
	return (
		LOCALFUNCTION__IGNORE_VALUE(LIST, 'w', wv_get(ENTRY, "by")) ||
		LOCALFUNCTION__IGNORE_VALUE(LIST, 'c', wv_get(ENTRY, "pc")) ||
		LOCALFUNCTION__IGNORE_VALUE(
			LIST,
			'p',
			wv_get(wv_get(ENTRY, "what"), "path")
		)
	);
}

/* 1 WHEN ONE OF THE COMPUTER FIELDS OF AN EVENT'S DATA IS PC */
static int
	LOCALFUNCTION__IGNORE_FROM(wv_value *DATA, const WCHAR *PC)
{
	static const char *PCS[] = { "FromName",
								 "FromIp",
								 "WorkstationName",
								 "IpAddress",
								 NULL };
	WCHAR	*WIDE;
	int		FOUND;
	int		INDEX;

	FOUND = 0;

	for (INDEX = 0; !FOUND && (PCS[INDEX] != NULL); INDEX++)
	{
		if (wv_string(wv_get(DATA, PCS[INDEX])) == NULL)
			continue ;

		WIDE = UTF8_TO_WIDE(wv_string(wv_get(DATA, PCS[INDEX])));
		FOUND = (WIDE != NULL) && (lstrcmpiW(WIDE, PC) == 0);
		free(WIDE);
	}

	return (FOUND);
}

/*
# A WINDOWS EVENT AGAINST THE "e:" RULES: ITS ID, ITS CODE (SubStatus, OR
# Status WITHOUT ONE; "0x0" IS NONE) AND, WHEN THE RULE NAMES ONE, THE
# COMPUTER. THE PAGE BUILDS THE RULE THE SAME WAY (log_event_rule).
*/
static int
	LOCALFUNCTION__IGNORE_EVENT(const S_IGNORES *LIST, wv_value *ROW)
{
	wv_value	*DATA;
	const char	*CODE;
	WCHAR		ID[48];
	WCHAR		RULE[MAX_PATH];
	WCHAR		*PC;
	WCHAR		*WIDE;
	int			LENGTH;
	int			SAME;
	int			INDEX;

	if (wv_get(ROW, "id") == NULL)
		return (0);

	_snwprintf(ID, 48, L"%d", (int)wv_number(wv_get(ROW, "id")));
	ID[47] = L'\0';
	LENGTH = lstrlenW(ID);
	DATA = wv_get(ROW, "data");
	CODE = wv_string(wv_get(DATA, "SubStatus"));

	if ((CODE == NULL) || (CODE[0] == '\0') || (lstrcmpiA(CODE, "0x0") == 0))
		CODE = wv_string(wv_get(DATA, "Status"));

	if ((CODE != NULL) && (lstrcmpiA(CODE, "0x0") == 0))
		CODE = NULL;

	for (INDEX = 0; INDEX < LIST->COUNT; INDEX++)
	{
		if (LIST->ITEMS[INDEX].KIND != 'e')
			continue ;

		lstrcpynW(RULE, LIST->ITEMS[INDEX].VALUE, MAX_PATH);
		PC = wcschr(RULE, L'@');

		if (PC != NULL)
			*PC++ = L'\0';

		if (
			(_wcsnicmp(RULE, ID, (size_t)LENGTH) != 0) ||
			((RULE[LENGTH] != L'\0') && (RULE[LENGTH] != L':'))
		)
			continue ;

		if (RULE[LENGTH] == L':')
		{
			if (CODE == NULL)
				continue ;

			WIDE = UTF8_TO_WIDE(CODE);
			SAME = (WIDE != NULL) && (lstrcmpiW(WIDE, RULE + LENGTH + 1) == 0);
			free(WIDE);

			if (!SAME)
				continue ;
		}

		if ((PC == NULL) || LOCALFUNCTION__IGNORE_FROM(DATA, PC))
			return (1);
	}

	return (0);
}

/* A ROW OF logs.read, AS JSON TEXT: 1 = IGNORED */
static int
	LOCALFUNCTION__IGNORE_ROW(const S_IGNORES *LIST, const char *JSON)
{
	static const char	*PATHS[] = { "ObjectName", "ShareLocalPath", NULL };
	static const char *PCS[] = { "FromName",
								 "FromIp",
								 "WorkstationName",
								 "IpAddress",
								 NULL };
	wv_value	*ROW;
	wv_value	*DATA;
	int			FOUND;
	int			INDEX;

	if ((LIST == NULL) || (LIST->COUNT == 0))
		return (0);

	ROW = wv_parse(JSON);
	DATA = wv_get(ROW, "data");
	FOUND = LOCALFUNCTION__IGNORE_ENTRY(LIST, wv_get(ROW, "entry")) ||
		LOCALFUNCTION__IGNORE_EVENT(LIST, ROW) ||
		LOCALFUNCTION__IGNORE_ACCOUNT(
				LIST,
				DATA,
				"SubjectDomainName",
				"SubjectUserName"
		) ||
		LOCALFUNCTION__IGNORE_ACCOUNT(
				LIST,
				DATA,
				"TargetDomainName",
				"TargetUserName"
		);

	for (INDEX = 0; !FOUND && (PATHS[INDEX] != NULL); INDEX++)
		FOUND =
			LOCALFUNCTION__IGNORE_VALUE(LIST, 'p', wv_get(DATA, PATHS[INDEX]));

	for (INDEX = 0; !FOUND && (PCS[INDEX] != NULL); INDEX++)
		FOUND =
			LOCALFUNCTION__IGNORE_VALUE(LIST, 'c', wv_get(DATA, PCS[INDEX]));

	wv_free(ROW);
	return (FOUND);
}

/* ************************ [^] THE IGNORE LIST [^] ************************* */

/* *********************** [v] USRMNGR'S OWN LOG [v] ************************ */
/* A FOLDER AND THE FOLDERS ABOVE IT; SA ONLY FOR THE LAST ONE */
static void
	LOCALFUNCTION__LOGS_MAKE_FOLDER(
		const WCHAR *FOLDER,
		SECURITY_ATTRIBUTES *SA
	)
{
	WCHAR	PART[MAX_PATH];
	int		AT;

	if (lstrlenW(FOLDER) >= MAX_PATH)
		return ;

	for (AT = 3; FOLDER[AT] != L'\0'; AT++)
	{
		if (FOLDER[AT] != L'\\')
			continue ;

		lstrcpynW(PART, FOLDER, AT + 1);
		CreateDirectoryW(PART, NULL);
	}

	CreateDirectoryW(FOLDER, SA);
}

/* ONLY ADMINISTRATORS AND SYSTEM WRITE THERE; USERS CAN READ IT */
#define LOCALMACRO__LOGS_SDDL \
	L"D:PAI(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)(A;OICI;0x1200a9;;;BU)"

static void
	LOCALFUNCTION__LOGS_FOLDER(const WCHAR *FOLDER)
{
	PSECURITY_DESCRIPTOR	SD;
	SECURITY_ATTRIBUTES		SA;

	if (GetFileAttributesW(FOLDER) != INVALID_FILE_ATTRIBUTES)
		return ;

	SD = NULL;
	ConvertStringSecurityDescriptorToSecurityDescriptorW(
		LOCALMACRO__LOGS_SDDL,
		SDDL_REVISION_1,
		&SD,
		NULL
	);
	SA.nLength = sizeof(SA);
	SA.lpSecurityDescriptor = SD;
	SA.bInheritHandle = FALSE;
	LOCALFUNCTION__LOGS_MAKE_FOLDER(FOLDER, &SA);

	if (SD != NULL)
		LocalFree(SD);
}

/* THE COMMANDS THAT ONLY READ OR OPEN SOMETHING: NOT WORTH A LINE */
static int
	LOGS_IS_CHANGE(const char *NAME)
{
	static const char *READS[] = { "sys.info",
								   "acl.get",
								   "here.mail.open",
								   "here.mail.close",
								   "here.printers.remote",
								   "here.printers.window",
								   "here.file.save",
								   "here.open.folder",
								   "logs.read",
								   "logs.settings",
								   "logs.add",
								   "logs.export",
								   "computer.info",
								   "computer.smb1",
								   NULL };
	size_t	LENGTH;
	int		INDEX;

	if (NAME == NULL)
		return (0);

	LENGTH = strlen(NAME);

	if ((LENGTH > 5) && (strcmp(NAME + LENGTH - 5, ".list") == 0))
		return (0);

	for (INDEX = 0; READS[INDEX] != NULL; INDEX++)
		if (strcmp(NAME, READS[INDEX]) == 0)
			return (0);

	return (1);
}

/* THE ARGUMENTS WORTH KEEPING: NAMES AND PLACES, NEVER A PASSWORD */
static void
	LOCALFUNCTION__LOGS_WHAT(S_JSON *JSON, wv_value *ARGS)
{
	static const char *KEYS[] = {
		"name",        "full_name",   "path",     "share",        "server",
		"remote",      "target",      "computer", "user",         "email",
		"app",         "host",        "queue",    "driver",       "local",
		"folder",      "id",          "what",     "how",          "rights",
		"sid",         "account",     "kind",     "in_server",    "out_server",
		"inf",         "enabled",     "admin",    "files",        "value",
		"remove",      "description", "owner",    "organization", "caption",
		"nla",         "dhcp",        "address",  "zone",         "smb1_client",
		"smb1_server", NULL
	};
	wv_value	*VALUE;
	char		TEXT[256];
	int			INDEX;

	JSON_OBJECT_BEGIN(JSON);

	for (INDEX = 0; KEYS[INDEX] != NULL; INDEX++)
	{
		VALUE = wv_get(ARGS, KEYS[INDEX]);

		if (VALUE == NULL)
			continue ;

		if (wv_type_of(VALUE) == WV_STRING)
		{
			snprintf(TEXT, sizeof(TEXT), "%s", wv_string(VALUE));
			JSON_KEY(JSON, KEYS[INDEX]);
			JSON_STRING(JSON, TEXT);
		}
		else if (wv_type_of(VALUE) == WV_NUMBER)
		{
			JSON_KEY(JSON, KEYS[INDEX]);
			JSON_INT(JSON, (long long)wv_number(VALUE));
		}
		else if (wv_type_of(VALUE) == WV_BOOL)
		{
			JSON_KEY(JSON, KEYS[INDEX]);
			JSON_BOOL(JSON, wv_bool(VALUE));
		}
	}

	JSON_OBJECT_END(JSON);
}

static long long
	LOCALFUNCTION__LOGS_NOW_MS(void)
{
	FILETIME		NOW;
	ULARGE_INTEGER	VALUE;

	GetSystemTimeAsFileTime(&NOW);
	VALUE.LowPart = NOW.dwLowDateTime;
	VALUE.HighPart = NOW.dwHighDateTime;
	return ((long long)((VALUE.QuadPart - 116444736000000000ULL) / 10000ULL));
}

/* WHO DID IT OR THE FOLDER IT WAS ON IS IGNORED: NO LINE */
static int
	LOCALFUNCTION__LOGS_ACTION_IGNORED(wv_value *ARGS, const char *BY)
{
	S_IGNORES	*LIST;
	WCHAR		ME[512];
	WCHAR		*WIDE;
	int			FOUND;

	LIST = LOCALFUNCTION__IGNORE_LOAD();

	if ((LIST == NULL) || (LIST->COUNT == 0))
	{
		free(LIST);
		return (0);
	}

	LOGS_ME(ME, 512);
	WIDE = NULL;

	if ((BY != NULL) && (BY[0] != '\0'))
		WIDE = UTF8_TO_WIDE(BY);

	FOUND = LOCALFUNCTION__IGNORE_TEXT(LIST, 'w', WTEXT_OR(WIDE, ME)) ||
		LOCALFUNCTION__IGNORE_VALUE(LIST, 'p', wv_get(ARGS, "path"));
	free(WIDE);
	free(LIST);
	return (FOUND);
}

/*
# ONE LINE IN USRMNGR.log: {"t":MS,"pc":..,"by":..,"cmd":..,"what":{..}}.
# BY IS NULL FOR THIS PROCESS'S OWN USER. NOTHING WHEN THE LOG IS OFF.
*/
static void
	LOGS_ACTION(const char *CMD, wv_value *ARGS, const char *BY)
{
	S_LOGS	LOGS;
	S_JSON	LINE;
	WCHAR	PATH[MAX_PATH + 32];
	WCHAR	OLD[MAX_PATH + 32];
	WCHAR	ME[512];
	WCHAR	PC[MAX_COMPUTERNAME_LENGTH + 1];
	HANDLE	FILE;
	DWORD	SIZE;
	DWORD	DONE;

	LOCALFUNCTION__LOGS_LOAD(&LOGS);

	if (!LOGS.ACTIONS || (CMD == NULL))
		return ;

	if (LOCALFUNCTION__LOGS_ACTION_IGNORED(ARGS, BY))
		return ;

	LOCALFUNCTION__LOGS_FOLDER(LOGS.FOLDER);
	_snwprintf(PATH, MAX_PATH + 32, L"%s\\USRMNGR.log", LOGS.FOLDER);
	_snwprintf(OLD, MAX_PATH + 32, L"%s\\USRMNGR.old.log", LOGS.FOLDER);
	PATH[MAX_PATH + 31] = L'\0';
	OLD[MAX_PATH + 31] = L'\0';
	SIZE = MAX_COMPUTERNAME_LENGTH + 1;

	if (!GetComputerNameW(PC, &SIZE))
		PC[0] = L'\0';

	LOGS_ME(ME, 512);
	JSON_INIT(&LINE);
	JSON_OBJECT_BEGIN(&LINE);
	JSON_KEY(&LINE, "t");
	JSON_INT(&LINE, LOCALFUNCTION__LOGS_NOW_MS());
	JSON_KEY(&LINE, "pc");
	JSON_WSTRING(&LINE, PC);
	JSON_KEY(&LINE, "by");

	if ((BY != NULL) && (BY[0] != '\0'))
		JSON_STRING(&LINE, BY);
	else
		JSON_WSTRING(&LINE, ME);

	JSON_KEY(&LINE, "cmd");
	JSON_STRING(&LINE, CMD);
	JSON_KEY(&LINE, "what");
	LOCALFUNCTION__LOGS_WHAT(&LINE, ARGS);
	JSON_OBJECT_END(&LINE);
	FILE = CreateFileW(
		PATH,
		FILE_APPEND_DATA | FILE_READ_ATTRIBUTES,
		FILE_SHARE_READ,
		NULL,
		OPEN_ALWAYS,
		FILE_ATTRIBUTE_NORMAL,
		NULL
	);

	if (
		(FILE != INVALID_HANDLE_VALUE) &&
		(GetFileSize(FILE, NULL) > (DWORD)LOGS.MAX_MB * 1024 * 1024)
	)
	{
		CloseHandle(FILE);
		MoveFileExW(PATH, OLD, MOVEFILE_REPLACE_EXISTING);
		FILE = CreateFileW(
			PATH,
			FILE_APPEND_DATA,
			FILE_SHARE_READ,
			NULL,
			OPEN_ALWAYS,
			FILE_ATTRIBUTE_NORMAL,
			NULL
		);
	}

	if (FILE != INVALID_HANDLE_VALUE)
	{
		WriteFile(
			FILE,
			JSON_TEXT(&LINE),
			(DWORD)strlen(JSON_TEXT(&LINE)),
			&DONE,
			NULL
		);
		WriteFile(FILE, "\r\n", 2, &DONE, NULL);
		CloseHandle(FILE);
	}

	JSON_FREE(&LINE);
}
/* *********************** [^] USRMNGR'S OWN LOG [^] ************************ */

/* ********************* [v] WINDOWS' AUDIT POLICY [v] ********************** */
/* THE SUBCATEGORIES (ntsecapi.h's Audit_* GUIDs, DEFINED HERE FOR MINGW) */
static const GUID G_AUDIT_LOGON = {
	0X0CCE9215,
	0X69AE,
	0X11D9,
	{ 0XBE, 0XD3, 0X50, 0X50, 0X54, 0X50, 0X30, 0X30 }
};
static const GUID G_AUDIT_LOGOFF = {
	0X0CCE9216,
	0X69AE,
	0X11D9,
	{ 0XBE, 0XD3, 0X50, 0X50, 0X54, 0X50, 0X30, 0X30 }
};
static const GUID G_AUDIT_LOCKOUT = {
	0X0CCE9217,
	0X69AE,
	0X11D9,
	{ 0XBE, 0XD3, 0X50, 0X50, 0X54, 0X50, 0X30, 0X30 }
};
static const GUID G_AUDIT_FILES = {
	0X0CCE921D,
	0X69AE,
	0X11D9,
	{ 0XBE, 0XD3, 0X50, 0X50, 0X54, 0X50, 0X30, 0X30 }
};
static const GUID G_AUDIT_SHARES = {
	0X0CCE9224,
	0X69AE,
	0X11D9,
	{ 0XBE, 0XD3, 0X50, 0X50, 0X54, 0X50, 0X30, 0X30 }
};
static const GUID G_AUDIT_USERS = {
	0X0CCE9235,
	0X69AE,
	0X11D9,
	{ 0XBE, 0XD3, 0X50, 0X50, 0X54, 0X50, 0X30, 0X30 }
};
static const GUID G_AUDIT_GROUPS = {
	0X0CCE9237,
	0X69AE,
	0X11D9,
	{ 0XBE, 0XD3, 0X50, 0X50, 0X54, 0X50, 0X30, 0X30 }
};

#define LOCALMACRO__AUDIT_YES \
	(LOCALMACRO__AUDIT_SUCCESS | LOCALMACRO__AUDIT_FAILURE)

typedef BOOLEAN WINAPI F_AUDIT_SET(const S_AUDIT *, ULONG);
typedef BOOLEAN WINAPI F_AUDIT_QUERY(const GUID *, ULONG, S_AUDIT **);
typedef VOID WINAPI F_AUDIT_FREE(PVOID);

/* advapi32.dll'S AUDIT FUNCTIONS (WINDOWS VISTA AND LATER). 0 = NOT THERE */
static int
	LOCALFUNCTION__AUDIT_LOAD(
		F_AUDIT_SET **SET,
		F_AUDIT_QUERY **QUERY,
		F_AUDIT_FREE **RELEASE
	)
{
	HMODULE	DLL;

	DLL = GetModuleHandleW(L"advapi32.dll");

	if (DLL == NULL)
		DLL = LoadLibraryW(L"advapi32.dll");

	if (DLL == NULL)
		return (0);

	*SET = (F_AUDIT_SET *)(void (*)(void)
	)GetProcAddress(DLL, "AuditSetSystemPolicy");
	*QUERY = (F_AUDIT_QUERY *)(void (*)(void)
	)GetProcAddress(DLL, "AuditQuerySystemPolicy");
	*RELEASE = (F_AUDIT_FREE *)(void (*)(void))GetProcAddress(DLL, "AuditFree");
	return ((*SET != NULL) && (*QUERY != NULL) && (*RELEASE != NULL));
}

/* 1 WHEN WINDOWS RECORDS THE SUCCESSES OF THIS SUBCATEGORY NOW */
static int
	LOCALFUNCTION__AUDIT_ON(const GUID *WHICH)
{
	F_AUDIT_SET		*SET;
	F_AUDIT_QUERY	*QUERY;
	F_AUDIT_FREE	*RELEASE;
	S_AUDIT			*POLICY;
	int				ON;

	POLICY = NULL;

	if (
		!LOCALFUNCTION__AUDIT_LOAD(&SET, &QUERY, &RELEASE) ||
		!QUERY(WHICH, 1, &POLICY) ||
		(POLICY == NULL)
	)
		return (0);

	ON = ((POLICY->FLAGS & LOCALMACRO__AUDIT_SUCCESS) != 0);
	RELEASE(POLICY);
	return (ON);
}

/*
# SETS ONE SUBCATEGORY. FLAGS 0 = NOTHING RECORDED. "FORCE AUDIT POLICY
# SUBCATEGORY SETTINGS" GOES ON TOO, SO AN OLD CATEGORY POLICY CAN NOT UNDO IT.
*/
static DWORD
	LOCALFUNCTION__AUDIT_SET(const GUID *WHICH, ULONG FLAGS)
{
	F_AUDIT_SET		*SET;
	F_AUDIT_QUERY	*QUERY;
	F_AUDIT_FREE	*RELEASE;
	S_AUDIT			POLICY;
	HKEY			KEY;
	DWORD			ONE;

	if (!LOCALFUNCTION__AUDIT_LOAD(&SET, &QUERY, &RELEASE))
		return (ERROR_PROC_NOT_FOUND);

	memset(&POLICY, 0, sizeof(POLICY));
	POLICY.SUBCATEGORY = *WHICH;
	POLICY.FLAGS = FLAGS;

	if (FLAGS == 0)
		POLICY.FLAGS = LOCALMACRO__AUDIT_NONE;

	if (
		RegOpenKeyExW(
			HKEY_LOCAL_MACHINE,
			L"SYSTEM\\CurrentControlSet\\Control\\Lsa",
			0,
			KEY_SET_VALUE | KEY_WOW64_64KEY,
			&KEY
		) == ERROR_SUCCESS
	)
	{
		ONE = 1;
		RegSetValueExW(
			KEY,
			L"SCENoApplyLegacyAuditPolicy",
			0,
			REG_DWORD,
			(BYTE *)&ONE,
			sizeof(ONE)
		);
		RegCloseKey(KEY);
	}

	if (!SET(&POLICY, 1))
		return (GetLastError());

	return (ERROR_SUCCESS);
}
/* ********************* [^] WINDOWS' AUDIT POLICY [^] ********************** */

/* **************** [v] THE SHARED FOLDERS' AUDIT ENTRY [v] ***************** */
/*
# THE AUDIT ENTRY IS FOR PEOPLE ONLY: SIGNED IN OVER THE NETWORK (NETWORK),
# AT THE PC (INTERACTIVE) OR WITH REMOTE DESKTOP (REMOTE INTERACTIVE).
# SERVICES (SQL SERVER, BACKUPS, ANTIVIRUS) ARE NONE OF THESE, SO WINDOWS DOES
# NOT EVEN WRITE THEIR FILE ACCESSES. THE FIRST VERSION USED EVERYONE (S-1-1-0);
# IT IS STILL KNOWN, TO BE REPLACED.
*/
#define LOCALMACRO__PEOPLE 3
#define LOCALMACRO__RID_REMOTE 14 /* SECURITY_REMOTE_LOGON_RID */

static void
	LOCALFUNCTION__WATCH_SIDS(PSID *PEOPLE, PSID *EVERYONE)
{
	SID_IDENTIFIER_AUTHORITY	NT = { SECURITY_NT_AUTHORITY };
	SID_IDENTIFIER_AUTHORITY	WORLD = { SECURITY_WORLD_SID_AUTHORITY };
	static const DWORD RIDS[LOCALMACRO__PEOPLE] = { SECURITY_NETWORK_RID,
													SECURITY_INTERACTIVE_RID,
													LOCALMACRO__RID_REMOTE };
	int	INDEX;

	for (INDEX = 0; INDEX < LOCALMACRO__PEOPLE; INDEX++)
		if (
			!AllocateAndInitializeSid(
				&NT, 1, RIDS[INDEX], 0, 0, 0, 0, 0, 0, 0, &PEOPLE[INDEX]
			)
		)
			PEOPLE[INDEX] = NULL;

	if (
		!AllocateAndInitializeSid(
			&WORLD, 1, SECURITY_WORLD_RID, 0, 0, 0, 0, 0, 0, 0, EVERYONE
		)
	)
		*EVERYONE = NULL;
}

static void
	LOCALFUNCTION__WATCH_SIDS_FREE(PSID *PEOPLE, PSID EVERYONE)
{
	int	INDEX;

	for (INDEX = 0; INDEX < LOCALMACRO__PEOPLE; INDEX++)
		if (PEOPLE[INDEX] != NULL)
			FreeSid(PEOPLE[INDEX]);

	if (EVERYONE != NULL)
		FreeSid(EVERYONE);
}

/* 0 = NOT OURS, 1 = FOR PEOPLE, 2 = THE OLD ONE FOR EVERYONE */
static int
	LOCALFUNCTION__WATCH_OURS(
		SYSTEM_AUDIT_ACE *ACE,
		PSID *PEOPLE,
		PSID EVERYONE
	)
{
	int	INDEX;

	if (
		(ACE->Header.AceType != SYSTEM_AUDIT_ACE_TYPE) ||
		(
			(ACE->Mask != LOCALMACRO__MASK_CHANGES) &&
			(ACE->Mask != LOCALMACRO__MASK_OPENS)
		)
	)
		return (0);

	if ((EVERYONE != NULL) && EqualSid((PSID)&ACE->SidStart, EVERYONE))
		return (2);

	for (INDEX = 0; INDEX < LOCALMACRO__PEOPLE; INDEX++)
		if (
			(PEOPLE[INDEX] != NULL) &&
			EqualSid((PSID)&ACE->SidStart, PEOPLE[INDEX])
		)
			return (1);

	return (0);
}

/*
# WHICH OF OUR ENTRIES A FOLDER HAS: 0 NONE, 1 CHANGES, 2 ALSO OPENS.
# *OLD = 1 WHEN IT IS STILL THE ONE FOR EVERYONE (SERVICES RECORDED TOO).
*/
static int
	LOCALFUNCTION__WATCH_STATE(PACL SACL, int *OLD)
{
	SYSTEM_AUDIT_ACE	*ACE;
	PSID				PEOPLE[LOCALMACRO__PEOPLE];
	PSID				EVERYONE;
	WORD				INDEX;
	int					KIND;
	int					STATE;

	STATE = 0;
	*OLD = 0;

	if (SACL == NULL)
		return (0);

	LOCALFUNCTION__WATCH_SIDS(PEOPLE, &EVERYONE);

	for (INDEX = 0; INDEX < SACL->AceCount; INDEX++)
	{
		if (!GetAce(SACL, INDEX, (LPVOID *)&ACE))
			continue ;

		KIND = LOCALFUNCTION__WATCH_OURS(ACE, PEOPLE, EVERYONE);

		if (KIND == 0)
			continue ;

		if (KIND == 2)
			*OLD = 1;

		STATE = 1;

		if (ACE->Mask == LOCALMACRO__MASK_OPENS)
			STATE = 2;
	}

	LOCALFUNCTION__WATCH_SIDS_FREE(PEOPLE, EVERYONE);
	return (STATE);
}

/*
# THE JOB'S PROGRESS. THE JOB THREAD WRITES IT, logs.settings READS IT; BOTH
# UNDER G_JOB_LOCK, EXCEPT THE COUNTERS (INTERLOCKED).
*/
typedef struct S_JOB_TASK
{
	struct S_JOB_TASK	*NEXT;
	int					KIND; /* 0, 1, 2 = LOGS_WATCH'S MODE; OR A JOB_ BELOW */
	WCHAR				PATH[MAX_PATH];
}	S_JOB_TASK;

#define LOCALMACRO__JOB_SKIP 3 /* AN IGNORED FOLDER: NOTHING FROM ABOVE */
#define LOCALMACRO__JOB_UNSKIP 4 /* NOT IGNORED ANY MORE */

static CRITICAL_SECTION	G_JOB_LOCK;
static int				G_JOB_READY;
static S_JOB_TASK		*G_JOB_FIRST;
static HANDLE			G_JOB_THREAD;
static int				G_JOB_RUNNING;
static volatile LONG	G_JOB_CANCEL;
static volatile LONG	G_JOB_FILES; /* FILES AND FOLDERS DONE IN THIS RUN */
static volatile LONG	G_JOB_LEFT; /* SHARED FOLDERS LEFT, THE ONE NOW TOO */
static WCHAR			G_JOB_NOW[MAX_PATH];
static WCHAR			G_JOB_FAILED_AT[MAX_PATH];
static DWORD			G_JOB_STATUS; /* THE FIRST ERROR OF THE LAST RUN */

/*
# TreeSetNamedSecurityInfoW (VISTA AND LATER) DOES WHAT SetNamedSecurityInfoW
# DOES, BUT CALLS BACK FOR EVERY FILE: THE PAGE SEES HOW FAR IT IS, AND
# "STOP" CAN STOP IT. OLD HEADERS DO NOT HAVE IT: OWN TYPES, LOADED BY NAME.
*/
#define LOCALMACRO__TREE_SET 1 /* TREE_SEC_INFO_SET */
#define LOCALMACRO__PROG_EVERY 2 /* ProgressInvokeEveryObject */
#define LOCALMACRO__PROG_CANCEL 4 /* ProgressCancelOperation */

typedef VOID F_TREE_PROGRESS(LPWSTR, DWORD, int *, PVOID, PVOID);
typedef DWORD WINAPI F_TREE_SET(
	LPWSTR,
	SE_OBJECT_TYPE,
	SECURITY_INFORMATION,
	PSID,
	PSID,
	PACL,
	PACL,
	DWORD,
	F_TREE_PROGRESS *,
	int,
	PVOID
);

static VOID
	LOCALFUNCTION__JOB_PROGRESS(
		LPWSTR NAME,
		DWORD STATUS,
		int *INVOKE,
		PVOID ARGS,
		PVOID SET
	)
{
	LONG	DONE;

	(void)STATUS;
	(void)ARGS;
	(void)SET;
	DONE = InterlockedIncrement(&G_JOB_FILES);

	if (((DONE & 63) == 1) && (NAME != NULL))
	{
		EnterCriticalSection(&G_JOB_LOCK);
		lstrcpynW(G_JOB_NOW, NAME, MAX_PATH);
		LeaveCriticalSection(&G_JOB_LOCK);
	}

	if (G_JOB_CANCEL)
		*INVOKE = LOCALMACRO__PROG_CANCEL;
}

/* SETS A FOLDER'S AUDIT LIST, AND WINDOWS COPIES IT DOWN TO EVERY FILE */
static DWORD
	LOCALFUNCTION__WATCH_APPLY(
		const WCHAR *PATH,
		SECURITY_INFORMATION WHAT,
		PACL SACL
	)
{
	static F_TREE_SET	*TREE_SET;
	static int			LOADED;
	HMODULE				ADVAPI;

	if (!LOADED)
	{
		LOADED = 1;
		ADVAPI = GetModuleHandleW(L"advapi32.dll");

		if (ADVAPI != NULL)
			TREE_SET = (F_TREE_SET *)(void *)
				GetProcAddress(ADVAPI, "TreeSetNamedSecurityInfoW");
	}

	if (TREE_SET == NULL)
		return (SetNamedSecurityInfoW(
			(LPWSTR)PATH,
			SE_FILE_OBJECT,
			WHAT,
			NULL,
			NULL,
			NULL,
			SACL
		));

	return (TREE_SET(
		(LPWSTR)PATH,
		SE_FILE_OBJECT,
		WHAT,
		NULL,
		NULL,
		NULL,
		SACL,
		LOCALMACRO__TREE_SET,
		&LOCALFUNCTION__JOB_PROGRESS,
		LOCALMACRO__PROG_EVERY,
		NULL
	));
}

/*
# PUTS OUR AUDIT ENTRIES ON A FOLDER (MODE 1 OR 2) OR TAKES THEM OFF (0); THE
# OTHER ENTRIES STAY. WINDOWS COPIES THEM DOWN TO EVERY FILE (NOT INTO AN
# IGNORED FOLDER, WHICH TAKES NOTHING FROM ABOVE), WHICH TAKES A WHILE IN A
# BIG FOLDER: ONLY THE JOB THREAD CALLS IT (LOGS_JOB_ADD).
# NEEDS SeSecurityPrivilege (WORKER_PRIVILEGES).
*/
static DWORD
	LOGS_WATCH(const WCHAR *PATH, int MODE)
{
	PSECURITY_DESCRIPTOR	SD;
	ACL_SIZE_INFORMATION	SIZES;
	SYSTEM_AUDIT_ACE		*ACE;
	PSID					PEOPLE[LOCALMACRO__PEOPLE];
	PSID					EVERYONE;
	PACL					OLD;
	PACL					NEW;
	DWORD					ROOM;
	DWORD					STATUS;
	DWORD					MASK;
	WORD					INDEX;

	SD = NULL;
	OLD = NULL;
	STATUS = GetNamedSecurityInfoW(
		PATH,
		SE_FILE_OBJECT,
		SACL_SECURITY_INFORMATION,
		NULL,
		NULL,
		NULL,
		&OLD,
		&SD
	);

	if (STATUS != ERROR_SUCCESS)
		return (STATUS);

	LOCALFUNCTION__WATCH_SIDS(PEOPLE, &EVERYONE);
	ROOM = sizeof(ACL) + LOCALMACRO__PEOPLE * (sizeof(SYSTEM_AUDIT_ACE) + 64);
	memset(&SIZES, 0, sizeof(SIZES));

	if (
		(OLD != NULL) &&
		GetAclInformation(OLD, &SIZES, sizeof(SIZES), AclSizeInformation)
	)
		ROOM += SIZES.AclBytesInUse;

	NEW = (PACL)malloc(ROOM);
	STATUS = ERROR_NOT_ENOUGH_MEMORY;

	if ((NEW != NULL) && InitializeAcl(NEW, ROOM, ACL_REVISION))
	{
		STATUS = ERROR_SUCCESS;

		for (INDEX = 0; (OLD != NULL) && (INDEX < OLD->AceCount); INDEX++)
		{
			if (
				!GetAce(OLD, INDEX, (LPVOID *)&ACE) ||
				(ACE->Header.AceFlags & INHERITED_ACE) ||
				LOCALFUNCTION__WATCH_OURS(ACE, PEOPLE, EVERYONE)
			)
				continue ; /* OURS: PUT BACK BELOW AS IT IS ASKED NOW */

			AddAce(NEW, ACL_REVISION, MAXDWORD, ACE, ACE->Header.AceSize);
		}

		MASK = LOCALMACRO__MASK_CHANGES;

		if (MODE == 2)
			MASK = LOCALMACRO__MASK_OPENS;

		for (INDEX = 0; (MODE > 0) && (INDEX < LOCALMACRO__PEOPLE) &&
			 (STATUS == ERROR_SUCCESS);
			 INDEX++)
		{
			if (
				(PEOPLE[INDEX] != NULL) &&
				!AddAuditAccessAceEx(
					NEW,
					ACL_REVISION,
					OBJECT_INHERIT_ACE | CONTAINER_INHERIT_ACE,
					MASK,
					PEOPLE[INDEX],
					TRUE,
					FALSE
				)
			)
				STATUS = GetLastError();
		}

		if (STATUS == ERROR_SUCCESS)
			STATUS = LOCALFUNCTION__WATCH_APPLY(
				PATH,
				SACL_SECURITY_INFORMATION,
				NEW
			);
	}

	free(NEW);
	LOCALFUNCTION__WATCH_SIDS_FREE(PEOPLE, EVERYONE);
	LocalFree(SD);
	return (STATUS);
}

/*
# EVERY FOLDER SHARED ON THIS PC (NOT C$, ADMIN$, PRINTERS), ONE AFTER
# ANOTHER: CALLS EACH(PATH, SHARE NAME, DATA). 0 = NetShareEnum FAILED.
*/
typedef void (*T_EACH_SHARE)(const WCHAR *, const WCHAR *, void *);

static int
	LOCALFUNCTION__LOGS_SHARES(T_EACH_SHARE EACH, void *DATA)
{
	SHARE_INFO_2	*SHARES;
	DWORD			READ;
	DWORD			TOTAL;
	DWORD			INDEX;

	SHARES = NULL;

	if (
		NetShareEnum(
			NULL,
			2,
			(LPBYTE *)&SHARES,
			MAX_PREFERRED_LENGTH,
			&READ,
			&TOTAL,
			NULL
		) != NERR_Success
	)
		return (0);

	for (INDEX = 0; INDEX < READ; INDEX++)
		if (
			((SHARES[INDEX].shi2_type & STYPE_MASK) == STYPE_DISKTREE) &&
			!(SHARES[INDEX].shi2_type & STYPE_SPECIAL) &&
			(SHARES[INDEX].shi2_path != NULL) &&
			(SHARES[INDEX].shi2_path[0] != L'\0')
		)
			EACH(SHARES[INDEX].shi2_path, SHARES[INDEX].shi2_netname, DATA);

	NetApiBufferFree(SHARES);
	return (1);
}

typedef struct S_WATCH_JOB
{
	int			MODE;
	int			AGAIN; /* EVERY SHARED FOLDER, EVEN ONE THAT LOOKS DONE */
	DWORD		STATUS; /* THE FIRST ERROR */
	S_JSON		*JSON; /* LISTING ONLY */
	const WCHAR	*PATH; /* ONE SHARED FOLDER ONLY (AN IGNORED ONE, TAKEN BACK) */
}	S_WATCH_JOB;

static void
	LOCALFUNCTION__LOGS_LIST_ONE(
		const WCHAR *PATH,
		const WCHAR *NAME,
		void *DATA
	)
{
	S_WATCH_JOB				*JOB;
	PSECURITY_DESCRIPTOR	SD;
	PACL					SACL;
	int						OLD;

	JOB = (S_WATCH_JOB *)DATA;
	OLD = 0;
	SD = NULL;
	SACL = NULL;
	JSON_OBJECT_BEGIN(JOB->JSON);
	JSON_KEY(JOB->JSON, "share");
	JSON_WSTRING(JOB->JSON, NAME);
	JSON_KEY(JOB->JSON, "path");
	JSON_WSTRING(JOB->JSON, PATH);
	JSON_KEY(JOB->JSON, "watched");

	if (
		GetNamedSecurityInfoW(
			PATH,
			SE_FILE_OBJECT,
			SACL_SECURITY_INFORMATION,
			NULL,
			NULL,
			NULL,
			&SACL,
			&SD
		) == ERROR_SUCCESS
	)
		JSON_INT(JOB->JSON, LOCALFUNCTION__WATCH_STATE(SACL, &OLD));
	else
		JSON_INT(JOB->JSON, -1); /* NOT READABLE */

	JSON_KEY(JOB->JSON, "old"); /* STILL FOR EVERYONE: SERVICES RECORDED */
	JSON_BOOL(JOB->JSON, OLD);
	JSON_OBJECT_END(JOB->JSON);

	if (SD != NULL)
		LocalFree(SD);
}

/*
# AN IGNORED FOLDER TAKES NO AUDIT ENTRY FROM ABOVE: AN EMPTY, PROTECTED
# AUDIT LIST (SACL). UNIGNORED, IT TAKES THEM FROM ABOVE AGAIN.
*/
static DWORD
	LOCALFUNCTION__IGNORE_FOLDER(const WCHAR *PATH, int SKIP)
{
	BYTE	BUFFER[sizeof(ACL) + 16];
	PACL	EMPTY;
	DWORD	FLAGS;
	DWORD	WHAT;

	FLAGS = GetFileAttributesW(PATH);

	if (
		(FLAGS == INVALID_FILE_ATTRIBUTES) ||
		!(FLAGS & FILE_ATTRIBUTE_DIRECTORY) ||
		(wcsncmp(PATH, L"\\\\", 2) == 0)
	)
		return (ERROR_SUCCESS); /* NOT A FOLDER OF THIS PC: ONLY HIDDEN */

	EMPTY = (PACL)BUFFER;

	if (!InitializeAcl(EMPTY, sizeof(BUFFER), ACL_REVISION))
		return (GetLastError());

	WHAT = SACL_SECURITY_INFORMATION | UNPROTECTED_SACL_SECURITY_INFORMATION;

	if (SKIP)
		WHAT = SACL_SECURITY_INFORMATION | PROTECTED_SACL_SECURITY_INFORMATION;

	return (LOCALFUNCTION__WATCH_APPLY(PATH, WHAT, EMPTY));
}
/*
# THE JOB THREAD: ONE TASK AFTER ANOTHER UNTIL NONE IS LEFT. THE COMMAND THAT
# ASKED HAS ANSWERED LONG BEFORE; THE PAGE WATCHES IT WITH logs.settings.
# A NAMED MUTEX KEEPS TWO HELPERS (THE WINDOW WAS CLOSED AND OPENED AGAIN)
# FROM WORKING ON THE SAME FOLDERS AT ONCE.
*/
#define LOCALMACRO__JOB_MUTEX L"Global\\USRMNGR_LOGS_JOB"

static int	G_JOB_WAITING; /* FOR THE OTHER HELPER'S JOB */
static int	G_JOB_BUSY; /* A TASK IS RUNNING NOW */
static int	G_JOB_STOPPED;

static void
	LOCALFUNCTION__JOB_INIT(void)
{
	if (!G_JOB_READY)
	{
		InitializeCriticalSection(&G_JOB_LOCK);
		G_JOB_READY = 1;
	}
}

static DWORD WINAPI
	LOCALFUNCTION__JOB_THREAD(LPVOID UNUSED)
{
	S_JOB_TASK	*TASK;
	HANDLE		MUTEX;
	DWORD		STATUS;

	(void)UNUSED;
	MUTEX = CreateMutexW(NULL, FALSE, LOCALMACRO__JOB_MUTEX);

	if (MUTEX != NULL)
	{
		G_JOB_WAITING = 1;
		WaitForSingleObject(MUTEX, INFINITE); /* ABANDONED IS OURS TOO */
		G_JOB_WAITING = 0;
	}

	for (;;)
	{
		EnterCriticalSection(&G_JOB_LOCK);
		G_JOB_BUSY = 0;
		TASK = G_JOB_FIRST;

		if (TASK == NULL)
		{
			G_JOB_RUNNING = 0;
			G_JOB_NOW[0] = L'\0';
			LeaveCriticalSection(&G_JOB_LOCK);
			break ;
		}

		G_JOB_FIRST = TASK->NEXT;
		G_JOB_BUSY = 1;
		G_JOB_CANCEL = 0; /* "STOP" EMPTIED THE LIST: THIS ONE CAME AFTER */
		lstrcpynW(G_JOB_NOW, TASK->PATH, MAX_PATH);
		LeaveCriticalSection(&G_JOB_LOCK);

		if (TASK->KIND >= LOCALMACRO__JOB_SKIP)
			STATUS = LOCALFUNCTION__IGNORE_FOLDER(
				TASK->PATH,
				TASK->KIND == LOCALMACRO__JOB_SKIP
			);
		else
			STATUS = LOGS_WATCH(TASK->PATH, TASK->KIND);

		EnterCriticalSection(&G_JOB_LOCK);

		if (
			(STATUS != ERROR_SUCCESS) &&
			(STATUS != ERROR_CANCELLED) &&
			(G_JOB_STATUS == ERROR_SUCCESS)
		)
		{
			G_JOB_STATUS = STATUS;
			lstrcpynW(G_JOB_FAILED_AT, TASK->PATH, MAX_PATH);
		}

		LeaveCriticalSection(&G_JOB_LOCK);
		free(TASK);
	}

	if (MUTEX != NULL)
	{
		ReleaseMutex(MUTEX);
		CloseHandle(MUTEX);
	}

	return (0);
}

/*
# ADDS A TASK FOR A FOLDER: KIND 0, 1, 2 (ITS AUDIT ENTRY) OR JOB_SKIP,
# JOB_UNSKIP. THE SAME FOLDER STILL WAITING WITH THE SAME SORT OF TASK: THE
# NEWER ONE WINS. STARTS THE JOB THREAD WHEN IT IS NOT RUNNING.
*/
static void
	LOGS_JOB_ADD(const WCHAR *PATH, int KIND)
{
	S_JOB_TASK	*TASK;
	S_JOB_TASK	**AT;
	S_JOB_TASK	*GONE;
	HANDLE		THREAD;

	if ((PATH == NULL) || (PATH[0] == L'\0') || (lstrlenW(PATH) >= MAX_PATH))
		return ;

	TASK = (S_JOB_TASK *)calloc(1, sizeof(S_JOB_TASK));

	if (TASK == NULL)
		return ;

	TASK->KIND = KIND;
	lstrcpynW(TASK->PATH, PATH, MAX_PATH);
	LOCALFUNCTION__JOB_INIT();
	EnterCriticalSection(&G_JOB_LOCK);
	AT = &G_JOB_FIRST;

	while (*AT != NULL)
	{
		GONE = *AT;

		if (
			(lstrcmpiW(GONE->PATH, PATH) == 0) &&
			(
				(GONE->KIND >= LOCALMACRO__JOB_SKIP) == (KIND >= LOCALMACRO__JOB_SKIP)
			)
		)
		{
			*AT = GONE->NEXT;
			free(GONE);
			continue ;
		}

		AT = &GONE->NEXT;
	}

	*AT = TASK;

	if (!G_JOB_RUNNING)
	{
		if (G_JOB_THREAD != NULL)
		{
			/* THE LAST RUN IS OVER, ONLY ITS MUTEX MAY STILL BE LET GO */
			WaitForSingleObject(G_JOB_THREAD, INFINITE);
			CloseHandle(G_JOB_THREAD);
			G_JOB_THREAD = NULL;
		}

		G_JOB_RUNNING = 1;
		G_JOB_STOPPED = 0;
		G_JOB_FILES = 0;
		G_JOB_STATUS = ERROR_SUCCESS;
		G_JOB_FAILED_AT[0] = L'\0';
		THREAD =
			CreateThread(NULL, 0, &LOCALFUNCTION__JOB_THREAD, NULL, 0, NULL);
		G_JOB_THREAD = THREAD;
		LeaveCriticalSection(&G_JOB_LOCK);

		if (THREAD == NULL)
			LOCALFUNCTION__JOB_THREAD(NULL); /* NO THREAD: HERE, AND WAIT */

		return ;
	}

	LeaveCriticalSection(&G_JOB_LOCK);
}

/* "STOP": THE WAITING TASKS ARE DROPPED, THE ONE RUNNING STOPS SOON */
static void
	LOGS_JOB_STOP(void)
{
	S_JOB_TASK	*TASK;

	LOCALFUNCTION__JOB_INIT();
	EnterCriticalSection(&G_JOB_LOCK);

	while (G_JOB_FIRST != NULL)
	{
		TASK = G_JOB_FIRST;
		G_JOB_FIRST = TASK->NEXT;
		free(TASK);
	}

	if (G_JOB_RUNNING)
	{
		G_JOB_STOPPED = 1;
		G_JOB_CANCEL = 1;
	}

	LeaveCriticalSection(&G_JOB_LOCK);
}

/*
# THE WINDOW IS GONE (THE PIPE CLOSED): THE HELPER FINISHES THE JOB BEFORE IT
# EXITS, SO NO FOLDER IS LEFT HALF DONE.
*/
static void
	LOGS_JOB_WAIT(void)
{
	HANDLE	THREAD;

	if (!G_JOB_READY)
		return ;

	EnterCriticalSection(&G_JOB_LOCK);
	THREAD = NULL;

	if (G_JOB_RUNNING)
		THREAD = G_JOB_THREAD;

	LeaveCriticalSection(&G_JOB_LOCK);

	if (THREAD != NULL)
		WaitForSingleObject(THREAD, INFINITE);
}

/*
# {running, waiting, left, files, now, stopped, error, failed_at}: HOW FAR
# THE JOB IS. files STAYS 0 WITHOUT TreeSetNamedSecurityInfoW (XP).
*/
static void
	LOCALFUNCTION__JOB_JSON(S_JSON *JSON)
{
	S_JOB_TASK	*TASK;
	char		TEXT[256];
	int			LEFT;

	LOCALFUNCTION__JOB_INIT();
	EnterCriticalSection(&G_JOB_LOCK);
	LEFT = G_JOB_BUSY;

	for (TASK = G_JOB_FIRST; TASK != NULL; TASK = TASK->NEXT)
		LEFT++;

	JSON_OBJECT_BEGIN(JSON);
	JSON_KEY(JSON, "running");
	JSON_BOOL(JSON, G_JOB_RUNNING);
	JSON_KEY(JSON, "waiting");
	JSON_BOOL(JSON, G_JOB_RUNNING && G_JOB_WAITING);
	JSON_KEY(JSON, "left");
	JSON_INT(JSON, LEFT);
	JSON_KEY(JSON, "files");
	JSON_INT(JSON, G_JOB_FILES);
	JSON_KEY(JSON, "now");
	JSON_WSTRING(JSON, G_JOB_NOW);
	JSON_KEY(JSON, "stopped");
	JSON_BOOL(JSON, G_JOB_STOPPED);
	JSON_KEY(JSON, "error");
	TEXT[0] = '\0';

	if (G_JOB_STATUS != ERROR_SUCCESS)
		ERROR_TEXT(G_JOB_STATUS, TEXT, sizeof(TEXT));

	JSON_STRING(JSON, TEXT);
	JSON_KEY(JSON, "failed_at");
	JSON_WSTRING(JSON, G_JOB_FAILED_AT);
	JSON_OBJECT_END(JSON);
	LeaveCriticalSection(&G_JOB_LOCK);
}

/*
# A SHARED FOLDER GETS A TASK ONLY WHEN ITS ENTRY IS NOT AS ASKED (OR STILL
# THE OLD ONE FOR EVERYONE), AND NOT WHEN IT IS IGNORED: "APPLY" WITH NOTHING
# CHANGED DOES NOT GO THROUGH EVERY FILE AGAIN.
*/
static void
	LOCALFUNCTION__LOGS_JOB_ONE(
		const WCHAR *PATH,
		const WCHAR *NAME,
		void *DATA
	)
{
	S_WATCH_JOB				*JOB;
	S_IGNORES				*IGNORED;
	PSECURITY_DESCRIPTOR	SD;
	PACL					SACL;
	int						OLD;
	int						STATE;

	(void)NAME;
	JOB = (S_WATCH_JOB *)DATA;

	if ((JOB->PATH != NULL) && (lstrcmpiW(PATH, JOB->PATH) != 0))
		return ; /* ONLY THAT ONE */

	IGNORED = LOCALFUNCTION__IGNORE_LOAD();
	STATE = LOCALFUNCTION__IGNORE_TEXT(IGNORED, 'p', PATH);
	free(IGNORED);

	if (STATE)
		return ;

	SD = NULL;
	SACL = NULL;
	OLD = 0;
	STATE = -1;

	if (
		GetNamedSecurityInfoW(
			PATH,
			SE_FILE_OBJECT,
			SACL_SECURITY_INFORMATION,
			NULL,
			NULL,
			NULL,
			&SACL,
			&SD
		) == ERROR_SUCCESS
	)
		STATE = LOCALFUNCTION__WATCH_STATE(SACL, &OLD);

	if (SD != NULL)
		LocalFree(SD);

	if ((STATE != JOB->MODE) || OLD || JOB->AGAIN)
		LOGS_JOB_ADD(PATH, JOB->MODE);
}

/*
# EVERY SHARED FOLDER (PATH NULL) OR ONLY THAT ONE, TO MODE 0, 1 OR 2. AGAIN:
# ALSO THE ONES WHOSE TOP FOLDER IS ALREADY RIGHT (THE LAST RUN WAS STOPPED,
# SO SOME FILES INSIDE MAY NOT HAVE IT).
*/
static void
	LOGS_JOB_SHARES(int MODE, const WCHAR *PATH, int AGAIN)
{
	S_WATCH_JOB	JOB;

	JOB.MODE = MODE;
	JOB.AGAIN = AGAIN;
	JOB.STATUS = ERROR_SUCCESS;
	JOB.JSON = NULL;
	JOB.PATH = PATH;
	LOCALFUNCTION__LOGS_SHARES(&LOCALFUNCTION__LOGS_JOB_ONE, &JOB);
}

/* A FOLDER SHARED WITH USRMNGR GETS THE AUDIT ENTRY TOO, WHEN IT IS ON */
static void
	LOGS_AFTER_SHARE(wv_value *ARGS)
{
	S_LOGS	LOGS;
	WCHAR	*PATH;

	LOCALFUNCTION__LOGS_LOAD(&LOGS);
	PATH = ARG_WIDE(ARGS, "path");

	if ((LOGS.FILES > 0) && (PATH != NULL))
		LOGS_JOB_SHARES(LOGS.FILES, PATH, 0);

	free(PATH);
}
/* **************** [^] THE SHARED FOLDERS' AUDIT ENTRY [^] ***************** */

/* *********************** [v] WINDOWS' EVENT LOG [v] *********************** */
/* THE FUNCTIONS OF wevtapi.dll, AS FUNCTION TYPES */
typedef T_EVT WINAPI F_QUERY(T_EVT, LPCWSTR, LPCWSTR, DWORD);
typedef BOOL WINAPI F_NEXT(T_EVT, DWORD, T_EVT *, DWORD, DWORD, DWORD *);
typedef BOOL WINAPI
	F_RENDER(T_EVT, T_EVT, DWORD, DWORD, PVOID, DWORD *, DWORD *);
typedef BOOL WINAPI F_CLOSE(T_EVT);
typedef T_EVT WINAPI F_OPEN_CONFIG(T_EVT, LPCWSTR, DWORD);
typedef BOOL WINAPI
	F_GET_CONFIG(T_EVT, int, DWORD, DWORD, S_EVT_VALUE *, DWORD *);
typedef BOOL WINAPI F_SET_CONFIG(T_EVT, int, DWORD, S_EVT_VALUE *);
typedef BOOL WINAPI F_SAVE_CONFIG(T_EVT, DWORD);
typedef BOOL WINAPI F_EXPORT(T_EVT, LPCWSTR, LPCWSTR, LPCWSTR, DWORD);

typedef struct S_EVT
{
	F_QUERY			*QUERY;
	F_NEXT			*NEXT;
	F_RENDER		*RENDER;
	F_CLOSE			*CLOSE;
	F_OPEN_CONFIG	*OPEN_CONFIG;
	F_GET_CONFIG	*GET_CONFIG;
	F_SET_CONFIG	*SET_CONFIG;
	F_SAVE_CONFIG	*SAVE_CONFIG;
	F_EXPORT		*EXPORT;
}	S_EVT;

static S_EVT	G_EVT;

/* wevtapi.dll, ONCE. 0 = NOT THERE (WINDOWS XP) */
static int
	LOCALFUNCTION__EVT_LOAD(void)
{
	HMODULE	DLL;

	if (G_EVT.QUERY != NULL)
		return (1);

	DLL = LoadLibraryW(L"wevtapi.dll");

	if (DLL == NULL)
		return (0);

	G_EVT.NEXT = (F_NEXT *)(void (*)(void))GetProcAddress(DLL, "EvtNext");
	G_EVT.RENDER = (F_RENDER *)(void (*)(void))GetProcAddress(DLL, "EvtRender");
	G_EVT.CLOSE = (F_CLOSE *)(void (*)(void))GetProcAddress(DLL, "EvtClose");
	G_EVT.OPEN_CONFIG = (F_OPEN_CONFIG *)(void (*)(void)
	)GetProcAddress(DLL, "EvtOpenChannelConfig");
	G_EVT.GET_CONFIG = (F_GET_CONFIG *)(void (*)(void)
	)GetProcAddress(DLL, "EvtGetChannelConfigProperty");
	G_EVT.SET_CONFIG = (F_SET_CONFIG *)(void (*)(void)
	)GetProcAddress(DLL, "EvtSetChannelConfigProperty");
	G_EVT.SAVE_CONFIG = (F_SAVE_CONFIG *)(void (*)(void)
	)GetProcAddress(DLL, "EvtSaveChannelConfig");
	G_EVT.EXPORT =
		(F_EXPORT *)(void (*)(void))GetProcAddress(DLL, "EvtExportLog");
	G_EVT.QUERY = (F_QUERY *)(void (*)(void))GetProcAddress(DLL, "EvtQuery");
	return (
		(G_EVT.QUERY != NULL) && (G_EVT.NEXT != NULL) &&
		(G_EVT.RENDER != NULL) && (G_EVT.CLOSE != NULL) &&
		(G_EVT.OPEN_CONFIG != NULL) && (G_EVT.GET_CONFIG != NULL) &&
		(G_EVT.SET_CONFIG != NULL) && (G_EVT.SAVE_CONFIG != NULL) &&
		(G_EVT.EXPORT != NULL)
	);
}

/* THE SECURITY LOG: ITS SIZE IN MB, WHETHER IT ARCHIVES WHEN FULL, ITS FILE */
static void
	LOCALFUNCTION__EVT_CONFIG_JSON(S_JSON *JSON)
{
	T_EVT		CONFIG;
	S_EVT_VALUE	*VALUE;
	BYTE		BUFFER[2048];
	DWORD		USED;

	VALUE = (S_EVT_VALUE *)BUFFER;
	JSON_OBJECT_BEGIN(JSON);
	CONFIG = NULL;

	if (LOCALFUNCTION__EVT_LOAD())
		CONFIG = G_EVT.OPEN_CONFIG(NULL, L"Security", 0);

	if (CONFIG != NULL)
	{
		if (
			G_EVT.GET_CONFIG(
				CONFIG,
				LOCALMACRO__EVT_MAX_SIZE,
				0,
				sizeof(BUFFER),
				VALUE,
				&USED
			)
		)
		{
			JSON_KEY(JSON, "max_mb");
			JSON_INT(JSON, (long long)(VALUE->DATA.NUMBER / (1024 * 1024)));
		}

		JSON_KEY(JSON, "archive");
		JSON_BOOL(
			JSON,
			G_EVT.GET_CONFIG(
				CONFIG,
				LOCALMACRO__EVT_AUTO_BACKUP,
				0,
				sizeof(BUFFER),
				VALUE,
				&USED
			) && VALUE->DATA.BOOLEAN_VALUE
		);

		if (
			G_EVT.GET_CONFIG(
				CONFIG,
				LOCALMACRO__EVT_FILE_PATH,
				0,
				sizeof(BUFFER),
				VALUE,
				&USED
			) &&
			(VALUE->DATA.TEXT != NULL)
		)
		{
			JSON_KEY(JSON, "path");
			JSON_WSTRING(JSON, VALUE->DATA.TEXT);
		}

		G_EVT.CLOSE(CONFIG);
	}

	JSON_OBJECT_END(JSON);
}

/* MB 1 TO 4096; ARCHIVE: KEEP THE FULL LOG AS A FILE AND START A NEW ONE */
static DWORD
	LOCALFUNCTION__EVT_CONFIGURE(long MB, int ARCHIVE, const WCHAR *FOLDER)
{
	T_EVT		CONFIG;
	S_EVT_VALUE	VALUE;
	WCHAR		PATH[MAX_PATH + 32];
	DWORD		STATUS;

	if (!LOCALFUNCTION__EVT_LOAD())
		return (ERROR_PROC_NOT_FOUND);

	CONFIG = G_EVT.OPEN_CONFIG(NULL, L"Security", 0);

	if (CONFIG == NULL)
		return (GetLastError());

	STATUS = ERROR_SUCCESS;
	memset(&VALUE, 0, sizeof(VALUE));

	if (MB > 0)
	{
		if (MB > 4096)
			MB = 4096;

		VALUE.TYPE = LOCALMACRO__EVT_TYPE_UINT64;
		VALUE.DATA.NUMBER = (ULONGLONG)MB * 1024 * 1024;

		if (!G_EVT.SET_CONFIG(CONFIG, LOCALMACRO__EVT_MAX_SIZE, 0, &VALUE))
			STATUS = GetLastError();
	}

	if (ARCHIVE >= 0)
	{
		VALUE.TYPE = LOCALMACRO__EVT_TYPE_BOOLEAN;
		VALUE.DATA.BOOLEAN_VALUE = (ARCHIVE != 0);

		if (
			!G_EVT.SET_CONFIG(CONFIG, LOCALMACRO__EVT_RETENTION, 0, &VALUE) ||
			!G_EVT.SET_CONFIG(CONFIG, LOCALMACRO__EVT_AUTO_BACKUP, 0, &VALUE)
		)
			STATUS = GetLastError();
	}

	if (
		(FOLDER != NULL) &&
		(FOLDER[0] != L'\0') &&
		(lstrlenW(FOLDER) < MAX_PATH)
	)
	{
		_snwprintf(PATH, MAX_PATH + 32, L"%s\\Security.evtx", FOLDER);
		PATH[MAX_PATH + 31] = L'\0';
		VALUE.TYPE = LOCALMACRO__EVT_TYPE_STRING;
		VALUE.DATA.TEXT = PATH;

		if (!G_EVT.SET_CONFIG(CONFIG, LOCALMACRO__EVT_FILE_PATH, 0, &VALUE))
			STATUS = GetLastError();
	}

	if ((STATUS == ERROR_SUCCESS) && !G_EVT.SAVE_CONFIG(CONFIG, 0))
		STATUS = GetLastError();

	G_EVT.CLOSE(CONFIG);
	return (STATUS);
}

/* MS SINCE 1970 -> "2026-12-01T09:30:00.000Z" */
static void
	LOCALFUNCTION__EVT_TIME(long long MS, WCHAR *DEST)
{
	ULARGE_INTEGER	VALUE;
	FILETIME		FILE;
	SYSTEMTIME		TIME;

	VALUE.QuadPart = (ULONGLONG)MS * 10000ULL + 116444736000000000ULL;
	FILE.dwLowDateTime = VALUE.LowPart;
	FILE.dwHighDateTime = VALUE.HighPart;
	FileTimeToSystemTime(&FILE, &TIME);
	wsprintfW(
		DEST,
		L"%04u-%02u-%02uT%02u:%02u:%02u.%03uZ",
		TIME.wYear,
		TIME.wMonth,
		TIME.wDay,
		TIME.wHour,
		TIME.wMinute,
		TIME.wSecond,
		TIME.wMilliseconds
	);
}

/* "2026-12-01T09:30:00.1234567Z" -> MS SINCE 1970 */
static long long
	LOCALFUNCTION__EVT_PARSE_TIME(const WCHAR *TEXT)
{
	SYSTEMTIME		TIME;
	FILETIME		FILE;
	ULARGE_INTEGER	VALUE;

	memset(&TIME, 0, sizeof(TIME));

	if (
		swscanf(
			TEXT,
			L"%hu-%hu-%huT%hu:%hu:%hu.%3hu",
			&TIME.wYear,
			&TIME.wMonth,
			&TIME.wDay,
			&TIME.wHour,
			&TIME.wMinute,
			&TIME.wSecond,
			&TIME.wMilliseconds
		) < 6
	)
		return (0);

	if (!SystemTimeToFileTime(&TIME, &FILE))
		return (0);

	VALUE.LowPart = FILE.dwLowDateTime;
	VALUE.HighPart = FILE.dwHighDateTime;
	return ((long long)((VALUE.QuadPart - 116444736000000000ULL) / 10000ULL));
}

/*
# THE TEXT AFTER THE FIRST "<TAG" UP TO ITS "<": <EventID>4624</EventID> ->
# "4624". FOR AN ATTRIBUTE (ATTR != NULL) ITS VALUE INSTEAD.
*/
static int
	LOCALFUNCTION__EVT_PICK(
		const WCHAR *XML,
		const WCHAR *TAG,
		const WCHAR *ATTR,
		WCHAR *DEST,
		int SIZE
	)
{
	const WCHAR	*AT;
	const WCHAR	*END;
	WCHAR		QUOTE;
	int			LENGTH;

	DEST[0] = L'\0';
	AT = wcsstr(XML, TAG);

	if (AT == NULL)
		return (0);

	if (ATTR != NULL)
	{
		AT = wcsstr(AT, ATTR);

		if (AT == NULL)
			return (0);

		AT += lstrlenW(ATTR);
		QUOTE = *AT++;
		END = wcschr(AT, QUOTE);
	}
	else
	{
		AT = wcschr(AT, L'>');

		if ((AT == NULL) || (AT[-1] == L'/'))
			return (0);

		AT++;
		END = wcschr(AT, L'<');
	}

	if (END == NULL)
		return (0);

	LENGTH = (int)(END - AT);

	if (LENGTH >= SIZE)
		LENGTH = SIZE - 1;

	memcpy(DEST, AT, (size_t)LENGTH * sizeof(WCHAR));
	DEST[LENGTH] = L'\0';
	return (1);
}

/* <Data Name='X'>VALUE</Data> (OR "X"); "" FOR <Data Name='X'/> */
static int
	LOCALFUNCTION__EVT_DATA(
		const WCHAR *XML,
		const WCHAR *NAME,
		WCHAR *DEST,
		int SIZE
	)
{
	WCHAR	TAG[80];

	wsprintfW(TAG, L"<Data Name='%s'", NAME);

	if (wcsstr(XML, TAG) == NULL)
		wsprintfW(TAG, L"<Data Name=\"%s\"", NAME);

	return (LOCALFUNCTION__EVT_PICK(XML, TAG, NULL, DEST, SIZE));
}

/* THE FIELDS THE PAGE SHOWS; THE OTHERS STAY IN THE EVENT LOG */
static const char *G_EVT_FIELDS[] = { "SubjectUserName",   "SubjectDomainName",
									  "TargetUserName",    "TargetDomainName",
									  "LogonType",         "IpAddress",
									  "WorkstationName",   "ObjectName",
									  "AccessMask",        "ProcessName",
									  "ShareName",         "ShareLocalPath",
									  "MemberName",        "MemberSid",
									  "FailureReason",     "Status",
									  "SubStatus",         "SubjectLogonId",
									  "OldTargetUserName", "NewTargetUserName",
									  "SamAccountName",    NULL };

/* {"source":"windows","id":..,"time":..,"computer":..,"data":{...}} */
static void
	LOCALFUNCTION__EVT_JSON(
		S_JSON *JSON,
		const WCHAR *XML,
		int ID,
		long long WHEN
	)
{
	WCHAR	NAME[64];
	WCHAR	VALUE[1024];
	int		FIELD;
	int		AT;

	JSON_OBJECT_BEGIN(JSON);
	JSON_KEY(JSON, "source");
	JSON_STRING(JSON, "windows");
	JSON_KEY(JSON, "id");
	JSON_INT(JSON, ID);
	JSON_KEY(JSON, "time");
	JSON_INT(JSON, WHEN);
	LOCALFUNCTION__EVT_PICK(XML, L"<Computer", NULL, VALUE, 256);
	JSON_KEY(JSON, "computer");
	JSON_WSTRING(JSON, VALUE);
	JSON_KEY(JSON, "data");
	JSON_OBJECT_BEGIN(JSON);

	for (FIELD = 0; G_EVT_FIELDS[FIELD] != NULL; FIELD++)
	{
		for (AT = 0; (G_EVT_FIELDS[FIELD][AT] != '\0') && (AT < 63); AT++)
			NAME[AT] = (WCHAR)G_EVT_FIELDS[FIELD][AT];

		NAME[AT] = L'\0';

		if (!LOCALFUNCTION__EVT_DATA(XML, NAME, VALUE, 1024))
			continue ;

		JSON_KEY(JSON, G_EVT_FIELDS[FIELD]);
		JSON_WSTRING(JSON, VALUE);
	}

	JSON_OBJECT_END(JSON);
	JSON_OBJECT_END(JSON);
}

/* ONE SELECTED EVENT, READY AS JSON TEXT, WITH ITS TIME FOR THE MERGE */
typedef struct S_ROW
{
	long long TIME;
	char	*JSON;
}	S_ROW;

typedef struct S_ROWS
{
	S_ROW	*ITEMS;
	int		COUNT;
	int		ROOM;
}	S_ROWS;

static int
	LOCALFUNCTION__ROWS_ADD(S_ROWS *ROWS, long long TIME, const char *JSON)
{
	S_ROW	*BIGGER;

	if (ROWS->COUNT == ROWS->ROOM)
	{
		BIGGER = (S_ROW *)
			realloc(ROWS->ITEMS, (size_t)(ROWS->ROOM + 128) * sizeof(S_ROW));

		if (BIGGER == NULL)
			return (0);

		ROWS->ITEMS = BIGGER;
		ROWS->ROOM += 128;
	}

	ROWS->ITEMS[ROWS->COUNT].TIME = TIME;
	ROWS->ITEMS[ROWS->COUNT].JSON = _strdup(JSON);

	if (ROWS->ITEMS[ROWS->COUNT].JSON == NULL)
		return (0);

	ROWS->COUNT++;
	return (1);
}

static void
	LOCALFUNCTION__ROWS_FREE(S_ROWS *ROWS)
{
	int	INDEX;

	for (INDEX = 0; INDEX < ROWS->COUNT; INDEX++)
		free(ROWS->ITEMS[INDEX].JSON);

	free(ROWS->ITEMS);
	memset(ROWS, 0, sizeof(*ROWS));
}

/* 1 WHEN TEXT HAS NEEDLE, WITHOUT CASE (NEEDLE ALREADY IN LOWER CASE) */
static int
	LOCALFUNCTION__LOGS_MATCH(WCHAR *TEXT, const WCHAR *NEEDLE)
{
	if ((NEEDLE == NULL) || (NEEDLE[0] == L'\0'))
		return (1);

	CharLowerBuffW(TEXT, (DWORD)lstrlenW(TEXT));
	return (wcsstr(TEXT, NEEDLE) != NULL);
}

/* NOISE IN THE FILE EVENTS: EXPLORER'S OWN FILES AND OFFICE'S TEMP FILES */
static int
	LOCALFUNCTION__LOGS_NOISE(const WCHAR *PATH)
{
	const WCHAR	*NAME;
	int			LENGTH;

	NAME = wcsrchr(PATH, L'\\');

	if (NAME == NULL)
		NAME = PATH;
	else
		NAME++;

	LENGTH = lstrlenW(NAME);
	return (
		(lstrcmpiW(NAME, L"desktop.ini") == 0) ||
		(lstrcmpiW(NAME, L"thumbs.db") == 0) ||
		(wcsncmp(NAME, L"~$", 2) == 0) ||
		((LENGTH > 4) && (lstrcmpiW(NAME + LENGTH - 4, L".tmp") == 0))
	);
}

/* WHO SIGNED IN WITH A LOGON ID: ITS COMPUTER AND ADDRESS, FROM ITS 4624 */
typedef struct S_LOGON
{
	WCHAR	ID[32];
	WCHAR	IP[64];
	WCHAR	NAME[64];
}	S_LOGON;

static void
	LOCALFUNCTION__EVT_LOGONS(S_LOGON *LOGONS, int COUNT)
{
	WCHAR	*QUERY;
	WCHAR	*XML;
	WCHAR	ID[32];
	T_EVT	RESULTS;
	T_EVT	EVENT;
	DWORD	GOT;
	DWORD	USED;
	DWORD	PROPS;
	int		INDEX;
	int		SEEN;

	if (COUNT == 0)
		return ;

	QUERY = (WCHAR *)malloc((size_t)(COUNT * 80 + 200) * sizeof(WCHAR));
	XML = (WCHAR *)malloc(LOCALMACRO__LOGS_LINE * sizeof(WCHAR) * 4);

	if ((QUERY == NULL) || (XML == NULL))
	{
		free(QUERY);
		free(XML);
		return ;
	}

	lstrcpyW(QUERY, L"*[System[EventID=4624]] and *[EventData[");

	for (INDEX = 0; INDEX < COUNT; INDEX++)
	{
		if (INDEX > 0)
			lstrcatW(QUERY, L" or ");

		wsprintfW(
			QUERY + lstrlenW(QUERY),
			L"Data[@Name='TargetLogonId']="
			L"'%s'",
			LOGONS[INDEX].ID
		);
	}

	lstrcatW(QUERY, L"]]");
	RESULTS = G_EVT.QUERY(
		NULL,
		L"Security",
		QUERY,
		LOCALMACRO__EVT_QUERY_CHANNEL | LOCALMACRO__EVT_QUERY_REVERSE
	);

	for (SEEN = 0; (RESULTS != NULL) && (SEEN < 500) &&
		 G_EVT.NEXT(RESULTS, 1, &EVENT, 2000, 0, &GOT) && (GOT == 1);
		 SEEN++)
	{
		if (
			G_EVT.RENDER(
				NULL,
				EVENT,
				LOCALMACRO__EVT_RENDER_XML,
				LOCALMACRO__LOGS_LINE * sizeof(WCHAR) * 4,
				XML,
				&USED,
				&PROPS
			)
		)
		{
			LOCALFUNCTION__EVT_DATA(XML, L"TargetLogonId", ID, 32);

			for (INDEX = 0; INDEX < COUNT; INDEX++)
			{
				if (
					(lstrcmpiW(ID, LOGONS[INDEX].ID) != 0) ||
					(LOGONS[INDEX].IP[0] != L'\0')
				)
					continue ;

				LOCALFUNCTION__EVT_DATA(
					XML,
					L"IpAddress",
					LOGONS[INDEX].IP,
					64
				);
				LOCALFUNCTION__EVT_DATA(
					XML,
					L"WorkstationName",
					LOGONS[INDEX].NAME,
					64
				);

				if (LOGONS[INDEX].IP[0] == L'\0')
					lstrcpyW(LOGONS[INDEX].IP, L"-");
			}
		}

		G_EVT.CLOSE(EVENT);
	}

	if (RESULTS != NULL)
		G_EVT.CLOSE(RESULTS);

	free(QUERY);
	free(XML);
}

/* ADDS "FromIp" AND "FromName" TO THE DATA OF THE ROWS WITH THIS LOGON ID */
static void
	LOCALFUNCTION__EVT_ADD_FROM(S_ROWS *ROWS, int FIRST, const S_LOGON *LOGON)
{
	S_JSON	EXTRA;
	char	*ID;
	char	NEEDLE[96];
	char	*JOINED;
	size_t	LENGTH;
	int		ROW;

	if ((LOGON->IP[0] == L'\0') || (lstrcmpW(LOGON->IP, L"-") == 0))
		return ;

	ID = WIDE_TO_UTF8(LOGON->ID);

	if ((ID == NULL) || (strlen(ID) > 40))
	{
		free(ID);
		return ;
	}

	snprintf(NEEDLE, sizeof(NEEDLE), "\"SubjectLogonId\":\"%s\"", ID);
	free(ID);
	JSON_INIT(&EXTRA);
	JSON_KEY(&EXTRA, "FromIp");
	JSON_WSTRING(&EXTRA, LOGON->IP);
	JSON_KEY(&EXTRA, "FromName");
	JSON_WSTRING(&EXTRA, LOGON->NAME);

	for (ROW = FIRST; ROW < ROWS->COUNT; ROW++)
	{
		LENGTH = strlen(ROWS->ITEMS[ROW].JSON);

		if ((strstr(ROWS->ITEMS[ROW].JSON, NEEDLE) == NULL) || (LENGTH < 2))
			continue ;

		JOINED = (char *)malloc(LENGTH + strlen(JSON_TEXT(&EXTRA)) + 4);

		if (JOINED == NULL)
			continue ;

		/* BEFORE THE LAST "}}": THE END OF "data" AND OF THE EVENT */
		memcpy(JOINED, ROWS->ITEMS[ROW].JSON, LENGTH - 2);
		sprintf(JOINED + LENGTH - 2, ",%s}}", JSON_TEXT(&EXTRA));
		free(ROWS->ITEMS[ROW].JSON);
		ROWS->ITEMS[ROW].JSON = JOINED;
	}

	JSON_FREE(&EXTRA);
}

/*
# THE QUERY FOR THE KINDS ASKED: A QueryList WITH ONE <Select> A KIND, THE
# NOISE SUPPRESSED (WINDOWS' OWN SIGN-INS, IPC$, PLAIN READS WHEN OPENED FILES
# ARE NOT WANTED). TIME IS "and TimeCreated[...]" OR "".
*/
static WCHAR *
	LOCALFUNCTION__EVT_QUERY_TEXT(wv_value *KINDS, const WCHAR *TIME, int OPENS)
{
	WCHAR		*QUERY;
	const WCHAR	*READS;
	const char	*KIND;
	int			INDEX;
	int			COUNT;

	READS = L" or Data[@Name='AccessMask']='0x1'"; /* PLAIN READS: NOT SHOWN */

	if (OPENS)
		READS = L"";

	QUERY = (WCHAR *)malloc(16384 * sizeof(WCHAR));

	if (QUERY == NULL)
		return (NULL);

	lstrcpyW(QUERY, L"<QueryList><Query Id=\"0\" Path=\"Security\">");
	COUNT = 0;

	for (INDEX = 0; INDEX < wv_count(KINDS); INDEX++)
	{
		KIND = wv_string(wv_at(KINDS, INDEX));

		if (KIND == NULL)
			continue ;

		if (strcmp(KIND, "signins") == 0)
		{
			wsprintfW(
				QUERY + lstrlenW(QUERY),
				L"<Select Path=\"Security\">*["
				L"System[(EventID=4624 or EventID=4625)%s]] and *[EventData["
				L"Data[@Name='LogonType']='2' or Data[@Name='LogonType']='3'"
				L" or Data[@Name='LogonType']='7' or Data[@Name='LogonType']"
				L"='10' or Data[@Name='LogonType']='11']]</Select><Select "
				L"Path=\""
				L"Security\">*[System[(EventID=4647 or EventID=4740 or "
				L"EventID=4767)%s]]</Select><Suppress Path=\"Security\">*["
				L"EventData[Data[@Name='TargetDomainName']='Window Manager' or "
				L"Data[@Name='TargetDomainName']='Font Driver Host' or Data["
				L"@Name='TargetDomainName']='NT AUTHORITY' or Data[@Name="
				L"'TargetUserName']='ANONYMOUS LOGON']]</Suppress>",
				TIME,
				TIME
			);
			COUNT++;
		}
		else if (strcmp(KIND, "accounts") == 0)
		{
			wsprintfW(
				QUERY + lstrlenW(QUERY),
				L"<Select Path=\"Security\">*["
				L"System[(EventID=4720 or EventID=4722 or EventID=4723 or "
				L"EventID=4724 or EventID=4725 or EventID=4726 or EventID=4738"
				L" or EventID=4781 or EventID=4731 or EventID=4732 or "
				L"EventID=4733 or EventID=4734 or EventID=4735)%s]]</Select>",
				TIME
			);
			COUNT++;
		}
		else if (strcmp(KIND, "shares") == 0)
		{
			wsprintfW(
				QUERY + lstrlenW(QUERY),
				L"<Select Path=\"Security\">*["
				L"System[(EventID=5140 or EventID=5142 or EventID=5143 or "
				L"EventID=5144)%s]]</Select><Suppress Path=\"Security\">*["
				L"EventData[Data[@Name='ShareName']='\\\\*\\IPC$']]</Suppress>",
				TIME
			);
			COUNT++;
		}
		else if (strcmp(KIND, "files") == 0)
		{
			wsprintfW(
				QUERY + lstrlenW(QUERY),
				L"<Select Path=\"Security\">*["
				L"System[EventID=4663%s]]</Select><Suppress Path=\"Security\">"
				L"*[EventData[Data[@Name='AccessMask']='0x80' or Data[@Name="
				L"'AccessMask']='0x100' or Data[@Name='AccessMask']='0x20000'"
				L" or Data[@Name='AccessMask']='0x100000'%s]]</Suppress>",
				TIME,
				READS
			);
			COUNT++;
		}
	}

	lstrcatW(QUERY, L"</Query></QueryList>");

	if (COUNT == 0)
	{
		free(QUERY);
		return (NULL);
	}

	return (QUERY);
}

/*
# UP TO LIMIT OF THE NEWEST WINDOWS EVENTS OLDER THAN BEFORE (MS, 0 = NOW)
# AND NOT OLDER THAN SINCE. *MORE = THERE WERE MORE THAN LIMIT. ERROR CODE
# OF THE QUERY (5 = NOT AN ADMINISTRATOR).
*/
static DWORD
	LOCALFUNCTION__EVT_READ(
		S_ROWS *ROWS,
		wv_value *KINDS,
		long long SINCE,
		long long BEFORE,
		int LIMIT,
		const WCHAR *NEEDLE,
		int OPENS,
		int *MORE,
		const S_IGNORES *IGNORED
	)
{
	WCHAR	FROM[40];
	WCHAR	UNTIL[40];
	WCHAR	TIME[120];
	WCHAR	*QUERY;
	WCHAR	*XML;
	WCHAR	*LOWER;
	WCHAR	VALUE[1024];
	T_EVT	RESULTS;
	T_EVT	EVENTS[32];
	S_LOGON	LOGONS[48];
	S_JSON	JSON;
	DWORD	GOT;
	DWORD	USED;
	DWORD	PROPS;
	DWORD	INDEX;
	DWORD	STATUS;
	long long WHEN;
	int	FIELD;
	int	LOGON_COUNT;
	int	FIRST;
	int	ID;

	*MORE = 0;

	if (!LOCALFUNCTION__EVT_LOAD())
		return (ERROR_PROC_NOT_FOUND);

	TIME[0] = L'\0';

	if (SINCE > 0)
	{
		LOCALFUNCTION__EVT_TIME(SINCE, FROM);
		wsprintfW(TIME, L" and TimeCreated[@SystemTime&gt;='%s']", FROM);
	}

	if (BEFORE > 0)
	{
		LOCALFUNCTION__EVT_TIME(BEFORE, UNTIL);
		wsprintfW(
			TIME + lstrlenW(TIME),
			L" and TimeCreated[@SystemTime&lt;'%s']",
			UNTIL
		);
	}

	QUERY = LOCALFUNCTION__EVT_QUERY_TEXT(KINDS, TIME, OPENS);

	if (QUERY == NULL)
		return (ERROR_SUCCESS); /* ONLY USRMNGR'S OWN LOG WAS ASKED */

	XML = (WCHAR *)malloc(LOCALMACRO__LOGS_LINE * sizeof(WCHAR) * 4);
	LOWER = (WCHAR *)malloc(LOCALMACRO__LOGS_LINE * sizeof(WCHAR) * 4);
	RESULTS = NULL;

	if ((XML != NULL) && (LOWER != NULL))
		RESULTS = G_EVT.QUERY(
			NULL,
			NULL,
			QUERY,
			LOCALMACRO__EVT_QUERY_CHANNEL | LOCALMACRO__EVT_QUERY_REVERSE
		);

	free(QUERY);

	if (RESULTS == NULL)
	{
		STATUS = GetLastError();
		free(XML);
		free(LOWER);
		return (STATUS);
	}

	FIRST = ROWS->COUNT;
	LOGON_COUNT = 0;

	while (
		(ROWS->COUNT - FIRST <= LIMIT) &&
		G_EVT.NEXT(RESULTS, 32, EVENTS, 5000, 0, &GOT) &&
		(GOT > 0)
	)
	{
		for (INDEX = 0; INDEX < GOT; INDEX++)
		{
			if (
				(ROWS->COUNT - FIRST <= LIMIT) &&
				G_EVT.RENDER(
					NULL,
					EVENTS[INDEX],
					LOCALMACRO__EVT_RENDER_XML,
					LOCALMACRO__LOGS_LINE * sizeof(WCHAR) * 4,
					XML,
					&USED,
					&PROPS
				)
			)
			{
				LOCALFUNCTION__EVT_PICK(XML, L"<EventID", NULL, VALUE, 16);
				ID = _wtoi(VALUE);
				LOCALFUNCTION__EVT_PICK(
					XML,
					L"<TimeCreated",
					L"SystemTime=",
					VALUE,
					64
				);
				WHEN = LOCALFUNCTION__EVT_PARSE_TIME(VALUE);
				/* COMPUTER ACCOUNTS (NAME$) SIGN IN ALL DAY: NOT PEOPLE */
				LOCALFUNCTION__EVT_DATA(XML, L"TargetUserName", VALUE, 256);

				if (
					((ID == 4624) || (ID == 4625) || (ID == 4647)) &&
					(lstrlenW(VALUE) > 0) &&
					(VALUE[lstrlenW(VALUE) - 1] == L'$')
				)
					WHEN = 0;

				LOCALFUNCTION__EVT_DATA(XML, L"ObjectName", VALUE, 1024);

				if ((ID == 4663) && LOCALFUNCTION__LOGS_NOISE(VALUE))
					WHEN = 0;

				lstrcpyW(LOWER, XML);

				if ((WHEN > 0) && LOCALFUNCTION__LOGS_MATCH(LOWER, NEEDLE))
				{
					JSON_INIT(&JSON);
					LOCALFUNCTION__EVT_JSON(&JSON, XML, ID, WHEN);

					if (!LOCALFUNCTION__IGNORE_ROW(IGNORED, JSON_TEXT(&JSON)))
						LOCALFUNCTION__ROWS_ADD(ROWS, WHEN, JSON_TEXT(&JSON));

					JSON_FREE(&JSON);
					LOCALFUNCTION__EVT_DATA(XML, L"SubjectLogonId", VALUE, 32);

					if (
						(ID == 4663) &&
						(LOGON_COUNT < 48) &&
						(VALUE[0] != L'\0')
					)
					{
						for (FIELD = 0; (FIELD < LOGON_COUNT) &&
							 (lstrcmpiW(LOGONS[FIELD].ID, VALUE) != 0);
							 FIELD++)
							;

						if (FIELD == LOGON_COUNT)
						{
							memset(&LOGONS[LOGON_COUNT], 0, sizeof(S_LOGON));
							lstrcpynW(LOGONS[LOGON_COUNT++].ID, VALUE, 32);
						}
					}
				}
			}

			G_EVT.CLOSE(EVENTS[INDEX]);
		}
	}

	G_EVT.CLOSE(RESULTS);
	free(XML);
	free(LOWER);

	if (ROWS->COUNT - FIRST > LIMIT)
	{
		*MORE = 1;
		free(ROWS->ITEMS[--ROWS->COUNT].JSON);
	}

	/* FILE EVENTS: THE COMPUTER EACH CAME FROM, ADDED TO ITS JSON */
	LOCALFUNCTION__EVT_LOGONS(LOGONS, LOGON_COUNT);

	for (FIELD = 0; FIELD < LOGON_COUNT; FIELD++)
		LOCALFUNCTION__EVT_ADD_FROM(ROWS, FIRST, &LOGONS[FIELD]);

	return (ERROR_SUCCESS);
}

/*
# THE N-TH (FROM 0) <Data> OF AN EVENT WITHOUT NAMES IN ITS DATA, AS AN
# EVENT LOG SOURCE LIKE INWAY WRITES THEM: <EventData><Data>A</Data>...
*/
static int
	LOCALFUNCTION__EVT_NTH_DATA(
		const WCHAR *XML,
		int NTH,
		WCHAR *DEST,
		int SIZE
	)
{
	const WCHAR	*AT;

	DEST[0] = L'\0';
	AT = wcsstr(XML, L"<EventData");

	if (AT == NULL)
		return (0);

	AT = wcsstr(AT, L"<Data");

	while ((AT != NULL) && (NTH > 0))
	{
		AT = wcsstr(AT + 5, L"<Data");
		NTH--;
	}

	if (AT == NULL)
		return (0);

	return (LOCALFUNCTION__EVT_PICK(AT, L"<Data", NULL, DEST, SIZE));
}

/*
# INWAY'S EVENTS: ITS SERVERS WRITE WHO CAME AND WHAT HAPPENED INTO THE
# APPLICATION LOG, SOURCE "INWAY", IDS 1000 TO 1007 (INWAY'S eventlog.h):
# EVERY ONE WITH THE OTHER PC'S ADDRESS, ITS NAME ("-" WHEN NOT SENT) AND A
# DETAIL, IN THAT ORDER. AS ROWS LIKE THE WINDOWS EVENTS, NEWEST FIRST:
# {"source":"inway","id":..,"time":..,"computer":..,"data":{"FromIp":..,
# "FromName":..,"Detail":..}}. FromIp AND FromName ARE THE NAMES THE FILE
# EVENTS USE, SO "IGNORE THIS COMPUTER" WORKS FOR THEM TOO. EVERY USER CAN
# READ THE APPLICATION LOG: NO ADMINISTRATOR IS NEEDED.
*/
static DWORD
	LOCALFUNCTION__INWAY_READ(
		S_ROWS *ROWS,
		long long SINCE,
		long long BEFORE,
		int LIMIT,
		const WCHAR *NEEDLE,
		int *MORE,
		const S_IGNORES *IGNORED
	)
{
	static const char	*NAMES[] = { "FromIp", "FromName", "Detail", NULL };
	WCHAR	TIME[40];
	WCHAR	QUERY[512];
	WCHAR	*XML;
	WCHAR	*LOWER;
	WCHAR	VALUE[256];
	T_EVT	RESULTS;
	T_EVT	EVENTS[32];
	S_JSON	JSON;
	DWORD	GOT;
	DWORD	USED;
	DWORD	PROPS;
	DWORD	INDEX;
	DWORD	STATUS;
	long long WHEN;
	int	FIRST;
	int	FIELD;
	int	ID;

	*MORE = 0;

	if (!LOCALFUNCTION__EVT_LOAD())
		return (ERROR_PROC_NOT_FOUND);

	lstrcpyW(
		QUERY,
		L"<QueryList><Query Id=\"0\" Path=\"Application\"><Select Path=\""
		L"Application\">*[System[Provider[@Name='INWAY'] and EventID&gt;=1000"
		L" and EventID&lt;=1007"
	);

	if (SINCE > 0)
	{
		LOCALFUNCTION__EVT_TIME(SINCE, TIME);
		wsprintfW(
			QUERY + lstrlenW(QUERY),
			L" and TimeCreated[@SystemTime&gt;='%s']",
			TIME
		);
	}

	if (BEFORE > 0)
	{
		LOCALFUNCTION__EVT_TIME(BEFORE, TIME);
		wsprintfW(
			QUERY + lstrlenW(QUERY),
			L" and TimeCreated[@SystemTime&lt;'%s']",
			TIME
		);
	}

	lstrcatW(QUERY, L"]]</Select></Query></QueryList>");
	XML = (WCHAR *)malloc(LOCALMACRO__LOGS_LINE * sizeof(WCHAR));
	LOWER = (WCHAR *)malloc(LOCALMACRO__LOGS_LINE * sizeof(WCHAR));
	RESULTS = NULL;

	if ((XML != NULL) && (LOWER != NULL))
		RESULTS = G_EVT.QUERY(
			NULL,
			NULL,
			QUERY,
			LOCALMACRO__EVT_QUERY_CHANNEL | LOCALMACRO__EVT_QUERY_REVERSE
		);

	if (RESULTS == NULL)
	{
		STATUS = GetLastError();
		free(XML);
		free(LOWER);
		return (STATUS);
	}

	FIRST = ROWS->COUNT;

	while (
		(ROWS->COUNT - FIRST <= LIMIT) &&
		G_EVT.NEXT(RESULTS, 32, EVENTS, 5000, 0, &GOT) &&
		(GOT > 0)
	)
	{
		for (INDEX = 0; INDEX < GOT; INDEX++)
		{
			if (
				(ROWS->COUNT - FIRST <= LIMIT) &&
				G_EVT.RENDER(
					NULL,
					EVENTS[INDEX],
					LOCALMACRO__EVT_RENDER_XML,
					LOCALMACRO__LOGS_LINE * sizeof(WCHAR),
					XML,
					&USED,
					&PROPS
				)
			)
			{
				LOCALFUNCTION__EVT_PICK(XML, L"<EventID", NULL, VALUE, 16);
				ID = _wtoi(VALUE);
				LOCALFUNCTION__EVT_PICK(
					XML,
					L"<TimeCreated",
					L"SystemTime=",
					VALUE,
					64
				);
				WHEN = LOCALFUNCTION__EVT_PARSE_TIME(VALUE);
				lstrcpyW(LOWER, XML);

				if ((WHEN > 0) && LOCALFUNCTION__LOGS_MATCH(LOWER, NEEDLE))
				{
					JSON_INIT(&JSON);
					JSON_OBJECT_BEGIN(&JSON);
					JSON_KEY(&JSON, "source");
					JSON_STRING(&JSON, "inway");
					JSON_KEY(&JSON, "id");
					JSON_INT(&JSON, ID);
					JSON_KEY(&JSON, "time");
					JSON_INT(&JSON, WHEN);
					LOCALFUNCTION__EVT_PICK(XML, L"<Computer", NULL, VALUE, 256);
					JSON_KEY(&JSON, "computer");
					JSON_WSTRING(&JSON, VALUE);
					JSON_KEY(&JSON, "data");
					JSON_OBJECT_BEGIN(&JSON);

					for (FIELD = 0; NAMES[FIELD] != NULL; FIELD++)
					{
						LOCALFUNCTION__EVT_NTH_DATA(XML, FIELD, VALUE, 256);
						JSON_KEY(&JSON, NAMES[FIELD]);
						JSON_WSTRING(&JSON, VALUE);
					}

					JSON_OBJECT_END(&JSON);
					JSON_OBJECT_END(&JSON);

					if (!LOCALFUNCTION__IGNORE_ROW(IGNORED, JSON_TEXT(&JSON)))
						LOCALFUNCTION__ROWS_ADD(ROWS, WHEN, JSON_TEXT(&JSON));

					JSON_FREE(&JSON);
				}
			}

			G_EVT.CLOSE(EVENTS[INDEX]);
		}
	}

	G_EVT.CLOSE(RESULTS);
	free(XML);
	free(LOWER);

	if (ROWS->COUNT - FIRST > LIMIT)
	{
		*MORE = 1;
		free(ROWS->ITEMS[--ROWS->COUNT].JSON);
	}

	return (ERROR_SUCCESS);
}

/* ONE OF THE TWO LOG FILES, NEWEST LINE FIRST, AS THE WINDOWS EVENTS */
static void
	LOCALFUNCTION__LOGS_READ_FILE(
		S_ROWS *ROWS,
		const WCHAR *PATH,
		long long SINCE,
		long long BEFORE,
		int LIMIT,
		const WCHAR *NEEDLE,
		int *MORE,
		int FIRST,
		const S_IGNORES *IGNORED
	)
{
	HANDLE		FILE;
	char		*TEXT;
	char		*END;
	char		*LINE;
	char		*DEST;
	WCHAR		*WIDE;
	wv_value	*ENTRY;
	DWORD		SIZE;
	DWORD		GOT;
	long long WHEN;
	S_JSON	JSON;

	FILE = CreateFileW(
		PATH,
		GENERIC_READ,
		FILE_SHARE_READ | FILE_SHARE_WRITE,
		NULL,
		OPEN_EXISTING,
		0,
		NULL
	);

	if (FILE == INVALID_HANDLE_VALUE)
		return ;

	SIZE = GetFileSize(FILE, NULL);
	TEXT = NULL;

	if ((SIZE != INVALID_FILE_SIZE) && (SIZE < 64 * 1024 * 1024))
		TEXT = (char *)malloc(SIZE + 1);

	if ((TEXT == NULL) || !ReadFile(FILE, TEXT, SIZE, &GOT, NULL))
	{
		free(TEXT);
		CloseHandle(FILE);
		return ;
	}

	CloseHandle(FILE);
	TEXT[GOT] = '\0';
	END = TEXT + GOT;

	while ((END > TEXT) && !*MORE)
	{
		while ((END > TEXT) && ((END[-1] == '\n') || (END[-1] == '\r')))
			*--END = '\0';

		LINE = END;

		while ((LINE > TEXT) && (LINE[-1] != '\n'))
			LINE--;

		if (LINE == END)
			break ;

		ENTRY = wv_parse(LINE);
		WHEN = (long long)wv_number(wv_get(ENTRY, "t"));
		WIDE = NULL;

		if ((NEEDLE != NULL) && (NEEDLE[0] != L'\0'))
			WIDE = UTF8_TO_WIDE(LINE);

		if (
			(ENTRY != NULL) &&
			(WHEN > 0) &&
			((BEFORE <= 0) || (WHEN < BEFORE)) &&
			(WHEN >= SINCE) &&
			((WIDE == NULL) || LOCALFUNCTION__LOGS_MATCH(WIDE, NEEDLE)) &&
			!LOCALFUNCTION__IGNORE_ENTRY(IGNORED, ENTRY)
		)
		{
			if (ROWS->COUNT - FIRST >= LIMIT)
				*MORE = 1;
			else
			{
				DEST = wv_json(ENTRY);
				JSON_INIT(&JSON);
				JSON_OBJECT_BEGIN(&JSON);
				JSON_KEY(&JSON, "source");
				JSON_STRING(&JSON, "usrmngr");
				JSON_KEY(&JSON, "time");
				JSON_INT(&JSON, WHEN);
				JSON_KEY(&JSON, "entry");

				if (DEST != NULL)
					JSON_RAW(&JSON, DEST);
				else
					JSON_RAW(&JSON, "null");

				JSON_OBJECT_END(&JSON);
				LOCALFUNCTION__ROWS_ADD(ROWS, WHEN, JSON_TEXT(&JSON));
				JSON_FREE(&JSON);
				free(DEST);
			}
		}

		free(WIDE);
		wv_free(ENTRY);
		END = LINE;
	}

	free(TEXT);
}

static int
	LOCALFUNCTION__ROWS_NEWEST_FIRST(const void *A, const void *B)
{
	long long LEFT;
	long long RIGHT;

	LEFT = ((const S_ROW *)A)->TIME;
	RIGHT = ((const S_ROW *)B)->TIME;

	if (LEFT > RIGHT)
		return (-1);

	if (LEFT < RIGHT)
		return (1);

	return (0);
}
/* *********************** [^] WINDOWS' EVENT LOG [^] *********************** */

/* **************************** [v] COMMANDS [v] **************************** */
/*
# {kinds:["usrmngr","signins","accounts","shares","files","inway"], since,
# before (MS, 0 = NOW), limit, text} -> {"events":[...],"more":..,"error":..}.
# "error" IS SET WHEN THE SECURITY LOG COULD NOT BE READ: USRMNGR'S OWN LOG
# AND INWAY'S EVENTS ARE STILL THERE.
*/
static int
	CMD_LOGS_READ(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	S_LOGS		LOGS;
	S_ROWS		ROWS;
	S_IGNORES	*IGNORED;
	wv_value	*KINDS;
	WCHAR		*NEEDLE;
	WCHAR		PATH[MAX_PATH + 32];
	char		WHY[512];
	long long SINCE;
	long long BEFORE;
	DWORD	STATUS;
	int		LIMIT;
	int		MORE;
	int		FILE_MORE;
	int		INWAY_MORE;
	int		INDEX;
	int		OWN;
	int		INWAY;

	(void)ERR;
	(void)ERR_SIZE;
	LOCALFUNCTION__LOGS_LOAD(&LOGS);
	KINDS = wv_get(ARGS, "kinds");
	SINCE = (long long)wv_number(wv_get(ARGS, "since"));
	BEFORE = (long long)wv_number(wv_get(ARGS, "before"));
	LIMIT = (int)ARG_INT(ARGS, "limit", 300);

	if ((LIMIT < 10) || (LIMIT > 2000))
		LIMIT = 300;

	NEEDLE = ARG_WIDE(ARGS, "text");

	if (NEEDLE != NULL)
		CharLowerBuffW(NEEDLE, (DWORD)lstrlenW(NEEDLE));

	memset(&ROWS, 0, sizeof(ROWS));
	OWN = 0;
	INWAY = 0;

	for (INDEX = 0; INDEX < wv_count(KINDS); INDEX++)
	{
		if (wv_string(wv_at(KINDS, INDEX)) == NULL)
			continue ;

		if (strcmp(wv_string(wv_at(KINDS, INDEX)), "usrmngr") == 0)
			OWN = 1;

		if (strcmp(wv_string(wv_at(KINDS, INDEX)), "inway") == 0)
			INWAY = 1;
	}

	MORE = 0;
	IGNORED = LOCALFUNCTION__IGNORE_LOAD();
	STATUS = LOCALFUNCTION__EVT_READ(
		&ROWS,
		KINDS,
		SINCE,
		BEFORE,
		LIMIT,
		NEEDLE,
		LOGS.FILES == 2,
		&MORE,
		IGNORED
	);
	FILE_MORE = 0;
	INWAY_MORE = 0;

	/* NO INWAY ON THIS PC: THE QUERY FINDS NOTHING, WHICH IS NOT AN ERROR */
	if (INWAY)
		LOCALFUNCTION__INWAY_READ(
			&ROWS,
			SINCE,
			BEFORE,
			LIMIT,
			NEEDLE,
			&INWAY_MORE,
			IGNORED
		);

	if (OWN)
	{
		INDEX = ROWS.COUNT;
		_snwprintf(PATH, MAX_PATH + 32, L"%s\\USRMNGR.log", LOGS.FOLDER);
		PATH[MAX_PATH + 31] = L'\0';
		LOCALFUNCTION__LOGS_READ_FILE(
			&ROWS,
			PATH,
			SINCE,
			BEFORE,
			LIMIT,
			NEEDLE,
			&FILE_MORE,
			INDEX,
			IGNORED
		);
		_snwprintf(PATH, MAX_PATH + 32, L"%s\\USRMNGR.old.log", LOGS.FOLDER);
		PATH[MAX_PATH + 31] = L'\0';

		if (!FILE_MORE)
			LOCALFUNCTION__LOGS_READ_FILE(
				&ROWS,
				PATH,
				SINCE,
				BEFORE,
				LIMIT,
				NEEDLE,
				&FILE_MORE,
				INDEX,
				IGNORED
			);
	}

	free(NEEDLE);
	qsort(
		ROWS.ITEMS,
		(size_t)ROWS.COUNT,
		sizeof(S_ROW),
		&LOCALFUNCTION__ROWS_NEWEST_FIRST
	);
	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "events");
	JSON_ARRAY_BEGIN(REPLY);

	/* AGAIN: A FILE'S COMPUTER IS ONLY KNOWN AFTER THE READING (ITS 4624) */
	for (INDEX = 0; (INDEX < ROWS.COUNT) && (INDEX < LIMIT); INDEX++)
		if (!LOCALFUNCTION__IGNORE_ROW(IGNORED, ROWS.ITEMS[INDEX].JSON))
			JSON_RAW(REPLY, ROWS.ITEMS[INDEX].JSON);

	JSON_ARRAY_END(REPLY);
	JSON_KEY(REPLY, "more");
	JSON_BOOL(
		REPLY,
		MORE || FILE_MORE || INWAY_MORE || (ROWS.COUNT > LIMIT)
	);

	if (STATUS != ERROR_SUCCESS)
	{
		ERROR_TEXT(STATUS, WHY, sizeof(WHY));
		JSON_KEY(REPLY, "error");
		JSON_STRING(REPLY, WHY);
	}

	JSON_OBJECT_END(REPLY);
	LOCALFUNCTION__ROWS_FREE(&ROWS);
	free(IGNORED);
	return (0);
}

/* WHAT IS RECORDED NOW, AS WINDOWS SAYS (NOT AS IT WAS LAST SET HERE) */
static void
	LOCALFUNCTION__LOGS_SETTINGS_JSON(S_JSON *JSON)
{
	S_LOGS		LOGS;
	S_WATCH_JOB	JOB;
	S_IGNORES	*IGNORED;
	int			INDEX;

	LOCALFUNCTION__LOGS_LOAD(&LOGS);
	IGNORED = LOCALFUNCTION__IGNORE_LOAD();
	JSON_OBJECT_BEGIN(JSON);
	JSON_KEY(JSON, "actions");
	JSON_BOOL(JSON, LOGS.ACTIONS);
	JSON_KEY(JSON, "max_mb");
	JSON_INT(JSON, LOGS.MAX_MB);
	JSON_KEY(JSON, "folder");
	JSON_WSTRING(JSON, LOGS.FOLDER);
	JSON_KEY(JSON, "files");
	JSON_INT(JSON, LOGS.FILES);
	JSON_KEY(JSON, "audit");
	JSON_OBJECT_BEGIN(JSON);
	JSON_KEY(JSON, "signins");
	JSON_BOOL(JSON, LOCALFUNCTION__AUDIT_ON(&G_AUDIT_LOGON));
	JSON_KEY(JSON, "accounts");
	JSON_BOOL(JSON, LOCALFUNCTION__AUDIT_ON(&G_AUDIT_USERS));
	JSON_KEY(JSON, "shares");
	JSON_BOOL(JSON, LOCALFUNCTION__AUDIT_ON(&G_AUDIT_SHARES));
	JSON_KEY(JSON, "files");
	JSON_BOOL(JSON, LOCALFUNCTION__AUDIT_ON(&G_AUDIT_FILES));
	JSON_OBJECT_END(JSON);
	JSON_KEY(JSON, "security");
	LOCALFUNCTION__EVT_CONFIG_JSON(JSON);
	JSON_KEY(JSON, "ignore");
	JSON_ARRAY_BEGIN(JSON);

	for (INDEX = 0; (IGNORED != NULL) && (INDEX < IGNORED->COUNT); INDEX++)
	{
		JSON_OBJECT_BEGIN(JSON);
		JSON_KEY(JSON, "kind");
		JSON_STRING(
			JSON,
			LOCALFUNCTION__IGNORE_NAME(IGNORED->ITEMS[INDEX].KIND)
		);
		JSON_KEY(JSON, "value");
		JSON_WSTRING(JSON, IGNORED->ITEMS[INDEX].VALUE);
		JSON_OBJECT_END(JSON);
	}

	JSON_ARRAY_END(JSON);
	free(IGNORED);
	JSON_KEY(JSON, "job");
	LOCALFUNCTION__JOB_JSON(JSON);
	JSON_KEY(JSON, "shared");
	JSON_ARRAY_BEGIN(JSON);
	JOB.MODE = 0;
	JOB.AGAIN = 0;
	JOB.STATUS = ERROR_SUCCESS;
	JOB.JSON = JSON;
	JOB.PATH = NULL;
	LOCALFUNCTION__LOGS_SHARES(&LOCALFUNCTION__LOGS_LIST_ONE, &JOB);
	JSON_ARRAY_END(JSON);
	JSON_OBJECT_END(JSON);
}

static int
	CMD_LOGS_SETTINGS(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	(void)ARGS;
	(void)ERR;
	(void)ERR_SIZE;
	LOCALFUNCTION__LOGS_SETTINGS_JSON(REPLY);
	return (0);
}

/*
# {actions, folder, max_mb, files: 0|1|2, again, signins, accounts, shares,
# security_mb, archive, security_folder}: ONLY WHAT IS GIVEN CHANGES.
# ANSWERS THE NEW SETTINGS (AS logs.settings).
*/
static int
	CMD_LOGS_CONFIGURE(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	S_LOGS	LOGS;
	WCHAR	*TEXT;
	DWORD	STATUS;
	ULONG	ON;
	int		ARCHIVE;

	LOCALFUNCTION__LOGS_LOAD(&LOGS);
	LOGS.ACTIONS = ARG_BOOL(ARGS, "actions", LOGS.ACTIONS);
	LOGS.MAX_MB = (int)ARG_INT(ARGS, "max_mb", LOGS.MAX_MB);

	if ((LOGS.MAX_MB < 1) || (LOGS.MAX_MB > 1024))
		LOGS.MAX_MB = 10;

	TEXT = ARG_WIDE(ARGS, "folder");

	if (
		(TEXT != NULL) &&
		(lstrlenW(TEXT) > 3) &&
		(lstrlenW(TEXT) < MAX_PATH - 32)
	)
		lstrcpyW(LOGS.FOLDER, TEXT);

	free(TEXT);
	STATUS = ERROR_SUCCESS;

	if (ARG_HAS(ARGS, "files"))
	{
		LOGS.FILES = (int)ARG_INT(ARGS, "files", 0);

		if ((LOGS.FILES < 0) || (LOGS.FILES > 2))
			LOGS.FILES = 0;

		/* THE FOLDERS IN THE BACKGROUND: logs.settings TELLS HOW FAR */
		LOGS_JOB_SHARES(LOGS.FILES, NULL, ARG_BOOL(ARGS, "again", 0));
		ON = 0;

		if (LOGS.FILES > 0)
			ON = LOCALMACRO__AUDIT_SUCCESS;

		STATUS = LOCALFUNCTION__AUDIT_SET(&G_AUDIT_FILES, ON);
	}

	if ((STATUS == ERROR_SUCCESS) && ARG_HAS(ARGS, "signins"))
	{
		ON = 0;

		if (ARG_BOOL(ARGS, "signins", 0))
			ON = LOCALMACRO__AUDIT_YES;

		STATUS = LOCALFUNCTION__AUDIT_SET(&G_AUDIT_LOGON, ON);
		LOCALFUNCTION__AUDIT_SET(
			&G_AUDIT_LOGOFF,
			ON & LOCALMACRO__AUDIT_SUCCESS
		);
		LOCALFUNCTION__AUDIT_SET(
			&G_AUDIT_LOCKOUT,
			ON & LOCALMACRO__AUDIT_SUCCESS
		);
	}

	if ((STATUS == ERROR_SUCCESS) && ARG_HAS(ARGS, "accounts"))
	{
		ON = 0;

		if (ARG_BOOL(ARGS, "accounts", 0))
			ON = LOCALMACRO__AUDIT_YES;

		STATUS = LOCALFUNCTION__AUDIT_SET(&G_AUDIT_USERS, ON);
		LOCALFUNCTION__AUDIT_SET(
			&G_AUDIT_GROUPS,
			ON & LOCALMACRO__AUDIT_SUCCESS
		);
	}

	if ((STATUS == ERROR_SUCCESS) && ARG_HAS(ARGS, "shares"))
	{
		ON = 0;

		if (ARG_BOOL(ARGS, "shares", 0))
			ON = LOCALMACRO__AUDIT_YES;

		STATUS = LOCALFUNCTION__AUDIT_SET(&G_AUDIT_SHARES, ON);
	}

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Changing Windows' auditing", STATUS));

	TEXT = ARG_WIDE(ARGS, "security_folder");

	if (
		ARG_HAS(ARGS, "security_mb") ||
		ARG_HAS(ARGS, "archive") ||
		((TEXT != NULL) && (TEXT[0] != L'\0'))
	)
	{
		if ((TEXT != NULL) && (TEXT[0] != L'\0'))
			LOCALFUNCTION__LOGS_MAKE_FOLDER(TEXT, NULL);

		ARCHIVE = -1; /* AS IT IS */

		if (ARG_HAS(ARGS, "archive"))
			ARCHIVE = ARG_BOOL(ARGS, "archive", 0);

		STATUS = LOCALFUNCTION__EVT_CONFIGURE(
			ARG_INT(ARGS, "security_mb", 0),
			ARCHIVE,
			TEXT
		);
	}

	free(TEXT);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Changing the Security log", STATUS));

	STATUS = (DWORD)LOCALFUNCTION__LOGS_SAVE(&LOGS);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Saving the log settings", STATUS));

	LOCALFUNCTION__LOGS_FOLDER(LOGS.FOLDER);
	LOCALFUNCTION__LOGS_SETTINGS_JSON(REPLY);
	return (0);
}

/* {cmd, args, by}: A CHANGE MADE IN THE WINDOW'S OWN PROCESS (main.c) */
static int
	CMD_LOGS_ADD(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	(void)REPLY;

	if (!LOGS_IS_CHANGE(ARG_STRING(ARGS, "cmd")))
		return (FAIL_TEXT(ERR, ERR_SIZE, "Not a change"));

	LOGS_ACTION(
		ARG_STRING(ARGS, "cmd"),
		wv_get(ARGS, "args"),
		ARG_STRING(ARGS, "by")
	);
	return (0);
}

/*
# {kind: "who" | "path" | "pc", value, remove}: ADDS TO OR TAKES OUT OF THE
# IGNORE LIST, AND ANSWERS THE SETTINGS (AS logs.settings).
*/
static int
	CMD_LOGS_IGNORE(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	S_IGNORES	*LIST;
	S_LOGS		LOGS;
	WCHAR		*VALUE;
	char		KIND;
	int			REMOVE;
	int			INDEX;
	int			AT;
	DWORD		STATUS;

	KIND = LOCALFUNCTION__IGNORE_KIND(ARG_STRING(ARGS, "kind"));
	VALUE = ARG_WIDE(ARGS, "value");
	REMOVE = ARG_BOOL(ARGS, "remove", 0);
	LIST = LOCALFUNCTION__IGNORE_LOAD();

	if (
		(KIND == 0) ||
		(VALUE == NULL) ||
		(VALUE[0] == L'\0') ||
		(lstrlenW(VALUE) >= MAX_PATH) ||
		(LIST == NULL)
	)
	{
		free(VALUE);
		free(LIST);
		return (FAIL_TEXT(ERR, ERR_SIZE, "Pick what to ignore"));
	}

	AT = 0;

	for (INDEX = 0; INDEX < LIST->COUNT; INDEX++)
	{
		if (
			(LIST->ITEMS[INDEX].KIND == KIND) &&
			(lstrcmpiW(LIST->ITEMS[INDEX].VALUE, VALUE) == 0)
		)
			continue ; /* TAKEN OUT, OR ADDED AGAIN BELOW */

		LIST->ITEMS[AT++] = LIST->ITEMS[INDEX];
	}

	LIST->COUNT = AT;

	if (!REMOVE && (LIST->COUNT < LOCALMACRO__IGNORE_MAX))
	{
		LIST->ITEMS[LIST->COUNT].KIND = KIND;
		lstrcpynW(LIST->ITEMS[LIST->COUNT].VALUE, VALUE, MAX_PATH);
		LIST->COUNT++;
	}

	STATUS = (DWORD)LOCALFUNCTION__IGNORE_SAVE(LIST);

	if ((STATUS == ERROR_SUCCESS) && (KIND == 'p') && REMOVE)
	{
		/* IT TAKES FROM ABOVE AGAIN; A SHARED FOLDER ITSELF GETS ITS ENTRY */
		LOGS_JOB_ADD(VALUE, LOCALMACRO__JOB_UNSKIP);
		LOCALFUNCTION__LOGS_LOAD(&LOGS);

		if (LOGS.FILES > 0)
			LOGS_JOB_SHARES(LOGS.FILES, VALUE, 0);
	}
	else if ((STATUS == ERROR_SUCCESS) && (KIND == 'p'))
		LOGS_JOB_ADD(VALUE, LOCALMACRO__JOB_SKIP);

	free(VALUE);
	free(LIST);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Changing the folder's recording", STATUS));

	LOCALFUNCTION__LOGS_SETTINGS_JSON(REPLY);
	return (0);
}

/* "STOP" ON THE JOB; ANSWERS THE SETTINGS (AS logs.settings) */
static int
	CMD_LOGS_STOP(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	(void)ARGS;
	(void)ERR;
	(void)ERR_SIZE;
	LOGS_JOB_STOP();
	LOCALFUNCTION__LOGS_SETTINGS_JSON(REPLY);
	return (0);
}

/* THE WHOLE SECURITY LOG AS AN .evtx FILE, FOR EVENT VIEWER OR A BACKUP */
static int
	CMD_LOGS_EXPORT(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	WCHAR	*PATH;
	DWORD	STATUS;

	(void)REPLY;
	PATH = ARG_WIDE(ARGS, "path");

	if ((PATH == NULL) || (PATH[0] == L'\0'))
	{
		free(PATH);
		return (FAIL_TEXT(ERR, ERR_SIZE, "Pick a file"));
	}

	STATUS = ERROR_PROC_NOT_FOUND;

	if (LOCALFUNCTION__EVT_LOAD())
	{
		STATUS = ERROR_SUCCESS;

		if (
			!G_EVT.EXPORT(
				NULL, L"Security", L"*", PATH, LOCALMACRO__EVT_EXPORT_CHANNEL
			)
		)
			STATUS = GetLastError();
	}

	free(PATH);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Saving the Security log", STATUS));

	return (0);
}

/* {path, text}: A CSV OR TEXT FILE THE PAGE MADE, UTF-8 WITH ITS BOM */
static int
	CMD_HERE_FILE_SAVE(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR		*PATH;
	const char	*TEXT;
	HANDLE		FILE;
	DWORD		DONE;
	DWORD		STATUS;

	(void)REPLY;
	PATH = ARG_WIDE(ARGS, "path");
	TEXT = ARG_STRING(ARGS, "text");

	if ((PATH == NULL) || (TEXT == NULL))
	{
		free(PATH);
		return (FAIL_TEXT(ERR, ERR_SIZE, "Pick a file"));
	}

	FILE = CreateFileW(
		PATH,
		GENERIC_WRITE,
		0,
		NULL,
		CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL,
		NULL
	);
	free(PATH);

	if (FILE == INVALID_HANDLE_VALUE)
		return (FAIL(ERR, ERR_SIZE, "Saving the file", GetLastError()));

	STATUS = ERROR_SUCCESS;

	if (
		!WriteFile(FILE, "\xEF\xBB\xBF", 3, &DONE, NULL) ||
		!WriteFile(FILE, TEXT, (DWORD)strlen(TEXT), &DONE, NULL)
	)
		STATUS = GetLastError();

	CloseHandle(FILE);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Saving the file", STATUS));

	return (0);
}

/* {path}: A FOLDER IN EXPLORER (ONLY A FOLDER THAT IS THERE) */
static int
	CMD_HERE_OPEN_FOLDER(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR	*PATH;
	DWORD	FLAGS;

	(void)REPLY;
	PATH = ARG_WIDE(ARGS, "path");
	FLAGS = INVALID_FILE_ATTRIBUTES;

	if (PATH != NULL)
		FLAGS = GetFileAttributesW(PATH);

	if (
		(FLAGS == INVALID_FILE_ATTRIBUTES) ||
		!(FLAGS & FILE_ATTRIBUTE_DIRECTORY)
	)
	{
		free(PATH);
		return (FAIL_TEXT(ERR, ERR_SIZE, "The folder is not there yet"));
	}

	ShellExecuteW(NULL, L"open", L"explorer.exe", PATH, NULL, SW_SHOWNORMAL);
	free(PATH);
	return (0);
}
/* **************************** [^] COMMANDS [^] **************************** */

#endif /* !LOGS_H */
