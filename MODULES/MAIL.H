/******************************************************************************\
# H - MAIL                                       #       Maximum Tension       #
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
|*|                                   MAIL                                   |*|
|*|__________________________________________________________________________|*|
|*|             ________                                                     |*|
|*| THE MAIL ACCOUNTS OF THE WINDOWS USER IN CLASSIC OUTLOOK (2010 TO 2021   |*|
|*| AND MICROSOFT 365), WINDOWS LIVE MAIL AND THUNDERBIRD: IMAP OR POP3 IN,  |*|
|*| SMTP OUT, WITH THEIR SERVERS, PORTS, ENCRYPTION, USER NAMES AND          |*|
|*| PASSWORDS. EVERY COMMAND IS "here.": THE ACCOUNTS AND THE ENCRYPTED      |*|
|*| PASSWORDS BELONG TO THE USER, NOT TO THE ADMINISTRATOR HELPER. A PROGRAM |*|
|*| THAT IS OPEN WRITES ITS OWN SETTINGS BACK WHEN IT CLOSES, SO SAVING      |*|
|*| NEEDS IT CLOSED FIRST. - OUTLOOK:                                        |*|
|*| HKCU\...\Outlook\Profiles\<PROFILE>\9375CFF0...\<ACCOUNT>, THE PASSWORD  |*|
|*| ENCRYPTED FOR THE USER (CryptProtectData). NEW ACCOUNTS: OUTLOOK'S OWN   |*|
|*| MAIL SETUP (mlcfg32.cpl). - WINDOWS LIVE MAIL: AN account{...}.oeaccount |*|
|*| XML FILE PER ACCOUNT. IT ASKS FOR A CHANGED PASSWORD ITSELF. -           |*|
|*| THUNDERBIRD: prefs.js OF EVERY PROFILE, NEW ACCOUNTS TOO. IT ASKS FOR A  |*|
|*| CHANGED PASSWORD ITSELF.                                                 |*|
|*|__________________________________________________________________________|*|
|*'..........................................................................'*|
|* :                                                                        : *|
|* :  v [PAGE (JAVASCRIPT)]                                                 : *|
|* : 1|                                                                     : *|
|* : 2| await usrmngr.call("here.mail.list", {});                           : *|
|* : 3| await usrmngr.call("here.mail.save", { app: "outlook", id: "...",   : *|
|* : 4|     in_server: "mail.example.com", in_port: 993, in_security: "ssl  : *|
|* : 5|     password: "..." });                                             : *|
|* : 6| await usrmngr.call("here.mail.close", { app: "thunderbird" });      : *|
|* : 7| await usrmngr.call("here.mail.open", { app: "outlook" });           : *|
|* : 8| await usrmngr.call("here.mail.delete", { app: "thunderbird", id: "  : *|
|* : 9|                                                                     : *|
|* :                                                                        : *|
|* '........................................................................' *|
\******************************************************************************/

#ifndef MAIL_H
#define MAIL_H 202612 /* VERSION */

/* **************************** [v] INCLUDES [v] **************************** */
#include "COMMON.H"
/******* """"""""""
 * typedef struct S_JSON	S_JSON;
 * static void				JSON_OBJECT_BEGIN(S_JSON *);
 * static void				JSON_OBJECT_END(S_JSON *);
 * static void				JSON_ARRAY_BEGIN(S_JSON *);
 * static void				JSON_ARRAY_END(S_JSON *);
 * static void				JSON_KEY(S_JSON *, const char *);
 * static void				JSON_STRING(S_JSON *, const char *);
 * static void				JSON_WSTRING(S_JSON *, const WCHAR *);
 * static void				JSON_INT(S_JSON *, long long);
 * static void				JSON_BOOL(S_JSON *, int);
 * static int				FAIL(char *, size_t, const char *, DWORD);
 * static int				FAIL_TEXT(char *, size_t, const char *);
 * static const char		*ARG_STRING(wv_value *, const char *);
 * static WCHAR				*ARG_WIDE(wv_value *, const char *);
 * static int				ARG_BOOL(wv_value *, const char *, int);
 * static long				ARG_INT(wv_value *, const char *, long);
 * static WCHAR				*UTF8_TO_WIDE(const char *);
 * static char				*WIDE_TO_UTF8(const WCHAR *);
 * static int				PROCESS_IS_ELEVATED(void);
 */
#include <tlhelp32.h>
/******* """"""""""""
 * HANDLE	CreateToolhelp32Snapshot(DWORD, DWORD);
 * BOOL		Process32FirstW(HANDLE, LPPROCESSENTRY32W);
 * BOOL		Process32NextW(HANDLE, LPPROCESSENTRY32W);
 */
#include <wincrypt.h>
/******* """"""""""""
 * DATA_BLOB;
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* ************************** [v] ONE ACCOUNT [v] *************************** */
#define LOCALMACRO__MAIL_TEXT 256

/* WHAT THE PAGE SEES OF AN ACCOUNT, THE SAME FOR THE THREE PROGRAMS */
typedef struct S_MAIL
{
	char	APP[16]; /* "outlook", "wlm", "thunderbird" */
	WCHAR	ID[1024]; /* REGISTRY KEY, FILE, OR "PROFILE|accountN" */
	WCHAR	PROFILE[LOCALMACRO__MAIL_TEXT];
	WCHAR	NAME[LOCALMACRO__MAIL_TEXT];
	WCHAR	DISPLAY[LOCALMACRO__MAIL_TEXT]; /* "YOUR NAME" ON SENT MAIL */
	WCHAR	EMAIL[LOCALMACRO__MAIL_TEXT];
	int		POP3; /* 0 = IMAP */
	WCHAR	IN_SERVER[LOCALMACRO__MAIL_TEXT];
	DWORD	IN_PORT;
	int		IN_SECURITY; /* 0 NONE, 1 SSL/TLS, 2 STARTTLS, 3 AUTO */
	WCHAR	IN_USER[LOCALMACRO__MAIL_TEXT];
	int		IN_SPA; /* SECURE PASSWORD AUTHENTICATION */
	int		IN_PASSWORD; /* A PASSWORD IS SAVED */
	WCHAR	OUT_SERVER[LOCALMACRO__MAIL_TEXT];
	DWORD	OUT_PORT;
	int		OUT_SECURITY;
	int		OUT_AUTH; /* 0 NONE, 1 SAME AS INCOMING, 2 ITS OWN */
	WCHAR	OUT_USER[LOCALMACRO__MAIL_TEXT];
	int		OUT_PASSWORD;
	int		LEAVE; /* POP3: KEEP A COPY ON THE SERVER. -1 = NOT KNOWN */
	int		EXCHANGE; /* EXCHANGE, MICROSOFT 365, OUTLOOK.COM: ONLY SHOWN */
}	S_MAIL;

static const char	*G_MAIL_SECURITY[4] = { "none", "ssl", "starttls", "auto" };
static const char	*G_MAIL_AUTH[3] = { "none", "same", "own" };

static void
	LOCALFUNCTION__MAIL_COPY(WCHAR *TO, const WCHAR *FROM)
{
	lstrcpynW(TO, WTEXT_OR(FROM, L""), LOCALMACRO__MAIL_TEXT);
}

static int
	LOCALFUNCTION__MAIL_PICK(
		const char *TEXT,
		const char **NAMES,
		int COUNT,
		int FALLBACK
	)
{
	int	INDEX;

	for (INDEX = 0; (TEXT != NULL) && (INDEX < COUNT); INDEX++)
		if (strcmp(TEXT, NAMES[INDEX]) == 0)
			return (INDEX);

	return (FALLBACK);
}

static void
	LOCALFUNCTION__MAIL_JSON(S_JSON *JSON, const S_MAIL *MAIL)
{
	JSON_OBJECT_BEGIN(JSON);
	JSON_KEY(JSON, "app");
	JSON_STRING(JSON, MAIL->APP);
	JSON_KEY(JSON, "id");
	JSON_WSTRING(JSON, MAIL->ID);
	JSON_KEY(JSON, "profile");
	JSON_WSTRING(JSON, MAIL->PROFILE);
	JSON_KEY(JSON, "name");
	JSON_WSTRING(JSON, MAIL->NAME);
	JSON_KEY(JSON, "display");
	JSON_WSTRING(JSON, MAIL->DISPLAY);
	JSON_KEY(JSON, "email");
	JSON_WSTRING(JSON, MAIL->EMAIL);
	JSON_KEY(JSON, "kind");

	if (MAIL->EXCHANGE)
		JSON_STRING(JSON, "exchange");
	else if (MAIL->POP3)
		JSON_STRING(JSON, "pop3");
	else
		JSON_STRING(JSON, "imap");

	JSON_KEY(JSON, "in_server");
	JSON_WSTRING(JSON, MAIL->IN_SERVER);
	JSON_KEY(JSON, "in_port");
	JSON_INT(JSON, MAIL->IN_PORT);
	JSON_KEY(JSON, "in_security");
	JSON_STRING(JSON, G_MAIL_SECURITY[MAIL->IN_SECURITY & 3]);
	JSON_KEY(JSON, "in_user");
	JSON_WSTRING(JSON, MAIL->IN_USER);
	JSON_KEY(JSON, "in_spa");
	JSON_BOOL(JSON, MAIL->IN_SPA);
	JSON_KEY(JSON, "in_password");
	JSON_BOOL(JSON, MAIL->IN_PASSWORD);
	JSON_KEY(JSON, "out_server");
	JSON_WSTRING(JSON, MAIL->OUT_SERVER);
	JSON_KEY(JSON, "out_port");
	JSON_INT(JSON, MAIL->OUT_PORT);
	JSON_KEY(JSON, "out_security");
	JSON_STRING(JSON, G_MAIL_SECURITY[MAIL->OUT_SECURITY & 3]);
	JSON_KEY(JSON, "out_auth");
	JSON_STRING(JSON, G_MAIL_AUTH[MAIL->OUT_AUTH % 3]);
	JSON_KEY(JSON, "out_user");
	JSON_WSTRING(JSON, MAIL->OUT_USER);
	JSON_KEY(JSON, "out_password");
	JSON_BOOL(JSON, MAIL->OUT_PASSWORD);
	JSON_KEY(JSON, "leave");
	JSON_INT(JSON, MAIL->LEAVE);
	JSON_OBJECT_END(JSON);
}

/* THE PAGE'S FORM: EVERY FIELD THE PAGE SENT, OVER WHAT WAS READ */
static void
	LOCALFUNCTION__MAIL_FROM_ARGS(S_MAIL *MAIL, wv_value *ARGS)
{
	static const char *NAMES[] = { "name",      "display", "email",
								   "in_server", "in_user", "out_server",
								   "out_user" };
	WCHAR	*FIELDS[7];
	WCHAR	*TEXT;
	int		INDEX;

	FIELDS[0] = MAIL->NAME;
	FIELDS[1] = MAIL->DISPLAY;
	FIELDS[2] = MAIL->EMAIL;
	FIELDS[3] = MAIL->IN_SERVER;
	FIELDS[4] = MAIL->IN_USER;
	FIELDS[5] = MAIL->OUT_SERVER;
	FIELDS[6] = MAIL->OUT_USER;

	for (INDEX = 0; INDEX < 7; INDEX++)
	{
		TEXT = ARG_WIDE(ARGS, NAMES[INDEX]);

		if (TEXT != NULL)
			LOCALFUNCTION__MAIL_COPY(FIELDS[INDEX], TEXT);

		free(TEXT);
	}

	if (ARG_STRING(ARGS, "kind") != NULL)
		MAIL->POP3 = (strcmp(ARG_STRING(ARGS, "kind"), "pop3") == 0);

	MAIL->IN_PORT = (DWORD)ARG_INT(ARGS, "in_port", (long)MAIL->IN_PORT);
	MAIL->OUT_PORT = (DWORD)ARG_INT(ARGS, "out_port", (long)MAIL->OUT_PORT);
	MAIL->IN_SECURITY = LOCALFUNCTION__MAIL_PICK(
		ARG_STRING(ARGS, "in_security"),
		G_MAIL_SECURITY,
		4,
		MAIL->IN_SECURITY
	);
	MAIL->OUT_SECURITY = LOCALFUNCTION__MAIL_PICK(
		ARG_STRING(ARGS, "out_security"),
		G_MAIL_SECURITY,
		4,
		MAIL->OUT_SECURITY
	);
	MAIL->OUT_AUTH = LOCALFUNCTION__MAIL_PICK(
		ARG_STRING(ARGS, "out_auth"),
		G_MAIL_AUTH,
		3,
		MAIL->OUT_AUTH
	);
	MAIL->IN_SPA = ARG_BOOL(ARGS, "in_spa", MAIL->IN_SPA);

	if (MAIL->LEAVE >= 0)
		MAIL->LEAVE = ARG_BOOL(ARGS, "leave", MAIL->LEAVE);

	if (MAIL->IN_PORT > 65535)
		MAIL->IN_PORT = 0;

	if (MAIL->OUT_PORT > 65535)
		MAIL->OUT_PORT = 0;
}

static DWORD
	LOCALFUNCTION__MAIL_DEFAULT_PORT(int POP3, int SECURITY)
{
	if (POP3)
	{
		if (SECURITY == 1)
			return (995);

		return (110);
	}

	if (SECURITY == 1)
		return (993);

	return (143);
}
/* ************************** [^] ONE ACCOUNT [^] *************************** */

/* ************************** [v] THE PROGRAMS [v] ************************** */
/* 1 WHEN A PROCESS WITH THIS EXE NAME RUNS (ANY USER: IT IS ENOUGH HERE) */
static int
	LOCALFUNCTION__MAIL_RUNNING(const WCHAR *EXE, DWORD *PID)
{
	PROCESSENTRY32W	ENTRY;
	HANDLE			SNAPSHOT;
	int				FOUND;

	FOUND = 0;
	SNAPSHOT = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

	if (SNAPSHOT == INVALID_HANDLE_VALUE)
		return (0);

	ENTRY.dwSize = sizeof(ENTRY);

	if (Process32FirstW(SNAPSHOT, &ENTRY))
	{
		do
		{
			if (lstrcmpiW(ENTRY.szExeFile, EXE) == 0)
			{
				FOUND = 1;

				if (PID != NULL)
					*PID = ENTRY.th32ProcessID;
			}
		} while (!FOUND && Process32NextW(SNAPSHOT, &ENTRY));
	}

	CloseHandle(SNAPSHOT);
	return (FOUND);
}

static const WCHAR *
	LOCALFUNCTION__MAIL_EXE(const char *APP)
{
	if (strcmp(APP, "outlook") == 0)
		return (L"OUTLOOK.EXE");

	if (strcmp(APP, "wlm") == 0)
		return (L"wlmail.exe");

	return (L"thunderbird.exe");
}

/* "Close Outlook first" AND SO ON, WHEN THE PROGRAM IS OPEN */
static int
	LOCALFUNCTION__MAIL_CLOSED(const char *APP, char *ERR, size_t ERR_SIZE)
{
	if (!LOCALFUNCTION__MAIL_RUNNING(LOCALFUNCTION__MAIL_EXE(APP), NULL))
		return (1);

	if (strcmp(APP, "outlook") == 0)
		FAIL_TEXT(ERR, ERR_SIZE, "Close Outlook first");
	else if (strcmp(APP, "wlm") == 0)
		FAIL_TEXT(ERR, ERR_SIZE, "Close Windows Live Mail first");
	else
		FAIL_TEXT(ERR, ERR_SIZE, "Close Thunderbird first");

	return (0);
}

static BOOL CALLBACK
	LOCALFUNCTION__MAIL_CLOSE_WINDOW(HWND WINDOW, LPARAM PID)
{
	DWORD	OWNER;

	OWNER = 0;
	GetWindowThreadProcessId(WINDOW, &OWNER);

	if (
		(OWNER == (DWORD)PID) &&
		IsWindowVisible(WINDOW) &&
		(GetWindow(WINDOW, GW_OWNER) == NULL)
	)
		PostMessageW(WINDOW, WM_CLOSE, 0, 0);

	return (TRUE);
}

/* A REG_SZ OR REG_EXPAND_SZ VALUE (NOT EXPANDED), WITH ITS NUL. 0 = NONE */
static int
	LOCALFUNCTION__MAIL_REG_TEXT(
		HKEY ROOT,
		const WCHAR *PATH,
		const WCHAR *NAME,
		WCHAR *TEXT,
		DWORD BYTES
	)
{
	HKEY	KEY;
	DWORD	TYPE;
	LONG	STATUS;

	TEXT[0] = L'\0';

	if (RegOpenKeyExW(ROOT, PATH, 0, KEY_READ, &KEY) != ERROR_SUCCESS)
		return (0);

	STATUS = RegQueryValueExW(KEY, NAME, NULL, &TYPE, (BYTE *)TEXT, &BYTES);
	RegCloseKey(KEY);

	if (
		(STATUS != ERROR_SUCCESS) ||
		((TYPE != REG_SZ) && (TYPE != REG_EXPAND_SZ))
	)
	{
		TEXT[0] = L'\0';
		return (0);
	}

	TEXT[BYTES / sizeof(WCHAR)] = L'\0';
	return (TEXT[0] != L'\0');
}

/* THE PROGRAM'S EXE FROM "App Paths", AS WINDOWS' Run BOX FINDS IT */
static int
	LOCALFUNCTION__MAIL_APP_PATH(const WCHAR *EXE, WCHAR *PATH, DWORD SIZE)
{
	WCHAR	KEY[MAX_PATH];
	DWORD	BYTES;
	HKEY	ROOTS[2];
	int		INDEX;

	ROOTS[0] = HKEY_CURRENT_USER;
	ROOTS[1] = HKEY_LOCAL_MACHINE;
	wsprintfW(
		KEY,
		L"Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\%s",
		EXE
	);

	for (INDEX = 0; INDEX < 2; INDEX++)
	{
		BYTES = (SIZE - 1) * sizeof(WCHAR);

		if (LOCALFUNCTION__MAIL_REG_TEXT(ROOTS[INDEX], KEY, NULL, PATH, BYTES))
			return (1);
	}

	PATH[0] = L'\0';
	return (0);
}
/* ************************** [^] THE PROGRAMS [^] ************************** */

/* **************************** [v] OUTLOOK [v] ***************************** */
#define LOCALMACRO__OL_ACCOUNTS L"9375CFF0413111d3B88A00104B2A6676"

static const WCHAR *G_OUTLOOK_ROOTS[3] = {
	L"Software\\Microsoft\\Office\\16.0\\Outlook\\Profiles",
	L"Software\\Microsoft\\Office\\15.0\\Outlook\\Profiles",
	L"Software\\Microsoft\\Windows NT\\CurrentVersion\\Windows Messaging "
	L"Subsystem\\Profiles"
};

/* OUTLOOK KEEPS ITS TEXT AS UTF-16 IN REG_BINARY (OLDER ONES AS REG_SZ) */
static int
	LOCALFUNCTION__OL_TEXT(HKEY KEY, const WCHAR *NAME, WCHAR *TEXT)
{
	DWORD	TYPE;
	DWORD	SIZE;

	TEXT[0] = L'\0';
	SIZE = (LOCALMACRO__MAIL_TEXT - 1) * sizeof(WCHAR);

	if (
		(
			RegQueryValueExW(
				KEY, NAME, NULL, &TYPE, (BYTE *)TEXT, &SIZE
			) != ERROR_SUCCESS
		) ||
		((TYPE != REG_BINARY) && (TYPE != REG_SZ))
	)
	{
		TEXT[0] = L'\0';
		return (0);
	}

	TEXT[SIZE / sizeof(WCHAR)] = L'\0';
	return (1);
}

static DWORD
	LOCALFUNCTION__OL_NUMBER(HKEY KEY, const WCHAR *NAME, DWORD FALLBACK)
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

	return (VALUE);
}

static int
	LOCALFUNCTION__OL_HAS(HKEY KEY, const WCHAR *NAME)
{
	DWORD	SIZE;

	SIZE = 0;
	return (
		(RegQueryValueExW(KEY, NAME, NULL, NULL, NULL, &SIZE) == ERROR_SUCCESS
		) &&
		(SIZE > 1)
	);
}

/* THE SAME TYPE AS BEFORE (REG_BINARY FOR A NEW ONE), WITH ITS NUL */
static LONG
	LOCALFUNCTION__OL_SET_TEXT(HKEY KEY, const WCHAR *NAME, const WCHAR *TEXT)
{
	DWORD	TYPE;

	TYPE = REG_BINARY;

	if (RegQueryValueExW(KEY, NAME, NULL, &TYPE, NULL, NULL) != ERROR_SUCCESS)
		TYPE = REG_BINARY;

	if (TYPE != REG_SZ)
		TYPE = REG_BINARY;

	return (RegSetValueExW(
		KEY,
		NAME,
		0,
		TYPE,
		(const BYTE *)TEXT,
		(DWORD)((lstrlenW(TEXT) + 1) * sizeof(WCHAR))
	));
}

static LONG
	LOCALFUNCTION__OL_SET_NUMBER(HKEY KEY, const WCHAR *NAME, DWORD VALUE)
{
	return (RegSetValueExW(
		KEY,
		NAME,
		0,
		REG_DWORD,
		(const BYTE *)&VALUE,
		sizeof(VALUE)
	));
}

/*
# A PASSWORD AS OUTLOOK KEEPS IT: ONE BYTE (2), THEN THE UTF-16 TEXT AND ITS
# NUL ENCRYPTED FOR THIS WINDOWS USER (DPAPI). THE BYTE THAT IS THERE ALREADY
# IS KEPT. crypt32.dll IS LOADED HERE, SO MAKE.bat NEEDS NO NEW LIBRARY.
*/
typedef BOOL WINAPI
	F_PROTECT(DATA_BLOB *, LPCWSTR, PVOID, PVOID, PVOID, DWORD, DATA_BLOB *);

static LONG
	LOCALFUNCTION__OL_SET_PASSWORD(
		HKEY KEY,
		const WCHAR *NAME,
		const WCHAR *PASSWORD
	)
{
	HMODULE		CRYPT;
	F_PROTECT	*PROTECT;
	DATA_BLOB	PLAIN;
	DATA_BLOB	SEALED;
	BYTE		*DATA;
	BYTE		FIRST;
	DWORD		SIZE;
	LONG		STATUS;

	FIRST = 2;
	SIZE = 1;
	RegQueryValueExW(KEY, NAME, NULL, NULL, &FIRST, &SIZE);
	CRYPT = LoadLibraryW(L"crypt32.dll");
	PROTECT = NULL;

	if (CRYPT != NULL)
		PROTECT = (F_PROTECT *)(void (*)(void)
		)GetProcAddress(CRYPT, "CryptProtectData");

	if (PROTECT == NULL)
		return (ERROR_PROC_NOT_FOUND);

	PLAIN.pbData = (BYTE *)PASSWORD;
	PLAIN.cbData = (DWORD)((lstrlenW(PASSWORD) + 1) * sizeof(WCHAR));
	SEALED.pbData = NULL;
	SEALED.cbData = 0;

	if (
		!PROTECT(
			&PLAIN, NULL, NULL, NULL, NULL, CRYPTPROTECT_UI_FORBIDDEN, &SEALED
		)
	)
	{
		STATUS = (LONG)GetLastError();
		FreeLibrary(CRYPT);
		return (STATUS);
	}

	DATA = (BYTE *)malloc(SEALED.cbData + 1);
	STATUS = ERROR_NOT_ENOUGH_MEMORY;

	if (DATA != NULL)
	{
		DATA[0] = FIRST;
		memcpy(DATA + 1, SEALED.pbData, SEALED.cbData);
		STATUS =
			RegSetValueExW(KEY, NAME, 0, REG_BINARY, DATA, SEALED.cbData + 1);
		SecureZeroMemory(DATA, SEALED.cbData + 1);
		free(DATA);
	}

	LocalFree(SEALED.pbData);
	FreeLibrary(CRYPT);
	return (STATUS);
}

/*
# AN EXCHANGE ACCOUNT (MICROSOFT 365, OUTLOOK.COM / HOTMAIL): OUTLOOK GETS ITS
# SERVERS FROM THE SERVER ITSELF (AUTODISCOVER), SO IT IS ONLY SHOWN.
# 0 = NOT AN ACCOUNT (NO NAME AND NO ADDRESS)
*/
static int
	LOCALFUNCTION__OL_READ_EXCHANGE(HKEY KEY, S_MAIL *MAIL)
{
	strcpy(MAIL->APP, "outlook");
	MAIL->EXCHANGE = 1;
	MAIL->LEAVE = -1;
	LOCALFUNCTION__OL_TEXT(KEY, L"Account Name", MAIL->NAME);
	LOCALFUNCTION__OL_TEXT(KEY, L"Display Name", MAIL->DISPLAY);
	LOCALFUNCTION__OL_TEXT(KEY, L"Email", MAIL->EMAIL);

	if (MAIL->EMAIL[0] == L'\0')
		LOCALFUNCTION__OL_TEXT(KEY, L"Account Name", MAIL->EMAIL);

	LOCALFUNCTION__OL_TEXT(KEY, L"EAS Server URL", MAIL->IN_SERVER);
	return ((MAIL->NAME[0] != L'\0') || (MAIL->EMAIL[0] != L'\0'));
}

/* 1 = AN ACCOUNT WAS READ: IMAP, POP3, OR EXCHANGE (ONLY SHOWN) */
static int
	LOCALFUNCTION__OL_READ(HKEY KEY, S_MAIL *MAIL)
{
	WCHAR		NAME[64];
	const WCHAR	*P;
	DWORD		AUTH;

	if (LOCALFUNCTION__OL_HAS(KEY, L"IMAP Server"))
		MAIL->POP3 = 0;
	else if (LOCALFUNCTION__OL_HAS(KEY, L"POP3 Server"))
		MAIL->POP3 = 1;
	else
		return (LOCALFUNCTION__OL_READ_EXCHANGE(KEY, MAIL));

	strcpy(MAIL->APP, "outlook");
	P = L"IMAP";

	if (MAIL->POP3)
		P = L"POP3";

	LOCALFUNCTION__OL_TEXT(KEY, L"Account Name", MAIL->NAME);
	LOCALFUNCTION__OL_TEXT(KEY, L"Display Name", MAIL->DISPLAY);
	LOCALFUNCTION__OL_TEXT(KEY, L"Email", MAIL->EMAIL);
	wsprintfW(NAME, L"%s Server", P);
	LOCALFUNCTION__OL_TEXT(KEY, NAME, MAIL->IN_SERVER);
	wsprintfW(NAME, L"%s User", P);
	LOCALFUNCTION__OL_TEXT(KEY, NAME, MAIL->IN_USER);
	wsprintfW(NAME, L"%s Use SSL", P);
	MAIL->IN_SECURITY = (int)(LOCALFUNCTION__OL_NUMBER(KEY, NAME, 0) & 3);
	wsprintfW(NAME, L"%s Port", P);
	MAIL->IN_PORT = LOCALFUNCTION__OL_NUMBER(
		KEY,
		NAME,
		LOCALFUNCTION__MAIL_DEFAULT_PORT(MAIL->POP3, MAIL->IN_SECURITY)
	);
	wsprintfW(NAME, L"%s Use SPA", P);
	MAIL->IN_SPA = (LOCALFUNCTION__OL_NUMBER(KEY, NAME, 0) != 0);
	wsprintfW(NAME, L"%s Password", P);
	MAIL->IN_PASSWORD = LOCALFUNCTION__OL_HAS(KEY, NAME);
	LOCALFUNCTION__OL_TEXT(KEY, L"SMTP Server", MAIL->OUT_SERVER);
	MAIL->OUT_PORT = LOCALFUNCTION__OL_NUMBER(KEY, L"SMTP Port", 25);
	MAIL->OUT_SECURITY =
		(int)(LOCALFUNCTION__OL_NUMBER(
				  KEY,
				  L"SMTP Secure Connection",
				  LOCALFUNCTION__OL_NUMBER(KEY, L"SMTP Use SSL", 0) != 0
			  ) &
			  3);
	AUTH = LOCALFUNCTION__OL_NUMBER(KEY, L"SMTP Auth Method", 0);
	MAIL->OUT_AUTH = 0;

	if (LOCALFUNCTION__OL_NUMBER(KEY, L"SMTP Use Auth", 0) != 0)
	{
		MAIL->OUT_AUTH = 1;

		if (AUTH == 1)
			MAIL->OUT_AUTH = 2;
	}

	LOCALFUNCTION__OL_TEXT(KEY, L"SMTP User", MAIL->OUT_USER);
	MAIL->OUT_PASSWORD = LOCALFUNCTION__OL_HAS(KEY, L"SMTP Password");
	MAIL->LEAVE = -1; /* NOT A VALUE KNOWN WELL ENOUGH TO CHANGE IT */
	return (1);
}

static void
	LOCALFUNCTION__OL_LIST(S_JSON *JSON, S_MAIL *MAIL, int *FOUND)
{
	WCHAR	PATH[1024];
	WCHAR	PROFILE[LOCALMACRO__MAIL_TEXT];
	WCHAR	ACCOUNT[LOCALMACRO__MAIL_TEXT];
	HKEY	PROFILES;
	HKEY	KEY;
	DWORD	SIZE;
	DWORD	AT;
	DWORD	NEXT;
	int		ROOT;

	for (ROOT = 0; ROOT < 3; ROOT++)
	{
		if (
			RegOpenKeyExW(
				HKEY_CURRENT_USER, G_OUTLOOK_ROOTS[ROOT], 0, KEY_READ, &PROFILES
			) != ERROR_SUCCESS
		)
			continue ;

		*FOUND = 1;

		for (AT = 0;; AT++)
		{
			SIZE = LOCALMACRO__MAIL_TEXT;

			if (
				RegEnumKeyExW(
					PROFILES, AT, PROFILE, &SIZE, NULL, NULL, NULL, NULL
				) != ERROR_SUCCESS
			)
				break ;

			for (NEXT = 0;; NEXT++)
			{
				wsprintfW(
					PATH,
					L"%s\\%s\\%s",
					G_OUTLOOK_ROOTS[ROOT],
					PROFILE,
					LOCALMACRO__OL_ACCOUNTS
				);

				if (
					RegOpenKeyExW(
						HKEY_CURRENT_USER, PATH, 0, KEY_READ, &KEY
					) != ERROR_SUCCESS
				)
					break ;

				SIZE = LOCALMACRO__MAIL_TEXT;

				if (
					RegEnumKeyExW(
						KEY, NEXT, ACCOUNT, &SIZE, NULL, NULL, NULL, NULL
					) != ERROR_SUCCESS
				)
				{
					RegCloseKey(KEY);
					break ;
				}

				RegCloseKey(KEY);
				lstrcatW(PATH, L"\\");
				lstrcatW(PATH, ACCOUNT);

				if (
					RegOpenKeyExW(
						HKEY_CURRENT_USER, PATH, 0, KEY_READ, &KEY
					) != ERROR_SUCCESS
				)
					continue ;

				memset(MAIL, 0, sizeof(*MAIL));

				if (LOCALFUNCTION__OL_READ(KEY, MAIL))
				{
					lstrcpynW(MAIL->ID, PATH, 1024);
					LOCALFUNCTION__MAIL_COPY(MAIL->PROFILE, PROFILE);
					LOCALFUNCTION__MAIL_JSON(JSON, MAIL);
				}

				RegCloseKey(KEY);
			}
		}

		RegCloseKey(PROFILES);
	}
}

/* 1 WHEN ID IS AN ACCOUNT KEY UNDER ONE OF OUTLOOK'S PROFILE ROOTS */
static int
	LOCALFUNCTION__OL_VALID(const WCHAR *ID)
{
	int	ROOT;
	int	LENGTH;

	if (
		(ID == NULL) ||
		(wcsstr(ID, L"\\" LOCALMACRO__OL_ACCOUNTS L"\\") == NULL) ||
		(wcsstr(ID, L"..") != NULL)
	)
		return (0);

	for (ROOT = 0; ROOT < 3; ROOT++)
	{
		LENGTH = lstrlenW(G_OUTLOOK_ROOTS[ROOT]);

		if (
			(_wcsnicmp(ID, G_OUTLOOK_ROOTS[ROOT], (size_t)LENGTH) == 0) &&
			(ID[LENGTH] == L'\\')
		)
			return (1);
	}

	return (0);
}

static int
	LOCALFUNCTION__OL_SAVE(
		const WCHAR *ID,
		wv_value *ARGS,
		char *ERR,
		size_t ERR_SIZE
	)
{
	S_MAIL	MAIL;
	WCHAR	NAME[64];
	WCHAR	*PASSWORD;
	HKEY	KEY;
	LONG	STATUS;
	DWORD	OLD;
	DWORD	SSL;
	WCHAR	*P;

	if (!LOCALFUNCTION__OL_VALID(ID))
		return (FAIL_TEXT(ERR, ERR_SIZE, "Pick an account"));

	STATUS =
		RegOpenKeyExW(HKEY_CURRENT_USER, ID, 0, KEY_READ | KEY_SET_VALUE, &KEY);

	if (STATUS != ERROR_SUCCESS)
		return (
			FAIL(ERR, ERR_SIZE, "Opening the Outlook account", (DWORD)STATUS)
		);

	memset(&MAIL, 0, sizeof(MAIL));

	if (!LOCALFUNCTION__OL_READ(KEY, &MAIL) || MAIL.EXCHANGE)
	{
		RegCloseKey(KEY);
		return (FAIL_TEXT(
			ERR,
			ERR_SIZE,
			"Outlook gets this account's settings from its server"
		));
	}

	OLD = (DWORD)MAIL.POP3;
	LOCALFUNCTION__MAIL_FROM_ARGS(&MAIL, ARGS);
	MAIL.POP3 = (int)OLD; /* AN ACCOUNT'S KIND DOES NOT CHANGE */
	P = (WCHAR *)L"IMAP";

	if (MAIL.POP3)
		P = (WCHAR *)L"POP3";

	STATUS = LOCALFUNCTION__OL_SET_TEXT(KEY, L"Account Name", MAIL.NAME);
	LOCALFUNCTION__OL_SET_TEXT(KEY, L"Display Name", MAIL.DISPLAY);
	LOCALFUNCTION__OL_SET_TEXT(KEY, L"Email", MAIL.EMAIL);
	wsprintfW(NAME, L"%s Server", P);
	LOCALFUNCTION__OL_SET_TEXT(KEY, NAME, MAIL.IN_SERVER);
	wsprintfW(NAME, L"%s User", P);
	LOCALFUNCTION__OL_SET_TEXT(KEY, NAME, MAIL.IN_USER);
	wsprintfW(NAME, L"%s Port", P);
	LOCALFUNCTION__OL_SET_NUMBER(KEY, NAME, MAIL.IN_PORT);
	wsprintfW(NAME, L"%s Use SSL", P);
	LOCALFUNCTION__OL_SET_NUMBER(KEY, NAME, (DWORD)MAIL.IN_SECURITY);
	wsprintfW(NAME, L"%s Use SPA", P);
	LOCALFUNCTION__OL_SET_NUMBER(KEY, NAME, (DWORD)MAIL.IN_SPA);
	LOCALFUNCTION__OL_SET_TEXT(KEY, L"SMTP Server", MAIL.OUT_SERVER);
	LOCALFUNCTION__OL_SET_NUMBER(KEY, L"SMTP Port", MAIL.OUT_PORT);
	LOCALFUNCTION__OL_SET_NUMBER(
		KEY,
		L"SMTP Secure Connection",
		(DWORD)MAIL.OUT_SECURITY
	);

	if (LOCALFUNCTION__OL_HAS(KEY, L"SMTP Use SSL"))
	{
		SSL = (MAIL.OUT_SECURITY == 1);
		LOCALFUNCTION__OL_SET_NUMBER(KEY, L"SMTP Use SSL", SSL);
	}

	LOCALFUNCTION__OL_SET_NUMBER(
		KEY,
		L"SMTP Use Auth",
		(DWORD)(MAIL.OUT_AUTH != 0)
	);
	LOCALFUNCTION__OL_SET_NUMBER(
		KEY,
		L"SMTP Auth Method",
		(DWORD)(MAIL.OUT_AUTH == 2)
	);

	if (MAIL.OUT_AUTH == 2)
		LOCALFUNCTION__OL_SET_TEXT(KEY, L"SMTP User", MAIL.OUT_USER);

	PASSWORD = ARG_WIDE(ARGS, "password");

	if (
		(STATUS == ERROR_SUCCESS) &&
		(PASSWORD != NULL) &&
		(PASSWORD[0] != L'\0')
	)
	{
		wsprintfW(NAME, L"%s Password", P);
		STATUS = LOCALFUNCTION__OL_SET_PASSWORD(KEY, NAME, PASSWORD);
	}

	if (PASSWORD != NULL)
	{
		SecureZeroMemory(PASSWORD, (size_t)lstrlenW(PASSWORD) * sizeof(WCHAR));
		free(PASSWORD);
	}

	PASSWORD = ARG_WIDE(ARGS, "out_password");

	if (
		(STATUS == ERROR_SUCCESS) &&
		(PASSWORD != NULL) &&
		(PASSWORD[0] != L'\0') &&
		(MAIL.OUT_AUTH == 2)
	)
		STATUS =
			LOCALFUNCTION__OL_SET_PASSWORD(KEY, L"SMTP Password", PASSWORD);

	if (PASSWORD != NULL)
	{
		SecureZeroMemory(PASSWORD, (size_t)lstrlenW(PASSWORD) * sizeof(WCHAR));
		free(PASSWORD);
	}

	RegCloseKey(KEY);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Saving the Outlook account", (DWORD)STATUS)
		);

	return (0);
}
/* **************************** [^] OUTLOOK [^] ***************************** */

/* ***************************** [v] FILES [v] ****************************** */
/* A WHOLE FILE IN MEMORY, WITH TWO NULS AFTER IT. NULL WHEN IT CAN'T */
static BYTE *
	LOCALFUNCTION__MAIL_READ_FILE(const WCHAR *PATH, DWORD *SIZE)
{
	HANDLE	FILE;
	BYTE	*DATA;
	DWORD	GOT;

	*SIZE = 0;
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
		return (NULL);

	*SIZE = GetFileSize(FILE, NULL);
	DATA = NULL;

	if ((*SIZE != INVALID_FILE_SIZE) && (*SIZE < 32 * 1024 * 1024))
		DATA = (BYTE *)malloc(*SIZE + 4);

	if (
		(DATA != NULL) &&
		(!ReadFile(FILE, DATA, *SIZE, &GOT, NULL) || (GOT != *SIZE))
	)
	{
		free(DATA);
		DATA = NULL;
	}

	CloseHandle(FILE);

	if (DATA != NULL)
		memset(DATA + *SIZE, 0, 4);

	return (DATA);
}

/*
# WRITES PATH.new, THEN PUTS IT IN PATH'S PLACE: A FAILED WRITE NEVER LEAVES
# HALF A FILE. THE OLD FILE STAYS AS PATH.usrmngr.bak.
*/
static DWORD
	LOCALFUNCTION__MAIL_WRITE_FILE(
		const WCHAR *PATH,
		const void *DATA,
		DWORD SIZE
	)
{
	WCHAR	TEMP[MAX_PATH + 16];
	WCHAR	BACKUP[MAX_PATH + 16];
	HANDLE	FILE;
	DWORD	DONE;
	DWORD	STATUS;

	if (lstrlenW(PATH) >= MAX_PATH)
		return (ERROR_FILENAME_EXCED_RANGE);

	wsprintfW(TEMP, L"%s.new", PATH);
	wsprintfW(BACKUP, L"%s.usrmngr.bak", PATH);
	FILE = CreateFileW(
		TEMP,
		GENERIC_WRITE,
		0,
		NULL,
		CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL,
		NULL
	);

	if (FILE == INVALID_HANDLE_VALUE)
		return (GetLastError());

	STATUS = ERROR_SUCCESS;

	if (!WriteFile(FILE, DATA, SIZE, &DONE, NULL) || (DONE != SIZE))
		STATUS = GetLastError();

	CloseHandle(FILE);

	if (STATUS == ERROR_SUCCESS)
	{
		CopyFileW(PATH, BACKUP, FALSE);

		if (!MoveFileExW(TEMP, PATH, MOVEFILE_REPLACE_EXISTING))
			STATUS = GetLastError();
	}

	if (STATUS != ERROR_SUCCESS)
		DeleteFileW(TEMP);

	return (STATUS);
}
/* ***************************** [^] FILES [^] ****************************** */

/* *********************** [v] WINDOWS LIVE MAIL [v] ************************ */
/* ITS STORE FOLDER: "Store Root" IN THE REGISTRY, OR THE USUAL PLACE */
static int
	LOCALFUNCTION__WLM_ROOT(WCHAR *ROOT, DWORD SIZE)
{
	WCHAR	RAW[MAX_PATH];
	DWORD	BYTES;

	BYTES = sizeof(RAW) - sizeof(WCHAR);

	if (
		!LOCALFUNCTION__MAIL_REG_TEXT(
			HKEY_CURRENT_USER,
			L"Software\\Microsoft\\Windows Live Mail",
			L"Store Root",
			RAW,
			BYTES
		)
	)
		lstrcpyW(RAW, L"%LOCALAPPDATA%\\Microsoft\\Windows Live Mail");

	if (
		(ExpandEnvironmentStringsW(RAW, ROOT, SIZE) == 0) ||
		(GetFileAttributesW(ROOT) == INVALID_FILE_ATTRIBUTES)
	)
		return (0);

	return (1);
}

/* THE CHARACTER AT TEXT[*INDEX]; AN XML ENTITY MOVES *INDEX TO ITS ';' */
static WCHAR
	LOCALFUNCTION__WLM_ENTITY(const WCHAR *TEXT, int *INDEX)
{
	static const WCHAR *NAMES[5] = { L"&amp;",
									 L"&lt;",
									 L"&gt;",
									 L"&quot;",
									 L"&apos;" };
	static const WCHAR	CHARS[5] = { L'&', L'<', L'>', L'"', L'\'' };
	int					AT;

	for (AT = 0; AT < 5; AT++)
	{
		if (wcsncmp(TEXT + *INDEX, NAMES[AT], (size_t)lstrlenW(NAMES[AT])) == 0)
		{
			*INDEX += lstrlenW(NAMES[AT]) - 1;
			return (CHARS[AT]);
		}
	}

	return (TEXT[*INDEX]);
}

/* THE TEXT OF <TAG type="...">TEXT</TAG>, XML ENTITIES TURNED BACK */
static int
	LOCALFUNCTION__WLM_GET(
		const WCHAR *XML,
		const WCHAR *TAG,
		WCHAR *DEST,
		int SIZE
	)
{
	WCHAR		OPEN[80];
	const WCHAR	*AT;
	const WCHAR	*END;
	int			LENGTH;
	int			INDEX;

	DEST[0] = L'\0';
	wsprintfW(OPEN, L"<%s ", TAG);
	AT = wcsstr(XML, OPEN);

	if (AT == NULL)
	{
		wsprintfW(OPEN, L"<%s>", TAG);
		AT = wcsstr(XML, OPEN);
	}

	if ((AT == NULL) || ((AT = wcschr(AT, L'>')) == NULL))
		return (0);

	AT++;
	END = wcschr(AT, L'<');

	if (END == NULL)
		return (0);

	LENGTH = 0;

	for (INDEX = 0; (AT + INDEX < END) && (LENGTH + 1 < SIZE); INDEX++)
		DEST[LENGTH++] = LOCALFUNCTION__WLM_ENTITY(AT, &INDEX);

	DEST[LENGTH] = L'\0';
	return (1);
}

/* A DWORD IS HEX WITHOUT "0x"; SOME FILES WRITE TRUE AND FALSE */
static DWORD
	LOCALFUNCTION__WLM_NUMBER(
		const WCHAR *XML,
		const WCHAR *TAG,
		DWORD FALLBACK
	)
{
	WCHAR	TEXT[32];

	if (!LOCALFUNCTION__WLM_GET(XML, TAG, TEXT, 32) || (TEXT[0] == L'\0'))
		return (FALLBACK);

	if (lstrcmpiW(TEXT, L"TRUE") == 0)
		return (1);

	if (lstrcmpiW(TEXT, L"FALSE") == 0)
		return (0);

	return ((DWORD)wcstoul(TEXT, NULL, 16));
}

/* "0" AND "FALSE" MEAN AN EMPTY STRING IN THESE FILES */
static void
	LOCALFUNCTION__WLM_TEXT(const WCHAR *XML, const WCHAR *TAG, WCHAR *DEST)
{
	LOCALFUNCTION__WLM_GET(XML, TAG, DEST, LOCALMACRO__MAIL_TEXT);

	if ((lstrcmpW(DEST, L"0") == 0) || (lstrcmpiW(DEST, L"FALSE") == 0))
		DEST[0] = L'\0';
}

/*
# A NEW COPY OF XML WITH <TAG> SET TO VALUE (ADDED BEFORE </MessageAccount>
# WHEN IT IS NOT THERE), OR TAKEN OUT WHEN TYPE IS NULL. free() IT.
*/
static WCHAR *
	LOCALFUNCTION__WLM_SET(
		const WCHAR *XML,
		const WCHAR *TAG,
		const WCHAR *TYPE,
		const WCHAR *VALUE
	)
{
	WCHAR		OPEN[80];
	WCHAR		CLOSE[80];
	const WCHAR	*START;
	const WCHAR	*END;
	WCHAR		*RESULT;
	WCHAR		*AT;
	size_t		ROOM;
	int			NEW_LINE;

	wsprintfW(OPEN, L"<%s ", TAG);
	wsprintfW(CLOSE, L"</%s>", TAG);
	START = wcsstr(XML, OPEN);
	END = NULL;

	if (START != NULL)
		END = wcsstr(START, CLOSE);

	NEW_LINE = (END == NULL);

	if (!NEW_LINE)
	{
		END += lstrlenW(CLOSE);

		if (TYPE == NULL) /* TAKEN OUT: ITS LINE GOES WITH IT */
		{
			while (
				(START > XML) &&
				((START[-1] == L'\t') || (START[-1] == L' '))
			)
				START--;

			if ((START > XML) && (START[-1] == L'\n'))
				START--;

			if ((START > XML) && (START[-1] == L'\r'))
				START--;
		}
	}
	else
	{
		if (TYPE == NULL)
			return (_wcsdup(XML)); /* NOT THERE: NOTHING TO TAKE OUT */

		START = wcsstr(XML, L"</MessageAccount>");

		if (START == NULL)
			return (NULL);

		END = START;
	}

	ROOM = (size_t)lstrlenW(XML) + 64 + (size_t)lstrlenW(TAG) * 2;

	if (VALUE != NULL)
		ROOM += (size_t)lstrlenW(VALUE) * 6;

	RESULT = (WCHAR *)malloc(ROOM * sizeof(WCHAR));

	if (RESULT == NULL)
		return (NULL);

	memcpy(RESULT, XML, (size_t)(START - XML) * sizeof(WCHAR));
	AT = RESULT + (START - XML);

	if ((TYPE != NULL) && (VALUE != NULL))
	{
		if (NEW_LINE)
			*AT++ = L'\t';

		AT += wsprintfW(AT, L"<%s type=\"%s\">", TAG, TYPE);

		for (; *VALUE != L'\0'; VALUE++)
			if (*VALUE == L'&')
				AT += wsprintfW(AT, L"&amp;");
			else if (*VALUE == L'<')
				AT += wsprintfW(AT, L"&lt;");
			else if (*VALUE == L'>')
				AT += wsprintfW(AT, L"&gt;");
			else
				*AT++ = *VALUE;

		AT += wsprintfW(AT, L"%s", CLOSE);

		if (NEW_LINE)
			AT += wsprintfW(AT, L"\r\n");
	}

	lstrcpyW(AT, END);
	return (RESULT);
}

/* SETS ONE TAG IN *XML, WHICH IS REPLACED. 0 = OUT OF MEMORY */
static int
	LOCALFUNCTION__WLM_PUT(
		WCHAR **XML,
		const WCHAR *TAG,
		const WCHAR *TYPE,
		const WCHAR *VALUE
	)
{
	WCHAR	*NEXT;

	NEXT = LOCALFUNCTION__WLM_SET(*XML, TAG, TYPE, VALUE);

	if (NEXT == NULL)
		return (0);

	free(*XML);
	*XML = NEXT;
	return (1);
}

static int
	LOCALFUNCTION__WLM_PUT_NUMBER(WCHAR **XML, const WCHAR *TAG, DWORD VALUE)
{
	WCHAR	TEXT[16];

	wsprintfW(TEXT, L"%08x", VALUE);
	return (LOCALFUNCTION__WLM_PUT(XML, TAG, L"DWORD", TEXT));
}

/* THE FILE AS UTF-16 TEXT (THESE FILES ARE UTF-16; UTF-8 IS ALSO READ) */
static WCHAR *
	LOCALFUNCTION__WLM_LOAD(const WCHAR *PATH)
{
	BYTE	*DATA;
	WCHAR	*TEXT;
	DWORD	SIZE;

	DATA = LOCALFUNCTION__MAIL_READ_FILE(PATH, &SIZE);

	if (DATA == NULL)
		return (NULL);

	if ((SIZE >= 2) && (DATA[0] == 0XFF) && (DATA[1] == 0XFE))
	{
		TEXT = (WCHAR *)malloc(SIZE + 2);

		if (TEXT != NULL)
			memcpy(TEXT, DATA + 2, SIZE); /* SIZE - 2 BYTES AND THE NULS */
	}
	else
	{
		if ((SIZE >= 3) && (DATA[0] == 0XEF) && (DATA[1] == 0XBB))
			TEXT = UTF8_TO_WIDE((const char *)DATA + 3);
		else
			TEXT = UTF8_TO_WIDE((const char *)DATA);
	}

	free(DATA);
	return (TEXT);
}

static void
	LOCALFUNCTION__WLM_READ(const WCHAR *XML, S_MAIL *MAIL)
{
	WCHAR	TEXT[LOCALMACRO__MAIL_TEXT];
	DWORD	AUTH;

	strcpy(MAIL->APP, "wlm");
	LOCALFUNCTION__WLM_TEXT(XML, L"IMAP_Server", MAIL->IN_SERVER);
	MAIL->POP3 = (MAIL->IN_SERVER[0] == L'\0');
	LOCALFUNCTION__WLM_TEXT(XML, L"Account_Name", MAIL->NAME);
	LOCALFUNCTION__WLM_TEXT(XML, L"SMTP_Display_Name", MAIL->DISPLAY);
	LOCALFUNCTION__WLM_TEXT(XML, L"SMTP_Email_Address", MAIL->EMAIL);

	if (MAIL->POP3)
	{
		LOCALFUNCTION__WLM_TEXT(XML, L"POP3_Server", MAIL->IN_SERVER);
		LOCALFUNCTION__WLM_TEXT(XML, L"POP3_User_Name", MAIL->IN_USER);
		MAIL->IN_SECURITY =
			(int)(LOCALFUNCTION__WLM_NUMBER(XML, L"POP3_Secure_Connection", 0) &
				  3);
		MAIL->IN_PORT = LOCALFUNCTION__WLM_NUMBER(XML, L"POP3_Port", 110);
		MAIL->IN_SPA =
			(LOCALFUNCTION__WLM_NUMBER(XML, L"POP3_Use_Sicily", 0) != 0);
		LOCALFUNCTION__WLM_TEXT(XML, L"POP3_Password2", TEXT);
		MAIL->LEAVE =
			(LOCALFUNCTION__WLM_NUMBER(XML, L"Leave_Mail_On_Server", 0) != 0);
	}
	else
	{
		LOCALFUNCTION__WLM_TEXT(XML, L"IMAP_User_Name", MAIL->IN_USER);
		MAIL->IN_SECURITY =
			(int)(LOCALFUNCTION__WLM_NUMBER(XML, L"IMAP_Secure_Connection", 0) &
				  3);
		MAIL->IN_PORT = LOCALFUNCTION__WLM_NUMBER(XML, L"IMAP_Port", 143);
		MAIL->IN_SPA =
			(LOCALFUNCTION__WLM_NUMBER(XML, L"IMAP_Use_Sicily", 0) != 0);
		LOCALFUNCTION__WLM_TEXT(XML, L"IMAP_Password2", TEXT);
		MAIL->LEAVE = -1;
	}

	MAIL->IN_PASSWORD = (TEXT[0] != L'\0');
	LOCALFUNCTION__WLM_TEXT(XML, L"SMTP_Server", MAIL->OUT_SERVER);
	MAIL->OUT_PORT = LOCALFUNCTION__WLM_NUMBER(XML, L"SMTP_Port", 25);
	MAIL->OUT_SECURITY =
		(int)(LOCALFUNCTION__WLM_NUMBER(XML, L"SMTP_Secure_Connection", 0) & 3);
	/* SMTPAUTHTYPE: 0 NONE, 1 SPA, 2 AS INCOMING, 3 ITS OWN NAME */
	AUTH = LOCALFUNCTION__WLM_NUMBER(XML, L"SMTP_Use_Sicily", 0);
	MAIL->OUT_AUTH = 0;

	if ((AUTH == 1) || (AUTH == 2))
		MAIL->OUT_AUTH = 1;
	else if (AUTH == 3)
		MAIL->OUT_AUTH = 2;

	LOCALFUNCTION__WLM_TEXT(XML, L"SMTP_User_Name", MAIL->OUT_USER);
	LOCALFUNCTION__WLM_TEXT(XML, L"SMTP_Password2", TEXT);
	MAIL->OUT_PASSWORD = (TEXT[0] != L'\0');
}

static void
	LOCALFUNCTION__WLM_LIST(S_JSON *JSON, S_MAIL *MAIL, int *FOUND)
{
	WIN32_FIND_DATAW	FOLDER;
	WIN32_FIND_DATAW	FILE;
	WCHAR				ROOT[MAX_PATH];
	WCHAR				PATTERN[MAX_PATH * 2];
	WCHAR				*XML;
	HANDLE				FOLDERS;
	HANDLE				FILES;

	if (!LOCALFUNCTION__WLM_ROOT(ROOT, MAX_PATH))
		return ;

	*FOUND = 1;
	wsprintfW(PATTERN, L"%s\\*", ROOT);
	FOLDERS = FindFirstFileW(PATTERN, &FOLDER);

	if (FOLDERS == INVALID_HANDLE_VALUE)
		return ;

	do
	{
		if (
			!(FOLDER.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ||
			(FOLDER.cFileName[0] == L'.')
		)
			continue ;

		wsprintfW(
			PATTERN,
			L"%s\\%s\\account{*}.oeaccount",
			ROOT,
			FOLDER.cFileName
		);
		FILES = FindFirstFileW(PATTERN, &FILE);

		if (FILES == INVALID_HANDLE_VALUE)
			continue ;

		do
		{
			memset(MAIL, 0, sizeof(*MAIL));
			wsprintfW(
				MAIL->ID,
				L"%s\\%s\\%s",
				ROOT,
				FOLDER.cFileName,
				FILE.cFileName
			);
			XML = LOCALFUNCTION__WLM_LOAD(MAIL->ID);

			if (XML == NULL)
				continue ;

			LOCALFUNCTION__WLM_READ(XML, MAIL);
			free(XML);

			if (MAIL->IN_SERVER[0] != L'\0') /* NEWS AND DIRECTORY ACCOUNTS */
				LOCALFUNCTION__MAIL_JSON(JSON, MAIL);
		} while (FindNextFileW(FILES, &FILE));

		FindClose(FILES);
	} while (FindNextFileW(FOLDERS, &FOLDER));

	FindClose(FOLDERS);
}

/* 1 WHEN ID IS AN .oeaccount FILE IN THE STORE FOLDER */
static int
	LOCALFUNCTION__WLM_VALID(const WCHAR *ID)
{
	WCHAR	ROOT[MAX_PATH];
	int		LENGTH;

	LENGTH = lstrlenW(WTEXT_OR(ID, L""));

	if (
		!LOCALFUNCTION__WLM_ROOT(ROOT, MAX_PATH) ||
		(LENGTH < 11) ||
		(lstrcmpiW(ID + LENGTH - 10, L".oeaccount") != 0) ||
		(wcsstr(ID, L"..") != NULL)
	)
		return (0);

	LENGTH = lstrlenW(ROOT);
	return (
		(_wcsnicmp(ID, ROOT, (size_t)LENGTH) == 0) && (ID[LENGTH] == L'\\')
	);
}

static int
	LOCALFUNCTION__WLM_SAVE(
		const WCHAR *ID,
		wv_value *ARGS,
		char *ERR,
		size_t ERR_SIZE
	)
{
	static const DWORD	AUTH_TYPES[3] = { 0, 2, 3 };
	S_MAIL				MAIL;
	WCHAR				*XML;
	WCHAR				*PASSWORD;
	const WCHAR			*P;
	WCHAR				TAG[64];
	BYTE				*DATA;
	DWORD				SIZE;
	DWORD				STATUS;
	int					OK;

	if (!LOCALFUNCTION__WLM_VALID(ID))
		return (FAIL_TEXT(ERR, ERR_SIZE, "Pick an account"));

	XML = LOCALFUNCTION__WLM_LOAD(ID);

	if (XML == NULL)
		return (FAIL(
			ERR,
			ERR_SIZE,
			"Opening the Windows Live Mail account",
			GetLastError()
		));

	memset(&MAIL, 0, sizeof(MAIL));
	LOCALFUNCTION__WLM_READ(XML, &MAIL);
	SIZE = (DWORD)MAIL.POP3;
	LOCALFUNCTION__MAIL_FROM_ARGS(&MAIL, ARGS);
	MAIL.POP3 = (int)SIZE;

	if (MAIL.IN_SECURITY > 1)
		MAIL.IN_SECURITY = 1; /* IT HAS ONLY "REQUIRES SSL" */

	if (MAIL.OUT_SECURITY > 1)
		MAIL.OUT_SECURITY = 1;

	P = L"IMAP";

	if (MAIL.POP3)
		P = L"POP3";

	OK = LOCALFUNCTION__WLM_PUT(&XML, L"Account_Name", L"SZ", MAIL.NAME);
	OK = OK &&
		LOCALFUNCTION__WLM_PUT(&XML, L"SMTP_Display_Name", L"SZ", MAIL.DISPLAY);
	OK = OK &&
		LOCALFUNCTION__WLM_PUT(&XML, L"SMTP_Email_Address", L"SZ", MAIL.EMAIL);
	wsprintfW(TAG, L"%s_Server", P);
	OK = OK && LOCALFUNCTION__WLM_PUT(&XML, TAG, L"SZ", MAIL.IN_SERVER);
	wsprintfW(TAG, L"%s_User_Name", P);
	OK = OK && LOCALFUNCTION__WLM_PUT(&XML, TAG, L"SZ", MAIL.IN_USER);
	wsprintfW(TAG, L"%s_Port", P);
	OK = OK && LOCALFUNCTION__WLM_PUT_NUMBER(&XML, TAG, MAIL.IN_PORT);
	wsprintfW(TAG, L"%s_Secure_Connection", P);
	OK =
		OK && LOCALFUNCTION__WLM_PUT_NUMBER(&XML, TAG, (DWORD)MAIL.IN_SECURITY);
	wsprintfW(TAG, L"%s_Use_Sicily", P);
	OK = OK && LOCALFUNCTION__WLM_PUT_NUMBER(&XML, TAG, (DWORD)MAIL.IN_SPA);

	if (MAIL.POP3 && (MAIL.LEAVE >= 0))
		OK = OK &&
			LOCALFUNCTION__WLM_PUT_NUMBER(
				 &XML,
				 L"Leave_Mail_On_Server",
				 (DWORD)MAIL.LEAVE
			);

	OK = OK &&
		LOCALFUNCTION__WLM_PUT(&XML, L"SMTP_Server", L"SZ", MAIL.OUT_SERVER);
	OK = OK && LOCALFUNCTION__WLM_PUT_NUMBER(&XML, L"SMTP_Port", MAIL.OUT_PORT);
	OK = OK &&
		LOCALFUNCTION__WLM_PUT_NUMBER(
			 &XML,
			 L"SMTP_Secure_Connection",
			 (DWORD)MAIL.OUT_SECURITY
		);
	OK = OK &&
		LOCALFUNCTION__WLM_PUT_NUMBER(
			 &XML,
			 L"SMTP_Use_Sicily",
			 AUTH_TYPES[MAIL.OUT_AUTH % 3]
		);

	if (MAIL.OUT_AUTH == 2)
		OK = OK &&
			LOCALFUNCTION__WLM_PUT(
				 &XML,
				 L"SMTP_User_Name",
				 L"SZ",
				 MAIL.OUT_USER
			);

	/*
	# A NEW PASSWORD: THE OLD ONE GOES, AND WINDOWS LIVE MAIL ASKS FOR IT THE
	# NEXT TIME IT CONNECTS (ITS ENCRYPTION IS ITS OWN).
	*/
	PASSWORD = ARG_WIDE(ARGS, "password");

	if (OK && (PASSWORD != NULL) && (PASSWORD[0] != L'\0'))
	{
		wsprintfW(TAG, L"%s_Password2", P);
		OK = LOCALFUNCTION__WLM_PUT(&XML, TAG, NULL, NULL);
		wsprintfW(TAG, L"%s_Prompt_for_Password", P);
		OK = OK && LOCALFUNCTION__WLM_PUT_NUMBER(&XML, TAG, 0);
	}

	free(PASSWORD);
	PASSWORD = ARG_WIDE(ARGS, "out_password");

	if (OK && (PASSWORD != NULL) && (PASSWORD[0] != L'\0'))
		OK = LOCALFUNCTION__WLM_PUT(&XML, L"SMTP_Password2", NULL, NULL);

	free(PASSWORD);
	STATUS = ERROR_NOT_ENOUGH_MEMORY;
	SIZE = (DWORD)(lstrlenW(XML) + 1) * sizeof(WCHAR);
	DATA = (BYTE *)malloc(SIZE);

	if (OK && (DATA != NULL))
	{
		DATA[0] = 0XFF;
		DATA[1] = 0XFE;
		memcpy(DATA + 2, XML, SIZE - sizeof(WCHAR));
		STATUS = LOCALFUNCTION__MAIL_WRITE_FILE(ID, DATA, SIZE);
	}

	free(DATA);
	free(XML);

	if (STATUS != ERROR_SUCCESS)
		return (
			FAIL(ERR, ERR_SIZE, "Saving the Windows Live Mail account", STATUS)
		);

	return (0);
}
/* *********************** [^] WINDOWS LIVE MAIL [^] ************************ */

/* ************************** [v] THUNDERBIRD [v] *************************** */
/*
# prefs.js, ONE user_pref("KEY", VALUE); A LINE. VALUE IS KEPT AS IT IS
# WRITTEN: "TEXT" (JAVASCRIPT ESCAPES), A NUMBER, true OR false.
*/
typedef struct S_PREF
{
	char	*KEY;
	char	*VALUE;
}	S_PREF;

typedef struct S_PREFS
{
	S_PREF	*ITEMS;
	int		COUNT;
	int		ROOM;
}	S_PREFS;

static void
	LOCALFUNCTION__TB_FREE(S_PREFS *PREFS)
{
	int	INDEX;

	for (INDEX = 0; INDEX < PREFS->COUNT; INDEX++)
	{
		free(PREFS->ITEMS[INDEX].KEY);
		free(PREFS->ITEMS[INDEX].VALUE);
	}

	free(PREFS->ITEMS);
	memset(PREFS, 0, sizeof(*PREFS));
}

static S_PREF *
	LOCALFUNCTION__TB_FIND(S_PREFS *PREFS, const char *KEY)
{
	int	INDEX;

	for (INDEX = 0; INDEX < PREFS->COUNT; INDEX++)
		if (strcmp(PREFS->ITEMS[INDEX].KEY, KEY) == 0)
			return (&PREFS->ITEMS[INDEX]);

	return (NULL);
}

/* SETS KEY TO A RAW VALUE (ADDED WHEN NEW). 0 = OUT OF MEMORY */
static int
	LOCALFUNCTION__TB_SET_RAW(
		S_PREFS *PREFS,
		const char *KEY,
		const char *VALUE
	)
{
	S_PREF	*PREF;
	S_PREF	*BIGGER;
	char	*COPY;

	COPY = _strdup(VALUE);

	if (COPY == NULL)
		return (0);

	PREF = LOCALFUNCTION__TB_FIND(PREFS, KEY);

	if (PREF != NULL)
	{
		free(PREF->VALUE);
		PREF->VALUE = COPY;
		return (1);
	}

	if (PREFS->COUNT == PREFS->ROOM)
	{
		BIGGER = (S_PREF *)
			realloc(PREFS->ITEMS, (size_t)(PREFS->ROOM + 256) * sizeof(S_PREF));

		if (BIGGER == NULL)
		{
			free(COPY);
			return (0);
		}

		PREFS->ITEMS = BIGGER;
		PREFS->ROOM += 256;
	}

	PREFS->ITEMS[PREFS->COUNT].KEY = _strdup(KEY);
	PREFS->ITEMS[PREFS->COUNT].VALUE = COPY;

	if (PREFS->ITEMS[PREFS->COUNT].KEY == NULL)
	{
		free(COPY);
		return (0);
	}

	PREFS->COUNT++;
	return (1);
}

/* A JAVASCRIPT STRING LITERAL FROM UTF-8 TEXT, IN A NEW BUFFER */
static char *
	LOCALFUNCTION__TB_QUOTE(const char *TEXT)
{
	char	*DEST;
	char	*AT;

	DEST = (char *)malloc(strlen(TEXT) * 6 + 3);

	if (DEST == NULL)
		return (NULL);

	AT = DEST;
	*AT++ = '"';

	for (; *TEXT != '\0'; TEXT++)
		if ((*TEXT == '"') || (*TEXT == '\\'))
		{
			*AT++ = '\\';
			*AT++ = *TEXT;
		}
		else if ((unsigned char)*TEXT < 0X20)
			AT += sprintf(AT, "\\u%04x", (unsigned char)*TEXT);
		else
			*AT++ = *TEXT;

	*AT++ = '"';
	*AT = '\0';
	return (DEST);
}

static int
	LOCALFUNCTION__TB_SET_TEXT(
		S_PREFS *PREFS,
		const char *KEY,
		const WCHAR *TEXT
	)
{
	char	*UTF8;
	char	*QUOTED;
	int		OK;

	UTF8 = WIDE_TO_UTF8(WTEXT_OR(TEXT, L""));
	QUOTED = NULL;

	if (UTF8 != NULL)
		QUOTED = LOCALFUNCTION__TB_QUOTE(UTF8);

	OK = (QUOTED != NULL) && LOCALFUNCTION__TB_SET_RAW(PREFS, KEY, QUOTED);
	free(UTF8);
	free(QUOTED);
	return (OK);
}

static int
	LOCALFUNCTION__TB_SET_NUMBER(S_PREFS *PREFS, const char *KEY, long VALUE)
{
	char	TEXT[24];

	snprintf(TEXT, sizeof(TEXT), "%ld", VALUE);
	return (LOCALFUNCTION__TB_SET_RAW(PREFS, KEY, TEXT));
}

/*
# THE TEXT OF A STRING VALUE (ESCAPES TURNED BACK) AS UTF-16, OR "" WHEN THE
# KEY IS NOT THERE. A \uXXXX ESCAPE IS ONE UTF-16 UNIT.
*/
static void
	LOCALFUNCTION__TB_TEXT(
		S_PREFS *PREFS,
		const char *KEY,
		WCHAR *DEST,
		int SIZE
	)
{
	S_PREF		*PREF;
	const char	*AT;
	char		*PLAIN;
	char		*TO;
	char		HEX[5];
	WCHAR		ONE[2];

	DEST[0] = L'\0';
	PREF = LOCALFUNCTION__TB_FIND(PREFS, KEY);

	if ((PREF == NULL) || (PREF->VALUE[0] != '"'))
		return ;

	PLAIN = (char *)malloc(strlen(PREF->VALUE) * 3 + 1);

	if (PLAIN == NULL)
		return ;

	TO = PLAIN;

	for (AT = PREF->VALUE + 1; (*AT != '\0') && (*AT != '"'); AT++)
	{
		if ((*AT == '\\') && (AT[1] == 'u') && (strlen(AT) >= 6))
		{
			memcpy(HEX, AT + 2, 4);
			HEX[4] = '\0';
			ONE[0] = (WCHAR)strtoul(HEX, NULL, 16);
			ONE[1] = L'\0';
			TO += WideCharToMultiByte(CP_UTF8, 0, ONE, 1, TO, 4, NULL, NULL);
			AT += 5;
		}
		else if ((*AT == '\\') && (AT[1] != '\0'))
		{
			AT++;

			if (*AT == 'n')
				*TO++ = '\n';
			else if (*AT == 't')
				*TO++ = '\t';
			else
				*TO++ = *AT;
		}
		else
			*TO++ = *AT;
	}

	*TO = '\0';
	MultiByteToWideChar(CP_UTF8, 0, PLAIN, -1, DEST, SIZE);
	DEST[SIZE - 1] = L'\0';
	free(PLAIN);
}

static long
	LOCALFUNCTION__TB_NUMBER(S_PREFS *PREFS, const char *KEY, long FALLBACK)
{
	S_PREF	*PREF;

	PREF = LOCALFUNCTION__TB_FIND(PREFS, KEY);

	if ((PREF == NULL) || (PREF->VALUE[0] == '"'))
		return (FALLBACK);

	if (strcmp(PREF->VALUE, "true") == 0)
		return (1);

	if (strcmp(PREF->VALUE, "false") == 0)
		return (0);

	return (strtol(PREF->VALUE, NULL, 10));
}

/* READS ONE prefs.js. 0 = IT COULD NOT BE READ */
static int
	LOCALFUNCTION__TB_LOAD(const WCHAR *FOLDER, S_PREFS *PREFS)
{
	WCHAR	PATH[MAX_PATH + 16];
	char	*TEXT;
	char	*LINE;
	char	*KEY;
	char	*END;
	char	*VALUE;
	DWORD	SIZE;
	int		OK;

	memset(PREFS, 0, sizeof(*PREFS));
	wsprintfW(PATH, L"%s\\prefs.js", FOLDER);
	TEXT = (char *)LOCALFUNCTION__MAIL_READ_FILE(PATH, &SIZE);

	if (TEXT == NULL)
		return (0);

	OK = 1;

	for (LINE = TEXT; OK && (LINE != NULL) && (*LINE != '\0');)
	{
		END = strchr(LINE, '\n');

		if (END != NULL)
			*END = '\0';

		KEY = strstr(LINE, "user_pref(\"");

		if (KEY != NULL)
		{
			KEY += 11;
			VALUE = KEY;

			while ((*VALUE != '\0') && (*VALUE != '"'))
			{
				if ((*VALUE == '\\') && (VALUE[1] != '\0'))
					VALUE++;

				VALUE++;
			}

			if (*VALUE == '"')
			{
				*VALUE++ = '\0';

				while ((*VALUE == ',') || (*VALUE == ' '))
					VALUE++;

				SIZE = (DWORD)strlen(VALUE);

				while (
					(SIZE > 0) &&
					(
						(VALUE[SIZE - 1] == '\r') ||
						(VALUE[SIZE - 1] == ';') ||
						(VALUE[SIZE - 1] == ' ')
					)
				)
					VALUE[--SIZE] = '\0';

				if ((SIZE > 0) && (VALUE[SIZE - 1] == ')'))
					VALUE[--SIZE] = '\0';

				OK = LOCALFUNCTION__TB_SET_RAW(PREFS, KEY, VALUE);
			}
		}

		if (END == NULL)
			break ;

		LINE = END + 1;
	}

	free(TEXT);

	if (!OK)
		LOCALFUNCTION__TB_FREE(PREFS);

	return (OK);
}

static DWORD
	LOCALFUNCTION__TB_STORE(const WCHAR *FOLDER, S_PREFS *PREFS)
{
	static const char HEAD[] =
		"// Mozilla User Preferences\r\n\r\n"
		"// Written by User Manager (USRMNGR) while Thunderbird was closed.\r\n"
		"// Thunderbird writes this file again when it closes.\r\n\r\n";
	WCHAR	PATH[MAX_PATH + 16];
	char	*TEXT;
	size_t	SIZE;
	size_t	AT;
	DWORD	STATUS;
	int		INDEX;

	SIZE = sizeof(HEAD);

	for (INDEX = 0; INDEX < PREFS->COUNT; INDEX++)
		SIZE += strlen(PREFS->ITEMS[INDEX].KEY) +
			strlen(PREFS->ITEMS[INDEX].VALUE) + 20;

	TEXT = (char *)malloc(SIZE);

	if (TEXT == NULL)
		return (ERROR_NOT_ENOUGH_MEMORY);

	AT = (size_t)sprintf(TEXT, "%s", HEAD);

	for (INDEX = 0; INDEX < PREFS->COUNT; INDEX++)
		AT += (size_t)sprintf(
			TEXT + AT,
			"user_pref(\"%s\", %s);\r\n",
			PREFS->ITEMS[INDEX].KEY,
			PREFS->ITEMS[INDEX].VALUE
		);

	wsprintfW(PATH, L"%s\\prefs.js", FOLDER);
	STATUS = LOCALFUNCTION__MAIL_WRITE_FILE(PATH, TEXT, (DWORD)AT);
	free(TEXT);
	return (STATUS);
}

/*
# EVERY PROFILE FOLDER IN %APPDATA%\Thunderbird\profiles.ini, ONE AFTER
# ANOTHER: INDEX 0, 1, ... GIVES ITS NAME AND FOLDER. 0 = NO MORE
*/
static int
	LOCALFUNCTION__TB_PROFILE(int INDEX, WCHAR *NAME, WCHAR *FOLDER)
{
	WCHAR	BASE[MAX_PATH];
	WCHAR	INI[MAX_PATH + 32];
	WCHAR	*TEXT;
	WCHAR	*LINE;
	WCHAR	*END;
	WCHAR	PATH[MAX_PATH];
	BYTE	*DATA;
	DWORD	SIZE;
	int		SECTION;
	int		IS_RELATIVE;
	int		FOUND;

	if (
		ExpandEnvironmentStringsW(
			L"%APPDATA%\\Thunderbird", BASE, MAX_PATH
		) == 0
	)
		return (0);

	wsprintfW(INI, L"%s\\profiles.ini", BASE);
	DATA = LOCALFUNCTION__MAIL_READ_FILE(INI, &SIZE);

	if (DATA == NULL)
		return (0);

	TEXT = UTF8_TO_WIDE((const char *)DATA);
	free(DATA);

	if (TEXT == NULL)
		return (0);

	SECTION = -1;
	FOUND = 0;
	NAME[0] = L'\0';
	PATH[0] = L'\0';
	IS_RELATIVE = 1;

	for (LINE = TEXT; (LINE != NULL) && !FOUND; LINE = END)
	{
		END = wcschr(LINE, L'\n');

		if (END != NULL)
			*END++ = L'\0';

		SIZE = (DWORD)lstrlenW(LINE);

		if ((SIZE > 0) && (LINE[SIZE - 1] == L'\r'))
			LINE[--SIZE] = L'\0';

		if (_wcsnicmp(LINE, L"[Profile", 8) == 0)
		{
			if ((SECTION == INDEX) && (PATH[0] != L'\0'))
				FOUND = 1;
			else
			{
				SECTION++;
				NAME[0] = L'\0';
				PATH[0] = L'\0';
				IS_RELATIVE = 1;
			}
		}
		else if (LINE[0] == L'[')
		{
			if ((SECTION == INDEX) && (PATH[0] != L'\0'))
				FOUND = 1;
			else if (SECTION == INDEX)
				SECTION = INDEX + 1000; /* NOT A PROFILE: STOP COUNTING IT */
		}
		else if ((SECTION == INDEX) && (_wcsnicmp(LINE, L"Name=", 5) == 0))
			lstrcpynW(NAME, LINE + 5, LOCALMACRO__MAIL_TEXT);
		else if ((SECTION == INDEX) && (_wcsnicmp(LINE, L"Path=", 5) == 0))
			lstrcpynW(PATH, LINE + 5, MAX_PATH);
		else if (
			(SECTION == INDEX) &&
			(_wcsnicmp(LINE, L"IsRelative=", 11) == 0)
		)
			IS_RELATIVE = (LINE[11] != L'0');
	}

	if ((SECTION == INDEX) && (PATH[0] != L'\0'))
		FOUND = 1;

	free(TEXT);

	if (!FOUND)
		return (0);

	for (SIZE = 0; PATH[SIZE] != L'\0'; SIZE++)
		if (PATH[SIZE] == L'/')
			PATH[SIZE] = L'\\';

	if (IS_RELATIVE)
		wsprintfW(FOLDER, L"%s\\%s", BASE, PATH);
	else
		lstrcpynW(FOLDER, PATH, MAX_PATH);

	return (1);
}

/* PART NUMBER N (FROM 0) OF A "a,b,c" LIST, IN UTF-8. 0 = NO SUCH PART */
static int
	LOCALFUNCTION__TB_PART(const WCHAR *LIST, int N, char *DEST, int SIZE)
{
	const WCHAR	*AT;
	WCHAR		ONE[128];
	int			LENGTH;

	AT = LIST;

	while (N-- > 0)
	{
		AT = wcschr(AT, L',');

		if (AT == NULL)
			return (0);

		AT++;
	}

	for (LENGTH = 0;
		 (AT[LENGTH] != L'\0') && (AT[LENGTH] != L',') && (LENGTH < 127);
		 LENGTH++)
		ONE[LENGTH] = AT[LENGTH];

	ONE[LENGTH] = L'\0';

	while ((LENGTH > 0) && (ONE[LENGTH - 1] == L' '))
		ONE[--LENGTH] = L'\0';

	AT = ONE;

	while (*AT == L' ')
		AT++;

	if (*AT == L'\0')
		return (0);

	WideCharToMultiByte(CP_UTF8, 0, AT, -1, DEST, SIZE, NULL, NULL);
	DEST[SIZE - 1] = '\0';
	return (1);
}

/* socketType / try_ssl: 0 PLAIN, 2 STARTTLS, 3 SSL/TLS */
static int
	LOCALFUNCTION__TB_SECURITY_IN(long VALUE)
{
	if (VALUE == 3)
		return (1);

	if (VALUE == 2)
		return (2);

	return (0);
}

static long
	LOCALFUNCTION__TB_SECURITY_OUT(int SECURITY)
{
	if (SECURITY == 1)
		return (3);

	if (SECURITY == 2)
		return (2);

	return (0);
}

/* THE KEYS OF ONE ACCOUNT: ITS SERVER, IDENTITY AND OUTGOING SERVER */
typedef struct S_TB_KEYS
{
	char	ACCOUNT[64];
	char	SERVER[64];
	char	IDENTITY[64];
	char	SMTP[64];
}	S_TB_KEYS;

static void
	LOCALFUNCTION__TB_KEYS(S_PREFS *PREFS, const char *ACCOUNT, S_TB_KEYS *KEYS)
{
	WCHAR	TEXT[LOCALMACRO__MAIL_TEXT];
	char	KEY[160];

	memset(KEYS, 0, sizeof(*KEYS));
	snprintf(KEYS->ACCOUNT, sizeof(KEYS->ACCOUNT), "%s", ACCOUNT);
	snprintf(KEY, sizeof(KEY), "mail.account.%s.server", ACCOUNT);
	LOCALFUNCTION__TB_TEXT(PREFS, KEY, TEXT, LOCALMACRO__MAIL_TEXT);
	LOCALFUNCTION__TB_PART(TEXT, 0, KEYS->SERVER, sizeof(KEYS->SERVER));
	snprintf(KEY, sizeof(KEY), "mail.account.%s.identities", ACCOUNT);
	LOCALFUNCTION__TB_TEXT(PREFS, KEY, TEXT, LOCALMACRO__MAIL_TEXT);
	LOCALFUNCTION__TB_PART(TEXT, 0, KEYS->IDENTITY, sizeof(KEYS->IDENTITY));
	TEXT[0] = L'\0';

	if (KEYS->IDENTITY[0] != '\0')
	{
		snprintf(
			KEY,
			sizeof(KEY),
			"mail.identity.%s.smtpServer",
			KEYS->IDENTITY
		);
		LOCALFUNCTION__TB_TEXT(PREFS, KEY, TEXT, LOCALMACRO__MAIL_TEXT);
	}

	if (TEXT[0] == L'\0')
		LOCALFUNCTION__TB_TEXT(
			PREFS,
			"mail.smtp.defaultserver",
			TEXT,
			LOCALMACRO__MAIL_TEXT
		);

	LOCALFUNCTION__TB_PART(TEXT, 0, KEYS->SMTP, sizeof(KEYS->SMTP));
}

/* 1 = AN IMAP OR POP3 ACCOUNT (NOT LOCAL FOLDERS, FEEDS OR NEWS) */
static int
	LOCALFUNCTION__TB_READ(S_PREFS *PREFS, const S_TB_KEYS *KEYS, S_MAIL *MAIL)
{
	WCHAR	TYPE[16];
	char	KEY[160];
	long	AUTH;

	if (KEYS->SERVER[0] == '\0')
		return (0);

	snprintf(KEY, sizeof(KEY), "mail.server.%s.type", KEYS->SERVER);
	LOCALFUNCTION__TB_TEXT(PREFS, KEY, TYPE, 16);

	if (lstrcmpW(TYPE, L"imap") == 0)
		MAIL->POP3 = 0;
	else if (lstrcmpW(TYPE, L"pop3") == 0)
		MAIL->POP3 = 1;
	else
		return (0);

	strcpy(MAIL->APP, "thunderbird");
	snprintf(KEY, sizeof(KEY), "mail.server.%s.name", KEYS->SERVER);
	LOCALFUNCTION__TB_TEXT(PREFS, KEY, MAIL->NAME, LOCALMACRO__MAIL_TEXT);
	snprintf(KEY, sizeof(KEY), "mail.server.%s.hostname", KEYS->SERVER);
	LOCALFUNCTION__TB_TEXT(PREFS, KEY, MAIL->IN_SERVER, LOCALMACRO__MAIL_TEXT);
	snprintf(KEY, sizeof(KEY), "mail.server.%s.userName", KEYS->SERVER);
	LOCALFUNCTION__TB_TEXT(PREFS, KEY, MAIL->IN_USER, LOCALMACRO__MAIL_TEXT);
	snprintf(KEY, sizeof(KEY), "mail.server.%s.socketType", KEYS->SERVER);
	MAIL->IN_SECURITY =
		LOCALFUNCTION__TB_SECURITY_IN(LOCALFUNCTION__TB_NUMBER(PREFS, KEY, 0));
	snprintf(KEY, sizeof(KEY), "mail.server.%s.port", KEYS->SERVER);
	MAIL->IN_PORT = (DWORD)LOCALFUNCTION__TB_NUMBER(
		PREFS,
		KEY,
		(long)LOCALFUNCTION__MAIL_DEFAULT_PORT(MAIL->POP3, MAIL->IN_SECURITY)
	);
	snprintf(KEY, sizeof(KEY), "mail.server.%s.authMethod", KEYS->SERVER);
	MAIL->IN_SPA = (LOCALFUNCTION__TB_NUMBER(PREFS, KEY, 3) == 4);
	MAIL->LEAVE = -1;

	if (MAIL->POP3)
	{
		snprintf(
			KEY,
			sizeof(KEY),
			"mail.server.%s.leave_on_server",
			KEYS->SERVER
		);
		MAIL->LEAVE = (LOCALFUNCTION__TB_NUMBER(PREFS, KEY, 0) != 0);
	}

	if (KEYS->IDENTITY[0] != '\0')
	{
		snprintf(KEY, sizeof(KEY), "mail.identity.%s.fullName", KEYS->IDENTITY);
		LOCALFUNCTION__TB_TEXT(
			PREFS,
			KEY,
			MAIL->DISPLAY,
			LOCALMACRO__MAIL_TEXT
		);
		snprintf(
			KEY,
			sizeof(KEY),
			"mail.identity.%s.useremail",
			KEYS->IDENTITY
		);
		LOCALFUNCTION__TB_TEXT(PREFS, KEY, MAIL->EMAIL, LOCALMACRO__MAIL_TEXT);
	}

	MAIL->OUT_PORT = 25;

	if (KEYS->SMTP[0] != '\0')
	{
		snprintf(KEY, sizeof(KEY), "mail.smtpserver.%s.hostname", KEYS->SMTP);
		LOCALFUNCTION__TB_TEXT(
			PREFS,
			KEY,
			MAIL->OUT_SERVER,
			LOCALMACRO__MAIL_TEXT
		);
		snprintf(KEY, sizeof(KEY), "mail.smtpserver.%s.try_ssl", KEYS->SMTP);
		MAIL->OUT_SECURITY = LOCALFUNCTION__TB_SECURITY_IN(
			LOCALFUNCTION__TB_NUMBER(PREFS, KEY, 0)
		);
		snprintf(KEY, sizeof(KEY), "mail.smtpserver.%s.port", KEYS->SMTP);
		MAIL->OUT_PORT = (DWORD)LOCALFUNCTION__TB_NUMBER(PREFS, KEY, 0);

		if ((MAIL->OUT_PORT == 0) && (MAIL->OUT_SECURITY == 1))
			MAIL->OUT_PORT = 465;
		else if (MAIL->OUT_PORT == 0)
			MAIL->OUT_PORT = 587;

		snprintf(KEY, sizeof(KEY), "mail.smtpserver.%s.username", KEYS->SMTP);
		LOCALFUNCTION__TB_TEXT(
			PREFS,
			KEY,
			MAIL->OUT_USER,
			LOCALMACRO__MAIL_TEXT
		);
		snprintf(KEY, sizeof(KEY), "mail.smtpserver.%s.authMethod", KEYS->SMTP);
		AUTH = LOCALFUNCTION__TB_NUMBER(PREFS, KEY, 3);
		MAIL->OUT_AUTH = 2;

		if (AUTH == 1)
			MAIL->OUT_AUTH = 0;
		else if (lstrcmpiW(MAIL->OUT_USER, MAIL->IN_USER) == 0)
			MAIL->OUT_AUTH = 1;
	}

	return (1);
}

/* THUNDERBIRD KEEPS PASSWORDS IN logins.json: IS THERE ONE FOR "imap://HOST" */
static int
	LOCALFUNCTION__TB_HAS_LOGIN(
		const char *LOGINS,
		const char *SCHEME,
		const WCHAR *HOST
	)
{
	char	*UTF8;
	char	NEEDLE[400];
	int		FOUND;

	if ((LOGINS == NULL) || (HOST[0] == L'\0'))
		return (0);

	UTF8 = WIDE_TO_UTF8(HOST);

	if (UTF8 == NULL)
		return (0);

	snprintf(NEEDLE, sizeof(NEEDLE), "\"hostname\":\"%s://%s\"", SCHEME, UTF8);
	FOUND = (strstr(LOGINS, NEEDLE) != NULL);
	free(UTF8);
	return (FOUND);
}

static void
	LOCALFUNCTION__TB_LIST(S_JSON *JSON, S_MAIL *MAIL, int *FOUND)
{
	S_PREFS		PREFS;
	S_TB_KEYS	KEYS;
	WCHAR		NAME[LOCALMACRO__MAIL_TEXT];
	WCHAR		FOLDER[MAX_PATH];
	WCHAR		LIST[2048];
	WCHAR		PATH[MAX_PATH + 16];
	char		ACCOUNT[64];
	char		*LOGINS;
	DWORD		SIZE;
	int			PROFILE;
	int			AT;

	for (PROFILE = 0;
		 (PROFILE < 32) && LOCALFUNCTION__TB_PROFILE(PROFILE, NAME, FOLDER);
		 PROFILE++)
	{
		*FOUND = 1;

		if (!LOCALFUNCTION__TB_LOAD(FOLDER, &PREFS))
			continue ;

		wsprintfW(PATH, L"%s\\logins.json", FOLDER);
		LOGINS = (char *)LOCALFUNCTION__MAIL_READ_FILE(PATH, &SIZE);
		LOCALFUNCTION__TB_TEXT(
			&PREFS,
			"mail.accountmanager.accounts",
			LIST,
			2048
		);

		for (AT = 0; LOCALFUNCTION__TB_PART(LIST, AT, ACCOUNT, sizeof(ACCOUNT));
			 AT++)
		{
			memset(MAIL, 0, sizeof(*MAIL));
			LOCALFUNCTION__TB_KEYS(&PREFS, ACCOUNT, &KEYS);

			if (!LOCALFUNCTION__TB_READ(&PREFS, &KEYS, MAIL))
				continue ;

			wsprintfW(MAIL->ID, L"%s|%S", FOLDER, ACCOUNT);
			LOCALFUNCTION__MAIL_COPY(MAIL->PROFILE, NAME);

			if (MAIL->POP3)
				MAIL->IN_PASSWORD = LOCALFUNCTION__TB_HAS_LOGIN(
					LOGINS,
					"mailbox",
					MAIL->IN_SERVER
				);
			else
				MAIL->IN_PASSWORD = LOCALFUNCTION__TB_HAS_LOGIN(
					LOGINS,
					"imap",
					MAIL->IN_SERVER
				);

			MAIL->OUT_PASSWORD =
				LOCALFUNCTION__TB_HAS_LOGIN(LOGINS, "smtp", MAIL->OUT_SERVER);
			LOCALFUNCTION__MAIL_JSON(JSON, MAIL);
		}

		free(LOGINS);
		LOCALFUNCTION__TB_FREE(&PREFS);
	}
}

/*
# "FOLDER|accountN" -> FOLDER AND accountN. FOLDER MUST BE ONE OF THE
# PROFILES OF profiles.ini (A NEW ACCOUNT GIVES "FOLDER|" ONLY)
*/
static int
	LOCALFUNCTION__TB_SPLIT(
		const WCHAR *ID,
		WCHAR *FOLDER,
		char *ACCOUNT,
		int SIZE
	)
{
	WCHAR		NAME[LOCALMACRO__MAIL_TEXT];
	WCHAR		KNOWN[MAX_PATH];
	const WCHAR	*BAR;
	int			INDEX;
	int			LENGTH;

	BAR = wcsrchr(WTEXT_OR(ID, L""), L'|');

	if ((BAR == NULL) || (BAR - ID >= MAX_PATH))
		return (0);

	LENGTH = (int)(BAR - ID);
	memcpy(FOLDER, ID, (size_t)LENGTH * sizeof(WCHAR));
	FOLDER[LENGTH] = L'\0';
	WideCharToMultiByte(CP_UTF8, 0, BAR + 1, -1, ACCOUNT, SIZE, NULL, NULL);
	ACCOUNT[SIZE - 1] = '\0';

	for (INDEX = 0; LOCALFUNCTION__TB_PROFILE(INDEX, NAME, KNOWN); INDEX++)
		if (lstrcmpiW(KNOWN, FOLDER) == 0)
			return (1);

	return (0);
}

/* THE NEXT FREE NUMBER FOR "mail.account.account" AND SO ON */
static int
	LOCALFUNCTION__TB_NEXT(S_PREFS *PREFS, const char *PREFIX, const char *NAME)
{
	char	START[96];
	size_t	LENGTH;
	int		BEST;
	int		NUMBER;
	int		INDEX;

	snprintf(START, sizeof(START), "%s%s", PREFIX, NAME);
	LENGTH = strlen(START);
	BEST = 0;

	for (INDEX = 0; INDEX < PREFS->COUNT; INDEX++)
	{
		if (strncmp(PREFS->ITEMS[INDEX].KEY, START, LENGTH) != 0)
			continue ;

		NUMBER = atoi(PREFS->ITEMS[INDEX].KEY + LENGTH);

		if (NUMBER > BEST)
			BEST = NUMBER;
	}

	return (BEST + 1);
}

/* ADDS ONE ITEM TO A "a,b,c" STRING PREF */
static int
	LOCALFUNCTION__TB_APPEND(S_PREFS *PREFS, const char *KEY, const char *ITEM)
{
	WCHAR	LIST[2048];
	WCHAR	NEXT[2200];

	LOCALFUNCTION__TB_TEXT(PREFS, KEY, LIST, 2048);

	if (LIST[0] != L'\0')
		wsprintfW(NEXT, L"%s,%S", LIST, ITEM);
	else
		wsprintfW(NEXT, L"%S", ITEM);

	return (LOCALFUNCTION__TB_SET_TEXT(PREFS, KEY, NEXT));
}

/* A NEW IMAP OR POP3 ACCOUNT: ITS ACCOUNT, SERVER, IDENTITY AND SMTP KEYS */
static int
	LOCALFUNCTION__TB_CREATE(S_PREFS *PREFS, int POP3, S_TB_KEYS *KEYS)
{
	char	KEY[160];
	WCHAR	WIDE[64];
	int		OK;

	snprintf(
		KEYS->ACCOUNT,
		64,
		"account%d",
		LOCALFUNCTION__TB_NEXT(PREFS, "mail.account.", "account")
	);
	snprintf(
		KEYS->SERVER,
		64,
		"server%d",
		LOCALFUNCTION__TB_NEXT(PREFS, "mail.server.", "server")
	);
	snprintf(
		KEYS->IDENTITY,
		64,
		"id%d",
		LOCALFUNCTION__TB_NEXT(PREFS, "mail.identity.", "id")
	);
	snprintf(
		KEYS->SMTP,
		64,
		"smtp%d",
		LOCALFUNCTION__TB_NEXT(PREFS, "mail.smtpserver.", "smtp")
	);
	snprintf(KEY, sizeof(KEY), "mail.account.%s.server", KEYS->ACCOUNT);
	wsprintfW(WIDE, L"%S", KEYS->SERVER);
	OK = LOCALFUNCTION__TB_SET_TEXT(PREFS, KEY, WIDE);
	snprintf(KEY, sizeof(KEY), "mail.account.%s.identities", KEYS->ACCOUNT);
	wsprintfW(WIDE, L"%S", KEYS->IDENTITY);
	OK = OK && LOCALFUNCTION__TB_SET_TEXT(PREFS, KEY, WIDE);
	snprintf(KEY, sizeof(KEY), "mail.identity.%s.smtpServer", KEYS->IDENTITY);
	wsprintfW(WIDE, L"%S", KEYS->SMTP);
	OK = OK && LOCALFUNCTION__TB_SET_TEXT(PREFS, KEY, WIDE);
	snprintf(KEY, sizeof(KEY), "mail.server.%s.type", KEYS->SERVER);
	lstrcpyW(WIDE, L"imap");

	if (POP3)
		lstrcpyW(WIDE, L"pop3");

	OK = OK && LOCALFUNCTION__TB_SET_TEXT(PREFS, KEY, WIDE);
	snprintf(KEY, sizeof(KEY), "mail.identity.%s.valid", KEYS->IDENTITY);
	OK = OK && LOCALFUNCTION__TB_SET_RAW(PREFS, KEY, "true");
	snprintf(KEY, sizeof(KEY), "mail.server.%s.login_at_startup", KEYS->SERVER);
	OK = OK && LOCALFUNCTION__TB_SET_RAW(PREFS, KEY, "true");
	snprintf(KEY, sizeof(KEY), "mail.server.%s.check_new_mail", KEYS->SERVER);
	OK = OK && LOCALFUNCTION__TB_SET_RAW(PREFS, KEY, "true");
	OK = OK &&
		LOCALFUNCTION__TB_APPEND(
			 PREFS,
			 "mail.accountmanager.accounts",
			 KEYS->ACCOUNT
		);
	OK = OK && LOCALFUNCTION__TB_APPEND(PREFS, "mail.smtpservers", KEYS->SMTP);

	if (
		OK &&
		(
			LOCALFUNCTION__TB_FIND(
				PREFS, "mail.accountmanager.defaultaccount"
			) == NULL
		)
	)
	{
		wsprintfW(WIDE, L"%S", KEYS->ACCOUNT);
		OK = LOCALFUNCTION__TB_SET_TEXT(
			PREFS,
			"mail.accountmanager.defaultaccount",
			WIDE
		);
	}

	return (OK);
}

/* THE FORM INTO THE ACCOUNT'S PREFS */
static int
	LOCALFUNCTION__TB_WRITE(
		S_PREFS *PREFS,
		const S_TB_KEYS *KEYS,
		const S_MAIL *MAIL
	)
{
	char	KEY[160];
	int		OK;

	snprintf(KEY, sizeof(KEY), "mail.server.%s.name", KEYS->SERVER);
	OK = LOCALFUNCTION__TB_SET_TEXT(PREFS, KEY, MAIL->NAME);
	snprintf(KEY, sizeof(KEY), "mail.server.%s.hostname", KEYS->SERVER);
	OK = OK && LOCALFUNCTION__TB_SET_TEXT(PREFS, KEY, MAIL->IN_SERVER);
	snprintf(KEY, sizeof(KEY), "mail.server.%s.userName", KEYS->SERVER);
	OK = OK && LOCALFUNCTION__TB_SET_TEXT(PREFS, KEY, MAIL->IN_USER);
	snprintf(KEY, sizeof(KEY), "mail.server.%s.port", KEYS->SERVER);
	OK = OK && LOCALFUNCTION__TB_SET_NUMBER(PREFS, KEY, (long)MAIL->IN_PORT);
	snprintf(KEY, sizeof(KEY), "mail.server.%s.socketType", KEYS->SERVER);
	OK = OK &&
		LOCALFUNCTION__TB_SET_NUMBER(
			 PREFS,
			 KEY,
			 LOCALFUNCTION__TB_SECURITY_OUT(MAIL->IN_SECURITY)
		);
	snprintf(KEY, sizeof(KEY), "mail.server.%s.authMethod", KEYS->SERVER);
	OK =
		OK && LOCALFUNCTION__TB_SET_NUMBER(PREFS, KEY, 3 + (MAIL->IN_SPA != 0));

	if (MAIL->POP3 && (MAIL->LEAVE >= 0))
	{
		snprintf(
			KEY,
			sizeof(KEY),
			"mail.server.%s.leave_on_server",
			KEYS->SERVER
		);

		if (MAIL->LEAVE)
			OK = OK && LOCALFUNCTION__TB_SET_RAW(PREFS, KEY, "true");
		else
			OK = OK && LOCALFUNCTION__TB_SET_RAW(PREFS, KEY, "false");
	}

	if (KEYS->IDENTITY[0] != '\0')
	{
		snprintf(KEY, sizeof(KEY), "mail.identity.%s.fullName", KEYS->IDENTITY);
		OK = OK && LOCALFUNCTION__TB_SET_TEXT(PREFS, KEY, MAIL->DISPLAY);
		snprintf(
			KEY,
			sizeof(KEY),
			"mail.identity.%s.useremail",
			KEYS->IDENTITY
		);
		OK = OK && LOCALFUNCTION__TB_SET_TEXT(PREFS, KEY, MAIL->EMAIL);
	}

	if (KEYS->SMTP[0] == '\0')
		return (OK);

	snprintf(KEY, sizeof(KEY), "mail.smtpserver.%s.hostname", KEYS->SMTP);
	OK = OK && LOCALFUNCTION__TB_SET_TEXT(PREFS, KEY, MAIL->OUT_SERVER);
	snprintf(KEY, sizeof(KEY), "mail.smtpserver.%s.description", KEYS->SMTP);
	OK = OK && LOCALFUNCTION__TB_SET_TEXT(PREFS, KEY, MAIL->NAME);
	snprintf(KEY, sizeof(KEY), "mail.smtpserver.%s.port", KEYS->SMTP);
	OK = OK && LOCALFUNCTION__TB_SET_NUMBER(PREFS, KEY, (long)MAIL->OUT_PORT);
	snprintf(KEY, sizeof(KEY), "mail.smtpserver.%s.try_ssl", KEYS->SMTP);
	OK = OK &&
		LOCALFUNCTION__TB_SET_NUMBER(
			 PREFS,
			 KEY,
			 LOCALFUNCTION__TB_SECURITY_OUT(MAIL->OUT_SECURITY)
		);
	snprintf(KEY, sizeof(KEY), "mail.smtpserver.%s.authMethod", KEYS->SMTP);
	OK = OK &&
		LOCALFUNCTION__TB_SET_NUMBER(
			 PREFS,
			 KEY,
			 1 + 2 * (MAIL->OUT_AUTH != 0)
		); /* 1 NO AUTHENTICATION, 3 NORMAL PASSWORD */
	snprintf(KEY, sizeof(KEY), "mail.smtpserver.%s.username", KEYS->SMTP);

	if (MAIL->OUT_AUTH == 2)
		OK = OK && LOCALFUNCTION__TB_SET_TEXT(PREFS, KEY, MAIL->OUT_USER);
	else if (MAIL->OUT_AUTH == 1)
		OK = OK && LOCALFUNCTION__TB_SET_TEXT(PREFS, KEY, MAIL->IN_USER);

	return (OK);
}

static int
	LOCALFUNCTION__TB_SAVE(
		const WCHAR *ID,
		wv_value *ARGS,
		int REMOVE,
		char *ERR,
		size_t ERR_SIZE
	)
{
	S_PREFS		PREFS;
	S_TB_KEYS	KEYS;
	S_MAIL		MAIL;
	WCHAR		FOLDER[MAX_PATH];
	WCHAR		LIST[2048];
	WCHAR		NEXT[2048];
	char		ACCOUNT[64];
	char		PART[64];
	DWORD		STATUS;
	int			OK;
	int			AT;

	if (!LOCALFUNCTION__TB_SPLIT(ID, FOLDER, ACCOUNT, sizeof(ACCOUNT)))
		return (FAIL_TEXT(ERR, ERR_SIZE, "Pick a Thunderbird profile"));

	if (!LOCALFUNCTION__TB_LOAD(FOLDER, &PREFS))
		return (FAIL(
			ERR,
			ERR_SIZE,
			"Reading Thunderbird's settings",
			GetLastError()
		));

	memset(&MAIL, 0, sizeof(MAIL));
	OK = 1;

	if (REMOVE)
	{
		/* OUT OF THE LIST; THUNDERBIRD CLEANS ITS OTHER KEYS ITSELF */
		LOCALFUNCTION__TB_TEXT(
			&PREFS,
			"mail.accountmanager.accounts",
			LIST,
			2048
		);
		NEXT[0] = L'\0';

		for (AT = 0; LOCALFUNCTION__TB_PART(LIST, AT, PART, sizeof(PART)); AT++)
		{
			if (strcmp(PART, ACCOUNT) == 0)
				continue ;

			if (NEXT[0] != L'\0')
				lstrcatW(NEXT, L",");

			wsprintfW(NEXT + lstrlenW(NEXT), L"%S", PART);
		}

		OK = LOCALFUNCTION__TB_SET_TEXT(
			&PREFS,
			"mail.accountmanager.accounts",
			NEXT
		);
		LOCALFUNCTION__TB_TEXT(
			&PREFS,
			"mail.accountmanager.defaultaccount",
			LIST,
			2048
		);
		WideCharToMultiByte(
			CP_UTF8,
			0,
			LIST,
			-1,
			PART,
			sizeof(PART),
			NULL,
			NULL
		);
		PART[sizeof(PART) - 1] = '\0';

		if (
			OK &&
			(strcmp(PART, ACCOUNT) == 0) &&
			LOCALFUNCTION__TB_PART(NEXT, 0, PART, sizeof(PART))
		)
		{
			wsprintfW(LIST, L"%S", PART);
			OK = LOCALFUNCTION__TB_SET_TEXT(
				&PREFS,
				"mail.accountmanager.defaultaccount",
				LIST
			);
		}
	}
	else if (ACCOUNT[0] == '\0')
	{
		MAIL.LEAVE = 1;
		MAIL.OUT_AUTH = 1;
		LOCALFUNCTION__MAIL_FROM_ARGS(&MAIL, ARGS);

		if ((MAIL.IN_SERVER[0] == L'\0') || (MAIL.EMAIL[0] == L'\0'))
		{
			LOCALFUNCTION__TB_FREE(&PREFS);
			return (FAIL_TEXT(
				ERR,
				ERR_SIZE,
				"Type the e-mail address and the incoming server"
			));
		}

		if (!MAIL.POP3)
			MAIL.LEAVE = -1;

		memset(&KEYS, 0, sizeof(KEYS));
		OK = LOCALFUNCTION__TB_CREATE(&PREFS, MAIL.POP3, &KEYS) &&
			LOCALFUNCTION__TB_WRITE(&PREFS, &KEYS, &MAIL);
	}
	else
	{
		LOCALFUNCTION__TB_KEYS(&PREFS, ACCOUNT, &KEYS);

		if (!LOCALFUNCTION__TB_READ(&PREFS, &KEYS, &MAIL))
		{
			LOCALFUNCTION__TB_FREE(&PREFS);
			return (FAIL_TEXT(ERR, ERR_SIZE, "Pick an account"));
		}

		AT = MAIL.POP3;
		LOCALFUNCTION__MAIL_FROM_ARGS(&MAIL, ARGS);
		MAIL.POP3 = AT;
		OK = LOCALFUNCTION__TB_WRITE(&PREFS, &KEYS, &MAIL);
	}

	STATUS = ERROR_NOT_ENOUGH_MEMORY;

	if (OK)
		STATUS = LOCALFUNCTION__TB_STORE(FOLDER, &PREFS);

	LOCALFUNCTION__TB_FREE(&PREFS);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Saving Thunderbird's settings", STATUS));

	return (0);
}
/* ************************** [^] THUNDERBIRD [^] *************************** */

/* **************************** [v] COMMANDS [v] **************************** */
/*
# {"apps":{"outlook":{"found":..,"running":..},"wlm":{..},
# "thunderbird":{..,"profiles":[{"name","folder"}]}},"accounts":[...],
# "elevated":..}
*/
static int
	CMD_HERE_MAIL_LIST(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	static const char	*APPS[3] = { "outlook", "wlm", "thunderbird" };
	S_MAIL				*MAIL;
	WCHAR				PATH[MAX_PATH];
	WCHAR				NAME[LOCALMACRO__MAIL_TEXT];
	int					FOUND[3];
	int					INDEX;

	(void)ARGS;
	MAIL = (S_MAIL *)malloc(sizeof(S_MAIL));

	if (MAIL == NULL)
		return (FAIL_TEXT(ERR, ERR_SIZE, "Out of memory"));

	memset(FOUND, 0, sizeof(FOUND));
	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(
		REPLY,
		"elevated"
	); /* THE ADMINISTRATOR'S ACCOUNTS, NOT THE USER'S */
	JSON_BOOL(REPLY, PROCESS_IS_ELEVATED());
	JSON_KEY(REPLY, "accounts");
	JSON_ARRAY_BEGIN(REPLY);
	LOCALFUNCTION__OL_LIST(REPLY, MAIL, &FOUND[0]);
	LOCALFUNCTION__WLM_LIST(REPLY, MAIL, &FOUND[1]);
	LOCALFUNCTION__TB_LIST(REPLY, MAIL, &FOUND[2]);
	JSON_ARRAY_END(REPLY);
	JSON_KEY(REPLY, "apps");
	JSON_OBJECT_BEGIN(REPLY);

	for (INDEX = 0; INDEX < 3; INDEX++)
	{
		if (
			LOCALFUNCTION__MAIL_APP_PATH(
				LOCALFUNCTION__MAIL_EXE(APPS[INDEX]), PATH, MAX_PATH
			)
		)
			FOUND[INDEX] = 1;

		JSON_KEY(REPLY, APPS[INDEX]);
		JSON_OBJECT_BEGIN(REPLY);
		JSON_KEY(REPLY, "found");
		JSON_BOOL(REPLY, FOUND[INDEX]);
		JSON_KEY(REPLY, "running");
		JSON_BOOL(
			REPLY,
			LOCALFUNCTION__MAIL_RUNNING(
				LOCALFUNCTION__MAIL_EXE(APPS[INDEX]),
				NULL
			)
		);

		if (INDEX == 2)
		{
			JSON_KEY(REPLY, "profiles");
			JSON_ARRAY_BEGIN(REPLY);

			for (FOUND[0] = 0; LOCALFUNCTION__TB_PROFILE(FOUND[0], NAME, PATH);
				 FOUND[0]++)
			{
				JSON_OBJECT_BEGIN(REPLY);
				JSON_KEY(REPLY, "name");
				JSON_WSTRING(REPLY, NAME);
				JSON_KEY(REPLY, "folder");
				JSON_WSTRING(REPLY, PATH);
				JSON_OBJECT_END(REPLY);
			}

			JSON_ARRAY_END(REPLY);
		}

		JSON_OBJECT_END(REPLY);
	}

	/*
	# NEW OUTLOOK (olk.exe): ITS ACCOUNTS ARE IN MICROSOFT'S CLOUD, NOT ON THIS
	# PC, SO THE PAGE SAYS WHY THEY ARE NOT IN THE LIST
	*/
	JSON_KEY(REPLY, "new_outlook");
	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "running");
	FOUND[0] = LOCALFUNCTION__MAIL_RUNNING(L"olk.exe", NULL);
	JSON_BOOL(REPLY, FOUND[0]);
	JSON_KEY(REPLY, "found");

	if (
		(
			ExpandEnvironmentStringsW(
				L"%LOCALAPPDATA%\\Microsoft\\Olk", PATH, MAX_PATH
			) > 0
		) &&
		(GetFileAttributesW(PATH) != INVALID_FILE_ATTRIBUTES)
	)
		FOUND[0] = 1;

	JSON_BOOL(REPLY, FOUND[0]);
	JSON_OBJECT_END(REPLY);
	JSON_OBJECT_END(REPLY);
	JSON_OBJECT_END(REPLY);
	free(MAIL);
	return (0);
}

/* {app, id ("" OR "PROFILE|" FOR A NEW THUNDERBIRD ACCOUNT), FIELDS...} */
static int
	CMD_HERE_MAIL_SAVE(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	const char	*APP;
	WCHAR		*ID;
	int			RESULT;

	(void)REPLY;
	APP = ARG_STRING(ARGS, "app");
	ID = ARG_WIDE(ARGS, "id");

	if ((APP == NULL) || (ID == NULL))
	{
		free(ID);
		return (FAIL_TEXT(ERR, ERR_SIZE, "Pick an account"));
	}

	if (!LOCALFUNCTION__MAIL_CLOSED(APP, ERR, ERR_SIZE))
	{
		free(ID);
		return (1);
	}

	if (strcmp(APP, "outlook") == 0)
		RESULT = LOCALFUNCTION__OL_SAVE(ID, ARGS, ERR, ERR_SIZE);
	else if (strcmp(APP, "wlm") == 0)
		RESULT = LOCALFUNCTION__WLM_SAVE(ID, ARGS, ERR, ERR_SIZE);
	else if (strcmp(APP, "thunderbird") == 0)
		RESULT = LOCALFUNCTION__TB_SAVE(ID, ARGS, 0, ERR, ERR_SIZE);
	else
		RESULT = FAIL_TEXT(ERR, ERR_SIZE, "Pick an account");

	free(ID);
	return (RESULT);
}

/*
# THUNDERBIRD: OUT OF ITS ACCOUNT LIST. WINDOWS LIVE MAIL: ITS .oeaccount
# FILE GOES (KEPT AS .usrmngr.bak). OUTLOOK: ITS OWN MAIL SETUP DOES IT.
*/
static int
	CMD_HERE_MAIL_DELETE(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	const char	*APP;
	WCHAR		*ID;
	WCHAR		BACKUP[MAX_PATH + 16];
	int			RESULT;

	(void)REPLY;
	APP = ARG_STRING(ARGS, "app");
	ID = ARG_WIDE(ARGS, "id");
	RESULT = FAIL_TEXT(ERR, ERR_SIZE, "Pick an account");

	if (
		(APP != NULL) &&
		(ID != NULL) &&
		LOCALFUNCTION__MAIL_CLOSED(APP, ERR, ERR_SIZE)
	)
	{
		if (strcmp(APP, "thunderbird") == 0)
			RESULT = LOCALFUNCTION__TB_SAVE(ID, ARGS, 1, ERR, ERR_SIZE);
		else if (
			(strcmp(APP, "wlm") == 0) &&
			LOCALFUNCTION__WLM_VALID(ID) &&
			(lstrlenW(ID) < MAX_PATH)
		)
		{
			wsprintfW(BACKUP, L"%s.usrmngr.bak", ID);
			RESULT = 0;

			if (!MoveFileExW(ID, BACKUP, MOVEFILE_REPLACE_EXISTING))
				RESULT = FAIL(
					ERR,
					ERR_SIZE,
					"Removing the Windows Live Mail account",
					GetLastError()
				);
		}
	}
	else if ((APP != NULL) && (ID != NULL))
		RESULT = 1; /* "Close ... first" */

	free(ID);
	return (RESULT);
}

/* CLOSES THE PROGRAM AS ITS X BUTTON WOULD, AND WAITS FOR IT (15 S) */
static int
	CMD_HERE_MAIL_CLOSE(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	const char	*APP;
	DWORD		PID;
	int			TRIES;

	APP = ARG_STRING(ARGS, "app");

	if (APP == NULL)
		return (FAIL_TEXT(ERR, ERR_SIZE, "Pick an account"));

	for (TRIES = 0; TRIES < 30; TRIES++)
	{
		PID = 0;

		if (!LOCALFUNCTION__MAIL_RUNNING(LOCALFUNCTION__MAIL_EXE(APP), &PID))
			break ;

		if ((TRIES % 10) == 0)
			EnumWindows(&LOCALFUNCTION__MAIL_CLOSE_WINDOW, (LPARAM)PID);

		Sleep(500);
	}

	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "running");
	JSON_BOOL(
		REPLY,
		LOCALFUNCTION__MAIL_RUNNING(LOCALFUNCTION__MAIL_EXE(APP), NULL)
	);
	JSON_OBJECT_END(REPLY);
	return (0);
}

/* THE PROGRAM ITSELF; FOR OUTLOOK ITS MAIL SETUP (PROFILES, NEW ACCOUNTS) */
static int
	CMD_HERE_MAIL_OPEN(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	const char	*APP;
	WCHAR		PATH[MAX_PATH];
	HINSTANCE	DONE;

	(void)REPLY;
	APP = ARG_STRING(ARGS, "app");

	if (APP == NULL)
		return (FAIL_TEXT(ERR, ERR_SIZE, "Pick an account"));

	if (strcmp(APP, "outlook") == 0)
		DONE = ShellExecuteW(
			NULL,
			L"open",
			L"control.exe",
			L"mlcfg32.cpl",
			NULL,
			SW_SHOWNORMAL
		);
	else
	{
		if (
			!LOCALFUNCTION__MAIL_APP_PATH(
				LOCALFUNCTION__MAIL_EXE(APP), PATH, MAX_PATH
			)
		)
			lstrcpyW(PATH, LOCALFUNCTION__MAIL_EXE(APP));

		DONE = ShellExecuteW(NULL, L"open", PATH, NULL, NULL, SW_SHOWNORMAL);
	}

	if ((INT_PTR)DONE <= 32)
		return (FAIL(
			ERR,
			ERR_SIZE,
			"Opening the mail program",
			(DWORD)(INT_PTR)DONE
		));

	return (0);
}
/* **************************** [^] COMMANDS [^] **************************** */

#endif /* !MAIL_H */
