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
# : License - MIT       :: Update - 2026/12/01 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/
/******************************************************************************\
|* __________________________________________________________________________ *|
|*|                                   LOGS                                   |*|
|*|__________________________________________________________________________|*|
|*|             ________                                                     |*|
|*| WHO DID WHAT. TWO SOURCES, READ TOGETHER, NEWEST FIRST: - USRMNGR'S OWN  |*|
|*| LOG: EVERY CHANGE MADE WITH THIS PROGRAM, ONE JSON LINE IN               |*|
|*| %ProgramData%\USRMNGR\Logs\USRMNGR.log (THE FOLDER IS A SETTING): WHEN,  |*|
|*| WHICH WINDOWS USER, WHICH COMMAND, ON WHAT. NEVER A PASSWORD. WHEN IT IS |*|
|*| BIGGER THAN ITS LIMIT IT BECOMES USRMNGR.old.log AND A NEW ONE STARTS.   |*|
|*| ONLY ADMINISTRATORS CAN CHANGE THE FOLDER. - WINDOWS' SECURITY LOG, WHAT |*|
|*| WINDOWS' AUDITING RECORDS ONCE IT IS ON: SIGN-INS AND FAILED ONES (4624, |*|
|*| 4625, 4647, 4740), ACCOUNT AND GROUP CHANGES (4720 TO 4781), SHARES      |*|
|*| OPENED FROM OTHER COMPUTERS AND SHARES CHANGED (5140 TO 5144) AND FILES  |*|
|*| CHANGED, DELETED OR OPENED IN THE SHARED FOLDERS (4663, WITH THE         |*|
|*| COMPUTER THEY CAME FROM, FROM ITS 4624). THE SETTINGS TURN WINDOWS'      |*|
|*| AUDIT POLICY ON OR OFF, PUT THE AUDIT ENTRY ON EVERY SHARED FOLDER, AND  |*|
|*| SET THE SECURITY LOG'S SIZE, PLACE AND WHAT HAPPENS WHEN IT IS FULL. ALL |*|
|*| OF IT NEEDS THE ADMINISTRATOR HELPER. wevtapi.dll IS LOADED HERE, SO     |*|
|*| MAKE.bat NEEDS NO NEW LIBRARY.                                           |*|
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
|* : 8| await usrmngr.call("logs.export", { path: "D:\\Security.evtx" });   : *|
|* : 9|                                                                     : *|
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
		"name",       "full_name", "path",    "share",   "server", "remote",
		"target",     "computer",  "user",    "email",   "app",    "host",
		"queue",      "driver",    "local",   "folder",  "id",     "what",
		"how",        "rights",    "sid",     "account", "kind",   "in_server",
		"out_server", "inf",       "enabled", "admin",   "files",  NULL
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
/* WHICH OF OUR TWO ENTRIES A FOLDER HAS: 0 NONE, 1 CHANGES, 2 ALSO OPENS */
static int
	LOCALFUNCTION__WATCH_STATE(PACL SACL)
{
	SYSTEM_AUDIT_ACE			*ACE;
	SID_IDENTIFIER_AUTHORITY	WORLD = { SECURITY_WORLD_SID_AUTHORITY };
	PSID						EVERYONE;
	WORD						INDEX;
	int							STATE;

	STATE = 0;

	if (
		(SACL == NULL) ||
		!AllocateAndInitializeSid(
			&WORLD, 1, SECURITY_WORLD_RID, 0, 0, 0, 0, 0, 0, 0, &EVERYONE
		)
	)
		return (0);

	for (INDEX = 0; INDEX < SACL->AceCount; INDEX++)
	{
		if (
			!GetAce(SACL, INDEX, (LPVOID *)&ACE) ||
			(ACE->Header.AceType != SYSTEM_AUDIT_ACE_TYPE) ||
			!EqualSid((PSID)&ACE->SidStart, EVERYONE)
		)
			continue ;

		if (ACE->Mask == LOCALMACRO__MASK_CHANGES)
			STATE = 1;
		else if (ACE->Mask == LOCALMACRO__MASK_OPENS)
			STATE = 2;
	}

	FreeSid(EVERYONE);
	return (STATE);
}

/*
# PUTS OUR AUDIT ENTRY ON A FOLDER (MODE 1 OR 2) OR TAKES IT OFF (0); THE
# OTHER ENTRIES STAY. WINDOWS COPIES IT DOWN TO EVERY FILE, WHICH TAKES A
# WHILE IN A BIG FOLDER. NEEDS SeSecurityPrivilege (WORKER_PRIVILEGES).
*/
static DWORD
	LOGS_WATCH(const WCHAR *PATH, int MODE)
{
	SID_IDENTIFIER_AUTHORITY	WORLD = { SECURITY_WORLD_SID_AUTHORITY };
	PSECURITY_DESCRIPTOR		SD;
	ACL_SIZE_INFORMATION		SIZES;
	SYSTEM_AUDIT_ACE			*ACE;
	PSID						EVERYONE;
	PACL						OLD;
	PACL						NEW;
	DWORD						ROOM;
	DWORD						STATUS;
	DWORD						MASK;
	WORD						INDEX;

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

	if (
		!AllocateAndInitializeSid(
			&WORLD, 1, SECURITY_WORLD_RID, 0, 0, 0, 0, 0, 0, 0, &EVERYONE
		)
	)
	{
		LocalFree(SD);
		return (GetLastError());
	}

	ROOM = sizeof(ACL) + sizeof(SYSTEM_AUDIT_ACE) + 64;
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
				(ACE->Header.AceFlags & INHERITED_ACE)
			)
				continue ;

			if (
				(ACE->Header.AceType == SYSTEM_AUDIT_ACE_TYPE) &&
				EqualSid((PSID)&ACE->SidStart, EVERYONE) &&
				(
					(ACE->Mask == LOCALMACRO__MASK_CHANGES) ||
					(ACE->Mask == LOCALMACRO__MASK_OPENS)
				)
			)
				continue ; /* OURS: PUT BACK BELOW AS IT IS ASKED NOW */

			AddAce(NEW, ACL_REVISION, MAXDWORD, ACE, ACE->Header.AceSize);
		}

		MASK = LOCALMACRO__MASK_CHANGES;

		if (MODE == 2)
			MASK = LOCALMACRO__MASK_OPENS;

		if (
			(MODE > 0) &&
			!AddAuditAccessAceEx(
				NEW,
				ACL_REVISION,
				OBJECT_INHERIT_ACE | CONTAINER_INHERIT_ACE,
				MASK,
				EVERYONE,
				TRUE,
				FALSE
			)
		)
			STATUS = GetLastError();

		if (STATUS == ERROR_SUCCESS)
			STATUS = SetNamedSecurityInfoW(
				(LPWSTR)PATH,
				SE_FILE_OBJECT,
				SACL_SECURITY_INFORMATION,
				NULL,
				NULL,
				NULL,
				NEW
			);
	}

	free(NEW);
	FreeSid(EVERYONE);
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
	int		MODE;
	DWORD	STATUS; /* THE FIRST ERROR */
	S_JSON	*JSON; /* LISTING ONLY */
}	S_WATCH_JOB;

static void
	LOCALFUNCTION__LOGS_WATCH_ONE(
		const WCHAR *PATH,
		const WCHAR *NAME,
		void *DATA
	)
{
	S_WATCH_JOB	*JOB;
	DWORD		STATUS;

	(void)NAME;
	JOB = (S_WATCH_JOB *)DATA;
	STATUS = LOGS_WATCH(PATH, JOB->MODE);

	if ((STATUS != ERROR_SUCCESS) && (JOB->STATUS == ERROR_SUCCESS))
		JOB->STATUS = STATUS;
}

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

	JOB = (S_WATCH_JOB *)DATA;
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
		JSON_INT(JOB->JSON, LOCALFUNCTION__WATCH_STATE(SACL));
	else
		JSON_INT(JOB->JSON, -1); /* NOT READABLE */

	JSON_OBJECT_END(JOB->JSON);

	if (SD != NULL)
		LocalFree(SD);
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
		LOGS_WATCH(PATH, LOGS.FILES);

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
		int *MORE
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
		int FIRST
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
			((WIDE == NULL) || LOCALFUNCTION__LOGS_MATCH(WIDE, NEEDLE))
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
# {kinds:["usrmngr","signins","accounts","shares","files"], since, before
# (MS, 0 = NOW), limit, text} -> {"events":[...],"more":..,"error":..}.
# "error" IS SET WHEN THE SECURITY LOG COULD NOT BE READ: USRMNGR'S OWN
# LOG IS STILL THERE.
*/
static int
	CMD_LOGS_READ(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	S_LOGS		LOGS;
	S_ROWS		ROWS;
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
	int		INDEX;
	int		OWN;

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

	for (INDEX = 0; INDEX < wv_count(KINDS); INDEX++)
		if (
			(wv_string(wv_at(KINDS, INDEX)) != NULL) &&
			(strcmp(wv_string(wv_at(KINDS, INDEX)), "usrmngr") == 0)
		)
			OWN = 1;

	MORE = 0;
	STATUS = LOCALFUNCTION__EVT_READ(
		&ROWS,
		KINDS,
		SINCE,
		BEFORE,
		LIMIT,
		NEEDLE,
		LOGS.FILES == 2,
		&MORE
	);
	FILE_MORE = 0;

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
			INDEX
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
				INDEX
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

	for (INDEX = 0; (INDEX < ROWS.COUNT) && (INDEX < LIMIT); INDEX++)
		JSON_RAW(REPLY, ROWS.ITEMS[INDEX].JSON);

	JSON_ARRAY_END(REPLY);
	JSON_KEY(REPLY, "more");
	JSON_BOOL(REPLY, MORE || FILE_MORE || (ROWS.COUNT > LIMIT));

	if (STATUS != ERROR_SUCCESS)
	{
		ERROR_TEXT(STATUS, WHY, sizeof(WHY));
		JSON_KEY(REPLY, "error");
		JSON_STRING(REPLY, WHY);
	}

	JSON_OBJECT_END(REPLY);
	LOCALFUNCTION__ROWS_FREE(&ROWS);
	return (0);
}

/* WHAT IS RECORDED NOW, AS WINDOWS SAYS (NOT AS IT WAS LAST SET HERE) */
static void
	LOCALFUNCTION__LOGS_SETTINGS_JSON(S_JSON *JSON)
{
	S_LOGS		LOGS;
	S_WATCH_JOB	JOB;

	LOCALFUNCTION__LOGS_LOAD(&LOGS);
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
	JSON_KEY(JSON, "shared");
	JSON_ARRAY_BEGIN(JSON);
	JOB.MODE = 0;
	JOB.STATUS = ERROR_SUCCESS;
	JOB.JSON = JSON;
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
# {actions, folder, max_mb, files: 0|1|2, signins, accounts, shares,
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
	S_LOGS		LOGS;
	S_WATCH_JOB	JOB;
	WCHAR		*TEXT;
	DWORD		STATUS;
	ULONG		ON;
	int			ARCHIVE;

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

		JOB.MODE = LOGS.FILES;
		JOB.STATUS = ERROR_SUCCESS;
		JOB.JSON = NULL;
		LOCALFUNCTION__LOGS_SHARES(&LOCALFUNCTION__LOGS_WATCH_ONE, &JOB);
		ON = 0;

		if (LOGS.FILES > 0)
			ON = LOCALMACRO__AUDIT_SUCCESS;

		STATUS = LOCALFUNCTION__AUDIT_SET(&G_AUDIT_FILES, ON);

		if ((STATUS == ERROR_SUCCESS) && (JOB.STATUS != ERROR_SUCCESS))
			STATUS = JOB.STATUS;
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
