/******************************************************************************\
# H - COMPUTER                                   #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/12/10 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - MIT       :: Update - 2026/12/12 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/
/******************************************************************************\
|* __________________________________________________________________________ *|
|*|                                 COMPUTER                                 |*|
|*|__________________________________________________________________________|*|
|*|             ________                                                     |*|
|*| THIS PC ITSELF: ITS NAME, DESCRIPTION AND OWNER, THE SUPPORT INFORMATION |*|
|*| OF ITS SYSTEM WINDOW, A NOTICE BEFORE SIGN-IN, REMOTE DESKTOP, THE IP    |*|
|*| SETTINGS OF EACH NETWORK ADAPTER, THE TIME ZONE AND TIME SERVER, AND     |*|
|*| SMB1 FOR OLD DEVICES. NAMES AND SMB1 NEED A RESTART: computer.restart    |*|
|*| DOES IT. SMB1 RUNS DISM, WHICH CAN TAKE MINUTES, SO IT WORKS IN A THREAD |*|
|*| OF ITS OWN AND computer.smb1 TELLS HOW FAR IT IS.                        |*|
|*|__________________________________________________________________________|*|
|*'..........................................................................'*|
|* :                                                                        : *|
|* :  v [PAGE (JAVASCRIPT)]                                                 : *|
|* : 1|                                                                     : *|
|* : 2| await usrmngr.call("computer.info", {});                            : *|
|* : 3| await usrmngr.call("computer.name", { name: "DEPO-PC" });           : *|
|* : 4| await usrmngr.call("computer.ip", { id: "{4D36E972-...}",           : *|
|* : 5|     dhcp: false, address: "192.168.1.20", mask: "255.255.255.0",    : *|
|* : 6|     gateway: "192.168.1.1", dns: ["192.168.1.1", "8.8.8.8"] });     : *|
|* : 7| await usrmngr.call("computer.smb1.set", { smb1_server: true });     : *|
|* : 8| await usrmngr.call("computer.smb1", {});                            : *|
|* : 9|                                                                     : *|
|* :                                                                        : *|
|* '........................................................................' *|
\******************************************************************************/

#ifndef COMPUTER_H
#define COMPUTER_H 202612 /* VERSION */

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
 * static void				JSON_NULL(S_JSON *);
 * static int				FAIL(char *, size_t, const char *, DWORD);
 * static int				FAIL_TEXT(char *, size_t, const char *);
 * static WCHAR				*UTF8_TO_WIDE(const char *);
 * static char				*WIDE_TO_UTF8(const WCHAR *);
 * static const char		*ARG_STRING(wv_value *, const char *);
 * static WCHAR				*ARG_WIDE(wv_value *, const char *);
 * static int				ARG_HAS(wv_value *, const char *);
 * static int				ARG_BOOL(wv_value *, const char *, int);
 * static const char		*TEXT_OR(const char *, const char *);
 * static const WCHAR		*WTEXT_OR(const WCHAR *, const WCHAR *);
 */
#include <winsock2.h>
/******* """"""""""""
 * char	*inet_ntoa(struct in_addr);
 */
#include "PRINTERS.H"
/******* """"""""""""
 * static const GUID	G_CLSID_FW_POLICY;
 * static const GUID	G_IID_FW_POLICY;
 */
#include <iphlpapi.h>
/******* """"""""""""
 * DWORD	GetAdaptersInfo(PIP_ADAPTER_INFO, PULONG);
 */
#include <lm.h>
/******* """"""
 * NET_API_STATUS	NetServerGetInfo(LMSTR, DWORD, LPBYTE *);
 * NET_API_STATUS	NetServerSetInfo(LMSTR, DWORD, LPBYTE, LPDWORD);
 * NET_API_STATUS	NetGetJoinInformation(
 * 	LPCWSTR, LPWSTR *, PNETSETUP_JOIN_STATUS
 * );
 * NET_API_STATUS	NetApiBufferFree(LPVOID);
 */
#include <netfw.h>
/******* """""""""
 * typedef	INetFwPolicy2;
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* ***************************** [v] STATE [v] ****************************** */
/* WHERE WINDOWS KEEPS EACH SETTING (HKEY_LOCAL_MACHINE) */
#define LOCALMACRO__PC_NT L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion"
#define LOCALMACRO__PC_WINLOGON LOCALMACRO__PC_NT L"\\Winlogon"
#define LOCALMACRO__PC_ZONES LOCALMACRO__PC_NT L"\\Time Zones"
#define LOCALMACRO__PC_OEM \
	L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\OEMInformation"
#define LOCALMACRO__PC_NOTICE \
	L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Policies\\System"
#define LOCALMACRO__PC_SERVICES L"SYSTEM\\CurrentControlSet\\Services\\"
#define LOCALMACRO__PC_LANMAN \
	LOCALMACRO__PC_SERVICES L"LanmanServer\\Parameters"
#define LOCALMACRO__PC_TCPIP LOCALMACRO__PC_SERVICES L"Tcpip\\Parameters"
#define LOCALMACRO__PC_W32TIME LOCALMACRO__PC_SERVICES L"W32Time\\Parameters"
#define LOCALMACRO__PC_SMB10 LOCALMACRO__PC_SERVICES L"mrxsmb10"
#define LOCALMACRO__PC_WORKSTATION LOCALMACRO__PC_SERVICES L"LanmanWorkstation"
#define LOCALMACRO__PC_TS L"SYSTEM\\CurrentControlSet\\Control\\Terminal Server"
#define LOCALMACRO__PC_RDP LOCALMACRO__PC_TS L"\\WinStations\\RDP-Tcp"
#define LOCALMACRO__PC_TS_POLICY \
	L"SOFTWARE\\Policies\\Microsoft\\Windows NT\\Terminal Services"
#define LOCALMACRO__PC_NAMES L"SYSTEM\\CurrentControlSet\\Control\\ComputerName"

/* WINDOWS' OWN "Remote Desktop" FIREWALL GROUP, IN ANY LANGUAGE */
#define LOCALMACRO__PC_RDP_GROUP L"@FirewallAPI.dll,-28752"

/* THE MOST A COMMAND'S OUTPUT CAN BE (dism /get-features IS A FEW KB) */
#define LOCALMACRO__PC_OUTPUT (128 * 1024)

/* TZI OF A TIME ZONE IN THE REGISTRY */
typedef struct S_PC_TZI
{
	LONG		BIAS;
	LONG		STANDARD_BIAS;
	LONG		DAYLIGHT_BIAS;
	SYSTEMTIME	STANDARD_DATE;
	SYSTEMTIME	DAYLIGHT_DATE;
}	S_PC_TZI;

/* DYNAMIC_TIME_ZONE_INFORMATION (VISTA), NOT IN EVERY MINGW KIT */
typedef struct S_PC_DTZI
{
	LONG		BIAS;
	WCHAR		STANDARD_NAME[32];
	SYSTEMTIME	STANDARD_DATE;
	LONG		STANDARD_BIAS;
	WCHAR		DAYLIGHT_NAME[32];
	SYSTEMTIME	DAYLIGHT_DATE;
	LONG		DAYLIGHT_BIAS;
	WCHAR		KEY_NAME[128];
	BOOLEAN		DYNAMIC_DST_DISABLED;
}	S_PC_DTZI;

/* VISTA AND NEWER, LOOKED UP AT RUN TIME */
typedef DWORD (WINAPI *T_PC_GET_ZONE)(S_PC_DTZI *);
typedef BOOL (WINAPI *T_PC_SET_ZONE)(const S_PC_DTZI *);
typedef LONG (WINAPI *T_PC_MUI_TEXT)(
	HKEY, LPCWSTR, LPWSTR, DWORD, LPDWORD, DWORD, LPCWSTR
);
typedef ULONG (WINAPI *T_PC_ADDRESSES)(
	ULONG, ULONG, PVOID, PIP_ADAPTER_ADDRESSES, PULONG
);

/*
# SMB1: HOW THIS WINDOWS TURNS IT ON AND OFF.
# - ONLY: WINDOWS XP, WHERE SMB1 IS THE ONLY WAY TO SHARE ANYTHING.
# - REGISTRY: VISTA, 7 AND 8 (A VALUE AND A DRIVER).
# - SINGLE: 8.1 AND 10 BEFORE 1709, ONE WINDOWS FEATURE FOR BOTH SIDES.
# - SPLIT: 10 1709 AND NEWER, A FEATURE FOR EACH SIDE.
*/
#define LOCALMACRO__SMB1_UNKNOWN 0
#define LOCALMACRO__SMB1_ONLY 1
#define LOCALMACRO__SMB1_REGISTRY 2
#define LOCALMACRO__SMB1_SINGLE 3
#define LOCALMACRO__SMB1_SPLIT 4

/* A WINDOWS FEATURE'S STATE, AS dism /get-features WRITES IT */
#define LOCALMACRO__FEATURE_NONE -1
#define LOCALMACRO__FEATURE_OFF 0
#define LOCALMACRO__FEATURE_ON 1
#define LOCALMACRO__FEATURE_ON_SOON 2
#define LOCALMACRO__FEATURE_OFF_SOON 3

/*
# WHAT THE SMB1 THREAD KNOWS. IT WRITES, computer.smb1 READS, BOTH UNDER
# G_SMB1_LOCK. CLIENT AND SERVER ARE A FEATURE_ STATE.
*/
typedef struct S_SMB1
{
	int		MODE;
	int		KNOWN;
	int		RUNNING;
	int		CLIENT;
	int		SERVER;
	int		DEPRECATION; /* WINDOWS TAKES SMB1 AWAY WHEN NOT USED */
	int		RESTART;
	int		WANT_CLIENT; /* -1 = LEAVE IT, 0 = OFF, 1 = ON */
	int		WANT_SERVER;
	char	MESSAGE[512];
}	S_SMB1;

static CRITICAL_SECTION	G_SMB1_LOCK;
static int				G_SMB1_READY;
static S_SMB1			G_SMB1;
/* ***************************** [^] STATE [^] ****************************** */

/* **************************** [v] HELPERS [v] ***************************** */
/* WINDOWS' VERSION AS 501, 601, 1000 ... (RtlGetVersion DOES NOT LIE) */
static DWORD
	LOCALFUNCTION__PC_VERSION(DWORD *BUILD)
{
	typedef LONG (WINAPI *T_VERSION)(OSVERSIONINFOW *);
	OSVERSIONINFOW	INFO;
	T_VERSION		VERSION;

	memset(&INFO, 0, sizeof(INFO));
	INFO.dwOSVersionInfoSize = sizeof(INFO);
	VERSION = (T_VERSION)(void *)
		GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion");

	if (VERSION != NULL)
		VERSION(&INFO);

	if (BUILD != NULL)
		*BUILD = INFO.dwBuildNumber;

	return (INFO.dwMajorVersion * 100 + INFO.dwMinorVersion);
}

/* A TEXT UNDER HKLM, THE 64-BIT VIEW ALSO FROM THE 32-BIT EXE. 0: NONE */
static int
	LOCALFUNCTION__PC_TEXT(
		const WCHAR *PATH,
		const WCHAR *NAME,
		WCHAR *TEXT,
		DWORD CHARS
	)
{
	HKEY	KEY;
	DWORD	TYPE;
	DWORD	BYTES;
	LONG	STATUS;

	TEXT[0] = L'\0';

	if (
		RegOpenKeyExW(
			HKEY_LOCAL_MACHINE, PATH, 0, KEY_READ | KEY_WOW64_64KEY, &KEY
		) != ERROR_SUCCESS
	)
		return (0);

	BYTES = (CHARS - 1) * sizeof(WCHAR);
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
	return (1);
}

/* A DWORD UNDER HKLM, OR FALLBACK WHEN IT IS NOT THERE */
static long
	LOCALFUNCTION__PC_NUMBER(
		const WCHAR *PATH,
		const WCHAR *NAME,
		long FALLBACK
	)
{
	HKEY	KEY;
	DWORD	VALUE;
	DWORD	SIZE;
	DWORD	TYPE;
	long	RESULT;

	RESULT = FALLBACK;

	if (
		RegOpenKeyExW(
			HKEY_LOCAL_MACHINE, PATH, 0, KEY_READ | KEY_WOW64_64KEY, &KEY
		) != ERROR_SUCCESS
	)
		return (RESULT);

	SIZE = sizeof(VALUE);

	if (
		(
			RegQueryValueExW(
				KEY, NAME, NULL, &TYPE, (BYTE *)&VALUE, &SIZE
			) == ERROR_SUCCESS
		) &&
		(TYPE == REG_DWORD)
	)
		RESULT = (long)VALUE;

	RegCloseKey(KEY);
	return (RESULT);
}

/* WRITES A TEXT (OR TAKES THE VALUE OUT WHEN TEXT IS NULL) UNDER HKLM */
static DWORD
	LOCALFUNCTION__PC_SET_TEXT(
		const WCHAR *PATH,
		const WCHAR *NAME,
		const WCHAR *TEXT
	)
{
	HKEY	KEY;
	DWORD	STATUS;

	STATUS = (DWORD)RegCreateKeyExW(
		HKEY_LOCAL_MACHINE,
		PATH,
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

	if (TEXT == NULL)
	{
		STATUS = (DWORD)RegDeleteValueW(KEY, NAME);

		if (STATUS == ERROR_FILE_NOT_FOUND)
			STATUS = ERROR_SUCCESS;
	}
	else
		STATUS = (DWORD)RegSetValueExW(
			KEY,
			NAME,
			0,
			REG_SZ,
			(const BYTE *)TEXT,
			(DWORD)((lstrlenW(TEXT) + 1) * sizeof(WCHAR))
		);

	RegCloseKey(KEY);
	return (STATUS);
}

static DWORD
	LOCALFUNCTION__PC_SET_NUMBER(
		const WCHAR *PATH,
		const WCHAR *NAME,
		DWORD VALUE
	)
{
	HKEY	KEY;
	DWORD	STATUS;

	STATUS = (DWORD)RegCreateKeyExW(
		HKEY_LOCAL_MACHINE,
		PATH,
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

	STATUS = (DWORD)RegSetValueExW(
		KEY,
		NAME,
		0,
		REG_DWORD,
		(const BYTE *)&VALUE,
		sizeof(VALUE)
	);
	RegCloseKey(KEY);
	return (STATUS);
}

/* "KEY": THE TEXT OF A REGISTRY VALUE, "" WHEN THERE IS NONE */
static void
	LOCALFUNCTION__PC_JSON_TEXT(
		S_JSON *REPLY,
		const char *KEY,
		const WCHAR *PATH,
		const WCHAR *NAME
	)
{
	WCHAR	TEXT[1024];

	LOCALFUNCTION__PC_TEXT(PATH, NAME, TEXT, 1024);
	JSON_KEY(REPLY, KEY);
	JSON_WSTRING(REPLY, TEXT);
}

/* TURNS ON ONE PRIVILEGE OF THIS PROCESS (SHUTDOWN, TIME ZONE ...) */
static int
	LOCALFUNCTION__PC_PRIVILEGE(const WCHAR *NAME)
{
	TOKEN_PRIVILEGES	PRIVILEGE;
	HANDLE				TOKEN;
	BOOL				DONE;

	if (
		!OpenProcessToken(
			GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &TOKEN
		)
	)
		return (0);

	PRIVILEGE.PrivilegeCount = 1;
	PRIVILEGE.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
	DONE = LookupPrivilegeValueW(NULL, NAME, &PRIVILEGE.Privileges[0].Luid) &&
		AdjustTokenPrivileges(TOKEN, FALSE, &PRIVILEGE, 0, NULL, NULL) &&
		(GetLastError() == ERROR_SUCCESS);
	CloseHandle(TOKEN);
	return (DONE != FALSE);
}

/*
# THE FULL PATH OF A PROGRAM IN System32. THE 32-BIT EXE ON 64-BIT WINDOWS
# ASKS FOR "Sysnative": A 32-BIT dism OR netsh CAN NOT CHANGE IT ALL.
*/
static void
	LOCALFUNCTION__PC_SYSTEM_EXE(WCHAR *PATH, const WCHAR *EXE)
{
	typedef BOOL (WINAPI *T_IS_WOW64)(HANDLE, PBOOL);
	T_IS_WOW64	IS_WOW64;
	WCHAR		WINDOWS[MAX_PATH];
	BOOL		WOW;

	GetWindowsDirectoryW(WINDOWS, MAX_PATH);
	IS_WOW64 = (T_IS_WOW64)(void *)
		GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "IsWow64Process");
	WOW = FALSE;

	if ((IS_WOW64 == NULL) || !IS_WOW64(GetCurrentProcess(), &WOW))
		WOW = FALSE;

	if (WOW)
		_snwprintf(PATH, MAX_PATH, L"%ls\\Sysnative\\%ls", WINDOWS, EXE);
	else
		_snwprintf(PATH, MAX_PATH, L"%ls\\System32\\%ls", WINDOWS, EXE);

	PATH[MAX_PATH - 1] = L'\0';
}

/*
# RUNS A COMMAND LINE WITHOUT A WINDOW AND KEEPS WHAT IT WROTE (UTF-8, AT
# MOST SIZE BYTES). CODE IS ITS EXIT CODE. A COMMAND THAT TAKES LONGER
# THAN WAIT MILLISECONDS IS STOPPED.
*/
static DWORD
	LOCALFUNCTION__PC_RUN(
		WCHAR *LINE,
		char *OUTPUT,
		size_t SIZE,
		DWORD *CODE,
		DWORD WAIT
	)
{
	SECURITY_ATTRIBUTES	INHERIT;
	STARTUPINFOW		START;
	PROCESS_INFORMATION	PROCESS;
	HANDLE				READ_END;
	HANDLE				WRITE_END;
	char				*RAW;
	WCHAR				*WIDE;
	char				*UTF8;
	DWORD				USED;
	DWORD				GOT;
	DWORD				READY;
	DWORD				WAITED;
	int					DONE;
	int					LENGTH;

	OUTPUT[0] = '\0';
	*CODE = 1;
	INHERIT.nLength = sizeof(INHERIT);
	INHERIT.lpSecurityDescriptor = NULL;
	INHERIT.bInheritHandle = TRUE;

	if (!CreatePipe(&READ_END, &WRITE_END, &INHERIT, 0))
		return (GetLastError());

	SetHandleInformation(READ_END, HANDLE_FLAG_INHERIT, 0);
	memset(&START, 0, sizeof(START));
	START.cb = sizeof(START);
	START.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
	START.wShowWindow = SW_HIDE;
	START.hStdOutput = WRITE_END;
	START.hStdError = WRITE_END;

	if (
		!CreateProcessW(
			NULL,
			LINE,
			NULL,
			NULL,
			TRUE,
			CREATE_NO_WINDOW,
			NULL,
			NULL,
			&START,
			&PROCESS
		)
	)
	{
		USED = GetLastError();
		CloseHandle(READ_END);
		CloseHandle(WRITE_END);
		return (USED);
	}

	CloseHandle(WRITE_END);
	RAW = (char *)malloc(LOCALMACRO__PC_OUTPUT + 1);
	USED = 0;
	WAITED = 0;
	DONE = 0;

	while (RAW != NULL)
	{
		READY = 0;

		if (!PeekNamedPipe(READ_END, NULL, 0, NULL, &READY, NULL))
			break ;

		if (READY > 0)
		{
			if (READY > LOCALMACRO__PC_OUTPUT - USED)
				READY = LOCALMACRO__PC_OUTPUT - USED;

			if (
				(READY == 0) ||
				!ReadFile(READ_END, RAW + USED, READY, &GOT, NULL)
			)
				break ;

			USED += GOT;
			continue ;
		}

		if (DONE)
			break ;

		if (WaitForSingleObject(PROCESS.hProcess, 50) == WAIT_OBJECT_0)
			DONE = 1;

		WAITED += 50;

		if (!DONE && (WAITED > WAIT))
		{
			TerminateProcess(PROCESS.hProcess, ERROR_TIMEOUT);
			DONE = 1;
		}
	}

	WaitForSingleObject(PROCESS.hProcess, 5000);
	GetExitCodeProcess(PROCESS.hProcess, CODE);
	CloseHandle(PROCESS.hThread);
	CloseHandle(PROCESS.hProcess);
	CloseHandle(READ_END);

	if (RAW == NULL)
		return (ERROR_OUTOFMEMORY);

	/* A CONSOLE PROGRAM WRITES IN THE OEM CODE PAGE */
	LENGTH = MultiByteToWideChar(CP_OEMCP, 0, RAW, (int)USED, NULL, 0);
	WIDE = (WCHAR *)malloc((size_t)(LENGTH + 1) * sizeof(WCHAR));

	if (WIDE != NULL)
	{
		MultiByteToWideChar(CP_OEMCP, 0, RAW, (int)USED, WIDE, LENGTH);
		WIDE[LENGTH] = L'\0';
		UTF8 = WIDE_TO_UTF8(WIDE);

		if (UTF8 != NULL)
			snprintf(OUTPUT, SIZE, "%s", UTF8);

		free(UTF8);
		free(WIDE);
	}

	free(RAW);
	return (ERROR_SUCCESS);
}

/*
# A COMMAND'S OUTPUT AS ONE LINE FOR AN ERROR MESSAGE: FROM "Error:" WHEN
# IT HAS ONE (dism), WITH THE LINE BREAKS AND RUNS OF SPACES TAKEN OUT.
*/
static void
	LOCALFUNCTION__PC_ONE_LINE(const char *OUTPUT, char *LINE, size_t SIZE)
{
	const char	*FROM;
	size_t		USED;
	int			SPACE;

	FROM = strstr(OUTPUT, "Error:");

	if (FROM == NULL)
		FROM = OUTPUT;

	USED = 0;
	SPACE = 0;

	while ((*FROM != '\0') && (USED + 1 < SIZE))
	{
		if (
			(*FROM == '\r') ||
			(*FROM == '\n') ||
			(*FROM == ' ') ||
			(*FROM == '\t')
		)
			SPACE = (USED > 0);
		else
		{
			if (SPACE && (USED + 2 < SIZE))
				LINE[USED++] = ' ';

			SPACE = 0;
			LINE[USED++] = *FROM;
		}

		FROM++;
	}

	LINE[USED] = '\0';
}

/* 1 = A DOTTED IPV4 ADDRESS ("192.168.1.20"); ITS NUMBER INTO VALUE */
static int
	LOCALFUNCTION__PC_IPV4(const char *TEXT, unsigned long *VALUE)
{
	unsigned long	PART;
	int				DOTS;
	int				DIGITS;

	*VALUE = 0;

	if (TEXT == NULL)
		return (0);

	PART = 0;
	DOTS = 0;
	DIGITS = 0;

	while (1)
	{
		if ((*TEXT >= '0') && (*TEXT <= '9'))
		{
			PART = PART * 10 + (unsigned long)(*TEXT - '0');
			DIGITS++;

			if ((PART > 255) || (DIGITS > 3))
				return (0);
		}
		else if ((*TEXT == '.') || (*TEXT == '\0'))
		{
			if (DIGITS == 0)
				return (0);

			*VALUE = (*VALUE << 8) | PART;

			if (*TEXT == '\0')
				break ;

			DOTS++;
			PART = 0;
			DIGITS = 0;
		}
		else
			return (0);

		TEXT++;
	}

	return (DOTS == 3);
}

/* 1 = A SUBNET MASK: ONES, THEN ZEROS (255.255.255.0) */
static int
	LOCALFUNCTION__PC_MASK(const char *TEXT)
{
	unsigned long	VALUE;
	unsigned long	ZEROS;

	if (!LOCALFUNCTION__PC_IPV4(TEXT, &VALUE) || (VALUE == 0))
		return (0);

	ZEROS = ~VALUE & 0XFFFFFFFFUL;
	return ((ZEROS & (ZEROS + 1)) == 0);
}
/* **************************** [^] HELPERS [^] ***************************** */

/* ****************************** [v] NAME [v] ****************************** */
/*
# {"netbios":, "dns":, "suffix":, "next":, "workgroup":, "domain":}: THE
# NAME NOW, AND "next" WHEN A NEW ONE WAITS FOR A RESTART.
*/
static void
	LOCALFUNCTION__PC_NAME_JSON(S_JSON *REPLY)
{
	NETSETUP_JOIN_STATUS	JOIN;
	WCHAR					TEXT[256];
	WCHAR					NOW[256];
	WCHAR					*GROUP;
	DWORD					SIZE;

	JSON_KEY(REPLY, "name");
	JSON_OBJECT_BEGIN(REPLY);
	SIZE = 256;
	TEXT[0] = L'\0';
	GetComputerNameExW(ComputerNameNetBIOS, TEXT, &SIZE);
	JSON_KEY(REPLY, "netbios");
	JSON_WSTRING(REPLY, TEXT);
	SIZE = 256;
	NOW[0] = L'\0';

	if (!GetComputerNameExW(ComputerNameDnsHostname, NOW, &SIZE))
		lstrcpynW(NOW, TEXT, 256);

	JSON_KEY(REPLY, "dns");
	JSON_WSTRING(REPLY, NOW);
	SIZE = 256;
	TEXT[0] = L'\0';
	GetComputerNameExW(ComputerNameDnsDomain, TEXT, &SIZE);
	JSON_KEY(REPLY, "suffix");
	JSON_WSTRING(REPLY, TEXT);
	/* THE NAME SET FOR THE NEXT START ("NV Hostname") */
	JSON_KEY(REPLY, "next");
	LOCALFUNCTION__PC_TEXT(LOCALMACRO__PC_TCPIP, L"NV Hostname", TEXT, 256);

	if ((TEXT[0] != L'\0') && (lstrcmpiW(TEXT, NOW) != 0))
		JSON_WSTRING(REPLY, TEXT);
	else
		JSON_NULL(REPLY);

	GROUP = NULL;
	JOIN = NetSetupUnknownStatus;
	NetGetJoinInformation(NULL, &GROUP, &JOIN);
	JSON_KEY(REPLY, "workgroup");

	if ((JOIN == NetSetupWorkgroupName) && (GROUP != NULL))
		JSON_WSTRING(REPLY, GROUP);
	else
		JSON_STRING(REPLY, "");

	JSON_KEY(REPLY, "domain");

	if ((JOIN == NetSetupDomainName) && (GROUP != NULL))
		JSON_WSTRING(REPLY, GROUP);
	else
		JSON_STRING(REPLY, "");

	if (GROUP != NULL)
		NetApiBufferFree(GROUP);

	JSON_OBJECT_END(REPLY);
}

/* THE COMMENT OTHER PCS SEE NEXT TO THE NAME (THE SERVER SERVICE'S) */
static void
	LOCALFUNCTION__PC_DESCRIPTION_JSON(S_JSON *REPLY)
{
	SERVER_INFO_101	*INFO;

	INFO = NULL;

	if (
		(NetServerGetInfo(NULL, 101, (LPBYTE *)&INFO) == NERR_Success) &&
		(INFO != NULL)
	)
	{
		JSON_KEY(REPLY, "description");
		JSON_WSTRING(REPLY, WTEXT_OR(INFO->sv101_comment, L""));
		NetApiBufferFree(INFO);
		return ;
	}

	if (INFO != NULL)
		NetApiBufferFree(INFO);

	/* THE SERVER SERVICE IS STOPPED: ITS SETTING IN THE REGISTRY */
	LOCALFUNCTION__PC_JSON_TEXT(
		REPLY,
		"description",
		LOCALMACRO__PC_LANMAN,
		L"srvcomment"
	);
}

/*
# 1 = A NAME WINDOWS TAKES FOR THE NETWORK: 1 TO 15 LETTERS, DIGITS OR "-",
# NOT ONLY DIGITS, NOT STARTING OR ENDING WITH "-".
*/
static int
	LOCALFUNCTION__PC_NAME_OK(const WCHAR *NAME)
{
	int	LENGTH;
	int	INDEX;
	int	LETTERS;

	LENGTH = lstrlenW(NAME);

	if (
		(LENGTH < 1) ||
		(LENGTH > 15) ||
		(NAME[0] == L'-') ||
		(NAME[LENGTH - 1] == L'-')
	)
		return (0);

	LETTERS = 0;

	for (INDEX = 0; INDEX < LENGTH; INDEX++)
		if (
			((NAME[INDEX] >= L'A') && (NAME[INDEX] <= L'Z')) ||
			((NAME[INDEX] >= L'a') && (NAME[INDEX] <= L'z')) ||
			(NAME[INDEX] == L'-')
		)
			LETTERS = 1;
		else if ((NAME[INDEX] < L'0') || (NAME[INDEX] > L'9'))
			return (0);

	return (LETTERS);
}

/* {name}: THE NEW NAME, FOR AFTER THE NEXT RESTART */
static int
	CMD_COMPUTER_NAME(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	NETSETUP_JOIN_STATUS	JOIN;
	WCHAR					*GROUP;
	WCHAR					*NAME;
	DWORD					STATUS;

	(void)REPLY;
	NAME = ARG_WIDE(ARGS, "name");

	if ((NAME == NULL) || !LOCALFUNCTION__PC_NAME_OK(NAME))
	{
		free(NAME);
		return (FAIL_TEXT(
			ERR,
			ERR_SIZE,
			"A computer name is 1 to 15 letters, "
			"digits or hyphens, and not only digits"
		));
	}

	GROUP = NULL;
	JOIN = NetSetupUnknownStatus;
	NetGetJoinInformation(NULL, &GROUP, &JOIN);

	if (GROUP != NULL)
		NetApiBufferFree(GROUP);

	if (JOIN == NetSetupDomainName)
	{
		free(NAME);
		return (FAIL_TEXT(
			ERR,
			ERR_SIZE,
			"This computer is in a domain: rename "
			"it in System Properties, so the domain renames it too"
		));
	}

	STATUS = ERROR_SUCCESS;

	if (!SetComputerNameExW(ComputerNamePhysicalDnsHostname, NAME))
		STATUS = GetLastError();

	free(NAME);

	if (STATUS != ERROR_SUCCESS)
		return (
			FAIL(ERR, ERR_SIZE, "Could not change the computer name", STATUS)
		);

	return (0);
}

/* {description, owner, organization}: EACH ONE THAT IS GIVEN */
static int
	CMD_COMPUTER_TEXT(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	SERVER_INFO_1005	INFO;
	WCHAR				*TEXT;
	DWORD				STATUS;

	(void)REPLY;
	STATUS = ERROR_SUCCESS;
	TEXT = ARG_WIDE(ARGS, "description");

	if (TEXT != NULL)
	{
		INFO.sv1005_comment = TEXT;

		if (NetServerSetInfo(NULL, 1005, (LPBYTE)&INFO, NULL) != NERR_Success)
			STATUS = LOCALFUNCTION__PC_SET_TEXT(
				LOCALMACRO__PC_LANMAN,
				L"srvcomment",
				TEXT
			);

		free(TEXT);
	}

	TEXT = ARG_WIDE(ARGS, "owner");

	if ((STATUS == ERROR_SUCCESS) && (TEXT != NULL))
		STATUS = LOCALFUNCTION__PC_SET_TEXT(
			LOCALMACRO__PC_NT,
			L"RegisteredOwner",
			TEXT
		);

	free(TEXT);
	TEXT = ARG_WIDE(ARGS, "organization");

	if ((STATUS == ERROR_SUCCESS) && (TEXT != NULL))
		STATUS = LOCALFUNCTION__PC_SET_TEXT(
			LOCALMACRO__PC_NT,
			L"RegisteredOrganization",
			TEXT
		);

	free(TEXT);

	if (STATUS != ERROR_SUCCESS)
		return (
			FAIL(ERR, ERR_SIZE, "Could not save the computer's details", STATUS)
		);

	return (0);
}
/* ****************************** [^] NAME [^] ****************************** */

/* ******************* [v] SUPPORT AND SIGN-IN NOTICE [v] ******************* */
/* THE SUPPORT INFORMATION OF THE SYSTEM WINDOW, AND THE ARGUMENT OF EACH */
static const char *G_PC_SUPPORT_ARGS[] = { "manufacturer", "model", "phone",
										   "hours",        "url",   NULL };
static const WCHAR *G_PC_SUPPORT_VALUES[] = { L"Manufacturer", L"Model",
											  L"SupportPhone", L"SupportHours",
											  L"SupportURL",   NULL };

static void
	LOCALFUNCTION__PC_SUPPORT_JSON(S_JSON *REPLY)
{
	int	INDEX;

	JSON_KEY(REPLY, "support");
	JSON_OBJECT_BEGIN(REPLY);

	for (INDEX = 0; G_PC_SUPPORT_ARGS[INDEX] != NULL; INDEX++)
		LOCALFUNCTION__PC_JSON_TEXT(
			REPLY,
			G_PC_SUPPORT_ARGS[INDEX],
			LOCALMACRO__PC_OEM,
			G_PC_SUPPORT_VALUES[INDEX]
		);

	JSON_OBJECT_END(REPLY);
}

/* {manufacturer, model, phone, hours, url}: "" TAKES ONE OUT */
static int
	CMD_COMPUTER_SUPPORT(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR	*TEXT;
	DWORD	STATUS;
	int		INDEX;

	(void)REPLY;
	STATUS = ERROR_SUCCESS;

	for (INDEX = 0;
		 (G_PC_SUPPORT_ARGS[INDEX] != NULL) && (STATUS == ERROR_SUCCESS);
		 INDEX++)
	{
		TEXT = ARG_WIDE(ARGS, G_PC_SUPPORT_ARGS[INDEX]);

		if (TEXT == NULL)
			continue ;

		if (TEXT[0] == L'\0')
			STATUS = LOCALFUNCTION__PC_SET_TEXT(
				LOCALMACRO__PC_OEM,
				G_PC_SUPPORT_VALUES[INDEX],
				NULL
			);
		else
			STATUS = LOCALFUNCTION__PC_SET_TEXT(
				LOCALMACRO__PC_OEM,
				G_PC_SUPPORT_VALUES[INDEX],
				TEXT
			);

		free(TEXT);
	}

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(
			ERR,
			ERR_SIZE,
			"Could not save the support information",
			STATUS
		));

	return (0);
}

/* THE NOTICE BEFORE SIGN-IN: VISTA AND NEWER READ IT FROM THE POLICY KEY */
static void
	LOCALFUNCTION__PC_NOTICE_JSON(S_JSON *REPLY)
{
	WCHAR	TEXT[1024];
	int		FOUND;

	JSON_KEY(REPLY, "notice");
	JSON_OBJECT_BEGIN(REPLY);
	FOUND = LOCALFUNCTION__PC_TEXT(
		LOCALMACRO__PC_NOTICE,
		L"LegalNoticeCaption",
		TEXT,
		1024
	);

	if (!FOUND || (TEXT[0] == L'\0'))
		LOCALFUNCTION__PC_TEXT(
			LOCALMACRO__PC_WINLOGON,
			L"LegalNoticeCaption",
			TEXT,
			1024
		);

	JSON_KEY(REPLY, "caption");
	JSON_WSTRING(REPLY, TEXT);
	FOUND = LOCALFUNCTION__PC_TEXT(
		LOCALMACRO__PC_NOTICE,
		L"LegalNoticeText",
		TEXT,
		1024
	);

	if (!FOUND || (TEXT[0] == L'\0'))
		LOCALFUNCTION__PC_TEXT(
			LOCALMACRO__PC_WINLOGON,
			L"LegalNoticeText",
			TEXT,
			1024
		);

	JSON_KEY(REPLY, "text");
	JSON_WSTRING(REPLY, TEXT);
	JSON_OBJECT_END(REPLY);
}

/* {caption, text}: BOTH EMPTY = NO NOTICE. XP READS THE Winlogon KEY TOO */
static int
	CMD_COMPUTER_NOTICE(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR	*CAPTION;
	WCHAR	*TEXT;
	DWORD	STATUS;

	(void)REPLY;
	CAPTION = ARG_WIDE(ARGS, "caption");
	TEXT = ARG_WIDE(ARGS, "text");
	STATUS = LOCALFUNCTION__PC_SET_TEXT(
		LOCALMACRO__PC_NOTICE,
		L"LegalNoticeCaption",
		WTEXT_OR(CAPTION, L"")
	);

	if (STATUS == ERROR_SUCCESS)
		STATUS = LOCALFUNCTION__PC_SET_TEXT(
			LOCALMACRO__PC_NOTICE,
			L"LegalNoticeText",
			WTEXT_OR(TEXT, L"")
		);

	if ((STATUS == ERROR_SUCCESS) && (LOCALFUNCTION__PC_VERSION(NULL) < 600))
	{
		STATUS = LOCALFUNCTION__PC_SET_TEXT(
			LOCALMACRO__PC_WINLOGON,
			L"LegalNoticeCaption",
			WTEXT_OR(CAPTION, L"")
		);

		if (STATUS == ERROR_SUCCESS)
			STATUS = LOCALFUNCTION__PC_SET_TEXT(
				LOCALMACRO__PC_WINLOGON,
				L"LegalNoticeText",
				WTEXT_OR(TEXT, L"")
			);
	}

	free(CAPTION);
	free(TEXT);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Could not save the sign-in notice", STATUS)
		);

	return (0);
}
/* ******************* [^] SUPPORT AND SIGN-IN NOTICE [^] ******************* */

/* ************************* [v] REMOTE DESKTOP [v] ************************* */
/* 0 = A HOME EDITION: OTHERS CAN NOT CONNECT TO IT WITH REMOTE DESKTOP */
static int
	LOCALFUNCTION__PC_CAN_HOST(void)
{
	OSVERSIONINFOEXW	INFO;
	WCHAR				EDITION[64];

	memset(&INFO, 0, sizeof(INFO));
	INFO.dwOSVersionInfoSize = sizeof(INFO);

	if (
		GetVersionExW((OSVERSIONINFOW *)&INFO) &&
		(INFO.wSuiteMask & VER_SUITE_PERSONAL)
	)
		return (0);

	if (!LOCALFUNCTION__PC_TEXT(LOCALMACRO__PC_NT, L"EditionID", EDITION, 64))
		return (1);

	if (
		(wcsncmp(EDITION, L"Core", 4) == 0) ||
		(wcsncmp(EDITION, L"Home", 4) == 0) ||
		(wcsncmp(EDITION, L"Starter", 7) == 0)
	)
		return (0);

	return (1);
}

static void
	LOCALFUNCTION__PC_RDP_JSON(S_JSON *REPLY)
{
	JSON_KEY(REPLY, "rdp");
	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "enabled");
	JSON_BOOL(
		REPLY,
		LOCALFUNCTION__PC_NUMBER(LOCALMACRO__PC_TS, L"fDenyTSConnections", 1) ==
			0
	);
	JSON_KEY(REPLY, "nla");
	JSON_BOOL(
		REPLY,
		LOCALFUNCTION__PC_NUMBER(
			LOCALMACRO__PC_RDP,
			L"UserAuthentication",
			0
		) != 0
	);
	JSON_KEY(REPLY, "port");
	JSON_INT(
		REPLY,
		LOCALFUNCTION__PC_NUMBER(LOCALMACRO__PC_RDP, L"PortNumber", 3389)
	);
	JSON_KEY(REPLY, "policy");
	JSON_BOOL(
		REPLY,
		LOCALFUNCTION__PC_NUMBER(
			LOCALMACRO__PC_TS_POLICY,
			L"fDenyTSConnections",
			-1
		) != -1
	);
	JSON_KEY(REPLY, "can_host");
	JSON_BOOL(REPLY, LOCALFUNCTION__PC_CAN_HOST());
	JSON_OBJECT_END(REPLY);
}

/*
# OPENS OR CLOSES THE FIREWALL FOR REMOTE DESKTOP: WINDOWS' OWN RULE GROUP
# ON VISTA AND NEWER, THE OLD FIREWALL'S "remotedesktop" SERVICE ON XP.
*/
static int
	LOCALFUNCTION__PC_RDP_FIREWALL(int ON)
{
	INetFwPolicy2	*POLICY;
	HRESULT			COM;
	HRESULT			RESULT;
	BSTR			GROUP;
	WCHAR			NETSH[MAX_PATH];
	WCHAR			LINE[MAX_PATH + 128];
	char			OUTPUT[1024];
	const WCHAR		*MODE;
	VARIANT_BOOL	ENABLE;
	DWORD			CODE;

	MODE = L"disable";
	ENABLE = VARIANT_FALSE;

	if (ON)
	{
		MODE = L"enable";
		ENABLE = VARIANT_TRUE;
	}

	if (LOCALFUNCTION__PC_VERSION(NULL) < 600)
	{
		LOCALFUNCTION__PC_SYSTEM_EXE(NETSH, L"netsh.exe");
		_snwprintf(
			LINE,
			MAX_PATH + 128,
			L"\"%ls\" firewall set service "
			L"type=remotedesktop mode=%ls",
			NETSH,
			MODE
		);
		LINE[MAX_PATH + 127] = L'\0';
		return (
			(LOCALFUNCTION__PC_RUN(
				 LINE,
				 OUTPUT,
				 sizeof(OUTPUT),
				 &CODE,
				 30000
			 ) == ERROR_SUCCESS) &&
			(CODE == 0)
		);
	}

	COM = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	POLICY = NULL;
	RESULT = CoCreateInstance(
		&G_CLSID_FW_POLICY,
		NULL,
		CLSCTX_INPROC_SERVER,
		&G_IID_FW_POLICY,
		(void **)&POLICY
	);

	if (SUCCEEDED(RESULT))
	{
		GROUP = SysAllocString(LOCALMACRO__PC_RDP_GROUP);
		RESULT =
			POLICY->lpVtbl->EnableRuleGroup(POLICY, 0X7FFFFFFF, GROUP, ENABLE);
		SysFreeString(GROUP);
		POLICY->lpVtbl->Release(POLICY);
	}

	if (SUCCEEDED(COM))
		CoUninitialize();

	return (SUCCEEDED(RESULT));
}

/* {enabled, nla}: ANSWERS {firewall: false} WHEN THE FIREWALL STAYED SHUT */
static int
	CMD_COMPUTER_RDP(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	DWORD	STATUS;
	int		ON;

	if (
		LOCALFUNCTION__PC_NUMBER(
			LOCALMACRO__PC_TS_POLICY, L"fDenyTSConnections", -1
		) != -1
	)
		return (FAIL_TEXT(
			ERR,
			ERR_SIZE,
			"A policy controls Remote Desktop on this computer"
		));

	if (!LOCALFUNCTION__PC_CAN_HOST())
		return (FAIL_TEXT(
			ERR,
			ERR_SIZE,
			"Windows Home can not be connected to with Remote Desktop"
		));

	ON = (ARG_BOOL(ARGS, "enabled", 0) != 0);
	STATUS = LOCALFUNCTION__PC_SET_NUMBER(
		LOCALMACRO__PC_TS,
		L"fDenyTSConnections",
		(DWORD)!ON
	);

	if (
		(STATUS == ERROR_SUCCESS) &&
		ARG_HAS(ARGS, "nla") &&
		(LOCALFUNCTION__PC_VERSION(NULL) >= 600)
	)
		STATUS = LOCALFUNCTION__PC_SET_NUMBER(
			LOCALMACRO__PC_RDP,
			L"UserAuthentication",
			(DWORD)(ARG_BOOL(ARGS, "nla", 1) != 0)
		);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Could not change Remote Desktop", STATUS));

	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "firewall");
	JSON_BOOL(REPLY, LOCALFUNCTION__PC_RDP_FIREWALL(ON));
	JSON_OBJECT_END(REPLY);
	return (0);
}
/* ************************* [^] REMOTE DESKTOP [^] ************************* */

/* ************************** [v] IP SETTINGS [v] *************************** */
/* IP_ADDR_STRING LIST AS ["192.168.1.1", ...], WITHOUT 0.0.0.0 */
static void
	LOCALFUNCTION__PC_JSON_ADDRESSES(
		S_JSON *REPLY,
		const char *KEY,
		IP_ADDR_STRING *LIST,
		int WITH_MASK
	)
{
	JSON_KEY(REPLY, KEY);
	JSON_ARRAY_BEGIN(REPLY);

	for (; LIST != NULL; LIST = LIST->Next)
	{
		if (
			(LIST->IpAddress.String[0] == '\0') ||
			(strcmp(LIST->IpAddress.String, "0.0.0.0") == 0)
		)
			continue ;

		if (!WITH_MASK)
		{
			JSON_STRING(REPLY, LIST->IpAddress.String);
			continue ;
		}

		JSON_OBJECT_BEGIN(REPLY);
		JSON_KEY(REPLY, "address");
		JSON_STRING(REPLY, LIST->IpAddress.String);
		JSON_KEY(REPLY, "mask");
		JSON_STRING(REPLY, LIST->IpMask.String);
		JSON_OBJECT_END(REPLY);
	}

	JSON_ARRAY_END(REPLY);
}

/*
# THE ADAPTERS WITH THEIR NAMES, STATE AND DNS SERVERS (XP AND NEWER), OR
# NULL. free() IT.
*/
static IP_ADAPTER_ADDRESSES *
	LOCALFUNCTION__PC_ADAPTER_NAMES(void)
{
	T_PC_ADDRESSES			ADDRESSES;
	IP_ADAPTER_ADDRESSES	*LIST;
	ULONG					SIZE;
	ULONG					STATUS;

	ADDRESSES = (T_PC_ADDRESSES)(void *)GetProcAddress(
		GetModuleHandleW(L"iphlpapi.dll"),
		"GetAdaptersAddresses"
	);

	if (ADDRESSES == NULL)
		return (NULL);

	SIZE = 16 * 1024;
	LIST = NULL;
	STATUS = ERROR_BUFFER_OVERFLOW;

	while (STATUS == ERROR_BUFFER_OVERFLOW)
	{
		free(LIST);
		LIST = (IP_ADAPTER_ADDRESSES *)malloc(SIZE);

		if (LIST == NULL)
			return (NULL);

		/* AF_INET; NO ANYCAST AND MULTICAST ADDRESSES */
		STATUS = ADDRESSES(AF_INET, 0X2 | 0X4, NULL, LIST, &SIZE);
	}

	if (STATUS != ERROR_SUCCESS)
	{
		free(LIST);
		return (NULL);
	}

	return (LIST);
}

static IP_ADAPTER_ADDRESSES *
	LOCALFUNCTION__PC_ADAPTER_FIND(IP_ADAPTER_ADDRESSES *LIST, const char *ID)
{
	for (; LIST != NULL; LIST = LIST->Next)
		if ((LIST->AdapterName != NULL) && (strcmp(LIST->AdapterName, ID) == 0))
			return (LIST);

	return (NULL);
}

/* ALL IPV4 ADAPTERS (GetAdaptersInfo: SINCE WINDOWS 98), OR NULL */
static IP_ADAPTER_INFO *
	LOCALFUNCTION__PC_ADAPTERS(void)
{
	IP_ADAPTER_INFO	*LIST;
	ULONG			SIZE;
	DWORD			STATUS;

	SIZE = 16 * 1024;
	LIST = NULL;
	STATUS = ERROR_BUFFER_OVERFLOW;

	while (STATUS == ERROR_BUFFER_OVERFLOW)
	{
		free(LIST);
		LIST = (IP_ADAPTER_INFO *)malloc(SIZE);

		if (LIST == NULL)
			return (NULL);

		STATUS = GetAdaptersInfo(LIST, &SIZE);
	}

	if (STATUS != ERROR_SUCCESS)
	{
		free(LIST);
		return (NULL);
	}

	return (LIST);
}

/* 1 = THE DNS SERVERS OF THIS ADAPTER ARE WRITTEN BY HAND (NameServer) */
static int
	LOCALFUNCTION__PC_DNS_FIXED(const char *ID)
{
	WCHAR	PATH[256];
	WCHAR	TEXT[512];

	_snwprintf(PATH, 256, LOCALMACRO__PC_TCPIP L"\\Interfaces\\%hs", ID);
	PATH[255] = L'\0';
	return (
		LOCALFUNCTION__PC_TEXT(PATH, L"NameServer", TEXT, 512) &&
		(TEXT[0] != L'\0')
	);
}

static void
	LOCALFUNCTION__PC_ADAPTERS_JSON(S_JSON *REPLY)
{
	IP_ADAPTER_INFO					*LIST;
	IP_ADAPTER_INFO					*ADAPTER;
	IP_ADAPTER_ADDRESSES			*NAMES;
	IP_ADAPTER_ADDRESSES			*NAME;
	IP_ADAPTER_DNS_SERVER_ADDRESS	*DNS;
	IP_ADAPTER_UNICAST_ADDRESS		*ONE;
	char							MAC[32];
	UINT							INDEX;
	int								CONFLICT;

	LIST = LOCALFUNCTION__PC_ADAPTERS();
	NAMES = LOCALFUNCTION__PC_ADAPTER_NAMES();
	JSON_KEY(REPLY, "adapters");
	JSON_ARRAY_BEGIN(REPLY);

	for (ADAPTER = LIST; ADAPTER != NULL; ADAPTER = ADAPTER->Next)
	{
		/* NOT THE LOOPBACK, NOT A TUNNEL */
		if ((ADAPTER->Type == 24) || (ADAPTER->Type == 131))
			continue ;

		NAME = LOCALFUNCTION__PC_ADAPTER_FIND(NAMES, ADAPTER->AdapterName);
		JSON_OBJECT_BEGIN(REPLY);
		JSON_KEY(REPLY, "id");
		JSON_STRING(REPLY, ADAPTER->AdapterName);
		JSON_KEY(REPLY, "name");

		if ((NAME != NULL) && (NAME->FriendlyName != NULL))
			JSON_WSTRING(REPLY, NAME->FriendlyName);
		else
			JSON_STRING(REPLY, ADAPTER->Description);

		JSON_KEY(REPLY, "description");

		if ((NAME != NULL) && (NAME->Description != NULL))
			JSON_WSTRING(REPLY, NAME->Description);
		else
			JSON_STRING(REPLY, ADAPTER->Description);

		JSON_KEY(REPLY, "up");

		if (NAME != NULL)
			JSON_BOOL(REPLY, NAME->OperStatus == IfOperStatusUp);
		else
			JSON_NULL(REPLY);

		/* AN ADDRESS WINDOWS TURNED OFF: ANOTHER DEVICE HAS IT */
		CONFLICT = 0;
		ONE = NULL;

		if (NAME != NULL)
			ONE = NAME->FirstUnicastAddress;

		for (; ONE != NULL; ONE = ONE->Next)
			if (ONE->DadState == IpDadStateDuplicate)
				CONFLICT = 1;

		JSON_KEY(REPLY, "duplicate");
		JSON_BOOL(REPLY, CONFLICT);
		MAC[0] = '\0';

		for (INDEX = 0; (INDEX < ADAPTER->AddressLength) && (INDEX < 8);
			 INDEX++)
		{
			if (INDEX > 0)
				strcat(MAC, "-");

			snprintf(
				MAC + strlen(MAC),
				sizeof(MAC) - strlen(MAC),
				"%02X",
				ADAPTER->Address[INDEX]
			);
		}

		JSON_KEY(REPLY, "mac");
		JSON_STRING(REPLY, MAC);
		JSON_KEY(REPLY, "dhcp");
		JSON_BOOL(REPLY, ADAPTER->DhcpEnabled != 0);
		LOCALFUNCTION__PC_JSON_ADDRESSES(
			REPLY,
			"addresses",
			&ADAPTER->IpAddressList,
			1
		);
		LOCALFUNCTION__PC_JSON_ADDRESSES(
			REPLY,
			"gateways",
			&ADAPTER->GatewayList,
			0
		);
		JSON_KEY(REPLY, "dns");
		JSON_ARRAY_BEGIN(REPLY);
		DNS = NULL;

		if (NAME != NULL)
			DNS = NAME->FirstDnsServerAddress;

		for (; DNS != NULL; DNS = DNS->Next)
			if (
				(DNS->Address.lpSockaddr != NULL) &&
				(DNS->Address.lpSockaddr->sa_family == AF_INET)
			)
				JSON_STRING(
					REPLY,
					inet_ntoa(((struct sockaddr_in *)DNS->Address.lpSockaddr)
								  ->sin_addr)
				);

		JSON_ARRAY_END(REPLY);
		JSON_KEY(REPLY, "dns_auto");
		JSON_BOOL(REPLY, !LOCALFUNCTION__PC_DNS_FIXED(ADAPTER->AdapterName));
		JSON_OBJECT_END(REPLY);
	}

	JSON_ARRAY_END(REPLY);
	free(NAMES);
	free(LIST);
}

/*
# ONE netsh LINE ("interface ip ..."): ITS EXIT CODE (0 = IT SAYS IT WORKED)
# AND WHAT IT WROTE, AS ONE LINE IN SAID. ITS EXIT CODE IS NOT THE TRUTH:
# "set address" PUTS THE NEW ADDRESS ON, THEN FAILS WITH "The object already
# exists" WHEN WINDOWS STILL HAS A ROUTE TO THE SAME GATEWAY. THE CALLER
# LOOKS AT WHAT WINDOWS DID (LOCALFUNCTION__PC_ADDRESS_WAIT).
*/
static DWORD
	LOCALFUNCTION__PC_NETSH(const WCHAR *ARGUMENTS, char *SAID, size_t SIZE)
{
	WCHAR	NETSH[MAX_PATH];
	WCHAR	LINE[1024];
	char	*OUTPUT;
	DWORD	CODE;
	DWORD	STATUS;

	SAID[0] = '\0';
	LOCALFUNCTION__PC_SYSTEM_EXE(NETSH, L"netsh.exe");
	_snwprintf(LINE, 1024, L"\"%ls\" interface ip %ls", NETSH, ARGUMENTS);
	LINE[1023] = L'\0';
	OUTPUT = (char *)malloc(8192);

	if (OUTPUT == NULL)
		return (ERROR_OUTOFMEMORY);

	STATUS = LOCALFUNCTION__PC_RUN(LINE, OUTPUT, 8192, &CODE, 60000);

	if (STATUS == ERROR_SUCCESS)
		LOCALFUNCTION__PC_ONE_LINE(OUTPUT, SAID, SIZE);
	else
		CODE = STATUS;

	free(OUTPUT);

	if ((CODE != 0) && (SAID[0] == '\0'))
		snprintf(SAID, SIZE, "netsh %lu", (unsigned long)CODE);

	return (CODE);
}

/* 1 = A REG_MULTI_SZ LIST ("a\0b\0\0") HAS THAT TEXT */
static int
	LOCALFUNCTION__PC_MULTI_HAS(const WCHAR *LIST, const WCHAR *TEXT)
{
	for (; *LIST != L'\0'; LIST += lstrlenW(LIST) + 1)
		if (lstrcmpW(LIST, TEXT) == 0)
			return (1);

	return (0);
}

/* 1 = ONE OF THE ADAPTERS IN THE COMPUTER NOW IS {GUID} */
static int
	LOCALFUNCTION__PC_ADAPTER_HERE(const char *GUID)
{
	IP_ADAPTER_INFO	*LIST;
	IP_ADAPTER_INFO	*ADAPTER;
	int				HERE;

	HERE = 0;
	LIST = LOCALFUNCTION__PC_ADAPTERS();

	for (ADAPTER = LIST; ADAPTER != NULL; ADAPTER = ADAPTER->Next)
		if (_stricmp(ADAPTER->AdapterName, GUID) == 0)
			HERE = 1;

	free(LIST);
	return (HERE);
}

/*
# ANOTHER ADAPTER WITH ADDRESS AS ITS FIXED ADDRESS IN THE REGISTRY.
# 0 = NONE, 1 = ONE IN THE COMPUTER, 2 = ONE THAT IS GONE: AN OLD NETWORK
# CARD OR DRIVER LEAVES ITS SETTINGS BEHIND, AND WINDOWS WILL NOT GIVE ITS
# ADDRESS TO ANOTHER ADAPTER.
*/
static int
	LOCALFUNCTION__PC_ADDRESS_OWNER(const char *ID, const char *ADDRESS)
{
	HKEY	ROOT;
	HKEY	KEY;
	WCHAR	GUID[128];
	WCHAR	WANT[32];
	WCHAR	ADDRESSES[1024];
	char	NAME[128];
	DWORD	CHARS;
	DWORD	BYTES;
	DWORD	TYPE;
	DWORD	DHCP;
	DWORD	INDEX;
	int		OWNER;

	OWNER = 0;
	_snwprintf(WANT, 32, L"%hs", ADDRESS);
	WANT[31] = L'\0';

	if (
		RegOpenKeyExW(
			HKEY_LOCAL_MACHINE,
			LOCALMACRO__PC_TCPIP L"\\Interfaces",
			0,
			KEY_READ | KEY_WOW64_64KEY,
			&ROOT
		) != ERROR_SUCCESS
	)
		return (0);

	for (INDEX = 0; OWNER == 0; INDEX++)
	{
		CHARS = 128;

		if (
			RegEnumKeyExW(
				ROOT, INDEX, GUID, &CHARS, NULL, NULL, NULL, NULL
			) != ERROR_SUCCESS
		)
			break ;

		snprintf(NAME, sizeof(NAME), "%ls", GUID);

		if (
			(_stricmp(NAME, ID) == 0) ||
			(RegOpenKeyExW(ROOT, GUID, 0, KEY_READ, &KEY) != ERROR_SUCCESS)
		)
			continue ;

		/* ONLY A FIXED ADDRESS: DHCP LEAVES ITS OLD ONE IN THE REGISTRY */
		DHCP = 1;
		BYTES = sizeof(DHCP);
		RegQueryValueExW(
			KEY,
			L"EnableDHCP",
			NULL,
			&TYPE,
			(BYTE *)&DHCP,
			&BYTES
		);
		memset(ADDRESSES, 0, sizeof(ADDRESSES));
		BYTES = sizeof(ADDRESSES) - 2 * sizeof(WCHAR);

		if (
			(DHCP == 0) &&
			(
				RegQueryValueExW(
					KEY, L"IPAddress", NULL, &TYPE, (BYTE *)ADDRESSES, &BYTES
				) == ERROR_SUCCESS
			) &&
			(TYPE == REG_MULTI_SZ) &&
			LOCALFUNCTION__PC_MULTI_HAS(ADDRESSES, WANT)
		)
		{
			OWNER = 2;

			if (LOCALFUNCTION__PC_ADAPTER_HERE(NAME))
				OWNER = 1;
		}

		RegCloseKey(KEY);
	}

	RegCloseKey(ROOT);
	return (OWNER);
}

/* 1 = THE LIST HAS THAT ADDRESS (WITH THAT MASK, WHEN MASK IS GIVEN) */
static int
	LOCALFUNCTION__PC_LIST_HAS(
		IP_ADDR_STRING *LIST,
		const char *ADDRESS,
		const char *MASK
	)
{
	for (; LIST != NULL; LIST = LIST->Next)
		if (
			(strcmp(LIST->IpAddress.String, ADDRESS) == 0) &&
			((MASK == NULL) || (strcmp(LIST->IpMask.String, MASK) == 0))
		)
			return (1);

	return (0);
}

/* WHAT WINDOWS HAS DONE WITH A NEW ADDRESS */
#define LOCALMACRO__IP_NOT_YET 0
#define LOCALMACRO__IP_NO_GATEWAY 1
#define LOCALMACRO__IP_DONE 2
#define LOCALMACRO__IP_TAKEN 3

/*
# THE ADAPTER NOW, AGAINST WHAT WAS ASKED. VISTA AND NEWER FIRST ASK THE
# NETWORK WHETHER A NEW ADDRESS IS FREE (TENTATIVE); WHEN ANOTHER DEVICE
# ANSWERS, WINDOWS TURNS THE ADDRESS OFF (CONFLICT): IP_TAKEN.
*/
static int
	LOCALFUNCTION__PC_ADDRESS_STATE(
		const char *ID,
		int DHCP,
		const char *ADDRESS,
		const char *MASK,
		const char *GATEWAY
	)
{
	IP_ADAPTER_ADDRESSES		*NAMES;
	IP_ADAPTER_ADDRESSES		*NAME;
	IP_ADAPTER_UNICAST_ADDRESS	*ONE;
	IP_ADAPTER_INFO				*LIST;
	IP_ADAPTER_INFO				*ADAPTER;
	struct sockaddr_in			*IP;
	int							STATE;

	STATE = LOCALMACRO__IP_NOT_YET;
	NAMES = LOCALFUNCTION__PC_ADAPTER_NAMES();
	NAME = LOCALFUNCTION__PC_ADAPTER_FIND(NAMES, ID);
	ONE = NULL;

	if (!DHCP && (NAME != NULL))
		ONE = NAME->FirstUnicastAddress;

	for (; ONE != NULL; ONE = ONE->Next)
	{
		if (
			(ONE->Address.lpSockaddr == NULL) ||
			(ONE->Address.lpSockaddr->sa_family != AF_INET)
		)
			continue ;

		IP = (struct sockaddr_in *)ONE->Address.lpSockaddr;

		if (strcmp(inet_ntoa(IP->sin_addr), ADDRESS) != 0)
			continue ;

		if (ONE->DadState == IpDadStateDuplicate)
			STATE = LOCALMACRO__IP_TAKEN;
		else if (ONE->DadState == IpDadStateTentative)
			STATE = -1;
	}

	free(NAMES);

	if (STATE == LOCALMACRO__IP_TAKEN)
		return (STATE);

	if (STATE == -1)
		return (LOCALMACRO__IP_NOT_YET);

	LIST = LOCALFUNCTION__PC_ADAPTERS();
	ADAPTER = LIST;

	while ((ADAPTER != NULL) && (strcmp(ADAPTER->AdapterName, ID) != 0))
		ADAPTER = ADAPTER->Next;

	if (ADAPTER == NULL)
		STATE = LOCALMACRO__IP_NOT_YET;
	else if (DHCP && ADAPTER->DhcpEnabled)
		STATE = LOCALMACRO__IP_DONE;
	else if (
		!DHCP &&
		!ADAPTER->DhcpEnabled &&
		LOCALFUNCTION__PC_LIST_HAS(&ADAPTER->IpAddressList, ADDRESS, MASK)
	)
	{
		STATE = LOCALMACRO__IP_NO_GATEWAY;

		if (
			(GATEWAY[0] == '\0') ||
			LOCALFUNCTION__PC_LIST_HAS(&ADAPTER->GatewayList, GATEWAY, NULL)
		)
			STATE = LOCALMACRO__IP_DONE;
	}

	free(LIST);
	return (STATE);
}

/* UP TO 10 SECONDS FOR WINDOWS TO SETTLE: THE LAST LOCALMACRO__IP_ STATE */
static int
	LOCALFUNCTION__PC_ADDRESS_WAIT(
		const char *ID,
		int DHCP,
		const char *ADDRESS,
		const char *MASK,
		const char *GATEWAY
	)
{
	int	STATE;
	int	TRIES;

	STATE = LOCALMACRO__IP_NOT_YET;

	for (TRIES = 0; TRIES < 20; TRIES++)
	{
		STATE =
			LOCALFUNCTION__PC_ADDRESS_STATE(ID, DHCP, ADDRESS, MASK, GATEWAY);

		if ((STATE == LOCALMACRO__IP_DONE) || (STATE == LOCALMACRO__IP_TAKEN))
			break ;

		Sleep(500);
	}

	return (STATE);
}

/*
# 1 = THE DNS SERVERS WRITTEN FOR THE ADAPTER ARE FIRST AND SECOND (NONE
# WRITTEN WHEN FIRST IS NULL: AUTOMATIC). WINDOWS KEEPS "a,b".
*/
static int
	LOCALFUNCTION__PC_DNS_IS(
		const char *ID,
		const char *FIRST,
		const char *SECOND
	)
{
	WCHAR	PATH[256];
	WCHAR	TEXT[512];
	char	*NOW;
	char	WANT[64];
	char	CLEAN[512];
	size_t	USED;
	size_t	INDEX;
	int		SAME;

	_snwprintf(PATH, 256, LOCALMACRO__PC_TCPIP L"\\Interfaces\\%hs", ID);
	PATH[255] = L'\0';
	LOCALFUNCTION__PC_TEXT(PATH, L"NameServer", TEXT, 512);
	NOW = WIDE_TO_UTF8(TEXT);

	if (NOW == NULL)
		return (0);

	USED = 0;

	for (INDEX = 0; (NOW[INDEX] != '\0') && (USED + 1 < sizeof(CLEAN)); INDEX++)
	{
		if ((NOW[INDEX] == ',') || (NOW[INDEX] == ' '))
		{
			if ((USED > 0) && (CLEAN[USED - 1] != ' '))
				CLEAN[USED++] = ' ';
		}
		else
			CLEAN[USED++] = NOW[INDEX];
	}

	while ((USED > 0) && (CLEAN[USED - 1] == ' '))
		USED--;

	CLEAN[USED] = '\0';
	free(NOW);
	WANT[0] = '\0';

	if ((FIRST != NULL) && (SECOND != NULL))
		snprintf(WANT, sizeof(WANT), "%s %s", FIRST, SECOND);
	else if (FIRST != NULL)
		snprintf(WANT, sizeof(WANT), "%s", FIRST);

	SAME = (strcmp(CLEAN, WANT) == 0);
	return (SAME);
}

/* 1 = THE ADDRESS IS ALREADY SO: netsh SAYS "already exists" FOR THE SAME */
static int
	LOCALFUNCTION__PC_SAME_ADDRESS(
		IP_ADAPTER_INFO *ADAPTER,
		int DHCP,
		const char *ADDRESS,
		const char *MASK,
		const char *GATEWAY
	)
{
	const char	*NOW_GATEWAY;

	if (ADAPTER == NULL)
		return (0);

	if (DHCP || ADAPTER->DhcpEnabled)
		return (DHCP && ADAPTER->DhcpEnabled);

	NOW_GATEWAY = ADAPTER->GatewayList.IpAddress.String;

	if (strcmp(NOW_GATEWAY, "0.0.0.0") == 0)
		NOW_GATEWAY = "";

	return (
		(strcmp(ADAPTER->IpAddressList.IpAddress.String, ADDRESS) == 0) &&
		(strcmp(ADAPTER->IpAddressList.IpMask.String, MASK) == 0) &&
		(strcmp(NOW_GATEWAY, GATEWAY) == 0)
	);
}

/*
# {id, dhcp, address, mask, gateway, dns_auto, dns: [first, second]}. THE
# ADDRESS, THEN THE DNS SERVERS, WITH netsh: IT KEEPS THE SETTING (THE IP
# HELPER FUNCTIONS ONLY CHANGE IT UNTIL THE NEXT START). THE VALUES GO IN
# ORDER WITHOUT THEIR NAMES, WHICH XP'S netsh READS THE SAME AS 10'S; XP
# HAS NO validate= (VISTA AND NEWER TRY THE DNS SERVER FIRST WITHOUT IT).
*/
static int
	CMD_COMPUTER_IP(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	IP_ADAPTER_ADDRESSES	*NAMES;
	IP_ADAPTER_ADDRESSES	*NAME;
	IP_ADAPTER_INFO			*LIST;
	IP_ADAPTER_INFO			*ADAPTER;
	const char				*ID;
	const char				*ADDRESS;
	const char				*MASK;
	const char				*GATEWAY;
	const char				*DNS[2];
	unsigned long			VALUE;
	WCHAR					ADAPTER_NAME[256];
	WCHAR					LINE[700];
	const WCHAR				*VALIDATE;
	char					SAID[400];
	char					GATEWAY_SAID[400];
	DWORD					CODE;
	int						DHCP;
	int						DNS_AUTO;
	int						STATE;
	int						OWNER;
	int						RESULT;

	(void)REPLY;
	ID = ARG_STRING(ARGS, "id");
	DHCP = ARG_BOOL(ARGS, "dhcp", 1);
	DNS_AUTO = ARG_BOOL(ARGS, "dns_auto", 1);
	ADDRESS = ARG_STRING(ARGS, "address");
	MASK = ARG_STRING(ARGS, "mask");
	GATEWAY = ARG_STRING(ARGS, "gateway");
	DNS[0] = wv_string(wv_at(wv_get(ARGS, "dns"), 0));
	DNS[1] = wv_string(wv_at(wv_get(ARGS, "dns"), 1));

	if ((GATEWAY == NULL) || (GATEWAY[0] == '\0'))
		GATEWAY = "";

	if ((DNS[1] != NULL) && (DNS[1][0] == '\0'))
		DNS[1] = NULL;

	if (
		!DHCP &&
		(
			!LOCALFUNCTION__PC_IPV4(ADDRESS, &VALUE) ||
			!LOCALFUNCTION__PC_MASK(MASK) ||
			((GATEWAY[0] != '\0') && !LOCALFUNCTION__PC_IPV4(GATEWAY, &VALUE))
		)
	)
		return (FAIL_TEXT(
			ERR,
			ERR_SIZE,
			"Write the address, mask and gateway as 192.168.1.20"
		));

	if (!DHCP && DNS_AUTO)
		return (FAIL_TEXT(
			ERR,
			ERR_SIZE,
			"With a fixed address, the DNS servers must be written too"
		));

	if (
		!DNS_AUTO &&
		(
			!LOCALFUNCTION__PC_IPV4(DNS[0], &VALUE) ||
			((DNS[1] != NULL) && !LOCALFUNCTION__PC_IPV4(DNS[1], &VALUE))
		)
	)
		return (FAIL_TEXT(ERR, ERR_SIZE, "Write the DNS servers as 192.168.1.1")
		);

	if (ID == NULL)
		return (FAIL_TEXT(ERR, ERR_SIZE, "Pick a network adapter"));

	/* netsh KNOWS AN ADAPTER BY ITS NAME IN THE NETWORK CONNECTIONS WINDOW */
	NAMES = LOCALFUNCTION__PC_ADAPTER_NAMES();
	NAME = LOCALFUNCTION__PC_ADAPTER_FIND(NAMES, ID);
	ADAPTER_NAME[0] = L'\0';

	if ((NAME != NULL) && (NAME->FriendlyName != NULL))
		lstrcpynW(ADAPTER_NAME, NAME->FriendlyName, 256);

	free(NAMES);

	if ((ADAPTER_NAME[0] == L'\0') || (wcschr(ADAPTER_NAME, L'"') != NULL))
		return (FAIL_TEXT(ERR, ERR_SIZE, "Could not find the network adapter"));

	VALIDATE = L" validate=no";

	if (LOCALFUNCTION__PC_VERSION(NULL) < 600)
		VALIDATE = L"";

	LIST = LOCALFUNCTION__PC_ADAPTERS();
	ADAPTER = LIST;

	while ((ADAPTER != NULL) && (strcmp(ADAPTER->AdapterName, ID) != 0))
		ADAPTER = ADAPTER->Next;

	RESULT = 0;
	GATEWAY_SAID[0] = '\0';
	/* WINDOWS GIVES A FIXED ADDRESS TO ONE ADAPTER: SAY WHICH ONE HAS IT */
	OWNER = 0;

	if (!DHCP)
		OWNER = LOCALFUNCTION__PC_ADDRESS_OWNER(ID, ADDRESS);

	if (OWNER == 2)
	{
		free(LIST);
		snprintf(
			ERR,
			ERR_SIZE,
			"An old network adapter that is no longer in "
			"this computer still has this address: remove it in Device "
			"Manager (View, Show hidden devices, Network adapters): %s",
			ADDRESS
		);
		return (-1);
	}

	if (OWNER == 1)
	{
		free(LIST);
		snprintf(
			ERR,
			ERR_SIZE,
			"Another network adapter of this computer "
			"already has this address: %s",
			ADDRESS
		);
		return (-1);
	}

	if (
		!LOCALFUNCTION__PC_SAME_ADDRESS(
			ADAPTER, DHCP, TEXT_OR(ADDRESS, ""), TEXT_OR(MASK, ""), GATEWAY
		)
	)
	{
		if (DHCP)
			_snwprintf(
				LINE,
				700,
				L"set address name=\"%ls\" dhcp",
				ADAPTER_NAME
			);
		else if (GATEWAY[0] == '\0')
			_snwprintf(
				LINE,
				700,
				L"set address name=\"%ls\" static %hs %hs "
				L"none",
				ADAPTER_NAME,
				ADDRESS,
				MASK
			);
		else
			_snwprintf(
				LINE,
				700,
				L"set address name=\"%ls\" static %hs %hs "
				L"%hs 1",
				ADAPTER_NAME,
				ADDRESS,
				MASK,
				GATEWAY
			);

		LINE[699] = L'\0';
		CODE = LOCALFUNCTION__PC_NETSH(LINE, SAID, sizeof(SAID));
		STATE = LOCALFUNCTION__PC_ADDRESS_WAIT(
			ID,
			DHCP,
			TEXT_OR(ADDRESS, ""),
			TEXT_OR(MASK, ""),
			GATEWAY
		);

		if (STATE == LOCALMACRO__IP_TAKEN)
		{
			snprintf(
				ERR,
				ERR_SIZE,
				"Another device on the network already "
				"uses this address: %s",
				ADDRESS
			);
			RESULT = -1;
		}
		else if (STATE == LOCALMACRO__IP_NO_GATEWAY)
			snprintf(GATEWAY_SAID, sizeof(GATEWAY_SAID), "%s", SAID);
		else if ((STATE == LOCALMACRO__IP_NOT_YET) && (CODE != 0))
		{
			snprintf(
				ERR,
				ERR_SIZE,
				"Could not change the IP settings: %s",
				SAID
			);
			RESULT = -1;
		}
		else if (STATE == LOCALMACRO__IP_NOT_YET)
		{
			snprintf(ERR, ERR_SIZE, "Windows did not take the new address");
			RESULT = -1;
		}
	}

	free(LIST);

	if (RESULT != 0)
		return (RESULT);

	/* THE DNS SERVERS: THEIR OWN CHECK, IN THE REGISTRY */
	CODE = 0;

	if (DNS_AUTO)
		_snwprintf(LINE, 700, L"set dns name=\"%ls\" dhcp", ADAPTER_NAME);
	else
		_snwprintf(
			LINE,
			700,
			L"set dns name=\"%ls\" static %hs primary%ls",
			ADAPTER_NAME,
			DNS[0],
			VALIDATE
		);

	LINE[699] = L'\0';
	CODE = LOCALFUNCTION__PC_NETSH(LINE, SAID, sizeof(SAID));

	if ((CODE == 0) && !DNS_AUTO && (DNS[1] != NULL))
	{
		_snwprintf(
			LINE,
			700,
			L"add dns name=\"%ls\" %hs 2%ls",
			ADAPTER_NAME,
			DNS[1],
			VALIDATE
		);
		LINE[699] = L'\0';
		CODE = LOCALFUNCTION__PC_NETSH(LINE, SAID, sizeof(SAID));
	}

	if ((CODE != 0) && DNS_AUTO && !LOCALFUNCTION__PC_DNS_IS(ID, NULL, NULL))
		RESULT = -1;

	if (
		(CODE != 0) &&
		!DNS_AUTO &&
		!LOCALFUNCTION__PC_DNS_IS(ID, DNS[0], DNS[1])
	)
		RESULT = -1;

	if (RESULT != 0)
	{
		snprintf(ERR, ERR_SIZE, "Could not change the DNS servers: %s", SAID);
		return (RESULT);
	}

	if (GATEWAY_SAID[0] != '\0')
	{
		snprintf(
			ERR,
			ERR_SIZE,
			"The address changed, but not the gateway: %s",
			GATEWAY_SAID
		);
		return (-1);
	}

	return (RESULT);
}
/* ************************** [^] IP SETTINGS [^] *************************** */

/* ****************************** [v] TIME [v] ****************************** */
/* ONE TIME ZONE'S TZI, AND ITS Std / Dlt NAMES. 0: NOT A TIME ZONE */
static int
	LOCALFUNCTION__PC_ZONE_READ(
		const WCHAR *ID,
		S_PC_TZI *TZI,
		WCHAR *STANDARD,
		WCHAR *DAYLIGHT
	)
{
	WCHAR	PATH[256];
	HKEY	KEY;
	DWORD	SIZE;
	DWORD	TYPE;
	LONG	STATUS;

	_snwprintf(PATH, 256, LOCALMACRO__PC_ZONES L"\\%ls", ID);
	PATH[255] = L'\0';

	if (
		RegOpenKeyExW(
			HKEY_LOCAL_MACHINE, PATH, 0, KEY_READ | KEY_WOW64_64KEY, &KEY
		) != ERROR_SUCCESS
	)
		return (0);

	SIZE = sizeof(*TZI);
	STATUS = RegQueryValueExW(KEY, L"TZI", NULL, &TYPE, (BYTE *)TZI, &SIZE);
	RegCloseKey(KEY);

	if ((STATUS != ERROR_SUCCESS) || (SIZE != sizeof(*TZI)))
		return (0);

	LOCALFUNCTION__PC_TEXT(PATH, L"Std", STANDARD, 32);
	LOCALFUNCTION__PC_TEXT(PATH, L"Dlt", DAYLIGHT, 32);
	return (1);
}

/*
# "time": THE ZONE NOW, EVERY ZONE (ITS NAME IN WINDOWS' LANGUAGE ON VISTA
# AND NEWER), WHETHER WINDOWS PICKS THE ZONE ITSELF (null: IT CAN NOT), AND
# THE TIME SERVER.
*/
static void
	LOCALFUNCTION__PC_TIME_JSON(S_JSON *REPLY)
{
	T_PC_GET_ZONE			GET_ZONE;
	T_PC_MUI_TEXT			MUI_TEXT;
	TIME_ZONE_INFORMATION	OLD_ZONE;
	S_PC_DTZI				ZONE;
	S_PC_TZI				TZI;
	SC_HANDLE				MANAGER;
	SC_HANDLE				SERVICE;
	QUERY_SERVICE_CONFIGW	*CONFIG;
	HKEY					ROOT;
	HKEY					KEY;
	WCHAR					ID[128];
	WCHAR					NOW[128];
	WCHAR					NAME[256];
	WCHAR					PATH[256];
	WCHAR					STANDARD[32];
	WCHAR					DAYLIGHT[32];
	WCHAR					SERVER[512];
	DWORD					SIZE;
	DWORD					INDEX;
	int						FROM;
	int						TO;
	int						AUTO;

	GET_ZONE = (T_PC_GET_ZONE)(void *)GetProcAddress(
		GetModuleHandleW(L"kernel32.dll"),
		"GetDynamicTimeZoneInformation"
	);
	MUI_TEXT = (T_PC_MUI_TEXT)(void *)
		GetProcAddress(GetModuleHandleW(L"advapi32.dll"), "RegLoadMUIStringW");
	NOW[0] = L'\0';
	memset(&ZONE, 0, sizeof(ZONE));

	if ((GET_ZONE != NULL) && (GET_ZONE(&ZONE) != TIME_ZONE_ID_INVALID))
		lstrcpynW(NOW, ZONE.KEY_NAME, 128);

	memset(&OLD_ZONE, 0, sizeof(OLD_ZONE));
	GetTimeZoneInformation(&OLD_ZONE);
	JSON_KEY(REPLY, "time");
	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "zones");
	JSON_ARRAY_BEGIN(REPLY);

	if (
		RegOpenKeyExW(
			HKEY_LOCAL_MACHINE,
			LOCALMACRO__PC_ZONES,
			0,
			KEY_READ | KEY_WOW64_64KEY,
			&ROOT
		) == ERROR_SUCCESS
	)
	{
		for (INDEX = 0;; INDEX++)
		{
			SIZE = 128;

			if (
				RegEnumKeyExW(
					ROOT, INDEX, ID, &SIZE, NULL, NULL, NULL, NULL
				) != ERROR_SUCCESS
			)
				break ;

			if (!LOCALFUNCTION__PC_ZONE_READ(ID, &TZI, STANDARD, DAYLIGHT))
				continue ;

			/* XP KNOWS ITS ZONE ONLY BY THE STANDARD TIME'S NAME */
			if (
				(NOW[0] == L'\0') &&
				(lstrcmpW(STANDARD, OLD_ZONE.StandardName) == 0)
			)
				lstrcpynW(NOW, ID, 128);

			NAME[0] = L'\0';

			if (
				(MUI_TEXT != NULL) &&
				(RegOpenKeyExW(ROOT, ID, 0, KEY_READ, &KEY) == ERROR_SUCCESS)
			)
			{
				if (
					MUI_TEXT(
						KEY, L"MUI_Display", NAME, sizeof(NAME), NULL, 0, NULL
					) != ERROR_SUCCESS
				)
					NAME[0] = L'\0';

				RegCloseKey(KEY);
			}

			if (NAME[0] == L'\0')
			{
				_snwprintf(PATH, 256, LOCALMACRO__PC_ZONES L"\\%ls", ID);
				PATH[255] = L'\0';

				if (!LOCALFUNCTION__PC_TEXT(PATH, L"Display", NAME, 256))
					lstrcpynW(NAME, ID, 256);
			}

			JSON_OBJECT_BEGIN(REPLY);
			JSON_KEY(REPLY, "id");
			JSON_WSTRING(REPLY, ID);
			JSON_KEY(REPLY, "name");
			JSON_WSTRING(REPLY, NAME);
			JSON_KEY(REPLY, "bias");
			JSON_INT(REPLY, TZI.BIAS);
			JSON_OBJECT_END(REPLY);
		}

		RegCloseKey(ROOT);
	}

	JSON_ARRAY_END(REPLY);
	JSON_KEY(REPLY, "zone");
	JSON_WSTRING(REPLY, NOW);
	/* WINDOWS 10 PICKS THE ZONE ITSELF WHILE tzautoupdate IS NOT DISABLED */
	AUTO = -1;
	MANAGER = OpenSCManagerW(NULL, NULL, SC_MANAGER_CONNECT);
	SERVICE = NULL;

	if (MANAGER != NULL)
		SERVICE = OpenServiceW(MANAGER, L"tzautoupdate", SERVICE_QUERY_CONFIG);

	CONFIG = (QUERY_SERVICE_CONFIGW *)malloc(8192);

	if (
		(SERVICE != NULL) &&
		(CONFIG != NULL) &&
		QueryServiceConfigW(SERVICE, CONFIG, 8192, &SIZE)
	)
		AUTO = (CONFIG->dwStartType != SERVICE_DISABLED);

	free(CONFIG);

	if (SERVICE != NULL)
		CloseServiceHandle(SERVICE);

	if (MANAGER != NULL)
		CloseServiceHandle(MANAGER);

	JSON_KEY(REPLY, "auto");

	if (AUTO < 0)
		JSON_NULL(REPLY);
	else
		JSON_BOOL(REPLY, AUTO);

	/* "time.windows.com,0x9 pool.ntp.org,0x9" -> "time.windows.com ..." */
	LOCALFUNCTION__PC_TEXT(LOCALMACRO__PC_W32TIME, L"NtpServer", SERVER, 512);
	TO = 0;

	for (FROM = 0; SERVER[FROM] != L'\0'; FROM++)
	{
		if (SERVER[FROM] == L',')
		{
			while ((SERVER[FROM + 1] != L'\0') && (SERVER[FROM + 1] != L' '))
				FROM++;

			continue ;
		}

		SERVER[TO++] = SERVER[FROM];
	}

	SERVER[TO] = L'\0';
	JSON_KEY(REPLY, "server");
	JSON_WSTRING(REPLY, SERVER);
	LOCALFUNCTION__PC_JSON_TEXT(REPLY, "sync", LOCALMACRO__PC_W32TIME, L"Type");
	JSON_OBJECT_END(REPLY);
}

/* tzautoupdate ON (MANUAL START) OR OFF (DISABLED) */
static DWORD
	LOCALFUNCTION__PC_ZONE_AUTO(int ON)
{
	SC_HANDLE	MANAGER;
	SC_HANDLE	SERVICE;
	DWORD		STATUS;
	DWORD		START;

	MANAGER = OpenSCManagerW(NULL, NULL, SC_MANAGER_CONNECT);

	if (MANAGER == NULL)
		return (GetLastError());

	STATUS = ERROR_SUCCESS;
	START = SERVICE_DISABLED;

	if (ON)
		START = SERVICE_DEMAND_START;

	SERVICE = OpenServiceW(
		MANAGER,
		L"tzautoupdate",
		SERVICE_CHANGE_CONFIG | SERVICE_START
	);

	if (SERVICE == NULL)
	{
		/* NO AUTOMATIC TIME ZONE ON THIS WINDOWS: IT IS OFF ALREADY */
		STATUS = GetLastError();

		if (!ON && (STATUS == ERROR_SERVICE_DOES_NOT_EXIST))
			STATUS = ERROR_SUCCESS;
	}
	else
	{
		if (
			!ChangeServiceConfigW(
				SERVICE,
				SERVICE_NO_CHANGE,
				START,
				SERVICE_NO_CHANGE,
				NULL,
				NULL,
				NULL,
				NULL,
				NULL,
				NULL,
				NULL
			)
		)
			STATUS = GetLastError();
		else if (ON)
			StartServiceW(SERVICE, 0, NULL);

		CloseServiceHandle(SERVICE);
	}

	CloseServiceHandle(MANAGER);
	return (STATUS);
}

/* A TIME ZONE BY ITS REGISTRY NAME ("Turkey Standard Time") */
static DWORD
	LOCALFUNCTION__PC_ZONE_SET(const WCHAR *ID)
{
	T_PC_SET_ZONE			SET_ZONE;
	TIME_ZONE_INFORMATION	OLD_ZONE;
	S_PC_DTZI				ZONE;
	S_PC_TZI				TZI;
	WCHAR					STANDARD[32];
	WCHAR					DAYLIGHT[32];
	BOOL					DONE;

	if (!LOCALFUNCTION__PC_ZONE_READ(ID, &TZI, STANDARD, DAYLIGHT))
		return (ERROR_FILE_NOT_FOUND);

	SET_ZONE = (T_PC_SET_ZONE)(void *)GetProcAddress(
		GetModuleHandleW(L"kernel32.dll"),
		"SetDynamicTimeZoneInformation"
	);

	if (SET_ZONE != NULL)
	{
		memset(&ZONE, 0, sizeof(ZONE));
		ZONE.BIAS = TZI.BIAS;
		lstrcpynW(ZONE.STANDARD_NAME, STANDARD, 32);
		ZONE.STANDARD_DATE = TZI.STANDARD_DATE;
		ZONE.STANDARD_BIAS = TZI.STANDARD_BIAS;
		lstrcpynW(ZONE.DAYLIGHT_NAME, DAYLIGHT, 32);
		ZONE.DAYLIGHT_DATE = TZI.DAYLIGHT_DATE;
		ZONE.DAYLIGHT_BIAS = TZI.DAYLIGHT_BIAS;
		lstrcpynW(ZONE.KEY_NAME, ID, 128);
		LOCALFUNCTION__PC_PRIVILEGE(L"SeTimeZonePrivilege");
		DONE = SET_ZONE(&ZONE);
	}
	else
	{
		memset(&OLD_ZONE, 0, sizeof(OLD_ZONE));
		OLD_ZONE.Bias = TZI.BIAS;
		lstrcpynW(OLD_ZONE.StandardName, STANDARD, 32);
		OLD_ZONE.StandardDate = TZI.STANDARD_DATE;
		OLD_ZONE.StandardBias = TZI.STANDARD_BIAS;
		lstrcpynW(OLD_ZONE.DaylightName, DAYLIGHT, 32);
		OLD_ZONE.DaylightDate = TZI.DAYLIGHT_DATE;
		OLD_ZONE.DaylightBias = TZI.DAYLIGHT_BIAS;
		LOCALFUNCTION__PC_PRIVILEGE(L"SeSystemtimePrivilege");
		DONE = SetTimeZoneInformation(&OLD_ZONE);
	}

	if (!DONE)
		return (GetLastError());

	/* THE CLOCK ON THE TASKBAR AND OPEN PROGRAMS FOLLOW */
	SendMessageTimeoutW(
		HWND_BROADCAST,
		WM_TIMECHANGE,
		0,
		0,
		SMTO_ABORTIFHUNG,
		1000,
		NULL
	);
	return (ERROR_SUCCESS);
}

/*
# THE TIME SERVERS ("time.windows.com pool.ntp.org"): WINDOWS TIME TAKES
# THEM AT ONCE AND SETS THE CLOCK. 0X9: ASK AT ITS OWN PACE, AS A CLIENT.
*/
static DWORD
	LOCALFUNCTION__PC_TIME_SERVER(const WCHAR *SERVERS)
{
	SC_HANDLE		MANAGER;
	SC_HANDLE		SERVICE;
	SERVICE_STATUS	STATE;
	WCHAR			VALUE[512];
	WCHAR			W32TM[MAX_PATH];
	WCHAR			LINE[MAX_PATH + 32];
	char			OUTPUT[1024];
	DWORD			STATUS;
	DWORD			CODE;
	int				USED;
	int				INDEX;
	int				START;

	USED = 0;
	INDEX = 0;

	while (SERVERS[INDEX] != L'\0')
	{
		while (SERVERS[INDEX] == L' ')
			INDEX++;

		START = INDEX;

		while ((SERVERS[INDEX] != L'\0') && (SERVERS[INDEX] != L' '))
			INDEX++;

		if ((INDEX == START) || (USED + (INDEX - START) + 8 >= 512))
			continue ;

		if (USED > 0)
			VALUE[USED++] = L' ';

		memcpy(VALUE + USED, SERVERS + START, (INDEX - START) * sizeof(WCHAR));
		USED += INDEX - START;
		memcpy(VALUE + USED, L",0x9", 4 * sizeof(WCHAR));
		USED += 4;
	}

	VALUE[USED] = L'\0';

	if (USED == 0)
		return (ERROR_INVALID_PARAMETER);

	STATUS =
		LOCALFUNCTION__PC_SET_TEXT(LOCALMACRO__PC_W32TIME, L"NtpServer", VALUE);

	if (STATUS == ERROR_SUCCESS)
		STATUS =
			LOCALFUNCTION__PC_SET_TEXT(LOCALMACRO__PC_W32TIME, L"Type", L"NTP");

	if (STATUS != ERROR_SUCCESS)
		return (STATUS);

	MANAGER = OpenSCManagerW(NULL, NULL, SC_MANAGER_CONNECT);
	SERVICE = NULL;

	if (MANAGER != NULL)
		SERVICE = OpenServiceW(
			MANAGER,
			L"W32Time",
			SERVICE_START | SERVICE_PAUSE_CONTINUE
		);

	if (
		(SERVICE != NULL) &&
		!ControlService(SERVICE, SERVICE_CONTROL_PARAMCHANGE, &STATE)
	)
		StartServiceW(SERVICE, 0, NULL);

	if (SERVICE != NULL)
		CloseServiceHandle(SERVICE);

	if (MANAGER != NULL)
		CloseServiceHandle(MANAGER);

	LOCALFUNCTION__PC_SYSTEM_EXE(W32TM, L"w32tm.exe");
	_snwprintf(LINE, MAX_PATH + 32, L"\"%ls\" /resync /nowait", W32TM);
	LINE[MAX_PATH + 31] = L'\0';
	LOCALFUNCTION__PC_RUN(LINE, OUTPUT, sizeof(OUTPUT), &CODE, 15000);
	return (ERROR_SUCCESS);
}

/* 1 = TIME SERVER NAMES: LETTERS, DIGITS, ".", "-", SPACES BETWEEN */
static int
	LOCALFUNCTION__PC_SERVERS_OK(const WCHAR *TEXT)
{
	int	ANY;

	ANY = 0;

	for (; *TEXT != L'\0'; TEXT++)
		if (
			((*TEXT >= L'a') && (*TEXT <= L'z')) ||
			((*TEXT >= L'A') && (*TEXT <= L'Z')) ||
			((*TEXT >= L'0') && (*TEXT <= L'9')) ||
			(*TEXT == L'.') ||
			(*TEXT == L'-')
		)
			ANY = 1;
		else if (*TEXT != L' ')
			return (0);

	return (ANY);
}

/* {auto, zone, server}: EACH ONE THAT IS GIVEN. A ZONE TURNS AUTO OFF */
static int
	CMD_COMPUTER_TIME(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	WCHAR	SYNC[32];
	WCHAR	*TEXT;
	DWORD	STATUS;
	int		AUTO;

	(void)REPLY;
	STATUS = ERROR_SUCCESS;
	AUTO = -1;

	if (ARG_HAS(ARGS, "auto"))
		AUTO = ARG_BOOL(ARGS, "auto", 0);

	TEXT = ARG_WIDE(ARGS, "zone");

	if ((TEXT != NULL) && (TEXT[0] != L'\0') && (AUTO != 1))
	{
		if (AUTO == 0)
			STATUS = LOCALFUNCTION__PC_ZONE_AUTO(0);

		if (STATUS == ERROR_SUCCESS)
			STATUS = LOCALFUNCTION__PC_ZONE_SET(TEXT);

		AUTO = -1;
	}

	free(TEXT);

	if ((STATUS == ERROR_SUCCESS) && (AUTO >= 0))
		STATUS = LOCALFUNCTION__PC_ZONE_AUTO(AUTO);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Could not change the time zone", STATUS));

	TEXT = ARG_WIDE(ARGS, "server");

	if (TEXT == NULL)
		return (0);

	LOCALFUNCTION__PC_TEXT(LOCALMACRO__PC_W32TIME, L"Type", SYNC, 32);

	if (lstrcmpiW(SYNC, L"NT5DS") == 0)
	{
		free(TEXT);
		return (FAIL_TEXT(
			ERR,
			ERR_SIZE,
			"This computer takes its time from the domain"
		));
	}

	if (!LOCALFUNCTION__PC_SERVERS_OK(TEXT))
	{
		free(TEXT);
		return (FAIL_TEXT(
			ERR,
			ERR_SIZE,
			"Write the time servers' names, with spaces between them"
		));
	}

	STATUS = LOCALFUNCTION__PC_TIME_SERVER(TEXT);
	free(TEXT);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Could not change the time server", STATUS)
		);

	return (0);
}
/* ****************************** [^] TIME [^] ****************************** */

/* ****************************** [v] SMB1 [v] ****************************** */
static void
	LOCALFUNCTION__SMB1_LOCK(void)
{
	if (!G_SMB1_READY)
	{
		InitializeCriticalSection(&G_SMB1_LOCK);
		G_SMB1_READY = 1;
	}

	EnterCriticalSection(&G_SMB1_LOCK);
}

/* A FEATURE'S LINE IN dism /get-features /format:table /english */
static int
	LOCALFUNCTION__SMB1_FEATURE(const char *TABLE, const char *NAME)
{
	const char	*LINE;
	const char	*STATE;
	size_t		LENGTH;

	LENGTH = strlen(NAME);

	for (LINE = TABLE; LINE != NULL; LINE = strchr(LINE, '\n'))
	{
		while ((*LINE == '\n') || (*LINE == '\r') || (*LINE == ' '))
			LINE++;

		if (
			(strncmp(LINE, NAME, LENGTH) != 0) ||
			((LINE[LENGTH] != ' ') && (LINE[LENGTH] != '|'))
		)
			continue ;

		STATE = strchr(LINE, '|');

		if (STATE == NULL)
			continue ;

		STATE++;

		while (*STATE == ' ')
			STATE++;

		if (strncmp(STATE, "Enable Pending", 14) == 0)
			return (LOCALMACRO__FEATURE_ON_SOON);

		if (strncmp(STATE, "Disable Pending", 15) == 0)
			return (LOCALMACRO__FEATURE_OFF_SOON);

		if (strncmp(STATE, "Enabled", 7) == 0)
			return (LOCALMACRO__FEATURE_ON);

		return (LOCALMACRO__FEATURE_OFF);
	}

	return (LOCALMACRO__FEATURE_NONE);
}

/* dism.exe WITH ITS ARGUMENTS: ERROR_SUCCESS, OR ITS EXIT CODE. 3010 = OK */
static DWORD
	LOCALFUNCTION__SMB1_DISM(
		const WCHAR *ARGUMENTS,
		char *OUTPUT,
		size_t SIZE,
		int *RESTART
	)
{
	WCHAR	DISM[MAX_PATH];
	WCHAR	LINE[MAX_PATH + 256];
	DWORD	CODE;
	DWORD	STATUS;

	LOCALFUNCTION__PC_SYSTEM_EXE(DISM, L"dism.exe");
	_snwprintf(
		LINE,
		MAX_PATH + 256,
		L"\"%ls\" /online /english /norestart "
		L"%ls",
		DISM,
		ARGUMENTS
	);
	LINE[MAX_PATH + 255] = L'\0';
	STATUS = LOCALFUNCTION__PC_RUN(LINE, OUTPUT, SIZE, &CODE, 20 * 60 * 1000);

	if (STATUS != ERROR_SUCCESS)
		return (STATUS);

	if (CODE == ERROR_SUCCESS_REBOOT_REQUIRED)
	{
		*RESTART = 1;
		return (ERROR_SUCCESS);
	}

	if (CODE != 0)
		return (CODE);

	return (ERROR_SUCCESS);
}

/* THE SERVER SIDE'S REGISTRY SWITCH (Set-SmbServerConfiguration'S) */
static int
	LOCALFUNCTION__SMB1_SERVER_VALUE(void)
{
	return (LOCALFUNCTION__PC_NUMBER(LOCALMACRO__PC_LANMAN, L"SMB1", 1) != 0);
}

/* VISTA AND 7: THE SMB1 DRIVER RUNS UNLESS IT IS DISABLED */
static int
	LOCALFUNCTION__SMB1_CLIENT_DRIVER(void)
{
	return (LOCALFUNCTION__PC_NUMBER(LOCALMACRO__PC_SMB10, L"Start", 4) != 4);
}

/*
# THE STATE NOW, INTO S. FOR THE FEATURES, THE SERVER IS ONLY ON WHEN THE
# REGISTRY SWITCH IS TOO. 0 OR A WINDOWS ERROR (MESSAGE IN OUTPUT).
*/
static DWORD
	LOCALFUNCTION__SMB1_QUERY(S_SMB1 *S, char *OUTPUT, size_t SIZE)
{
	DWORD	VERSION;
	DWORD	STATUS;
	int		RESTART;

	VERSION = LOCALFUNCTION__PC_VERSION(NULL);
	S->DEPRECATION = LOCALMACRO__FEATURE_NONE;

	if (VERSION < 600)
	{
		S->MODE = LOCALMACRO__SMB1_ONLY;
		S->CLIENT = LOCALMACRO__FEATURE_ON;
		S->SERVER = LOCALMACRO__FEATURE_ON;
		return (ERROR_SUCCESS);
	}

	S->MODE = LOCALMACRO__SMB1_REGISTRY;

	if (VERSION >= 602)
	{
		RESTART = 0;
		STATUS = LOCALFUNCTION__SMB1_DISM(
			L"/get-features /format:table",
			OUTPUT,
			SIZE,
			&RESTART
		);

		if (STATUS != ERROR_SUCCESS)
			return (STATUS);

		S->CLIENT = LOCALFUNCTION__SMB1_FEATURE(OUTPUT, "SMB1Protocol-Client");
		S->SERVER = LOCALFUNCTION__SMB1_FEATURE(OUTPUT, "SMB1Protocol-Server");
		S->DEPRECATION =
			LOCALFUNCTION__SMB1_FEATURE(OUTPUT, "SMB1Protocol-Deprecation");

		if (S->CLIENT != LOCALMACRO__FEATURE_NONE)
			S->MODE = LOCALMACRO__SMB1_SPLIT;
		else
		{
			S->CLIENT = LOCALFUNCTION__SMB1_FEATURE(OUTPUT, "SMB1Protocol");
			S->SERVER = S->CLIENT;

			if (S->CLIENT != LOCALMACRO__FEATURE_NONE)
				S->MODE = LOCALMACRO__SMB1_SINGLE;
		}
	}

	if (S->MODE == LOCALMACRO__SMB1_REGISTRY)
	{
		S->CLIENT = LOCALMACRO__FEATURE_OFF;

		if (LOCALFUNCTION__SMB1_CLIENT_DRIVER())
			S->CLIENT = LOCALMACRO__FEATURE_ON;

		S->SERVER = LOCALMACRO__FEATURE_ON;
	}

	if (
		(
			(S->SERVER == LOCALMACRO__FEATURE_ON) ||
			(S->SERVER == LOCALMACRO__FEATURE_ON_SOON)
		) &&
		!LOCALFUNCTION__SMB1_SERVER_VALUE()
	)
		S->SERVER = LOCALMACRO__FEATURE_OFF;

	return (ERROR_SUCCESS);
}

/*
# VISTA AND 7: THE WORKSTATION SERVICE WAITS FOR THE SMB1 DRIVER WHILE IT
# IS IN ITS DependOnService LIST; WITHOUT IT THE DRIVER CAN BE DISABLED.
*/
static DWORD
	LOCALFUNCTION__SMB1_DEPENDS(int ON)
{
	HKEY	KEY;
	WCHAR	OLD[1024];
	WCHAR	NEW[1040];
	WCHAR	*ITEM;
	DWORD	SIZE;
	DWORD	TYPE;
	DWORD	STATUS;
	size_t	USED;
	size_t	LENGTH;

	STATUS = (DWORD)RegOpenKeyExW(
		HKEY_LOCAL_MACHINE,
		LOCALMACRO__PC_WORKSTATION,
		0,
		KEY_READ | KEY_SET_VALUE | KEY_WOW64_64KEY,
		&KEY
	);

	if (STATUS != ERROR_SUCCESS)
		return (STATUS);

	memset(OLD, 0, sizeof(OLD));
	SIZE = sizeof(OLD) - 2 * sizeof(WCHAR);
	STATUS = (DWORD
	)RegQueryValueExW(KEY, L"DependOnService", NULL, &TYPE, (BYTE *)OLD, &SIZE);

	if ((STATUS != ERROR_SUCCESS) || (TYPE != REG_MULTI_SZ))
	{
		RegCloseKey(KEY);
		return (ERROR_FILE_NOT_FOUND);
	}

	USED = 0;

	for (ITEM = OLD; *ITEM != L'\0'; ITEM += LENGTH + 1)
	{
		LENGTH = (size_t)lstrlenW(ITEM);

		if (lstrcmpiW(ITEM, L"MRxSmb10") == 0)
			continue ;

		memcpy(NEW + USED, ITEM, (LENGTH + 1) * sizeof(WCHAR));
		USED += LENGTH + 1;

		if (ON && (lstrcmpiW(ITEM, L"Bowser") == 0))
		{
			memcpy(NEW + USED, L"MRxSmb10", 9 * sizeof(WCHAR));
			USED += 9;
			ON = 0;
		}
	}

	if (ON)
	{
		memcpy(NEW + USED, L"MRxSmb10", 9 * sizeof(WCHAR));
		USED += 9;
	}

	NEW[USED++] = L'\0';
	STATUS = (DWORD)RegSetValueExW(
		KEY,
		L"DependOnService",
		0,
		REG_MULTI_SZ,
		(const BYTE *)NEW,
		(DWORD)(USED * sizeof(WCHAR))
	);
	RegCloseKey(KEY);
	return (STATUS);
}

/* ONE SIDE ON OR OFF. 0 OR A WINDOWS ERROR, ITS TEXT IN OUTPUT (dism) */
static DWORD
	LOCALFUNCTION__SMB1_CHANGE(
		S_SMB1 *S,
		int CLIENT,
		int ON,
		char *OUTPUT,
		size_t SIZE,
		int *RESTART
	)
{
	const WCHAR	*FEATURE;
	WCHAR		ARGUMENTS[128];
	DWORD		STATUS;
	DWORD		DRIVER;

	if (S->MODE == LOCALMACRO__SMB1_REGISTRY)
	{
		*RESTART = 1;

		if (!CLIENT)
			return (LOCALFUNCTION__PC_SET_NUMBER(
				LOCALMACRO__PC_LANMAN,
				L"SMB1",
				(DWORD)(ON != 0)
			));

		/* 2: STARTS WITH WINDOWS, 4: DISABLED */
		DRIVER = 4;

		if (ON)
			DRIVER = 2;

		STATUS = LOCALFUNCTION__PC_SET_NUMBER(
			LOCALMACRO__PC_SMB10,
			L"Start",
			DRIVER
		);

		if (STATUS == ERROR_SUCCESS)
			STATUS = LOCALFUNCTION__SMB1_DEPENDS(ON);

		return (STATUS);
	}

	FEATURE = L"SMB1Protocol";

	if ((S->MODE == LOCALMACRO__SMB1_SPLIT) && CLIENT)
		FEATURE = L"SMB1Protocol-Client";
	else if (S->MODE == LOCALMACRO__SMB1_SPLIT)
		FEATURE = L"SMB1Protocol-Server";

	STATUS = ERROR_SUCCESS;

	/* ONE FEATURE FOR BOTH: TURNING THE SERVER OFF LEAVES THE FEATURE ON */
	if ((S->MODE == LOCALMACRO__SMB1_SPLIT) || CLIENT || ON)
	{
		if (ON)
			_snwprintf(
				ARGUMENTS,
				128,
				L"/enable-feature /featurename:%ls "
				L"/all",
				FEATURE
			);
		else
			_snwprintf(
				ARGUMENTS,
				128,
				L"/disable-feature /featurename:%ls",
				FEATURE
			);

		ARGUMENTS[127] = L'\0';
		STATUS = LOCALFUNCTION__SMB1_DISM(ARGUMENTS, OUTPUT, SIZE, RESTART);
	}

	if ((STATUS == ERROR_SUCCESS) && !CLIENT)
	{
		STATUS = LOCALFUNCTION__PC_SET_NUMBER(
			LOCALMACRO__PC_LANMAN,
			L"SMB1",
			(DWORD)(ON != 0)
		);
		*RESTART = 1;
	}

	return (STATUS);
}

/*
# SMB1 THAT IS ON STAYS ON: WINDOWS 10 TAKES IT AWAY AFTER 15 DAYS UNUSED
# WHILE "SMB1Protocol-Deprecation" IS ON, AND TURNING SMB1 ON CAN TURN THAT
# ON TOO. 1 = IT WAS TURNED OFF (READ THE STATE AGAIN).
*/
static int
	LOCALFUNCTION__SMB1_KEEP(S_SMB1 *S, char *OUTPUT, int *RESTART)
{
	int	ANY_ON;

	ANY_ON = (S->CLIENT == LOCALMACRO__FEATURE_ON) ||
		(S->CLIENT == LOCALMACRO__FEATURE_ON_SOON) ||
		(S->SERVER == LOCALMACRO__FEATURE_ON) ||
		(S->SERVER == LOCALMACRO__FEATURE_ON_SOON);

	if (
		!ANY_ON ||
		(
			(S->DEPRECATION != LOCALMACRO__FEATURE_ON) &&
			(S->DEPRECATION != LOCALMACRO__FEATURE_ON_SOON)
		)
	)
		return (0);

	LOCALFUNCTION__SMB1_DISM(
		L"/disable-feature "
		L"/featurename:SMB1Protocol-Deprecation",
		OUTPUT,
		LOCALMACRO__PC_OUTPUT,
		RESTART
	);
	return (1);
}

/* THE ERROR OF A STEP INTO G_SMB1.MESSAGE: dism'S WORDS, OR WINDOWS' */
static void
	LOCALFUNCTION__SMB1_ERROR(
		const char *WHAT,
		DWORD STATUS,
		const char *OUTPUT
	)
{
	char	LINE[400];

	LOCALFUNCTION__PC_ONE_LINE(OUTPUT, LINE, sizeof(LINE));
	LOCALFUNCTION__SMB1_LOCK();

	if (strstr(LINE, "Error:") != NULL)
		snprintf(G_SMB1.MESSAGE, sizeof(G_SMB1.MESSAGE), "%s: %s", WHAT, LINE);
	else
		FAIL(G_SMB1.MESSAGE, sizeof(G_SMB1.MESSAGE), WHAT, STATUS);

	LeaveCriticalSection(&G_SMB1_LOCK);
}

/* THE THREAD: THE CHANGES ASKED FOR (IF ANY), THEN THE STATE AFTERWARDS */
static DWORD WINAPI
	LOCALFUNCTION__SMB1_THREAD(LPVOID PARAMETER)
{
	S_SMB1	S;
	char	*OUTPUT;
	DWORD	STATUS;
	int		RESTART;

	(void)PARAMETER;
	OUTPUT = (char *)malloc(LOCALMACRO__PC_OUTPUT);
	LOCALFUNCTION__SMB1_LOCK();
	S = G_SMB1;
	G_SMB1.WANT_CLIENT = -1;
	G_SMB1.WANT_SERVER = -1;
	LeaveCriticalSection(&G_SMB1_LOCK);
	STATUS = ERROR_OUTOFMEMORY;
	RESTART = 0;

	if (OUTPUT != NULL)
	{
		OUTPUT[0] = '\0';
		STATUS = ERROR_SUCCESS;

		if (!S.KNOWN && ((S.WANT_CLIENT >= 0) || (S.WANT_SERVER >= 0)))
			STATUS =
				LOCALFUNCTION__SMB1_QUERY(&S, OUTPUT, LOCALMACRO__PC_OUTPUT);

		if ((STATUS == ERROR_SUCCESS) && (S.WANT_CLIENT >= 0))
			STATUS = LOCALFUNCTION__SMB1_CHANGE(
				&S,
				1,
				S.WANT_CLIENT,
				OUTPUT,
				LOCALMACRO__PC_OUTPUT,
				&RESTART
			);

		if ((STATUS == ERROR_SUCCESS) && (S.WANT_SERVER >= 0))
			STATUS = LOCALFUNCTION__SMB1_CHANGE(
				&S,
				0,
				S.WANT_SERVER,
				OUTPUT,
				LOCALMACRO__PC_OUTPUT,
				&RESTART
			);

		if (STATUS != ERROR_SUCCESS)
			LOCALFUNCTION__SMB1_ERROR("Could not change SMB1", STATUS, OUTPUT);
		else
		{
			STATUS =
				LOCALFUNCTION__SMB1_QUERY(&S, OUTPUT, LOCALMACRO__PC_OUTPUT);

			/* ONLY AFTER A CHANGE: OPENING THE TAB CHANGES NOTHING */
			if (
				(STATUS == ERROR_SUCCESS) &&
				((S.WANT_CLIENT >= 0) || (S.WANT_SERVER >= 0)) &&
				LOCALFUNCTION__SMB1_KEEP(&S, OUTPUT, &RESTART)
			)
				STATUS = LOCALFUNCTION__SMB1_QUERY(
					&S,
					OUTPUT,
					LOCALMACRO__PC_OUTPUT
				);

			if (STATUS != ERROR_SUCCESS)
				LOCALFUNCTION__SMB1_ERROR(
					"Could not read the SMB1 setting",
					STATUS,
					OUTPUT
				);
		}
	}

	LOCALFUNCTION__SMB1_LOCK();

	if (STATUS == ERROR_SUCCESS)
	{
		G_SMB1.MODE = S.MODE;
		G_SMB1.CLIENT = S.CLIENT;
		G_SMB1.SERVER = S.SERVER;
		G_SMB1.DEPRECATION = S.DEPRECATION;
		G_SMB1.KNOWN = 1;
		G_SMB1.MESSAGE[0] = '\0';
	}

	if (RESTART)
		G_SMB1.RESTART = 1;

	G_SMB1.RUNNING = 0;
	LeaveCriticalSection(&G_SMB1_LOCK);
	free(OUTPUT);
	return (0);
}

/* STARTS THE THREAD UNLESS IT RUNS. CALLED WITH G_SMB1_LOCK HELD */
static DWORD
	LOCALFUNCTION__SMB1_START(void)
{
	HANDLE	THREAD;

	if (G_SMB1.RUNNING)
		return (ERROR_SUCCESS);

	G_SMB1.RUNNING = 1;
	THREAD = CreateThread(NULL, 0, &LOCALFUNCTION__SMB1_THREAD, NULL, 0, NULL);

	if (THREAD == NULL)
	{
		G_SMB1.RUNNING = 0;
		return (GetLastError());
	}

	CloseHandle(THREAD);
	return (ERROR_SUCCESS);
}

static const char *
	LOCALFUNCTION__SMB1_MODE_NAME(int MODE)
{
	if (MODE == LOCALMACRO__SMB1_ONLY)
		return ("only");

	if (MODE == LOCALMACRO__SMB1_REGISTRY)
		return ("registry");

	if (MODE == LOCALMACRO__SMB1_SINGLE)
		return ("single");

	if (MODE == LOCALMACRO__SMB1_SPLIT)
		return ("split");

	return ("unknown");
}

/* ONE SIDE: {"on":, "pending":} */
static void
	LOCALFUNCTION__SMB1_SIDE_JSON(S_JSON *REPLY, const char *KEY, int STATE)
{
	JSON_KEY(REPLY, KEY);
	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "on");
	JSON_BOOL(
		REPLY,
		(STATE == LOCALMACRO__FEATURE_ON) ||
			(STATE == LOCALMACRO__FEATURE_ON_SOON)
	);
	JSON_KEY(REPLY, "pending");
	JSON_BOOL(
		REPLY,
		(STATE == LOCALMACRO__FEATURE_ON_SOON) ||
			(STATE == LOCALMACRO__FEATURE_OFF_SOON)
	);
	JSON_OBJECT_END(REPLY);
}

/*
# THE STATE AS FAR AS IT IS KNOWN; THE FIRST CALL STARTS READING IT. WHILE
# "running" THE PAGE ASKS AGAIN.
*/
static int
	CMD_COMPUTER_SMB1(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	DWORD	STATUS;

	(void)ARGS;
	LOCALFUNCTION__SMB1_LOCK();
	STATUS = ERROR_SUCCESS;

	if (!G_SMB1.KNOWN && !G_SMB1.RUNNING && (G_SMB1.MESSAGE[0] == '\0'))
	{
		G_SMB1.WANT_CLIENT = -1;
		G_SMB1.WANT_SERVER = -1;
		STATUS = LOCALFUNCTION__SMB1_START();
	}

	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "mode");
	JSON_STRING(REPLY, LOCALFUNCTION__SMB1_MODE_NAME(G_SMB1.MODE));
	JSON_KEY(REPLY, "known");
	JSON_BOOL(REPLY, G_SMB1.KNOWN);
	JSON_KEY(REPLY, "running");
	JSON_BOOL(REPLY, G_SMB1.RUNNING);
	LOCALFUNCTION__SMB1_SIDE_JSON(REPLY, "client", G_SMB1.CLIENT);
	LOCALFUNCTION__SMB1_SIDE_JSON(REPLY, "server", G_SMB1.SERVER);
	JSON_KEY(REPLY, "restart");
	JSON_BOOL(REPLY, G_SMB1.RESTART);
	JSON_KEY(REPLY, "error");
	JSON_STRING(REPLY, G_SMB1.MESSAGE);
	JSON_OBJECT_END(REPLY);
	G_SMB1.MESSAGE[0] = '\0';
	LeaveCriticalSection(&G_SMB1_LOCK);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Could not read the SMB1 setting", STATUS));

	return (0);
}

/* {smb1_client, smb1_server}: EACH ONE THAT IS GIVEN, IN THE THREAD */
static int
	CMD_COMPUTER_SMB1_SET(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	DWORD	STATUS;

	(void)REPLY;

	if (LOCALFUNCTION__PC_VERSION(NULL) < 600)
		return (FAIL_TEXT(
			ERR,
			ERR_SIZE,
			"Windows XP shares only with SMB1: it can not be turned off"
		));

	LOCALFUNCTION__SMB1_LOCK();

	if (G_SMB1.RUNNING)
	{
		LeaveCriticalSection(&G_SMB1_LOCK);
		return (FAIL_TEXT(ERR, ERR_SIZE, "SMB1 is still being changed"));
	}

	G_SMB1.WANT_CLIENT = -1;
	G_SMB1.WANT_SERVER = -1;

	if (ARG_HAS(ARGS, "smb1_client"))
		G_SMB1.WANT_CLIENT = ARG_BOOL(ARGS, "smb1_client", 0);

	if (ARG_HAS(ARGS, "smb1_server"))
		G_SMB1.WANT_SERVER = ARG_BOOL(ARGS, "smb1_server", 0);

	G_SMB1.MESSAGE[0] = '\0';
	STATUS = LOCALFUNCTION__SMB1_START();
	LeaveCriticalSection(&G_SMB1_LOCK);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Could not change SMB1", STATUS));

	return (0);
}
/* ****************************** [^] SMB1 [^] ****************************** */

/* **************************** [v] COMMANDS [v] **************************** */
/* EVERYTHING ABOUT THIS PC THE COMPUTER TAB SHOWS (BUT SMB1: computer.smb1) */
static int
	CMD_COMPUTER_INFO(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	DWORD	VERSION;
	DWORD	BUILD;

	(void)ARGS;
	(void)ERR;
	(void)ERR_SIZE;
	VERSION = LOCALFUNCTION__PC_VERSION(&BUILD);
	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "version");
	JSON_INT(REPLY, VERSION);
	JSON_KEY(REPLY, "build");
	JSON_INT(REPLY, BUILD);
	LOCALFUNCTION__PC_NAME_JSON(REPLY);
	LOCALFUNCTION__PC_DESCRIPTION_JSON(REPLY);
	LOCALFUNCTION__PC_JSON_TEXT(
		REPLY,
		"owner",
		LOCALMACRO__PC_NT,
		L"RegisteredOwner"
	);
	LOCALFUNCTION__PC_JSON_TEXT(
		REPLY,
		"organization",
		LOCALMACRO__PC_NT,
		L"RegisteredOrganization"
	);
	LOCALFUNCTION__PC_SUPPORT_JSON(REPLY);
	LOCALFUNCTION__PC_NOTICE_JSON(REPLY);
	LOCALFUNCTION__PC_RDP_JSON(REPLY);
	LOCALFUNCTION__PC_ADAPTERS_JSON(REPLY);
	LOCALFUNCTION__PC_TIME_JSON(REPLY);
	JSON_OBJECT_END(REPLY);
	return (0);
}

/*
# RESTARTS WINDOWS THE WAY THE START MENU DOES: OPEN PROGRAMS ARE ASKED TO
# CLOSE FIRST, AND ONE WITH UNSAVED WORK CAN STILL HOLD IT UP.
*/
static int
	CMD_COMPUTER_RESTART(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	DWORD	REASON;

	(void)ARGS;
	(void)REPLY;
	REASON = SHTDN_REASON_MAJOR_OPERATINGSYSTEM | SHTDN_REASON_MINOR_RECONFIG;
	REASON |= SHTDN_REASON_FLAG_PLANNED;
	LOCALFUNCTION__PC_PRIVILEGE(L"SeShutdownPrivilege");

	if (!ExitWindowsEx(EWX_REBOOT, REASON))
		return (FAIL(ERR, ERR_SIZE, "Could not restart Windows", GetLastError())
		);

	return (0);
}
/* **************************** [^] COMMANDS [^] **************************** */

#endif /* COMPUTER_H */
