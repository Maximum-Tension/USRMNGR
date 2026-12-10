/******************************************************************************\
# H - NETWORK                                    #       Maximum Tension       #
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
|*|                                 NETWORK                                  |*|
|*|__________________________________________________________________________|*|
|*|             ________                                                     |*|
|*| BOTH WAYS OF WINDOWS FILE SHARING. "here." COMMANDS RUN IN THE WINDOW'S  |*|
|*| OWN PROCESS, BECAUSE WINDOWS KEEPS CONNECTIONS AND SAVED PASSWORDS PER   |*|
|*| SIGN-IN: THE SERVERS THIS PC IS CONNECTED TO (LIKE "net use"), AS WHICH  |*|
|*| USER, DISCONNECTING THEM, SIGNING OUT OF A SERVER (ALL ITS CONNECTIONS   |*|
|*| AND ITS SAVED PASSWORD) AND CONNECTING AS SOMEONE ELSE. THE OTHER        |*|
|*| COMMANDS NEED THE ADMINISTRATOR HELPER: THE COMPUTERS CONNECTED TO THIS  |*|
|*| PC, WITH THEIR NAME, MAC ADDRESS, USER AND OPEN FILES, AND DISCONNECTING |*|
|*| THEM.                                                                    |*|
|*|__________________________________________________________________________|*|
|*'..........................................................................'*|
|* :                                                                        : *|
|* :  v [PAGE (JAVASCRIPT)]                                                 : *|
|* : 1|                                                                     : *|
|* : 2| await usrmngr.call("here.uses.list", {});                           : *|
|* : 3| await usrmngr.call("here.uses.delete", { name: "\\\\SERVER\\Data"   : *|
|* : 4| await usrmngr.call("here.server.signout", { server: "SERVER" });    : *|
|* : 5| await usrmngr.call("here.uses.connect", { remote: "\\\\SERVER\\Dat  : *|
|* : 6|     user: "SERVER\\ali", password: "...", save: true });            : *|
|* : 7| await usrmngr.call("here.credentials.delete", { target: "SERVER" }  : *|
|* : 8| await usrmngr.call("sessions.list", {});                            : *|
|* : 9| await usrmngr.call("sessions.disconnect", { computer: "\\\\10.0.0.  : *|
|* :10|     user: "ali" });                                                 : *|
|* :11| await usrmngr.call("files.close", { id: 1234 });                    : *|
|* :12|                                                                     : *|
|* :                                                                        : *|
|* '........................................................................' *|
\******************************************************************************/

#ifndef NETWORK_H
#define NETWORK_H 202611 /* VERSION */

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
 * static WCHAR				*ARG_WIDE(wv_value *, const char *);
 * static int				ARG_BOOL(wv_value *, const char *, int);
 * static long				ARG_INT(wv_value *, const char *, long);
 * static int				PROCESS_IS_ELEVATED(void);
 * static const WCHAR		*WTEXT_OR(const WCHAR *, const WCHAR *);
 */
#include <winsock2.h>
/******* """"""""""""
 * SOCKET	socket(int, int, int);
 * int		sendto(
 * 	SOCKET, const char *, int, int, const struct sockaddr *, int
 * );
 * int		recvfrom(SOCKET, char *, int, int, struct sockaddr *, int *);
 * int		select(int, fd_set *, fd_set *, fd_set *, const struct timeval *);
 */
#include <ws2tcpip.h>
/******* """"""""""""
 * struct hostent	*gethostbyaddr(const char *, int, int);
 */
#include <iphlpapi.h>
/******* """"""""""""
 * DWORD	SendARP(IPAddr, IPAddr, PVOID, PULONG);
 */
#include <lm.h>
/******* """"""
 * NET_API_STATUS	NetUseEnum(
 * 	LMSTR, DWORD, LPBYTE *, DWORD, LPDWORD, LPDWORD, LPDWORD
 * );
 * NET_API_STATUS	NetUseAdd(LMSTR, DWORD, LPBYTE, LPDWORD);
 * NET_API_STATUS	NetUseDel(LMSTR, LMSTR, DWORD);
 * NET_API_STATUS	NetSessionEnum(
 * 	LMSTR, LMSTR, LMSTR, DWORD, LPBYTE *, DWORD, LPDWORD, LPDWORD, LPDWORD
 * );
 * NET_API_STATUS	NetSessionDel(LMSTR, LMSTR, LMSTR);
 * NET_API_STATUS	NetFileEnum(
 * 	LMSTR, LMSTR, LMSTR, DWORD, LPBYTE *, DWORD, LPDWORD, LPDWORD, PDWORD_PTR
 * );
 * NET_API_STATUS	NetFileClose(LMSTR, DWORD);
 */
#include <wincred.h>
/******* """""""""""
 * BOOL	CredEnumerateW(LPCWSTR, DWORD, DWORD *, PCREDENTIALW **);
 * BOOL	CredWriteW(PCREDENTIALW, DWORD);
 * BOOL	CredDeleteW(LPCWSTR, DWORD, DWORD);
 * VOID	CredFree(PVOID);
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* ***************************** [v] NAMES [v] ****************************** */
#define LOCALMACRO__NBSTAT_PORT 137
#define LOCALMACRO__NBSTAT_WAIT 700 /* MS FOR ALL ANSWERS TOGETHER */
#define LOCALMACRO__HOSTS_MAX 64

/* "\\SERVER\Share" -> "SERVER" (CASE IS KEPT: COMPARED WITHOUT CASE) */
static void
	LOCALFUNCTION__SERVER_OF(const WCHAR *REMOTE, WCHAR *SERVER, size_t SIZE)
{
	size_t	AT;

	SERVER[0] = L'\0';

	if (REMOTE == NULL)
		return ;

	while (*REMOTE == L'\\')
		REMOTE++;

	for (AT = 0;
		 (REMOTE[AT] != L'\0') && (REMOTE[AT] != L'\\') && (AT + 1 < SIZE);
		 AT++)
		SERVER[AT] = REMOTE[AT];

	SERVER[AT] = L'\0';
}

/*
# THE NETBIOS NAME QUERY ("nbtstat -A"): ONE PACKET TO UDP 137 OF EVERY
# ADDRESS, THEN THE ANSWERS FOR A MOMENT. EACH ANSWER HAS THE COMPUTER'S
# NAME AND ITS MAC ADDRESS, EVEN THROUGH A ROUTER.
*/
typedef struct S_HOST
{
	char			ADDRESS[64]; /* AS NetSessionEnum GAVE IT, NO "\\" */
	unsigned long	IPV4; /* 0 = NOT AN IPV4 ADDRESS */
	char			NAME[64];
	char			MAC[24];
}	S_HOST;

static void
	LOCALFUNCTION__NBSTAT_PACKET(unsigned char *PACKET, unsigned short ID)
{
	int	INDEX;

	memset(PACKET, 0, 50);
	PACKET[0] = (unsigned char)(ID >> 8);
	PACKET[1] = (unsigned char)ID;
	PACKET[5] = 1; /* ONE QUESTION */
	PACKET[12] = 32;
	/* THE NAME "*" PADDED WITH ZEROS, EACH HALF BYTE AS 'A' + VALUE */
	PACKET[13] = 'C';
	PACKET[14] = 'K';

	for (INDEX = 15; INDEX < 45; INDEX++)
		PACKET[INDEX] = 'A';

	PACKET[46] = 0;
	PACKET[47] = 0X21; /* NBSTAT */
	PACKET[48] = 0;
	PACKET[49] = 1; /* IN */
}

/* THE ANSWER: THE FIRST UNIQUE NAME OF TYPE 00 (THE COMPUTER), THEN THE MAC */
static void
	LOCALFUNCTION__NBSTAT_READ(
		const unsigned char *DATA,
		int SIZE,
		S_HOST *HOST
	)
{
	int	AT;
	int	COUNT;
	int	INDEX;
	int	END;

	AT = 12;

	while ((AT < SIZE) && (DATA[AT] != 0) && (DATA[AT] < 0XC0))
		AT += DATA[AT] + 1;

	if ((AT < SIZE) && (DATA[AT] >= 0XC0))
		AT += 2;
	else
		AT += 1;

	AT += 10; /* TYPE, CLASS, TTL, LENGTH */

	if (AT >= SIZE)
		return ;

	COUNT = DATA[AT++];

	for (INDEX = 0; (INDEX < COUNT) && (AT + 18 <= SIZE); INDEX++, AT += 18)
	{
		if (
			(HOST->NAME[0] != '\0') ||
			(DATA[AT + 15] != 0) ||
			(DATA[AT + 16] & 0X80)
		)
			continue ;

		memcpy(HOST->NAME, DATA + AT, 15);
		HOST->NAME[15] = '\0';
		END = 14;

		while ((END >= 0) && (HOST->NAME[END] == ' '))
			HOST->NAME[END--] = '\0';
	}

	AT = 12;

	while ((AT < SIZE) && (DATA[AT] != 0) && (DATA[AT] < 0XC0))
		AT += DATA[AT] + 1;

	AT += ((AT < SIZE) && (DATA[AT] >= 0XC0)) + 1 + 10;
	AT += 1 + COUNT * 18;
	END = 0; /* ANY BYTE OF THE MAC: ALL ZERO MEANS NONE */

	for (INDEX = 0; (INDEX < 6) && (AT + INDEX < SIZE); INDEX++)
		END |= DATA[AT + INDEX];

	if ((AT + 6 <= SIZE) && (HOST->MAC[0] == '\0') && (END != 0))
		snprintf(
			HOST->MAC,
			sizeof(HOST->MAC),
			"%02X-%02X-%02X-%02X-%02X-%02X",
			DATA[AT],
			DATA[AT + 1],
			DATA[AT + 2],
			DATA[AT + 3],
			DATA[AT + 4],
			DATA[AT + 5]
		);
}

static void
	LOCALFUNCTION__NBSTAT_ALL(S_HOST *HOSTS, int COUNT)
{
	SOCKET				SOCK;
	struct sockaddr_in	TO;
	struct sockaddr_in	FROM;
	unsigned char		PACKET[50];
	unsigned char		ANSWER[1024];
	fd_set				READY;
	struct timeval		WAIT;
	DWORD				START;
	int					FROM_SIZE;
	int					SIZE;
	int					INDEX;

	SOCK = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

	if (SOCK == INVALID_SOCKET)
		return ;

	memset(&TO, 0, sizeof(TO));
	TO.sin_family = AF_INET;
	TO.sin_port = htons(LOCALMACRO__NBSTAT_PORT);

	for (INDEX = 0; INDEX < COUNT; INDEX++)
	{
		if (HOSTS[INDEX].IPV4 == 0)
			continue ;

		TO.sin_addr.s_addr = HOSTS[INDEX].IPV4;
		LOCALFUNCTION__NBSTAT_PACKET(PACKET, (unsigned short)(0X5500 + INDEX));
		sendto(
			SOCK,
			(const char *)PACKET,
			sizeof(PACKET),
			0,
			(struct sockaddr *)&TO,
			sizeof(TO)
		);
	}

	START = GetTickCount();

	while (GetTickCount() - START < LOCALMACRO__NBSTAT_WAIT)
	{
		FD_ZERO(&READY);
		FD_SET(SOCK, &READY);
		WAIT.tv_sec = 0;
		WAIT.tv_usec = 100000;

		if (select(0, &READY, NULL, NULL, &WAIT) <= 0)
			continue ;

		FROM_SIZE = sizeof(FROM);
		SIZE = recvfrom(
			SOCK,
			(char *)ANSWER,
			sizeof(ANSWER),
			0,
			(struct sockaddr *)&FROM,
			&FROM_SIZE
		);

		for (INDEX = 0; (SIZE > 56) && (INDEX < COUNT); INDEX++)
			if (HOSTS[INDEX].IPV4 == FROM.sin_addr.s_addr)
				LOCALFUNCTION__NBSTAT_READ(ANSWER, SIZE, &HOSTS[INDEX]);
	}

	closesocket(SOCK);
}

/* WHAT NETBIOS DID NOT ANSWER: THE NAME FROM DNS, THE MAC FROM ARP */
static void
	LOCALFUNCTION__HOST_FALLBACK(S_HOST *HOST)
{
	struct sockaddr_in	ADDRESS;
	unsigned char		MAC[8];
	ULONG				MAC_SIZE;
	struct hostent		*FOUND;

	if (HOST->IPV4 == 0)
		return ;

	memset(&ADDRESS, 0, sizeof(ADDRESS));
	ADDRESS.sin_family = AF_INET;
	ADDRESS.sin_addr.s_addr = HOST->IPV4;

	/* gethostbyaddr, NOT getnameinfo: THAT ONE CAME WITH XP */
	if (HOST->NAME[0] == '\0')
	{
		FOUND = gethostbyaddr((const char *)&ADDRESS.sin_addr, 4, AF_INET);

		if ((FOUND != NULL) && (FOUND->h_name != NULL))
			snprintf(HOST->NAME, sizeof(HOST->NAME), "%s", FOUND->h_name);
	}

	MAC_SIZE = sizeof(MAC);

	if (
		(HOST->MAC[0] == '\0') &&
		(SendARP(HOST->IPV4, 0, MAC, &MAC_SIZE) == NO_ERROR) &&
		(MAC_SIZE >= 6)
	)
		snprintf(
			HOST->MAC,
			sizeof(HOST->MAC),
			"%02X-%02X-%02X-%02X-%02X-%02X",
			MAC[0],
			MAC[1],
			MAC[2],
			MAC[3],
			MAC[4],
			MAC[5]
		);
}
/* ***************************** [^] NAMES [^] ****************************** */

/* ********************* [v] THIS PC'S CONNECTIONS [v] ********************** */
/*
# WINDOWS' SAVED PASSWORDS (Cred*, XP AND LATER), LOOKED UP AT RUN TIME SO
# THE EXE STILL STARTS ON WINDOWS 2000: THERE THE LIST IS EMPTY AND SAVING
# ONE SAYS IT IS NOT THERE (ERROR_CALL_NOT_IMPLEMENTED).
*/
typedef BOOL(WINAPI
				 *T_CRED_ENUMERATE)(LPCWSTR, DWORD, DWORD *, PCREDENTIALW **);
typedef BOOL (WINAPI *T_CRED_WRITE)(PCREDENTIALW, DWORD);
typedef BOOL (WINAPI *T_CRED_REMOVE)(LPCWSTR, DWORD, DWORD);
typedef VOID (WINAPI *T_CRED_FREE)(PVOID);

typedef struct S_CRED
{
	int					LOADED;
	T_CRED_ENUMERATE	ENUMERATE;
	T_CRED_WRITE		WRITE;
	T_CRED_REMOVE		REMOVE;
	T_CRED_FREE			FREE;
}	S_CRED;

static S_CRED	G_CRED;

/* 1 = WINDOWS HAS SAVED PASSWORDS */
static int
	LOCALFUNCTION__CRED_LOAD(void)
{
	HMODULE	ADVAPI;

	if (!G_CRED.LOADED)
	{
		G_CRED.LOADED = 1;
		ADVAPI = GetModuleHandleW(L"advapi32.dll");

		if (ADVAPI != NULL)
		{
			G_CRED.ENUMERATE = (T_CRED_ENUMERATE)(void *)
				GetProcAddress(ADVAPI, "CredEnumerateW");
			G_CRED.WRITE =
				(T_CRED_WRITE)(void *)GetProcAddress(ADVAPI, "CredWriteW");
			G_CRED.REMOVE =
				(T_CRED_REMOVE)(void *)GetProcAddress(ADVAPI, "CredDeleteW");
			G_CRED.FREE =
				(T_CRED_FREE)(void *)GetProcAddress(ADVAPI, "CredFree");
		}
	}

	return (
		(G_CRED.ENUMERATE != NULL) && (G_CRED.WRITE != NULL) &&
		(G_CRED.REMOVE != NULL) && (G_CRED.FREE != NULL)
	);
}

/*
# THE DRIVE LETTERS THAT ARE TAKEN, AS BITS (A = 1): DISKS AND DRIVES OF
# THIS USER (GetLogicalDrives), CONNECTIONS (USES) AND THE REMEMBERED ONES
# THAT ARE NOT CONNECTED NOW (HKCU\Network\Z): WINDOWS PUTS THOSE BACK AT
# THE NEXT SIGN-IN, SO THEIR LETTER IS NOT FREE EITHER.
*/
static DWORD
	LOCALFUNCTION__DRIVES_TAKEN(const USE_INFO_2 *USES, DWORD COUNT)
{
	DWORD	TAKEN;
	DWORD	INDEX;
	DWORD	SIZE;
	HKEY	KEY;
	WCHAR	NAME[16];
	WCHAR	LETTER;

	TAKEN = GetLogicalDrives();

	for (INDEX = 0; INDEX < COUNT; INDEX++)
	{
		if (
			(USES[INDEX].ui2_local == NULL) ||
			(USES[INDEX].ui2_local[0] == L'\0') ||
			(USES[INDEX].ui2_local[1] != L':')
		)
			continue ;

		LETTER = (WCHAR)towupper(USES[INDEX].ui2_local[0]);

		if ((LETTER >= L'A') && (LETTER <= L'Z'))
			TAKEN |= 1UL << (LETTER - L'A');
	}

	if (
		RegOpenKeyExW(
			HKEY_CURRENT_USER, L"Network", 0, KEY_READ, &KEY
		) != ERROR_SUCCESS
	)
		return (TAKEN);

	for (INDEX = 0;; INDEX++)
	{
		SIZE = 16;

		if (
			RegEnumKeyExW(
				KEY, INDEX, NAME, &SIZE, NULL, NULL, NULL, NULL
			) != ERROR_SUCCESS
		)
			break ;

		LETTER = (WCHAR)towupper(NAME[0]);

		if ((SIZE == 1) && (LETTER >= L'A') && (LETTER <= L'Z'))
			TAKEN |= 1UL << (LETTER - L'A');
	}

	RegCloseKey(KEY);
	return (TAKEN);
}

/*
# {"uses":[{local, remote, server, status, user}], "saved":[{target, user}],
# "drives":["C:", ...] (TAKEN), "elevated"}. "elevated": THIS WINDOW RUNS AS ADMINISTRATOR, SO THESE ARE
# NOT THE CONNECTIONS EXPLORER SEES.
*/
static int
	CMD_HERE_USES_LIST(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	USE_INFO_2		*USES;
	PCREDENTIALW	*SAVED;
	DWORD			READ;
	DWORD			TOTAL;
	DWORD			RESUME;
	DWORD			INDEX;
	NET_API_STATUS	STATUS;
	WCHAR			SERVER[256];
	WCHAR			USER[300];
	DWORD			TAKEN;
	char			DRIVE[4];

	(void)ARGS;
	USES = NULL;
	RESUME = 0;
	STATUS = NetUseEnum(
		NULL,
		2,
		(LPBYTE *)&USES,
		MAX_PREFERRED_LENGTH,
		&READ,
		&TOTAL,
		&RESUME
	);

	if ((STATUS != NERR_Success) && (STATUS != ERROR_MORE_DATA))
		return (FAIL(ERR, ERR_SIZE, "Reading the connections", STATUS));

	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "elevated");
	JSON_BOOL(REPLY, PROCESS_IS_ELEVATED());
	JSON_KEY(REPLY, "uses");
	JSON_ARRAY_BEGIN(REPLY);

	for (INDEX = 0; INDEX < READ; INDEX++)
	{
		LOCALFUNCTION__SERVER_OF(USES[INDEX].ui2_remote, SERVER, 256);
		USER[0] = L'\0';

		if (
			(USES[INDEX].ui2_domainname != NULL) &&
			(USES[INDEX].ui2_domainname[0] != L'\0')
		)
			_snwprintf(
				USER,
				300,
				L"%ls\\%ls",
				USES[INDEX].ui2_domainname,
				WTEXT_OR(USES[INDEX].ui2_username, L"")
			);
		else
			_snwprintf(
				USER,
				300,
				L"%ls",
				WTEXT_OR(USES[INDEX].ui2_username, L"")
			);

		USER[299] = L'\0';
		JSON_OBJECT_BEGIN(REPLY);
		JSON_KEY(REPLY, "local");
		JSON_WSTRING(REPLY, WTEXT_OR(USES[INDEX].ui2_local, L""));
		JSON_KEY(REPLY, "remote");
		JSON_WSTRING(REPLY, WTEXT_OR(USES[INDEX].ui2_remote, L""));
		JSON_KEY(REPLY, "server");
		JSON_WSTRING(REPLY, SERVER);
		JSON_KEY(REPLY, "status");
		JSON_INT(REPLY, (long long)USES[INDEX].ui2_status);
		JSON_KEY(REPLY, "kind");
		JSON_INT(REPLY, (long long)USES[INDEX].ui2_asg_type);
		JSON_KEY(REPLY, "user");
		JSON_WSTRING(REPLY, USER);
		JSON_OBJECT_END(REPLY);
	}

	JSON_ARRAY_END(REPLY);
	JSON_KEY(REPLY, "drives");
	JSON_ARRAY_BEGIN(REPLY);
	TAKEN = LOCALFUNCTION__DRIVES_TAKEN(USES, READ);

	for (INDEX = 0; INDEX < 26; INDEX++)
	{
		if (!(TAKEN & (1UL << INDEX)))
			continue ;

		DRIVE[0] = (char)('A' + INDEX);
		DRIVE[1] = ':';
		DRIVE[2] = '\0';
		JSON_STRING(REPLY, DRIVE);
	}

	JSON_ARRAY_END(REPLY);

	if (USES != NULL)
		NetApiBufferFree(USES);

	JSON_KEY(REPLY, "saved");
	JSON_ARRAY_BEGIN(REPLY);
	SAVED = NULL;

	if (LOCALFUNCTION__CRED_LOAD() && G_CRED.ENUMERATE(NULL, 0, &TOTAL, &SAVED))
	{
		for (INDEX = 0; INDEX < TOTAL; INDEX++)
		{
			if (SAVED[INDEX]->Type != CRED_TYPE_DOMAIN_PASSWORD)
				continue ;

			JSON_OBJECT_BEGIN(REPLY);
			JSON_KEY(REPLY, "target");
			JSON_WSTRING(REPLY, WTEXT_OR(SAVED[INDEX]->TargetName, L""));
			JSON_KEY(REPLY, "user");
			JSON_WSTRING(REPLY, WTEXT_OR(SAVED[INDEX]->UserName, L""));
			JSON_OBJECT_END(REPLY);
		}

		G_CRED.FREE(SAVED);
	}

	JSON_ARRAY_END(REPLY);
	JSON_OBJECT_END(REPLY);
	return (0);
}

/* ONE CONNECTION ("\\SERVER\Share" OR "Z:"), EVEN WITH FILES OPEN ON IT */
static int
	CMD_HERE_USES_DELETE(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR			*NAME;
	NET_API_STATUS	STATUS;

	NAME = ARG_WIDE(ARGS, "name");
	STATUS = NERR_UseNotFound;

	if (NAME != NULL)
		STATUS = NetUseDel(NULL, NAME, USE_LOTS_OF_FORCE);

	free(NAME);

	if (STATUS != NERR_Success)
		return (FAIL(ERR, ERR_SIZE, "Disconnecting", STATUS));

	JSON_BOOL(REPLY, 1);
	return (0);
}

/* EVERY CONNECTION TO SERVER, AND ITS SAVED PASSWORDS. RETURNS HOW MANY */
static int
	LOCALFUNCTION__SERVER_FORGET(const WCHAR *SERVER, int FORGET_PASSWORD)
{
	USE_INFO_0		*USES;
	PCREDENTIALW	*SAVED;
	DWORD			READ;
	DWORD			TOTAL;
	DWORD			RESUME;
	DWORD			INDEX;
	WCHAR			OF[256];
	int				COUNT;

	COUNT = 0;
	USES = NULL;
	RESUME = 0;

	if (
		NetUseEnum(
			NULL,
			0,
			(LPBYTE *)&USES,
			MAX_PREFERRED_LENGTH,
			&READ,
			&TOTAL,
			&RESUME
		) == NERR_Success
	)
	{
		for (INDEX = 0; INDEX < READ; INDEX++)
		{
			LOCALFUNCTION__SERVER_OF(USES[INDEX].ui0_remote, OF, 256);

			if (
				(_wcsicmp(OF, SERVER) == 0) &&
				(
					NetUseDel(
						NULL, USES[INDEX].ui0_remote, USE_LOTS_OF_FORCE
					) == NERR_Success
				)
			)
				COUNT++;
		}

		NetApiBufferFree(USES);
	}

	SAVED = NULL;

	if (
		FORGET_PASSWORD &&
		LOCALFUNCTION__CRED_LOAD() &&
		G_CRED.ENUMERATE(NULL, 0, &TOTAL, &SAVED)
	)
	{
		for (INDEX = 0; INDEX < TOTAL; INDEX++)
			if (
				(SAVED[INDEX]->Type == CRED_TYPE_DOMAIN_PASSWORD) &&
				(_wcsicmp(SAVED[INDEX]->TargetName, SERVER) == 0) &&
				G_CRED.REMOVE(
					SAVED[INDEX]->TargetName, CRED_TYPE_DOMAIN_PASSWORD, 0
				)
			)
				COUNT++;

		G_CRED.FREE(SAVED);
	}

	return (COUNT);
}

/* SIGN OUT: NOTHING OF THIS PC STAYS CONNECTED TO THE SERVER, NOR REMEMBERED */
static int
	CMD_HERE_SERVER_SIGNOUT(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR	*SERVER;
	WCHAR	NAME[256];

	SERVER = ARG_WIDE(ARGS, "server");

	if ((SERVER == NULL) || (SERVER[0] == L'\0'))
	{
		free(SERVER);
		return (FAIL_TEXT(ERR, ERR_SIZE, "Pick a server"));
	}

	LOCALFUNCTION__SERVER_OF(SERVER, NAME, 256);
	free(SERVER);
	JSON_INT(REPLY, LOCALFUNCTION__SERVER_FORGET(NAME, 1));
	return (0);
}

/* A PASSWORD WINDOWS USES FOR SERVER BY ITSELF ("cmdkey /add") */
static int
	LOCALFUNCTION__CREDENTIAL_SAVE(
		const WCHAR *SERVER,
		const WCHAR *USER,
		const WCHAR *PASSWORD
	)
{
	CREDENTIALW	CREDENTIAL;

	memset(&CREDENTIAL, 0, sizeof(CREDENTIAL));
	CREDENTIAL.Type = CRED_TYPE_DOMAIN_PASSWORD;
	CREDENTIAL.TargetName = (LPWSTR)SERVER;
	CREDENTIAL.UserName = (LPWSTR)USER;
	CREDENTIAL.CredentialBlob = (LPBYTE)PASSWORD;
	CREDENTIAL.CredentialBlobSize = (DWORD)(wcslen(PASSWORD) * sizeof(WCHAR));
	CREDENTIAL.Persist = CRED_PERSIST_ENTERPRISE;

	if (!LOCALFUNCTION__CRED_LOAD())
		return (ERROR_CALL_NOT_IMPLEMENTED);

	if (!G_CRED.WRITE(&CREDENTIAL, 0))
		return ((int)GetLastError());

	return (0);
}

/*
# CONNECTS TO \\SERVER\Share AS USER (EMPTY: AS THIS WINDOWS USER). WINDOWS
# ALLOWS ONE USER PER SERVER, SO THE OLD CONNECTIONS TO IT GO FIRST. "save":
# THE PASSWORD IS KEPT FOR THE SERVER, SO EXPLORER AND PRINTERS USE IT TOO.
# ONLY \\SERVER: ITS IPC$, LIKE "net use \\SERVER" (SIGNED IN, NO DRIVE).
# THE TYPE IS USE_WILDCARD ONLY WITHOUT A DRIVE LETTER: WITH ONE, WINDOWS
# ANSWERS 87 (ERROR_INVALID_PARAMETER), SO A DRIVE IS USE_DISKDEV.
*/
static int
	CMD_HERE_USES_CONNECT(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	USE_INFO_2		USE;
	WCHAR			*REMOTE;
	WCHAR			*USER;
	WCHAR			*PASSWORD;
	WCHAR			*LOCAL;
	WCHAR			*SLASH;
	WCHAR			SERVER[256];
	WCHAR			IPC[300];
	NET_API_STATUS	STATUS;
	int				RESULT;
	int				ROOT;

	REMOTE = ARG_WIDE(ARGS, "remote");
	USER = ARG_WIDE(ARGS, "user");
	PASSWORD = ARG_WIDE(ARGS, "password");
	LOCAL = ARG_WIDE(ARGS, "local");
	SLASH = NULL;
	RESULT = 0;

	if ((REMOTE == NULL) || (wcsncmp(REMOTE, L"\\\\", 2) != 0))
		RESULT =
			FAIL_TEXT(ERR, ERR_SIZE, "Type the address as \\\\SERVER\\Share");

	ROOT = 0;

	if (RESULT == 0)
	{
		LOCALFUNCTION__SERVER_OF(REMOTE, SERVER, 256);
		ROOT = (wcschr(REMOTE + 2, L'\\') == NULL);

		if (ROOT && (LOCAL != NULL) && (LOCAL[0] != L'\0'))
			RESULT = FAIL_TEXT(
				ERR,
				ERR_SIZE,
				"A drive letter needs a shared folder: \\\\SERVER\\Share"
			);
	}

	if (RESULT == 0)
	{
		LOCALFUNCTION__SERVER_FORGET(SERVER, 0);
		memset(&USE, 0, sizeof(USE));
		USE.ui2_remote = REMOTE;
		USE.ui2_asg_type = USE_WILDCARD;

		if (ROOT)
		{
			_snwprintf(IPC, 300, L"\\\\%ls\\IPC$", SERVER);
			IPC[299] = L'\0';
			USE.ui2_remote = IPC;
			USE.ui2_asg_type = USE_IPC;
		}

		if ((LOCAL != NULL) && (LOCAL[0] != L'\0'))
		{
			USE.ui2_local = LOCAL;
			USE.ui2_asg_type = USE_DISKDEV;
		}

		if ((USER != NULL) && (USER[0] != L'\0'))
		{
			USE.ui2_password = (LPWSTR)WTEXT_OR(PASSWORD, L"");
			SLASH = wcschr(USER, L'\\');
			USE.ui2_username = USER;

			if (SLASH != NULL)
			{
				*SLASH = L'\0';
				USE.ui2_domainname = USER;
				USE.ui2_username = SLASH + 1;
			}
		}

		STATUS = NetUseAdd(NULL, 2, (LPBYTE)&USE, NULL);

		if (SLASH != NULL)
			*SLASH = L'\\'; /* "SERVER\ali" AGAIN, FOR THE SAVED PASSWORD */

		if (STATUS != NERR_Success)
			RESULT = FAIL(ERR, ERR_SIZE, "Connecting", STATUS);

		if (
			(RESULT == 0) &&
			ARG_BOOL(ARGS, "save", 0) &&
			(USER != NULL) &&
			(USER[0] != L'\0')
		)
		{
			STATUS = (NET_API_STATUS)LOCALFUNCTION__CREDENTIAL_SAVE(
				SERVER,
				USER,
				WTEXT_OR(PASSWORD, L"")
			);

			if (STATUS != 0)
				RESULT = FAIL(ERR, ERR_SIZE, "Saving the password", STATUS);
		}
	}

	free(REMOTE);
	free(USER);

	if (PASSWORD != NULL)
		SecureZeroMemory(PASSWORD, wcslen(PASSWORD) * sizeof(WCHAR));

	free(PASSWORD);
	free(LOCAL);

	if (RESULT == 0)
		JSON_BOOL(REPLY, 1);

	return (RESULT);
}

/* SAVES A PASSWORD FOR A SERVER WITHOUT CONNECTING (A PRINTER'S HOST) */
static int
	CMD_HERE_CREDENTIALS_ADD(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR	*TARGET;
	WCHAR	*USER;
	WCHAR	*PASSWORD;
	WCHAR	SERVER[256];
	int		STATUS;

	TARGET = ARG_WIDE(ARGS, "target");
	USER = ARG_WIDE(ARGS, "user");
	PASSWORD = ARG_WIDE(ARGS, "password");
	STATUS = ERROR_INVALID_PARAMETER;

	if ((TARGET != NULL) && (USER != NULL) && (USER[0] != L'\0'))
	{
		LOCALFUNCTION__SERVER_OF(TARGET, SERVER, 256);
		STATUS = LOCALFUNCTION__CREDENTIAL_SAVE(
			SERVER,
			USER,
			WTEXT_OR(PASSWORD, L"")
		);
	}

	free(TARGET);
	free(USER);

	if (PASSWORD != NULL)
		SecureZeroMemory(PASSWORD, wcslen(PASSWORD) * sizeof(WCHAR));

	free(PASSWORD);

	if (STATUS != 0)
		return (FAIL(ERR, ERR_SIZE, "Saving the password", (DWORD)STATUS));

	JSON_BOOL(REPLY, 1);
	return (0);
}

static int
	CMD_HERE_CREDENTIALS_DELETE(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR	*TARGET;
	BOOL	DONE;

	TARGET = ARG_WIDE(ARGS, "target");
	DONE = FALSE;

	if (TARGET != NULL)
		DONE = LOCALFUNCTION__CRED_LOAD() &&
			G_CRED.REMOVE(TARGET, CRED_TYPE_DOMAIN_PASSWORD, 0);

	free(TARGET);

	if (!DONE)
		return (FAIL(ERR, ERR_SIZE, "Forgetting the password", GetLastError()));

	JSON_BOOL(REPLY, 1);
	return (0);
}
/* ********************* [^] THIS PC'S CONNECTIONS [^] ********************** */

/* ********************** [v] CONNECTED TO THIS PC [v] ********************** */
/* ONE SESSION: WHO, FROM WHERE, FOR HOW LONG */
static void
	LOCALFUNCTION__SESSION_JSON(
		S_JSON *REPLY,
		const SESSION_INFO_502 *SESSION,
		const S_HOST *HOST
	)
{
	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "computer");
	JSON_WSTRING(REPLY, WTEXT_OR(SESSION->sesi502_cname, L""));
	JSON_KEY(REPLY, "address");
	JSON_STRING(REPLY, HOST->ADDRESS);
	JSON_KEY(REPLY, "name");
	JSON_STRING(REPLY, HOST->NAME);
	JSON_KEY(REPLY, "mac");
	JSON_STRING(REPLY, HOST->MAC);
	JSON_KEY(REPLY, "user");
	JSON_WSTRING(REPLY, WTEXT_OR(SESSION->sesi502_username, L""));
	JSON_KEY(REPLY, "guest");
	JSON_BOOL(REPLY, (SESSION->sesi502_user_flags & SESS_GUEST) != 0);
	JSON_KEY(REPLY, "opens");
	JSON_INT(REPLY, (long long)SESSION->sesi502_num_opens);
	JSON_KEY(REPLY, "seconds");
	JSON_INT(REPLY, (long long)SESSION->sesi502_time);
	JSON_KEY(REPLY, "idle");
	JSON_INT(REPLY, (long long)SESSION->sesi502_idle_time);
	JSON_KEY(REPLY, "client");
	JSON_WSTRING(REPLY, WTEXT_OR(SESSION->sesi502_cltype_name, L""));
	JSON_OBJECT_END(REPLY);
}

/* THE FILES OPEN THROUGH THE SHARES, AND WHICH USER HAS THEM */
static void
	LOCALFUNCTION__FILES_JSON(S_JSON *REPLY)
{
	FILE_INFO_3	*FILES;
	DWORD		READ;
	DWORD		TOTAL;
	DWORD_PTR	RESUME;
	DWORD		INDEX;

	FILES = NULL;
	RESUME = 0;
	JSON_ARRAY_BEGIN(REPLY);

	if (
		NetFileEnum(
			NULL,
			NULL,
			NULL,
			3,
			(LPBYTE *)&FILES,
			MAX_PREFERRED_LENGTH,
			&READ,
			&TOTAL,
			&RESUME
		) == NERR_Success
	)
	{
		for (INDEX = 0; INDEX < READ; INDEX++)
		{
			JSON_OBJECT_BEGIN(REPLY);
			JSON_KEY(REPLY, "id");
			JSON_INT(REPLY, (long long)FILES[INDEX].fi3_id);
			JSON_KEY(REPLY, "path");
			JSON_WSTRING(REPLY, WTEXT_OR(FILES[INDEX].fi3_pathname, L""));
			JSON_KEY(REPLY, "user");
			JSON_WSTRING(REPLY, WTEXT_OR(FILES[INDEX].fi3_username, L""));
			JSON_KEY(REPLY, "locks");
			JSON_INT(REPLY, (long long)FILES[INDEX].fi3_num_locks);
			JSON_KEY(REPLY, "write");
			JSON_BOOL(
				REPLY,
				(FILES[INDEX].fi3_permissions & PERM_FILE_WRITE) != 0
			);
			JSON_OBJECT_END(REPLY);
		}
	}

	if (FILES != NULL)
		NetApiBufferFree(FILES);

	JSON_ARRAY_END(REPLY);
}

/* "\\10.0.0.5" -> "10.0.0.5", AND ITS IPV4 NUMBER WHEN IT IS ONE */
static void
	LOCALFUNCTION__HOST_FROM(S_HOST *HOST, const WCHAR *CNAME)
{
	memset(HOST, 0, sizeof(S_HOST));

	while ((CNAME != NULL) && (*CNAME == L'\\'))
		CNAME++;

	WideCharToMultiByte(
		CP_UTF8,
		0,
		WTEXT_OR(CNAME, L""),
		-1,
		HOST->ADDRESS,
		sizeof(HOST->ADDRESS),
		NULL,
		NULL
	);
	HOST->ADDRESS[sizeof(HOST->ADDRESS) - 1] = '\0';
	HOST->IPV4 = inet_addr(HOST->ADDRESS);

	if (HOST->IPV4 == INADDR_NONE)
		HOST->IPV4 = 0;
}

/* {"sessions":[...], "files":[...]} */
static int
	CMD_SESSIONS_LIST(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	SESSION_INFO_502	*SESSIONS;
	S_HOST				*HOSTS;
	WSADATA				WSA;
	DWORD				READ;
	DWORD				TOTAL;
	DWORD				RESUME;
	DWORD				INDEX;
	DWORD				COUNT;
	NET_API_STATUS		STATUS;

	(void)ARGS;
	SESSIONS = NULL;
	RESUME = 0;
	STATUS = NetSessionEnum(
		NULL,
		NULL,
		NULL,
		502,
		(LPBYTE *)&SESSIONS,
		MAX_PREFERRED_LENGTH,
		&READ,
		&TOTAL,
		&RESUME
	);

	if ((STATUS != NERR_Success) && (STATUS != ERROR_MORE_DATA))
		return (FAIL(ERR, ERR_SIZE, "Reading the sessions", STATUS));

	COUNT = READ;

	if (COUNT > LOCALMACRO__HOSTS_MAX)
		COUNT = LOCALMACRO__HOSTS_MAX;

	HOSTS = (S_HOST *)calloc(COUNT + 1, sizeof(S_HOST));

	if (HOSTS == NULL)
	{
		NetApiBufferFree(SESSIONS);
		return (FAIL_TEXT(ERR, ERR_SIZE, "Out of memory"));
	}

	for (INDEX = 0; INDEX < COUNT; INDEX++)
		LOCALFUNCTION__HOST_FROM(&HOSTS[INDEX], SESSIONS[INDEX].sesi502_cname);

	if (WSAStartup(MAKEWORD(2, 2), &WSA) == 0)
	{
		LOCALFUNCTION__NBSTAT_ALL(HOSTS, (int)COUNT);

		for (INDEX = 0; INDEX < COUNT; INDEX++)
			LOCALFUNCTION__HOST_FALLBACK(&HOSTS[INDEX]);

		WSACleanup();
	}

	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "sessions");
	JSON_ARRAY_BEGIN(REPLY);

	for (INDEX = 0; INDEX < COUNT; INDEX++)
		LOCALFUNCTION__SESSION_JSON(REPLY, &SESSIONS[INDEX], &HOSTS[INDEX]);

	JSON_ARRAY_END(REPLY);
	JSON_KEY(REPLY, "files");
	LOCALFUNCTION__FILES_JSON(REPLY);
	JSON_OBJECT_END(REPLY);
	free(HOSTS);

	if (SESSIONS != NULL)
		NetApiBufferFree(SESSIONS);

	return (0);
}

/* CLOSES EVERYTHING ONE COMPUTER HAS OPEN AS ONE USER; IT CAN CONNECT AGAIN */
static int
	CMD_SESSIONS_DISCONNECT(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR			*COMPUTER;
	WCHAR			*USER;
	NET_API_STATUS	STATUS;

	COMPUTER = ARG_WIDE(ARGS, "computer");
	USER = ARG_WIDE(ARGS, "user");
	STATUS = NERR_ClientNameNotFound;

	if (COMPUTER != NULL)
	{
		if ((USER != NULL) && (USER[0] == L'\0'))
		{
			free(USER);
			USER = NULL;
		}

		STATUS = NetSessionDel(NULL, COMPUTER, USER);
	}

	free(COMPUTER);
	free(USER);

	if (STATUS != NERR_Success)
		return (FAIL(ERR, ERR_SIZE, "Disconnecting the computer", STATUS));

	JSON_BOOL(REPLY, 1);
	return (0);
}

static int
	CMD_FILES_CLOSE(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	NET_API_STATUS	STATUS;

	STATUS = NetFileClose(NULL, (DWORD)ARG_INT(ARGS, "id", 0));

	if (STATUS != NERR_Success)
		return (FAIL(ERR, ERR_SIZE, "Closing the file", STATUS));

	JSON_BOOL(REPLY, 1);
	return (0);
}
/* ********************** [^] CONNECTED TO THIS PC [^] ********************** */

#endif /* !NETWORK_H */
