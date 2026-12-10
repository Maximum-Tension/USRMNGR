/******************************************************************************\
# H - PRINTERS                                   #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/11/27 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - MIT       :: Update - 2026/12/09 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/
/******************************************************************************\
|* __________________________________________________________________________ *|
|*|                                 PRINTERS                                 |*|
|*|__________________________________________________________________________|*|
|*|             ________                                                     |*|
|*| PRINTERS: THE ONES OF THIS PC AND THE ONES IT USES FROM OTHER COMPUTERS, |*|
|*| SHARING THEM, AND THE TWO SIDES OF SHARING BETWEEN OLD AND NEW WINDOWS.  |*|
|*| ON THE PC THAT SHARES (THE HOST), WINDOWS 11 22H2 AND NEWER ONLY LISTEN  |*|
|*| THE NEW WAY (RPC OVER TCP); WINDOWS 7 AND 8 ONLY TALK THE OLD WAY (RPC   |*|
|*| OVER NAMED PIPES). PRINTERS_FIX TURNS THE OLD WAY BACK ON, AND CAN ADD   |*|
|*| THE LPD SERVICE, WHICH ANY PC CAN PRINT TO WITH ITS OWN DRIVER. ON THE   |*|
|*| PC THAT CONNECTS, A PRINTER CAN BE ADDED WITH THIS PC'S OWN DRIVER,      |*|
|*| PRINTING TO THE SHARE (A LOCAL PORT "\\HOST\SHARE") OR TO THE HOST'S LPD |*|
|*| SERVICE, SO NO DRIVER COMES FROM THE HOST. "here." COMMANDS RUN IN THE   |*|
|*| WINDOW'S PROCESS: PRINTER CONNECTIONS AND THE DEFAULT PRINTER ARE KEPT   |*|
|*| PER USER.                                                                |*|
|*|__________________________________________________________________________|*|
|*'..........................................................................'*|
|* :                                                                        : *|
|* :  v [PAGE (JAVASCRIPT)]                                                 : *|
|* : 1|                                                                     : *|
|* : 2| await usrmngr.call("here.printers.list", {});                       : *|
|* : 3| await usrmngr.call("here.printers.remote", { host: "EMIRHANSEPIK"   : *|
|* : 4| await usrmngr.call("printers.share", { name: "HP", share: "HP" });  : *|
|* : 5| await usrmngr.call("printers.fix", { remote_rpc: true, named_pipes  : *|
|* : 6|     privacy: false, firewall: true, lpd: false });                  : *|
|* : 7| await usrmngr.call("printers.add", { name: "HP on EMIRHANSEPIK",    : *|
|* : 8|     driver: "HP LaserJet M1530 MFP Series PCL 6", how: "share",     : *|
|* : 9|     host: "EMIRHANSEPIK", queue: "HP" });                           : *|
|* :10| await usrmngr.call("printers.driver", { inf: "C:\\HP\\hpcm1530.inf  : *|
|* :11|     driver: "HP LaserJet M1530 MFP Series PCL 6" });                : *|
|* :12|                                                                     : *|
|* :                                                                        : *|
|* '........................................................................' *|
\******************************************************************************/

#ifndef PRINTERS_H
#define PRINTERS_H 202611 /* VERSION */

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
 * static WCHAR				*ARG_WIDE(wv_value *, const char *);
 * static int				ARG_BOOL(wv_value *, const char *, int);
 * static int				ARG_HAS(wv_value *, const char *);
 * static const WCHAR		*WTEXT_OR(const WCHAR *, const WCHAR *);
 */
#include <winspool.h>
/******* """"""""""""
 * BOOL		EnumPrintersW(
 * 	DWORD, LPWSTR, DWORD, LPBYTE, DWORD, LPDWORD, LPDWORD
 * );
 * BOOL		OpenPrinterW(LPWSTR, LPHANDLE, LPPRINTER_DEFAULTSW);
 * BOOL		GetPrinterW(HANDLE, DWORD, LPBYTE, DWORD, LPDWORD);
 * BOOL		SetPrinterW(HANDLE, DWORD, LPBYTE, DWORD);
 * HANDLE	AddPrinterW(LPWSTR, DWORD, LPBYTE);
 * BOOL		DeletePrinter(HANDLE);
 * BOOL		ClosePrinter(HANDLE);
 * BOOL		AddPrinterConnectionW(LPWSTR);
 * BOOL		DeletePrinterConnectionW(LPWSTR);
 * BOOL		GetDefaultPrinterW(LPWSTR, LPDWORD);
 * BOOL		SetDefaultPrinterW(LPCWSTR);
 * BOOL		EnumPrinterDriversW(
 * 	LPWSTR, LPWSTR, DWORD, LPBYTE, DWORD, LPDWORD, LPDWORD
 * );
 * BOOL		XcvDataW(
 * 	HANDLE, PCWSTR, PBYTE, DWORD, PBYTE, DWORD, PDWORD, PDWORD
 * );
 */
#include <lm.h>
/******* """"""
 * NET_API_STATUS	NetShareEnum(
 * 	LMSTR, DWORD, LPBYTE *, DWORD, LPDWORD, LPDWORD, LPDWORD
 * );
 * NET_API_STATUS	NetServerGetInfo(LMSTR, DWORD, LPBYTE *);
 */
#include <netfw.h>
/******* """""""""
 * typedef	INetFwPolicy2;
 * typedef	INetFwRules;
 * typedef	INetFwRule;
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* ***************************** [v] STATE [v] ****************************** */
/* THE REGISTRY VALUES OF THE HOST FIXES (ALL UNDER HKEY_LOCAL_MACHINE) */
#define LOCALMACRO__POLICY \
	L"SOFTWARE\\Policies\\Microsoft\\Windows NT\\Printers"
#define LOCALMACRO__POLICY_RPC \
	L"SOFTWARE\\Policies\\Microsoft\\Windows NT\\Printers\\RPC"
#define LOCALMACRO__PRINT L"SYSTEM\\CurrentControlSet\\Control\\Print"

/* WINDOWS' OWN "File and Printer Sharing" FIREWALL GROUP, IN ANY LANGUAGE */
#define LOCALMACRO__FW_GROUP L"@FirewallAPI.dll,-28502"
#define LOCALMACRO__FW_LPD L"USRMNGR LPD (TCP 515)"
#define LOCALMACRO__FW_DOMAIN 1
#define LOCALMACRO__FW_PRIVATE 2

/* THE LPD SERVICE, AND THE WINDOWS FEATURE THAT HAS IT */
#define LOCALMACRO__LPD_SERVICE L"LPDSVC"
#define LOCALMACRO__LPD_PORT 515

/* PORT_DATA_1 OF tcpxcv.h (THE STANDARD TCP/IP PORT), NOT IN MINGW */
#define LOCALMACRO__LPR_TYPE 2

typedef struct S_PORT_DATA_1
{
	WCHAR	PORT_NAME[64];
	DWORD	VERSION;
	DWORD	PROTOCOL;
	DWORD	SIZE;
	DWORD	RESERVED_1;
	WCHAR	HOST_ADDRESS[49];
	WCHAR	SNMP_COMMUNITY[33];
	DWORD	DOUBLE_SPOOL;
	WCHAR	QUEUE[33];
	WCHAR	IP_ADDRESS[16];
	BYTE	RESERVED_2[540];
	DWORD	PORT_NUMBER;
	DWORD	SNMP_ENABLED;
	DWORD	SNMP_DEVICE_INDEX;
}	S_PORT_DATA_1;

/* THE FIREWALL'S COM CLASSES (netfw.h NAMES THEM, LIBUUID MAY NOT HAVE THEM) */
static const GUID G_CLSID_FW_POLICY = {
	0XE2B3C97F,
	0X6AE1,
	0X41AC,
	{ 0X81, 0X7A, 0XF6, 0XF9, 0X21, 0X66, 0XD7, 0XDD }
};
static const GUID G_IID_FW_POLICY = {
	0X98325047,
	0XC671,
	0X4174,
	{ 0X8D, 0X81, 0XDE, 0XFC, 0XD3, 0XF0, 0X31, 0X86 }
};
static const GUID G_CLSID_FW_RULE = {
	0X2C5BC43E,
	0X3369,
	0X4C33,
	{ 0XAB, 0X0C, 0XBE, 0X94, 0X69, 0X67, 0X7A, 0XF4 }
};
static const GUID G_IID_FW_RULE = {
	0XAF230D27,
	0XBABA,
	0X4E42,
	{ 0XAC, 0XED, 0XF5, 0X24, 0XF2, 0X2C, 0XFC, 0XE2 }
};

/* VISTA AND NEWER, LOOKED UP AT RUN TIME (OLD MINGW KITS LACK THE IMPORT) */
typedef HRESULT (WINAPI *T_UPLOAD_DRIVER)(
	LPCWSTR, LPCWSTR, LPCWSTR, DWORD, HWND, LPWSTR, PULONG
);
typedef HRESULT (WINAPI *T_INSTALL_DRIVER)(
	LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR, DWORD
);
/* ***************************** [^] STATE [^] ****************************** */

/* **************************** [v] READING [v] ***************************** */
/* 1 = A 32-BIT EXE ON 64-BIT WINDOWS. IsWow64Process CAME WITH XP SP2 */
static int
	LOCALFUNCTION__IS_WOW64(void)
{
	typedef BOOL (WINAPI *T_IS_WOW64)(HANDLE, PBOOL);
	T_IS_WOW64	IS_WOW64;
	BOOL		WOW;

	IS_WOW64 = (T_IS_WOW64)(void *)
		GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "IsWow64Process");
	WOW = FALSE;

	if ((IS_WOW64 == NULL) || !IS_WOW64(GetCurrentProcess(), &WOW))
		return (0);

	return (WOW != FALSE);
}

/* A DWORD UNDER HKLM (THE 64-BIT VIEW, ALSO FROM THE 32-BIT EXE); -1: NONE */
static long
	LOCALFUNCTION__MACHINE_NUMBER(const WCHAR *PATH, const WCHAR *NAME)
{
	HKEY	KEY;
	DWORD	VALUE;
	DWORD	SIZE;
	DWORD	TYPE;
	long	RESULT;

	RESULT = -1;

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

/* 1 = THE SERVICE EXISTS (INSTALLED), 2 = AND IT RUNS */
static int
	LOCALFUNCTION__SERVICE_STATE(const WCHAR *NAME)
{
	SC_HANDLE		MANAGER;
	SC_HANDLE		SERVICE;
	SERVICE_STATUS	STATUS;
	int				RESULT;

	RESULT = 0;
	MANAGER = OpenSCManagerW(NULL, NULL, SC_MANAGER_CONNECT);

	if (MANAGER == NULL)
		return (0);

	SERVICE = OpenServiceW(MANAGER, NAME, SERVICE_QUERY_STATUS);

	if (SERVICE != NULL)
	{
		RESULT = 1;

		if (
			QueryServiceStatus(SERVICE, &STATUS) &&
			(STATUS.dwCurrentState == SERVICE_RUNNING)
		)
			RESULT = 2;

		CloseServiceHandle(SERVICE);
	}

	CloseServiceHandle(MANAGER);
	return (RESULT);
}

/* THE FIREWALL POLICY (COM MUST BE STARTED), OR NULL */
static INetFwPolicy2 *
	LOCALFUNCTION__FIREWALL(void)
{
	INetFwPolicy2	*POLICY;

	POLICY = NULL;

	if (
		FAILED(
			CoCreateInstance(
				&G_CLSID_FW_POLICY,
				NULL,
				CLSCTX_INPROC_SERVER,
				&G_IID_FW_POLICY,
				(void **)&POLICY
			)
		)
	)
		return (NULL);

	return (POLICY);
}

/* 1 = "File and Printer Sharing" IS ALLOWED ON THE NETWORKS IN USE NOW */
static int
	LOCALFUNCTION__FIREWALL_OPEN(void)
{
	INetFwPolicy2	*POLICY;
	VARIANT_BOOL	ENABLED;
	LONG			PROFILES;
	BSTR			GROUP;
	int				RESULT;

	RESULT = 0;
	POLICY = LOCALFUNCTION__FIREWALL();

	if (POLICY == NULL)
		return (0);

	GROUP = SysAllocString(LOCALMACRO__FW_GROUP);
	ENABLED = VARIANT_FALSE;

	if (
		SUCCEEDED(POLICY->lpVtbl->get_CurrentProfileTypes(POLICY, &PROFILES)) &&
		SUCCEEDED(
			POLICY->lpVtbl->IsRuleGroupEnabled(
				POLICY, PROFILES, GROUP, &ENABLED
			)
		)
	)
		RESULT = (ENABLED == VARIANT_TRUE);

	SysFreeString(GROUP);
	POLICY->lpVtbl->Release(POLICY);
	return (RESULT);
}

/* THE WINDOWS BUILD (RtlGetVersion: GetVersionEx LIES WITHOUT A MANIFEST) */
static DWORD
	LOCALFUNCTION__WINDOWS_BUILD(DWORD *MAJOR)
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

	*MAJOR = INFO.dwMajorVersion * 100 + INFO.dwMinorVersion;
	return (INFO.dwBuildNumber);
}

/* THE HOST FIXES AS THEY ARE NOW: {"remote_rpc":..., ..., "build":...} */
static void
	LOCALFUNCTION__FIXES_JSON(S_JSON *REPLY)
{
	DWORD	MAJOR;
	DWORD	BUILD;
	long	PROTOCOLS;

	BUILD = LOCALFUNCTION__WINDOWS_BUILD(&MAJOR);
	PROTOCOLS =
		LOCALFUNCTION__MACHINE_NUMBER(LOCALMACRO__POLICY_RPC, L"RpcProtocols");
	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "version");
	JSON_INT(REPLY, (long long)MAJOR);
	JSON_KEY(REPLY, "build");
	JSON_INT(REPLY, (long long)BUILD);
	JSON_KEY(REPLY, "remote_rpc");
	JSON_BOOL(
		REPLY,
		LOCALFUNCTION__MACHINE_NUMBER(
			LOCALMACRO__POLICY,
			L"RegisterSpoolerRemoteRpcEndPoint"
		) == 1
	);
	/* BEFORE 22H2 (BUILD 22621) WINDOWS LISTENED ON NAMED PIPES ANYWAY */
	JSON_KEY(REPLY, "named_pipes");
	JSON_BOOL(REPLY, (BUILD < 22621) || ((PROTOCOLS > 0) && (PROTOCOLS & 1)));
	JSON_KEY(REPLY, "privacy");
	JSON_BOOL(
		REPLY,
		LOCALFUNCTION__MACHINE_NUMBER(
			LOCALMACRO__PRINT,
			L"RpcAuthnLevelPrivacyEnabled"
		) == 0
	);
	JSON_KEY(REPLY, "firewall");
	JSON_BOOL(REPLY, LOCALFUNCTION__FIREWALL_OPEN());
	JSON_KEY(REPLY, "lpd");
	JSON_INT(REPLY, LOCALFUNCTION__SERVICE_STATE(LOCALMACRO__LPD_SERVICE));
	JSON_OBJECT_END(REPLY);
}

static void
	LOCALFUNCTION__PRINTER_JSON(
		S_JSON *REPLY,
		const PRINTER_INFO_2W *INFO,
		const WCHAR *DEFAULT_NAME
	)
{
	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "name");
	JSON_WSTRING(REPLY, WTEXT_OR(INFO->pPrinterName, L""));
	JSON_KEY(REPLY, "connection");
	JSON_BOOL(REPLY, 0);
	JSON_KEY(REPLY, "driver");
	JSON_WSTRING(REPLY, WTEXT_OR(INFO->pDriverName, L""));
	JSON_KEY(REPLY, "port");
	JSON_WSTRING(REPLY, WTEXT_OR(INFO->pPortName, L""));
	JSON_KEY(REPLY, "shared");
	JSON_BOOL(REPLY, (INFO->Attributes & PRINTER_ATTRIBUTE_SHARED) != 0);
	JSON_KEY(REPLY, "share");
	JSON_WSTRING(REPLY, WTEXT_OR(INFO->pShareName, L""));
	JSON_KEY(REPLY, "status");
	JSON_INT(REPLY, (long long)INFO->Status);
	JSON_KEY(REPLY, "offline");
	JSON_BOOL(REPLY, (INFO->Attributes & PRINTER_ATTRIBUTE_WORK_OFFLINE) != 0);
	JSON_KEY(REPLY, "jobs");
	JSON_INT(REPLY, (long long)INFO->cJobs);
	JSON_KEY(REPLY, "location");
	JSON_WSTRING(REPLY, WTEXT_OR(INFO->pLocation, L""));
	JSON_KEY(REPLY, "default");
	JSON_BOOL(
		REPLY,
		(INFO->pPrinterName != NULL) &&
			(_wcsicmp(INFO->pPrinterName, DEFAULT_NAME) == 0)
	);
	JSON_OBJECT_END(REPLY);
}

/* EnumPrinters INTO A NEW BUFFER (free IT), OR NULL */
static BYTE *
	LOCALFUNCTION__ENUM_PRINTERS(
		DWORD FLAGS,
		WCHAR *NAME,
		DWORD LEVEL,
		DWORD *COUNT
	)
{
	BYTE	*BUFFER;
	DWORD	NEEDED;

	*COUNT = 0;
	NEEDED = 0;
	EnumPrintersW(FLAGS, NAME, LEVEL, NULL, 0, &NEEDED, COUNT);

	if (NEEDED == 0)
		return (NULL);

	BUFFER = (BYTE *)malloc(NEEDED);

	if (
		(BUFFER != NULL) &&
		!EnumPrintersW(FLAGS, NAME, LEVEL, BUFFER, NEEDED, &NEEDED, COUNT)
	)
	{
		free(BUFFER);
		BUFFER = NULL;
		*COUNT = 0;
	}

	return (BUFFER);
}

/*
# {"printers":[...], "fixes":{...}}. CONNECTIONS ARE READ AT LEVEL 4: LEVEL
# 2 WOULD ASK EVERY HOST, AND AN OFF HOST WOULD MAKE THE LIST WAIT
*/
static int
	CMD_HERE_PRINTERS_LIST(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	PRINTER_INFO_2W	*LOCAL;
	PRINTER_INFO_4W	*CONNECTIONS;
	WCHAR			DEFAULT_NAME[512];
	DWORD			SIZE;
	DWORD			COUNT;
	DWORD			INDEX;
	HRESULT			COM;

	(void)ARGS;
	(void)ERR;
	(void)ERR_SIZE;
	SIZE = 512;
	DEFAULT_NAME[0] = L'\0';
	GetDefaultPrinterW(DEFAULT_NAME, &SIZE);
	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "printers");
	JSON_ARRAY_BEGIN(REPLY);
	LOCAL = (PRINTER_INFO_2W *)
		LOCALFUNCTION__ENUM_PRINTERS(PRINTER_ENUM_LOCAL, NULL, 2, &COUNT);

	for (INDEX = 0; (LOCAL != NULL) && (INDEX < COUNT); INDEX++)
		LOCALFUNCTION__PRINTER_JSON(REPLY, &LOCAL[INDEX], DEFAULT_NAME);

	free(LOCAL);
	CONNECTIONS = (PRINTER_INFO_4W *)
		LOCALFUNCTION__ENUM_PRINTERS(PRINTER_ENUM_CONNECTIONS, NULL, 4, &COUNT);

	for (INDEX = 0; (CONNECTIONS != NULL) && (INDEX < COUNT); INDEX++)
	{
		JSON_OBJECT_BEGIN(REPLY);
		JSON_KEY(REPLY, "name");
		JSON_WSTRING(REPLY, WTEXT_OR(CONNECTIONS[INDEX].pPrinterName, L""));
		JSON_KEY(REPLY, "connection");
		JSON_BOOL(REPLY, 1);
		JSON_KEY(REPLY, "server");
		JSON_WSTRING(REPLY, WTEXT_OR(CONNECTIONS[INDEX].pServerName, L""));
		JSON_KEY(REPLY, "default");
		JSON_BOOL(
			REPLY,
			(CONNECTIONS[INDEX].pPrinterName != NULL) &&
				(_wcsicmp(CONNECTIONS[INDEX].pPrinterName, DEFAULT_NAME) == 0)
		);
		JSON_OBJECT_END(REPLY);
	}

	free(CONNECTIONS);
	JSON_ARRAY_END(REPLY);
	COM = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	JSON_KEY(REPLY, "fixes");
	LOCALFUNCTION__FIXES_JSON(REPLY);

	if (SUCCEEDED(COM))
		CoUninitialize();

	JSON_KEY(REPLY, "x64");
#ifdef _WIN64
	JSON_BOOL(REPLY, 1);
#else /* !_WIN64 */
	JSON_BOOL(REPLY, LOCALFUNCTION__IS_WOW64());
#endif /* _WIN64 */
	JSON_OBJECT_END(REPLY);
	return (0);
}

/*
# 1 = SOMETHING ANSWERS ON HOST:PORT WITHIN WAIT_MS (THE LPD SERVICE). AN
# ADDRESS OR gethostbyname, NOT GetAddrInfoW: THAT ONE CAME WITH XP SP2.
*/
static int
	LOCALFUNCTION__PORT_OPEN(const WCHAR *HOST, int PORT, int WAIT_MS)
{
	struct sockaddr_in	ADDRESS;
	struct hostent		*FOUND;
	SOCKET				SOCK;
	u_long				NONBLOCKING;
	fd_set				WRITABLE;
	struct timeval		WAIT;
	char				NAME[256];
	int					RESULT;

	if (
		WideCharToMultiByte(
			CP_ACP, 0, HOST, -1, NAME, sizeof(NAME), NULL, NULL
		) == 0
	)
		return (0);

	memset(&ADDRESS, 0, sizeof(ADDRESS));
	ADDRESS.sin_family = AF_INET;
	ADDRESS.sin_port = htons((u_short)PORT);
	ADDRESS.sin_addr.s_addr = inet_addr(NAME);

	if (ADDRESS.sin_addr.s_addr == INADDR_NONE)
	{
		FOUND = gethostbyname(NAME);

		if (
			(FOUND == NULL) ||
			(FOUND->h_addrtype != AF_INET) ||
			(FOUND->h_addr_list[0] == NULL)
		)
			return (0);

		memcpy(&ADDRESS.sin_addr, FOUND->h_addr_list[0], 4);
	}

	RESULT = 0;
	SOCK = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (SOCK != INVALID_SOCKET)
	{
		NONBLOCKING = 1;
		ioctlsocket(SOCK, FIONBIO, &NONBLOCKING);
		connect(SOCK, (struct sockaddr *)&ADDRESS, sizeof(ADDRESS));
		FD_ZERO(&WRITABLE);
		FD_SET(SOCK, &WRITABLE);
		WAIT.tv_sec = WAIT_MS / 1000;
		WAIT.tv_usec = (WAIT_MS % 1000) * 1000;
		RESULT = (select(0, NULL, &WRITABLE, NULL, &WAIT) == 1);
		closesocket(SOCK);
	}

	return (RESULT);
}

/* THE DRIVER A REMOTE PRINTER USES ON ITS HOST, OR "" (THE HOST DID NOT SAY) */
static void
	LOCALFUNCTION__REMOTE_DRIVER(
		const WCHAR *HOST,
		const WCHAR *SHARE,
		S_JSON *REPLY
	)
{
	PRINTER_DEFAULTSW	ACCESS;
	PRINTER_INFO_2W		*INFO;
	HANDLE				PRINTER;
	WCHAR				PATH[600];
	DWORD				NEEDED;

	_snwprintf(PATH, 600, L"\\\\%ls\\%ls", HOST, SHARE);
	PATH[599] = L'\0';
	memset(&ACCESS, 0, sizeof(ACCESS));
	ACCESS.DesiredAccess = PRINTER_ACCESS_USE;
	INFO = NULL;
	PRINTER = NULL;

	if (OpenPrinterW(PATH, &PRINTER, &ACCESS))
	{
		NEEDED = 0;
		GetPrinterW(PRINTER, 2, NULL, 0, &NEEDED);
		INFO = (PRINTER_INFO_2W *)malloc(NEEDED + 1);

		if (
			(INFO != NULL) &&
			!GetPrinterW(PRINTER, 2, (BYTE *)INFO, NEEDED, &NEEDED)
		)
		{
			free(INFO);
			INFO = NULL;
		}

		ClosePrinter(PRINTER);
	}

	JSON_KEY(REPLY, "driver");

	if (INFO != NULL)
		JSON_WSTRING(REPLY, WTEXT_OR(INFO->pDriverName, L""));
	else
		JSON_STRING(REPLY, "");

	JSON_KEY(REPLY, "location");

	if (INFO != NULL)
		JSON_WSTRING(REPLY, WTEXT_OR(INFO->pLocation, L""));
	else
		JSON_STRING(REPLY, "");

	free(INFO);
}

/* THE PRINTER DRIVERS INSTALLED ON THIS PC */
static void
	LOCALFUNCTION__DRIVERS_JSON(S_JSON *REPLY)
{
	DRIVER_INFO_1W	*DRIVERS;
	DWORD			NEEDED;
	DWORD			COUNT;
	DWORD			INDEX;

	NEEDED = 0;
	COUNT = 0;
	EnumPrinterDriversW(NULL, NULL, 1, NULL, 0, &NEEDED, &COUNT);
	DRIVERS = NULL;

	if (NEEDED > 0)
		DRIVERS = (DRIVER_INFO_1W *)malloc(NEEDED);

	if (
		(DRIVERS != NULL) &&
		!EnumPrinterDriversW(
			NULL, NULL, 1, (BYTE *)DRIVERS, NEEDED, &NEEDED, &COUNT
		)
	)
		COUNT = 0;

	JSON_ARRAY_BEGIN(REPLY);

	for (INDEX = 0; (DRIVERS != NULL) && (INDEX < COUNT); INDEX++)
		JSON_WSTRING(REPLY, WTEXT_OR(DRIVERS[INDEX].pName, L""));

	JSON_ARRAY_END(REPLY);
	free(DRIVERS);
}

/*
# WHAT A HOST SHARES: {"host", "windows", "lpd", "printers":[{share,
# driver, location}], "drivers":[THIS PC'S DRIVERS]}. ASKS THE HOST, SO IT
# CAN TAKE A FEW SECONDS.
*/
static int
	CMD_HERE_PRINTERS_REMOTE(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	SHARE_INFO_1	*SHARES;
	SERVER_INFO_101	*SERVER;
	WSADATA			WSA;
	WCHAR			*GIVEN;
	WCHAR			HOST[256];
	WCHAR			UNC[260];
	DWORD			READ;
	DWORD			TOTAL;
	DWORD			RESUME;
	DWORD			INDEX;
	NET_API_STATUS	STATUS;

	GIVEN = ARG_WIDE(ARGS, "host");
	LOCALFUNCTION__SERVER_OF(GIVEN, HOST, 256);
	free(GIVEN);

	if (HOST[0] == L'\0')
		return (FAIL_TEXT(ERR, ERR_SIZE, "Type the name of the computer"));

	_snwprintf(UNC, 260, L"\\\\%ls", HOST);
	UNC[259] = L'\0';
	SHARES = NULL;
	RESUME = 0;
	STATUS = NetShareEnum(
		UNC,
		1,
		(LPBYTE *)&SHARES,
		MAX_PREFERRED_LENGTH,
		&READ,
		&TOTAL,
		&RESUME
	);

	if ((STATUS != NERR_Success) && (STATUS != ERROR_MORE_DATA))
		return (FAIL(ERR, ERR_SIZE, "Reading the computer's shares", STATUS));

	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "host");
	JSON_WSTRING(REPLY, HOST);
	JSON_KEY(REPLY, "windows");
	SERVER = NULL;

	if (
		(NetServerGetInfo(UNC, 101, (LPBYTE *)&SERVER) == NERR_Success) &&
		(SERVER != NULL)
	)
		JSON_INT(
			REPLY,
			(long long)((SERVER->sv101_version_major & 0X0F) * 100 +
						SERVER->sv101_version_minor)
		);
	else
		JSON_INT(REPLY, 0);

	if (SERVER != NULL)
		NetApiBufferFree(SERVER);

	JSON_KEY(REPLY, "lpd");
	JSON_BOOL(
		REPLY,
		(WSAStartup(MAKEWORD(2, 2), &WSA) == 0) &&
			LOCALFUNCTION__PORT_OPEN(HOST, LOCALMACRO__LPD_PORT, 800)
	);
	WSACleanup();
	JSON_KEY(REPLY, "printers");
	JSON_ARRAY_BEGIN(REPLY);

	for (INDEX = 0; INDEX < READ; INDEX++)
	{
		if ((SHARES[INDEX].shi1_type & 0XFF) != STYPE_PRINTQ)
			continue ;

		JSON_OBJECT_BEGIN(REPLY);
		JSON_KEY(REPLY, "share");
		JSON_WSTRING(REPLY, WTEXT_OR(SHARES[INDEX].shi1_netname, L""));
		JSON_KEY(REPLY, "remark");
		JSON_WSTRING(REPLY, WTEXT_OR(SHARES[INDEX].shi1_remark, L""));
		LOCALFUNCTION__REMOTE_DRIVER(HOST, SHARES[INDEX].shi1_netname, REPLY);
		JSON_OBJECT_END(REPLY);
	}

	JSON_ARRAY_END(REPLY);
	NetApiBufferFree(SHARES);
	JSON_KEY(REPLY, "drivers");
	LOCALFUNCTION__DRIVERS_JSON(REPLY);
	JSON_OBJECT_END(REPLY);
	return (0);
}
/* **************************** [^] READING [^] ***************************** */

/* ********************** [v] THIS USER'S PRINTERS [v] ********************** */
/* WINDOWS' OWN WAY ("POINT AND PRINT"): THE DRIVER COMES FROM THE HOST */
static int
	CMD_HERE_PRINTERS_CONNECT(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR	*PATH;
	BOOL	DONE;

	PATH = ARG_WIDE(ARGS, "path");
	DONE = FALSE;

	if (PATH != NULL)
		DONE = AddPrinterConnectionW(PATH);

	free(PATH);

	if (!DONE)
		return (FAIL(ERR, ERR_SIZE, "Connecting to the printer", GetLastError())
		);

	JSON_BOOL(REPLY, 1);
	return (0);
}

static int
	CMD_HERE_PRINTERS_DISCONNECT(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR	*NAME;
	BOOL	DONE;

	NAME = ARG_WIDE(ARGS, "name");
	DONE = FALSE;

	if (NAME != NULL)
		DONE = DeletePrinterConnectionW(NAME);

	free(NAME);

	if (!DONE)
		return (FAIL(ERR, ERR_SIZE, "Removing the printer", GetLastError()));

	JSON_BOOL(REPLY, 1);
	return (0);
}

static int
	CMD_HERE_PRINTERS_DEFAULT(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR	*NAME;
	BOOL	DONE;

	NAME = ARG_WIDE(ARGS, "name");
	DONE = FALSE;

	if (NAME != NULL)
		DONE = SetDefaultPrinterW(NAME);

	free(NAME);

	if (!DONE)
		return (
			FAIL(ERR, ERR_SIZE, "Setting the default printer", GetLastError())
		);

	JSON_BOOL(REPLY, 1);
	return (0);
}

/*
# WINDOWS' OWN PRINTER WINDOWS (printui.dll): "queue", "test" (A TEST PAGE),
# "properties", "add" (THE ADD PRINTER WIZARD, WITH ITS WINDOWS UPDATE LIST
# OF DRIVERS)
*/
static int
	CMD_HERE_PRINTERS_WINDOW(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	STARTUPINFOW		START;
	PROCESS_INFORMATION	PROCESS;
	WCHAR				*WHAT;
	WCHAR				*NAME;
	WCHAR				SYSTEM[MAX_PATH];
	WCHAR				LINE[1024];
	const WCHAR			*SWITCH;
	int					RESULT;

	WHAT = ARG_WIDE(ARGS, "what");
	NAME = ARG_WIDE(ARGS, "name");
	SWITCH = NULL;

	if ((WHAT != NULL) && (wcscmp(WHAT, L"queue") == 0))
		SWITCH = L"/o";
	else if ((WHAT != NULL) && (wcscmp(WHAT, L"test") == 0))
		SWITCH = L"/k";
	else if ((WHAT != NULL) && (wcscmp(WHAT, L"properties") == 0))
		SWITCH = L"/p";

	RESULT = 0;
	GetSystemDirectoryW(SYSTEM, MAX_PATH);

	if ((WHAT != NULL) && (wcscmp(WHAT, L"add") == 0))
		_snwprintf(
			LINE,
			1024,
			L"\"%ls\\rundll32.exe\" printui.dll,PrintUIEntry /il",
			SYSTEM
		);
	else if ((SWITCH == NULL) || (NAME == NULL) || (wcschr(NAME, L'"') != NULL))
		RESULT = FAIL_TEXT(ERR, ERR_SIZE, "Pick a printer");
	else
		_snwprintf(
			LINE,
			1024,
			L"\"%ls\\rundll32.exe\" printui.dll,PrintUIEntry %ls /n \"%ls\"",
			SYSTEM,
			SWITCH,
			NAME
		);

	LINE[1023] = L'\0';
	memset(&START, 0, sizeof(START));
	START.cb = sizeof(START);

	if (
		(RESULT == 0) &&
		!CreateProcessW(
			NULL, LINE, NULL, NULL, FALSE, 0, NULL, NULL, &START, &PROCESS
		)
	)
		RESULT =
			FAIL(ERR, ERR_SIZE, "Opening the printer window", GetLastError());
	else if (RESULT == 0)
	{
		CloseHandle(PROCESS.hThread);
		CloseHandle(PROCESS.hProcess);
		JSON_BOOL(REPLY, 1);
	}

	free(WHAT);
	free(NAME);
	return (RESULT);
}
/* ********************** [^] THIS USER'S PRINTERS [^] ********************** */

/* *************** [v] THIS PC'S PRINTERS (ADMINISTRATOR) [v] *************** */
/* A LOCAL PRINTER, OPENED TO CHANGE IT */
static HANDLE
	LOCALFUNCTION__OPEN_ADMIN(const WCHAR *NAME)
{
	PRINTER_DEFAULTSW	ACCESS;
	HANDLE				PRINTER;

	memset(&ACCESS, 0, sizeof(ACCESS));
	ACCESS.DesiredAccess = PRINTER_ALL_ACCESS;
	PRINTER = NULL;

	if (!OpenPrinterW((LPWSTR)NAME, &PRINTER, &ACCESS))
		return (NULL);

	return (PRINTER);
}

/* SHARES A PRINTER AS "share", OR STOPS SHARING IT (NO "share") */
static int
	CMD_PRINTERS_SHARE(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	PRINTER_INFO_2W	*INFO;
	HANDLE			PRINTER;
	WCHAR			*NAME;
	WCHAR			*SHARE;
	DWORD			NEEDED;
	DWORD			STATUS;

	NAME = ARG_WIDE(ARGS, "name");
	SHARE = ARG_WIDE(ARGS, "share");
	STATUS = ERROR_INVALID_PRINTER_NAME;
	INFO = NULL;
	PRINTER = NULL;

	if (NAME != NULL)
		PRINTER = LOCALFUNCTION__OPEN_ADMIN(NAME);

	if (PRINTER != NULL)
	{
		NEEDED = 0;
		GetPrinterW(PRINTER, 2, NULL, 0, &NEEDED);
		INFO = (PRINTER_INFO_2W *)malloc(NEEDED + 1);
		STATUS = ERROR_NOT_ENOUGH_MEMORY;

		if (
			(INFO != NULL) &&
			GetPrinterW(PRINTER, 2, (BYTE *)INFO, NEEDED, &NEEDED)
		)
		{
			INFO->pSecurityDescriptor = NULL; /* KEEP WHO MAY PRINT */

			if ((SHARE != NULL) && (SHARE[0] != L'\0'))
			{
				INFO->Attributes |= PRINTER_ATTRIBUTE_SHARED;
				INFO->pShareName = SHARE;
			}
			else
				INFO->Attributes &= ~(DWORD)PRINTER_ATTRIBUTE_SHARED;

			STATUS = ERROR_SUCCESS;

			if (!SetPrinterW(PRINTER, 2, (BYTE *)INFO, 0))
				STATUS = GetLastError();
		}

		ClosePrinter(PRINTER);
	}
	else if (NAME != NULL)
		STATUS = GetLastError();

	free(INFO);
	free(NAME);
	free(SHARE);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Sharing the printer", STATUS));

	JSON_BOOL(REPLY, 1);
	return (0);
}

static int
	CMD_PRINTERS_DELETE(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	HANDLE	PRINTER;
	WCHAR	*NAME;
	DWORD	STATUS;

	NAME = ARG_WIDE(ARGS, "name");
	STATUS = ERROR_INVALID_PRINTER_NAME;
	PRINTER = NULL;

	if (NAME != NULL)
		PRINTER = LOCALFUNCTION__OPEN_ADMIN(NAME);

	if (PRINTER != NULL)
	{
		STATUS = ERROR_SUCCESS;

		if (!DeletePrinter(PRINTER))
			STATUS = GetLastError();

		ClosePrinter(PRINTER);
	}
	else if (NAME != NULL)
		STATUS = GetLastError();

	free(NAME);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Removing the printer", STATUS));

	JSON_BOOL(REPLY, 1);
	return (0);
}

/* SETS (VALUE >= 0) OR DELETES (VALUE < 0) A DWORD UNDER HKLM */
static DWORD
	LOCALFUNCTION__MACHINE_SET(const WCHAR *PATH, const WCHAR *NAME, long VALUE)
{
	HKEY	KEY;
	DWORD	DATA;
	LONG	STATUS;

	STATUS = RegCreateKeyExW(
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
		return ((DWORD)STATUS);

	DATA = (DWORD)VALUE;

	if (VALUE >= 0)
		STATUS = RegSetValueExW(
			KEY,
			NAME,
			0,
			REG_DWORD,
			(BYTE *)&DATA,
			sizeof(DATA)
		);
	else
	{
		STATUS = RegDeleteValueW(KEY, NAME);

		if (STATUS == ERROR_FILE_NOT_FOUND)
			STATUS = ERROR_SUCCESS;
	}

	RegCloseKey(KEY);
	return ((DWORD)STATUS);
}

/* WAITS UNTIL A SERVICE IS IN STATE, AT MOST 20 SECONDS */
static int
	LOCALFUNCTION__SERVICE_WAIT(SC_HANDLE SERVICE, DWORD STATE)
{
	SERVICE_STATUS	STATUS;
	int				TRIES;

	for (TRIES = 0; TRIES < 80; TRIES++)
	{
		if (!QueryServiceStatus(SERVICE, &STATUS))
			return (0);

		if (STATUS.dwCurrentState == STATE)
			return (1);

		Sleep(250);
	}

	return (0);
}

/* THE PRINT SPOOLER READS ITS RPC SETTINGS WHEN IT STARTS */
static DWORD
	LOCALFUNCTION__SPOOLER_RESTART(void)
{
	SC_HANDLE		MANAGER;
	SC_HANDLE		SERVICE;
	SERVICE_STATUS	STATUS;
	DWORD			RESULT;

	MANAGER = OpenSCManagerW(NULL, NULL, SC_MANAGER_CONNECT);

	if (MANAGER == NULL)
		return (GetLastError());

	SERVICE = OpenServiceW(
		MANAGER,
		L"Spooler",
		SERVICE_STOP | SERVICE_START | SERVICE_QUERY_STATUS
	);
	RESULT = ERROR_SUCCESS;

	if (SERVICE == NULL)
		RESULT = GetLastError();
	else
	{
		if (ControlService(SERVICE, SERVICE_CONTROL_STOP, &STATUS))
			LOCALFUNCTION__SERVICE_WAIT(SERVICE, SERVICE_STOPPED);

		if (
			!StartServiceW(SERVICE, 0, NULL) &&
			(GetLastError() != ERROR_SERVICE_ALREADY_RUNNING)
		)
			RESULT = GetLastError();
		else
			LOCALFUNCTION__SERVICE_WAIT(SERVICE, SERVICE_RUNNING);

		CloseServiceHandle(SERVICE);
	}

	CloseServiceHandle(MANAGER);
	return (RESULT);
}

/*
# "File and Printer Sharing" ON (FOR THE NETWORKS IN USE NOW, PRIVATE AND
# DOMAIN) OR OFF, AND THE LPD RULE (TCP 515 FROM THE LOCAL SUBNET ONLY)
*/
static DWORD
	LOCALFUNCTION__FIREWALL_SET(int SHARING, int LPD)
{
	INetFwPolicy2	*POLICY;
	INetFwRules		*RULES;
	INetFwRule		*RULE;
	LONG			PROFILES;
	BSTR			TEXT;
	HRESULT			RESULT;
	VARIANT_BOOL	ON;

	ON = VARIANT_FALSE;

	if (SHARING > 0)
		ON = VARIANT_TRUE;

	POLICY = LOCALFUNCTION__FIREWALL();

	if (POLICY == NULL)
		return (ERROR_SERVICE_NOT_ACTIVE);

	PROFILES = 0;
	POLICY->lpVtbl->get_CurrentProfileTypes(POLICY, &PROFILES);
	TEXT = SysAllocString(LOCALMACRO__FW_GROUP);
	RESULT = S_OK;

	if (SHARING >= 0)
		RESULT = POLICY->lpVtbl->EnableRuleGroup(
			POLICY,
			PROFILES | LOCALMACRO__FW_DOMAIN | LOCALMACRO__FW_PRIVATE,
			TEXT,
			ON
		);

	SysFreeString(TEXT);
	RULES = NULL;

	if (
		(LPD >= 0) &&
		SUCCEEDED(RESULT) &&
		SUCCEEDED(POLICY->lpVtbl->get_Rules(POLICY, &RULES))
	)
	{
		TEXT = SysAllocString(LOCALMACRO__FW_LPD);
		RULES->lpVtbl->Remove(RULES, TEXT);
		RULE = NULL;

		if (
			LPD &&
			SUCCEEDED(
				RESULT = CoCreateInstance(
					&G_CLSID_FW_RULE,
					NULL,
					CLSCTX_INPROC_SERVER,
					&G_IID_FW_RULE,
					(void **)&RULE
				)
			)
		)
		{
			RULE->lpVtbl->put_Name(RULE, TEXT);
			RULE->lpVtbl->put_Protocol(RULE, 6); /* TCP */
			SysFreeString(TEXT);
			TEXT = SysAllocString(L"515");
			RULE->lpVtbl->put_LocalPorts(RULE, TEXT);
			SysFreeString(TEXT);
			TEXT = SysAllocString(L"LocalSubnet");
			RULE->lpVtbl->put_RemoteAddresses(RULE, TEXT);
			RULE->lpVtbl->put_Direction(RULE, 1); /* IN */
			RULE->lpVtbl->put_Action(RULE, 1); /* ALLOW */
			RULE->lpVtbl->put_Profiles(RULE, 0X7FFFFFFF);
			RULE->lpVtbl->put_Enabled(RULE, VARIANT_TRUE);
			RESULT = RULES->lpVtbl->Add(RULES, RULE);
			RULE->lpVtbl->Release(RULE);
		}

		SysFreeString(TEXT);
		RULES->lpVtbl->Release(RULES);
	}

	POLICY->lpVtbl->Release(POLICY);

	if (FAILED(RESULT))
		return ((DWORD)RESULT);

	return (ERROR_SUCCESS);
}

/*
# THE LPD SERVICE IS A WINDOWS FEATURE: DISM ADDS OR REMOVES IT. A 32-BIT
# DISM CAN NOT CHANGE A 64-BIT WINDOWS, SO "Sysnative" FROM THE 32-BIT EXE
*/
static DWORD
	LOCALFUNCTION__LPD_FEATURE(int ON)
{
	STARTUPINFOW		START;
	PROCESS_INFORMATION	PROCESS;
	WCHAR				WINDOWS[MAX_PATH];
	WCHAR				LINE[1024];
	const WCHAR			*FOLDER;
	DWORD				CODE;

	GetWindowsDirectoryW(WINDOWS, MAX_PATH);
	FOLDER = L"System32";

	if (LOCALFUNCTION__IS_WOW64())
		FOLDER = L"Sysnative";

	if (ON)
		_snwprintf(
			LINE,
			1024,
			L"\"%ls\\%ls\\dism.exe\" /online /norestart "
			L"/enable-feature /featurename:Printing-Foundation-Features "
			L"/featurename:Printing-Foundation-LPDPrintService",
			WINDOWS,
			FOLDER
		);
	else
		_snwprintf(
			LINE,
			1024,
			L"\"%ls\\%ls\\dism.exe\" /online /norestart "
			L"/disable-feature "
			L"/featurename:Printing-Foundation-LPDPrintService",
			WINDOWS,
			FOLDER
		);

	LINE[1023] = L'\0';
	memset(&START, 0, sizeof(START));
	START.cb = sizeof(START);
	START.dwFlags = STARTF_USESHOWWINDOW;
	START.wShowWindow = SW_HIDE;

	if (
		!CreateProcessW(
			NULL,
			LINE,
			NULL,
			NULL,
			FALSE,
			CREATE_NO_WINDOW,
			NULL,
			NULL,
			&START,
			&PROCESS
		)
	)
		return (GetLastError());

	WaitForSingleObject(PROCESS.hProcess, 10 * 60 * 1000);
	CODE = 1;
	GetExitCodeProcess(PROCESS.hProcess, &CODE);
	CloseHandle(PROCESS.hThread);
	CloseHandle(PROCESS.hProcess);

	if ((CODE == 0) || (CODE == ERROR_SUCCESS_REBOOT_REQUIRED))
		return (ERROR_SUCCESS);

	return (CODE);
}

/* ON (A BOOL ARGUMENT THAT IS TRUE) OR OFF */
static long
	LOCALFUNCTION__ARG_PICK(wv_value *ARGS, const char *NAME, long ON, long OFF)
{
	if (ARG_BOOL(ARGS, NAME, 0))
		return (ON);

	return (OFF);
}

/* 1 OR 0 FOR A BOOL ARGUMENT, -1 WHEN IT IS NOT GIVEN (LEAVE IT AS IT IS) */
static int
	LOCALFUNCTION__ARG_TRI(wv_value *ARGS, const char *NAME)
{
	if (!ARG_HAS(ARGS, NAME))
		return (-1);

	return (ARG_BOOL(ARGS, NAME, 0) != 0);
}

/*
# THE HOST FIXES, EACH ONLY WHEN IT IS IN ARGS: true TURNS IT ON, false PUTS
# WINDOWS' DEFAULT BACK. THE SPOOLER STARTS AGAIN WHEN ITS SETTINGS CHANGED.
# ANSWERS THE FIXES AS THEY ARE AFTERWARDS.
*/
static int
	CMD_PRINTERS_FIX(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	DWORD	STATUS;
	int		SPOOLER;
	int		LPD;
	HRESULT	COM;

	STATUS = ERROR_SUCCESS;
	SPOOLER = 0;

	if (ARG_HAS(ARGS, "remote_rpc"))
	{
		STATUS = LOCALFUNCTION__MACHINE_SET(
			LOCALMACRO__POLICY,
			L"RegisterSpoolerRemoteRpcEndPoint",
			LOCALFUNCTION__ARG_PICK(ARGS, "remote_rpc", 1, -1)
		);
		SPOOLER = 1;
	}

	if ((STATUS == ERROR_SUCCESS) && ARG_HAS(ARGS, "named_pipes"))
	{
		/* 7: LISTEN ON NAMED PIPES AND TCP ("RpcOverNamedPipesAndTcp") */
		STATUS = LOCALFUNCTION__MACHINE_SET(
			LOCALMACRO__POLICY_RPC,
			L"RpcProtocols",
			LOCALFUNCTION__ARG_PICK(ARGS, "named_pipes", 7, -1)
		);
		SPOOLER = 1;
	}

	if ((STATUS == ERROR_SUCCESS) && ARG_HAS(ARGS, "privacy"))
	{
		STATUS = LOCALFUNCTION__MACHINE_SET(
			LOCALMACRO__PRINT,
			L"RpcAuthnLevelPrivacyEnabled",
			LOCALFUNCTION__ARG_PICK(ARGS, "privacy", 0, -1)
		);
		SPOOLER = 1;
	}

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Changing the print settings", STATUS));

	LPD = (LOCALFUNCTION__SERVICE_STATE(LOCALMACRO__LPD_SERVICE) != 0);

	if (ARG_HAS(ARGS, "lpd") && (ARG_BOOL(ARGS, "lpd", 0) != LPD))
	{
		STATUS = LOCALFUNCTION__LPD_FEATURE(ARG_BOOL(ARGS, "lpd", 0));

		if (STATUS != ERROR_SUCCESS)
			return (FAIL(ERR, ERR_SIZE, "Changing the LPD service", STATUS));
	}

	COM = CoInitializeEx(NULL, COINIT_MULTITHREADED);

	if (ARG_HAS(ARGS, "firewall") || ARG_HAS(ARGS, "lpd"))
	{
		STATUS = LOCALFUNCTION__FIREWALL_SET(
			LOCALFUNCTION__ARG_TRI(ARGS, "firewall"),
			LOCALFUNCTION__ARG_TRI(ARGS, "lpd")
		);
	}

	if ((STATUS == ERROR_SUCCESS) && SPOOLER)
		STATUS = LOCALFUNCTION__SPOOLER_RESTART();

	if (STATUS == ERROR_SUCCESS)
		LOCALFUNCTION__FIXES_JSON(REPLY);

	if (SUCCEEDED(COM))
		CoUninitialize();

	if (STATUS != ERROR_SUCCESS)
		return (
			FAIL(ERR, ERR_SIZE, "Changing the firewall or the spooler", STATUS)
		);

	return (0);
}

/* ADDS A PORT THROUGH ITS PORT MONITOR (",XcvMonitor <MONITOR>") */
static DWORD
	LOCALFUNCTION__ADD_PORT(const WCHAR *MONITOR, const BYTE *DATA, DWORD SIZE)
{
	PRINTER_DEFAULTSW	ACCESS;
	HANDLE				XCV;
	WCHAR				NAME[128];
	DWORD				NEEDED;
	DWORD				STATUS;

	_snwprintf(NAME, 128, L",XcvMonitor %ls", MONITOR);
	NAME[127] = L'\0';
	memset(&ACCESS, 0, sizeof(ACCESS));
	ACCESS.DesiredAccess = SERVER_ACCESS_ADMINISTER;
	XCV = NULL;

	if (!OpenPrinterW(NAME, &XCV, &ACCESS))
		return (GetLastError());

	STATUS = ERROR_SUCCESS;

	if (
		!XcvDataW(XCV, L"AddPort", (PBYTE)DATA, SIZE, NULL, 0, &NEEDED, &STATUS)
	)
		STATUS = GetLastError();

	ClosePrinter(XCV);

	if (STATUS == ERROR_ALREADY_EXISTS)
		STATUS = ERROR_SUCCESS; /* THE SAME PORT, FROM AN EARLIER PRINTER */

	return (STATUS);
}

/*
# A PRINTER OF THIS PC WITH ITS OWN DRIVER. "how": "share" PRINTS TO THE
# HOST'S SHARE (A LOCAL PORT NAMED \\HOST\QUEUE, LIKE A FILE; THE HOST'S
# DRIVER AND RPC ARE NOT USED), "lpr" TO THE HOST'S LPD SERVICE.
*/
static int
	CMD_PRINTERS_ADD(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	PRINTER_INFO_2W	INFO;
	S_PORT_DATA_1	LPR;
	WCHAR			*NAME;
	WCHAR			*DRIVER;
	WCHAR			*HOW;
	WCHAR			*HOST;
	WCHAR			*QUEUE;
	WCHAR			PORT[300];
	HANDLE			PRINTER;
	DWORD			STATUS;

	NAME = ARG_WIDE(ARGS, "name");
	DRIVER = ARG_WIDE(ARGS, "driver");
	HOW = ARG_WIDE(ARGS, "how");
	HOST = ARG_WIDE(ARGS, "host");
	QUEUE = ARG_WIDE(ARGS, "queue");
	STATUS = ERROR_INVALID_PARAMETER;

	if (
		(NAME != NULL) &&
		(DRIVER != NULL) &&
		(HOW != NULL) &&
		(HOST != NULL) &&
		(QUEUE != NULL) &&
		(NAME[0] != L'\0') &&
		(DRIVER[0] != L'\0')
	)
	{
		if (wcscmp(HOW, L"lpr") == 0)
		{
			memset(&LPR, 0, sizeof(LPR));
			_snwprintf(LPR.PORT_NAME, 63, L"LPR_%ls_%ls", HOST, QUEUE);
			LPR.VERSION = 1;
			LPR.PROTOCOL = LOCALMACRO__LPR_TYPE;
			LPR.SIZE = sizeof(LPR);
			_snwprintf(LPR.HOST_ADDRESS, 48, L"%ls", HOST);
			_snwprintf(LPR.SNMP_COMMUNITY, 32, L"public");
			_snwprintf(LPR.QUEUE, 32, L"%ls", QUEUE);
			LPR.PORT_NUMBER = LOCALMACRO__LPD_PORT;
			LPR.SNMP_DEVICE_INDEX = 1;
			_snwprintf(PORT, 300, L"%ls", LPR.PORT_NAME);
			STATUS = LOCALFUNCTION__ADD_PORT(
				L"Standard TCP/IP Port",
				(BYTE *)&LPR,
				sizeof(LPR)
			);
		}
		else
		{
			_snwprintf(PORT, 300, L"\\\\%ls\\%ls", HOST, QUEUE);
			PORT[299] = L'\0';
			STATUS = LOCALFUNCTION__ADD_PORT(
				L"Local Port",
				(BYTE *)PORT,
				(DWORD)((wcslen(PORT) + 1) * sizeof(WCHAR))
			);
		}
	}

	if (STATUS == ERROR_SUCCESS)
	{
		memset(&INFO, 0, sizeof(INFO));
		INFO.pPrinterName = NAME;
		INFO.pPortName = PORT;
		INFO.pDriverName = DRIVER;
		INFO.pPrintProcessor = L"winprint";
		INFO.pDatatype = L"RAW";
		INFO.Attributes = PRINTER_ATTRIBUTE_LOCAL;
		PRINTER = AddPrinterW(NULL, 2, (BYTE *)&INFO);

		if (PRINTER == NULL)
			STATUS = GetLastError();
		else
			ClosePrinter(PRINTER);
	}

	free(NAME);
	free(DRIVER);
	free(HOW);
	free(HOST);
	free(QUEUE);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Adding the printer", STATUS));

	JSON_BOOL(REPLY, 1);
	return (0);
}

/*
# INSTALLS A DRIVER FROM A FOLDER: ITS .inf GOES INTO WINDOWS' DRIVER STORE,
# THEN THE MODEL NAMED "driver" IS INSTALLED FROM IT
*/
static int
	CMD_PRINTERS_DRIVER(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	HMODULE				SPOOL;
	T_UPLOAD_DRIVER		UPLOAD;
	T_INSTALL_DRIVER	INSTALL;
	WCHAR				*INF;
	WCHAR				*DRIVER;
	WCHAR				STORED[MAX_PATH];
	ULONG				SIZE;
	HRESULT				RESULT;

	SPOOL = LoadLibraryW(L"winspool.drv");
	UPLOAD = NULL;
	INSTALL = NULL;

	if (SPOOL != NULL)
	{
		UPLOAD = (T_UPLOAD_DRIVER)(void *)
			GetProcAddress(SPOOL, "UploadPrinterDriverPackageW");
		INSTALL = (T_INSTALL_DRIVER)(void *)
			GetProcAddress(SPOOL, "InstallPrinterDriverFromPackageW");
	}

	INF = ARG_WIDE(ARGS, "inf");
	DRIVER = ARG_WIDE(ARGS, "driver");
	RESULT = E_INVALIDARG;

	if ((UPLOAD == NULL) || (INSTALL == NULL))
		RESULT = HRESULT_FROM_WIN32(ERROR_CALL_NOT_IMPLEMENTED);
	else if ((INF != NULL) && (DRIVER != NULL) && (DRIVER[0] != L'\0'))
	{
		SIZE = MAX_PATH;
		RESULT = UPLOAD(
			NULL,
			INF,
			NULL,
			0X00000001 | 0X00000002,
			NULL,
			STORED,
			&SIZE
		); /* UPDP_SILENT_UPLOAD | UPDP_UPLOAD_ALWAYS */

		if (SUCCEEDED(RESULT))
			RESULT = INSTALL(NULL, STORED, DRIVER, NULL, 0);
	}

	free(INF);
	free(DRIVER);

	if (SPOOL != NULL)
		FreeLibrary(SPOOL);

	if (FAILED(RESULT))
		return (FAIL(ERR, ERR_SIZE, "Installing the driver", (DWORD)RESULT));

	JSON_BOOL(REPLY, 1);
	return (0);
}
/* *************** [^] THIS PC'S PRINTERS (ADMINISTRATOR) [^] *************** */

#endif /* !PRINTERS_H */
