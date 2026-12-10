/******************************************************************************\
# H - WORKER                                     #       Maximum Tension       #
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
|*|                                  WORKER                                  |*|
|*|__________________________________________________________________________|*|
|*|             ________                                                     |*|
|*| THE WINDOW RUNS AS THE NORMAL SIGNED-IN USER, SO EXPLORER CAN DRAG FILES |*|
|*| INTO IT (WINDOWS BLOCKS DRAG AND DROP INTO AN ELEVATED WINDOW).          |*|
|*| EVERYTHING THAT NEEDS ADMINISTRATOR RIGHTS RUNS IN A SECOND COPY OF THE  |*|
|*| SAME EXE, STARTED ELEVATED ONCE (ONE UAC PROMPT) AND TALKED TO OVER A    |*|
|*| NAMED PIPE. EACH MESSAGE IS A 4 BYTE LENGTH, THEN THAT MANY BYTES OF     |*|
|*| JSON. BOTH SIDES CHECK THE PROCESS ID OF THE OTHER END, SO NO OTHER      |*|
|*| PROGRAM CAN TAKE ITS PLACE ON THE PIPE.                                  |*|
|*|__________________________________________________________________________|*|
|*'..........................................................................'*|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| WORKER_START();                                                     : *|
|* : 3| ANSWER = WORKER_CALL("{\"cmd\":\"accounts.list\",\"args\":{}}");    : *|
|* : 4| WORKER_STOP();                                                      : *|
|* : 5|                                                                     : *|
|* : 6| return (WORKER_MAIN(ARGC, ARGV));                                   : *|
|* : 7|                                                                     : *|
|* :                                                                        : *|
|* '........................................................................' *|
\******************************************************************************/

#ifndef WORKER_H
#define WORKER_H 202611 /* VERSION */

/* **************************** [v] INCLUDES [v] **************************** */
#include "COMMANDS.H"
/******* """"""""""""
 * static char	G_PROTECTED_SID[256];
 * static char	*COMMAND_RUN(const char *);
 * static int	FAIL(char *, size_t, const char *, DWORD);
 * static WCHAR	*UTF8_TO_WIDE(const char *);
 * static char	*WIDE_TO_UTF8(const WCHAR *);
 * static PSID	TEXT_TO_SID(const char *);
 */
#include <shellapi.h>
/******* """"""""""""
 * BOOL	ShellExecuteExW(SHELLEXECUTEINFOW *);
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* ***************************** [v] STATE [v] ****************************** */
#define WORKER_NONE 0 /* NOT STARTED YET                           */
#define WORKER_RUNNING 1 /* CONNECTED: CHANGES WORK                   */
#define WORKER_DECLINED 2 /* THE UAC PROMPT WAS ANSWERED "NO"          */
#define WORKER_FAILED 3 /* IT DID NOT START, OR STOPPED ON THE WAY   */

#define LOCALMACRO__FRAME_MAX (64 * 1024 * 1024)

static HANDLE			G_WORKER_PIPE = INVALID_HANDLE_VALUE;
static HANDLE			G_WORKER_PROCESS = NULL;
static CRITICAL_SECTION	G_WORKER_LOCK;
static int				G_WORKER_LOCK_READY;
static int				G_WORKER_STATE = WORKER_NONE;
static char				G_WORKER_ERROR[512];

/* ONE LOCK FOR EVERY COMMAND, WORKER OR NOT: THE UNDO LIST IS SHARED STATE */
static void
	WORKER_LOCK(void)
{
	if (!G_WORKER_LOCK_READY)
	{
		InitializeCriticalSection(&G_WORKER_LOCK);
		G_WORKER_LOCK_READY = 1;
	}

	EnterCriticalSection(&G_WORKER_LOCK);
}

static void
	WORKER_UNLOCK(void)
{
	LeaveCriticalSection(&G_WORKER_LOCK);
}
/* ***************************** [^] STATE [^] ****************************** */

/* *********************** [v] FRAMES ON THE PIPE [v] *********************** */
/*
# THE PROCESS ID ON THE OTHER END OF THE PIPE (SERVER 1: THE ONE THAT MADE
# IT). LOOKED UP AT RUN TIME: SOME 32-BIT MINGW KITS HAVE NO IMPORT FOR
# GetNamedPipe*ProcessId. 0 = NOT KNOWN, WHICH NEVER MATCHES A PROCESS.
# LOCALMACRO__PEER_UNKNOWABLE: WINDOWS BEFORE VISTA CAN NOT TELL AT ALL.
# THERE THE PIPE'S NAME (THIS PROCESS ID AND A COUNTER) AND ITS ONE
# INSTANCE ARE THE ONLY GUARD; THOSE WINDOWS HAVE NO UAC EITHER, AND AN
# ADMINISTRATOR NEEDS NO HELPER THERE (PROCESS_IS_ELEVATED).
*/
#define LOCALMACRO__PEER_UNKNOWABLE ((DWORD) - 1)

static DWORD
	LOCALFUNCTION__PIPE_PEER(HANDLE PIPE, int SERVER)
{
	typedef BOOL (WINAPI *T_PEER)(HANDLE, PULONG);
	HMODULE	KERNEL;
	T_PEER	PEER;
	ULONG	ID;

	KERNEL = GetModuleHandleW(L"kernel32.dll");

	if (KERNEL == NULL)
		return (0);

	if (SERVER)
		PEER = (T_PEER)(void *)
			GetProcAddress(KERNEL, "GetNamedPipeServerProcessId");
	else
		PEER = (T_PEER)(void *)
			GetProcAddress(KERNEL, "GetNamedPipeClientProcessId");

	ID = 0;

	if (PEER == NULL)
		return (LOCALMACRO__PEER_UNKNOWABLE);

	if (!PEER(PIPE, &ID))
		return (0);

	return ((DWORD)ID);
}

/* GetProcessId (XP SP1 AND LATER), LOOKED UP: 0 WHEN IT IS NOT THERE */
static DWORD
	LOCALFUNCTION__PROCESS_ID(HANDLE PROCESS)
{
	typedef DWORD (WINAPI *T_PROCESS_ID)(HANDLE);
	T_PROCESS_ID	PROCESS_ID;

	PROCESS_ID = (T_PROCESS_ID)(void *)
		GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetProcessId");

	if (PROCESS_ID == NULL)
		return (0);

	return (PROCESS_ID(PROCESS));
}

/* READS OR WRITES EXACTLY LENGTH BYTES. WORKS ON OVERLAPPED HANDLES TOO */
static int
	LOCALFUNCTION__WORKER_IO(HANDLE PIPE, int WRITE, void *BUFFER, DWORD LENGTH)
{
	OVERLAPPED	IO;
	DWORD		DONE;
	DWORD		TOTAL;
	BOOL		OK;

	TOTAL = 0;
	memset(&IO, 0, sizeof(IO));
	IO.hEvent = CreateEventW(NULL, TRUE, FALSE, NULL);

	if (IO.hEvent == NULL)
		return (-1);

	while (TOTAL < LENGTH)
	{
		DONE = 0;
		ResetEvent(IO.hEvent);

		if (WRITE)
		{
			OK = WriteFile(
				PIPE,
				(BYTE *)BUFFER + TOTAL,
				LENGTH - TOTAL,
				&DONE,
				&IO
			);
		}
		else
		{
			OK = ReadFile(
				PIPE,
				(BYTE *)BUFFER + TOTAL,
				LENGTH - TOTAL,
				&DONE,
				&IO
			);
		}

		if (!OK && (GetLastError() == ERROR_IO_PENDING))
			OK = GetOverlappedResult(PIPE, &IO, &DONE, TRUE);

		if (!OK || (DONE == 0))
		{
			CloseHandle(IO.hEvent);
			return (-1);
		}

		TOTAL += DONE;
	}

	CloseHandle(IO.hEvent);
	return (0);
}

static int
	LOCALFUNCTION__WORKER_SEND(HANDLE PIPE, const char *TEXT)
{
	DWORD	LENGTH;

	LENGTH = (DWORD)strlen(TEXT);

	if (
		(LOCALFUNCTION__WORKER_IO(PIPE, 1, &LENGTH, sizeof(LENGTH)) != 0) ||
		(LOCALFUNCTION__WORKER_IO(PIPE, 1, (void *)TEXT, LENGTH) != 0)
	)
		return (-1);

	return (0);
}

/* THE NEXT MESSAGE AS A NEW STRING (free() IT), NULL WHEN THE PIPE CLOSED */
static char *
	LOCALFUNCTION__WORKER_RECEIVE(HANDLE PIPE)
{
	DWORD	LENGTH;
	char	*TEXT;

	if (
		(LOCALFUNCTION__WORKER_IO(PIPE, 0, &LENGTH, sizeof(LENGTH)) != 0) ||
		(LENGTH > LOCALMACRO__FRAME_MAX)
	)
		return (NULL);

	TEXT = (char *)malloc(LENGTH + 1);

	if (TEXT == NULL)
		return (NULL);

	if ((LENGTH > 0) && (LOCALFUNCTION__WORKER_IO(PIPE, 0, TEXT, LENGTH) != 0))
	{
		free(TEXT);
		return (NULL);
	}

	TEXT[LENGTH] = '\0';
	return (TEXT);
}
/* *********************** [^] FRAMES ON THE PIPE [^] *********************** */

/* ************************** [v] WINDOW SIDE [v] *************************** */
static void
	WORKER_STOP(void)
{
	if (G_WORKER_PIPE != INVALID_HANDLE_VALUE)
	{
		CloseHandle(G_WORKER_PIPE); /* THE WORKER READS NOTHING, AND EXITS */
		G_WORKER_PIPE = INVALID_HANDLE_VALUE;
	}

	if (G_WORKER_PROCESS != NULL)
	{
		CloseHandle(G_WORKER_PROCESS);
		G_WORKER_PROCESS = NULL;
	}

	if (G_WORKER_STATE == WORKER_RUNNING)
		G_WORKER_STATE = WORKER_NONE;
}

static int
	LOCALFUNCTION__WORKER_FAIL(int STATE, const char *TEXT)
{
	snprintf(G_WORKER_ERROR, sizeof(G_WORKER_ERROR), "%s", TEXT);
	G_WORKER_STATE = STATE;

	if (G_WORKER_PIPE != INVALID_HANDLE_VALUE)
	{
		CloseHandle(G_WORKER_PIPE);
		G_WORKER_PIPE = INVALID_HANDLE_VALUE;
	}

	if (G_WORKER_PROCESS != NULL)
	{
		CloseHandle(G_WORKER_PROCESS);
		G_WORKER_PROCESS = NULL;
	}

	return (-1);
}

/*
# STARTS THE ELEVATED WORKER AND WAITS UNTIL IT IS ON THE PIPE.
# - 0 WHEN IT RUNS. -1 OTHERWISE, G_WORKER_STATE SAYS WHY.
# - SHOWS THE UAC PROMPT, SO CALL IT FROM THE UI THREAD, OUTSIDE ANY
#   WEBVIEW2 EVENT HANDLER (THROUGH webview_dispatch).
*/
static int
	WORKER_START(void)
{
	WCHAR				PIPE_NAME[128];
	WCHAR				EXE[MAX_PATH];
	WCHAR				PARAMETERS[512];
	WCHAR				*SID;
	SHELLEXECUTEINFOW	RUN;
	OVERLAPPED			CONNECT;
	HANDLE				WAIT_ON[2];
	DWORD				WAITED;
	DWORD				CLIENT;
	LARGE_INTEGER		COUNTER;
	char				MESSAGE[256];

	WORKER_STOP();
	G_WORKER_ERROR[0] = '\0';
	QueryPerformanceCounter(&COUNTER);
	_snwprintf(
		PIPE_NAME,
		128,
		L"\\\\.\\pipe\\usrmngr_%lu_%08lx%08lx",
		(unsigned long)GetCurrentProcessId(),
		(unsigned long)COUNTER.HighPart,
		(unsigned long)COUNTER.LowPart
	);
	PIPE_NAME[127] = L'\0';
	G_WORKER_PIPE = CreateNamedPipeW(
		PIPE_NAME,
		PIPE_ACCESS_DUPLEX | FILE_FLAG_FIRST_PIPE_INSTANCE |
			FILE_FLAG_OVERLAPPED,
		PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT |
			PIPE_REJECT_REMOTE_CLIENTS,
		1,
		65536,
		65536,
		0,
		NULL
	);

	if (G_WORKER_PIPE == INVALID_HANDLE_VALUE)
	{
		FAIL(MESSAGE, sizeof(MESSAGE), "Creating the pipe", GetLastError());
		return (LOCALFUNCTION__WORKER_FAIL(WORKER_FAILED, MESSAGE));
	}

	GetModuleFileNameW(NULL, EXE, MAX_PATH);
	SID = UTF8_TO_WIDE(G_PROTECTED_SID);
	_snwprintf(
		PARAMETERS,
		512,
		L"--worker %s %lu %s",
		PIPE_NAME,
		(unsigned long)GetCurrentProcessId(),
		WTEXT_OR(SID, L"-")
	);
	PARAMETERS[511] = L'\0';
	free(SID);
	memset(&RUN, 0, sizeof(RUN));
	RUN.cbSize = sizeof(RUN);
	RUN.fMask =
		SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NOASYNC | SEE_MASK_FLAG_NO_UI;
	RUN.lpVerb = L"runas";
	RUN.lpFile = EXE;
	RUN.lpParameters = PARAMETERS;
	RUN.nShow = SW_HIDE;

	if (!ShellExecuteExW(&RUN) || (RUN.hProcess == NULL))
	{
		if (GetLastError() == ERROR_CANCELLED)
		{
			return (LOCALFUNCTION__WORKER_FAIL(
				WORKER_DECLINED,
				"Administrator rights were not given"
			));
		}

		FAIL(
			MESSAGE,
			sizeof(MESSAGE),
			"Starting as administrator",
			GetLastError()
		);
		return (LOCALFUNCTION__WORKER_FAIL(WORKER_FAILED, MESSAGE));
	}

	G_WORKER_PROCESS = RUN.hProcess;
	memset(&CONNECT, 0, sizeof(CONNECT));
	CONNECT.hEvent = CreateEventW(NULL, TRUE, FALSE, NULL);

	if (!ConnectNamedPipe(G_WORKER_PIPE, &CONNECT))
	{
		if (GetLastError() == ERROR_IO_PENDING)
		{
			WAIT_ON[0] = CONNECT.hEvent;
			WAIT_ON[1] = G_WORKER_PROCESS;
			WAITED = WaitForMultipleObjects(2, WAIT_ON, FALSE, 20000);

			if (WAITED != WAIT_OBJECT_0)
			{
				CancelIo(G_WORKER_PIPE);
				CloseHandle(CONNECT.hEvent);
				return (LOCALFUNCTION__WORKER_FAIL(
					WORKER_FAILED,
					"The administrator helper did not connect"
				));
			}
		}
		else if (GetLastError() != ERROR_PIPE_CONNECTED)
		{
			FAIL(
				MESSAGE,
				sizeof(MESSAGE),
				"Waiting for the helper",
				GetLastError()
			);
			CloseHandle(CONNECT.hEvent);
			return (LOCALFUNCTION__WORKER_FAIL(WORKER_FAILED, MESSAGE));
		}
	}

	CloseHandle(CONNECT.hEvent);
	/* ONLY THE PROCESS WE STARTED MAY BE ON THE OTHER END */
	CLIENT = LOCALFUNCTION__PIPE_PEER(G_WORKER_PIPE, 0);

	if (
		(CLIENT != LOCALMACRO__PEER_UNKNOWABLE) &&
		(
			(CLIENT == 0) ||
			(CLIENT != LOCALFUNCTION__PROCESS_ID(G_WORKER_PROCESS))
		)
	)
	{
		return (LOCALFUNCTION__WORKER_FAIL(
			WORKER_FAILED,
			"An unknown program connected to the pipe"
		));
	}

	G_WORKER_STATE = WORKER_RUNNING;
	return (0);
}

/*
# ONE REQUEST, ONE ANSWER (A NEW STRING, free() IT). NULL WHEN THERE IS NO
# WORKER; IF IT DIED ON THE WAY, THE STATE BECOMES WORKER_FAILED.
*/
static char *
	WORKER_CALL(const char *REQUEST)
{
	char	*ANSWER;

	ANSWER = NULL;
	WORKER_LOCK();

	if (G_WORKER_STATE == WORKER_RUNNING)
	{
		if (LOCALFUNCTION__WORKER_SEND(G_WORKER_PIPE, REQUEST) == 0)
			ANSWER = LOCALFUNCTION__WORKER_RECEIVE(G_WORKER_PIPE);

		if (ANSWER == NULL)
		{
			LOCALFUNCTION__WORKER_FAIL(
				WORKER_FAILED,
				"The administrator helper stopped"
			);
		}
	}

	WORKER_UNLOCK();
	return (ANSWER);
}

static const char *
	WORKER_STATE_NAME(void)
{
	if (G_WORKER_STATE == WORKER_RUNNING)
		return ("running");

	if (G_WORKER_STATE == WORKER_DECLINED)
		return ("declined");

	if (G_WORKER_STATE == WORKER_FAILED)
		return ("failed");

	return ("none");
}
/* ************************** [^] WINDOW SIDE [^] *************************** */

/* ************************** [v] WORKER SIDE [v] *************************** */
static void
	LOCALFUNCTION__WORKER_PRIVILEGE(HANDLE TOKEN, const WCHAR *NAME)
{
	TOKEN_PRIVILEGES	PRIVILEGE;

	PRIVILEGE.PrivilegeCount = 1;
	PRIVILEGE.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

	if (LookupPrivilegeValueW(NULL, NAME, &PRIVILEGE.Privileges[0].Luid))
		AdjustTokenPrivileges(TOKEN, FALSE, &PRIVILEGE, 0, NULL, NULL);
}

/*
# BACKUP AND RESTORE LET AN ADMINISTRATOR READ AND SET PERMISSIONS EVEN ON
# FILES THAT DENY THEM; TAKE OWNERSHIP IS FOR "CHANGE OWNER".
*/
static void
	WORKER_PRIVILEGES(void)
{
	HANDLE	TOKEN;

	if (
		!OpenProcessToken(
			GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &TOKEN
		)
	)
		return ;

	LOCALFUNCTION__WORKER_PRIVILEGE(TOKEN, L"SeBackupPrivilege");
	LOCALFUNCTION__WORKER_PRIVILEGE(TOKEN, L"SeRestorePrivilege");
	LOCALFUNCTION__WORKER_PRIVILEGE(TOKEN, L"SeTakeOwnershipPrivilege");
	LOCALFUNCTION__WORKER_PRIVILEGE(TOKEN, L"SeSecurityPrivilege");
	CloseHandle(TOKEN);
}

/*
# THE WORKER: ARGV IS --worker <pipe> <window pid> <user sid>.
# ANSWERS REQUESTS UNTIL THE WINDOW CLOSES THE PIPE.
*/
static int
	WORKER_MAIN(int ARGC, WCHAR **ARGV)
{
	HANDLE	PIPE;
	DWORD	SERVER;
	DWORD	WINDOW;
	char	*SID;
	PSID	CHECK;
	char	*REQUEST;
	char	*ANSWER;

	if (ARGC < 5)
		return (2);

	WINDOW = (DWORD)wcstoul(ARGV[3], NULL, 10);
	/*
	# THE UAC PROMPT TOOK THE FOREGROUND AND GAVE IT TO THIS NEW PROCESS: PASS
	# IT ON, OR THE WINDOW OPENS BEHIND THE OTHER WINDOWS
	*/
	AllowSetForegroundWindow(WINDOW);

	if (!WaitNamedPipeW(ARGV[2], 5000))
		return (3);

	PIPE = CreateFileW(
		ARGV[2],
		GENERIC_READ | GENERIC_WRITE,
		0,
		NULL,
		OPEN_EXISTING,
		0,
		NULL
	);

	if (PIPE == INVALID_HANDLE_VALUE)
		return (3);

	/* ONLY THE WINDOW THAT STARTED US MAY GIVE ORDERS */
	SERVER = LOCALFUNCTION__PIPE_PEER(PIPE, 1);

	if (
		(SERVER != LOCALMACRO__PEER_UNKNOWABLE) &&
		((SERVER == 0) || (SERVER != WINDOW))
	)
	{
		CloseHandle(PIPE);
		return (4);
	}

	SID = WIDE_TO_UTF8(ARGV[4]);
	CHECK = TEXT_TO_SID(SID);

	if (CHECK != NULL)
	{
		snprintf(G_PROTECTED_SID, sizeof(G_PROTECTED_SID), "%s", SID);
		LocalFree(CHECK);
	}

	free(SID);
	WORKER_PRIVILEGES();

	while ((REQUEST = LOCALFUNCTION__WORKER_RECEIVE(PIPE)) != NULL)
	{
		ANSWER = COMMAND_RUN(REQUEST);
		free(REQUEST);

		if ((ANSWER == NULL) || (LOCALFUNCTION__WORKER_SEND(PIPE, ANSWER) != 0))
		{
			free(ANSWER);
			break ;
		}

		free(ANSWER);
	}

	CloseHandle(PIPE);
	LOGS_JOB_WAIT(); /* FOLDERS STILL BEING CHANGED: NOT LEFT HALF DONE */
	return (0);
}
/* ************************** [^] WORKER SIDE [^] *************************** */

#endif /* WORKER_H */
