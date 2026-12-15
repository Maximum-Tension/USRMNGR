/******************************************************************************\
# H - ACL                                        #       Maximum Tension       #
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
|*|                               PERMISSIONS                                |*|
|*|__________________________________________________________________________|*|
|*|             ________                                                     |*|
|*| NTFS PERMISSIONS OF ONE FILE_HANDLE OR FOLDER: READ THEM, ADD, EDIT AND  |*|
|*| REMOVE ONE ENTRY, TURN INHERITANCE OFF OR ON, CHANGE THE OWNER, RESET    |*|
|*| THE CHILDREN AND UNDO. EVERY CHANGE SAVES THE OLD PERMISSIONS FIRST: IN  |*|
|*| MEMORY FOR UNDO, AND AS SDDL TEXT IN                                     |*|
|*| %PROGRAMDATA%\USRMNGR\acl_backup.log FOR LATER. EACH COMMAND ANSWERS     |*|
|*| WITH THE NEW STATE, SO THE PAGE NEEDS ONE ROUND TRIP PER CLICK.          |*|
|*|__________________________________________________________________________|*|
|*'..........................................................................'*|
|* :                                                                        : *|
|* :  v [PAGE (JAVASCRIPT)]                                                 : *|
|* : 1|                                                                     : *|
|* : 2| await usrmngr.call("acl.get", { path: "D:\\Shared" });              : *|
|* : 3| await usrmngr.call("acl.save", { path: "D:\\Shared", index: -1,     : *|
|* : 4|     sid: "S-1-5-32-545", type: "allow", rights: "modify",           : *|
|* : 5|     applies: "all" });                                              : *|
|* : 6| await usrmngr.call("acl.inheritance", { path: "D:\\Shared",         : *|
|* : 7|     enabled: false, keep: true });                                  : *|
|* : 8| await usrmngr.call("acl.undo", { path: "D:\\Shared" });             : *|
|* : 9|                                                                     : *|
|* :                                                                        : *|
|* '........................................................................' *|
\******************************************************************************/

#ifndef ACL_H
#define ACL_H 202611 /* VERSION */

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
 * static void				JSON_NULL(S_JSON *);
 * static void				JSON_ACCOUNT(S_JSON *, PSID);
 * static char				*SID_TO_TEXT(PSID);
 * static PSID				TEXT_TO_SID(const char *);
 * static char				*WIDE_TO_UTF8(const WCHAR *);
 * static const char		*ARG_STRING(wv_value *, const char *);
 * static WCHAR				*ARG_WIDE(wv_value *, const char *);
 * static int				ARG_BOOL(wv_value *, const char *, int);
 * static long				ARG_INT(wv_value *, const char *, long);
 */
#include <sddl.h>
/******* """"""""
 * BOOL	ConvertSecurityDescriptorToStringSecurityDescriptorW(
 * 	PSECURITY_DESCRIPTOR, DWORD, SECURITY_INFORMATION, LPWSTR *, PULONG
 * );
 * BOOL	ConvertStringSecurityDescriptorToSecurityDescriptorW(
 * 	LPCWSTR, DWORD, PSECURITY_DESCRIPTOR *, PULONG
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
 * DWORD	GetSecurityInfo(
 * 	HANDLE,
 * 	SE_OBJECT_TYPE,
 * 	SECURITY_INFORMATION,
 * 	PSID *,
 * 	PSID *,
 * 	PACL *,
 * 	PACL *,
 * 	PSECURITY_DESCRIPTOR *
 * );
 * DWORD	GetInheritanceSourceW(
 * 	LPWSTR,
 * 	SE_OBJECT_TYPE,
 * 	SECURITY_INFORMATION,
 * 	BOOL,
 * 	GUID **,
 * 	DWORD,
 * 	PACL,
 * 	PFN_OBJECT_MGR_FUNCTS,
 * 	PGENERIC_MAPPING,
 * 	PINHERITED_FROMW
 * );
 * DWORD	FreeInheritedFromArray(
 * 	PINHERITED_FROMW, USHORT, PFN_OBJECT_MGR_FUNCTS
 * );
 * DWORD	TreeResetNamedSecurityInfoW(
 * 	LPWSTR,
 * 	SE_OBJECT_TYPE,
 * 	SECURITY_INFORMATION,
 * 	PSID,
 * 	PSID,
 * 	PACL,
 * 	PACL,
 * 	BOOL,
 * 	FN_PROGRESS,
 * 	PROG_INVOKE_SETTING,
 * 	PVOID
 * );
 * DWORD	SetEntriesInAclW(ULONG, PEXPLICIT_ACCESSW, PACL, PACL *);
 * VOID		BuildTrusteeWithSidW(PTRUSTEEW, PSID);
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* ********************* [v] RIGHTS AND APPLIES TO [v] ********************** */
/* THE PRESETS WINDOWS' OWN SECURITY TAB SHOWS, AS ACCESS MASKS */
#define RIGHTS_FULL 0X1F01FF
#define RIGHTS_MODIFY 0X1301BF
#define RIGHTS_READ_EXECUTE 0X1200A9
#define RIGHTS_READ 0X120089
#define RIGHTS_WRITE 0X100116
#define RIGHTS_READ_WRITE 0X12019F

typedef struct S_RIGHTS_NAME
{
	const char	*KEY;
	DWORD		MASK;
}	S_RIGHTS_NAME;

static const S_RIGHTS_NAME G_RIGHTS[] = { { "full", RIGHTS_FULL },
										  { "modify", RIGHTS_MODIFY },
										  { "read_execute",
											RIGHTS_READ_EXECUTE },
										  { "list", RIGHTS_READ_EXECUTE },
										  { "read", RIGHTS_READ },
										  { "write", RIGHTS_WRITE },
										  { "read_write", RIGHTS_READ_WRITE },
										  { NULL, 0 } };

typedef struct S_APPLIES_NAME
{
	const char	*KEY;
	BYTE		FLAGS;
}	S_APPLIES_NAME;

#define LOCALMACRO__OI OBJECT_INHERIT_ACE
#define LOCALMACRO__CI CONTAINER_INHERIT_ACE
#define LOCALMACRO__IO INHERIT_ONLY_ACE
#define LOCALMACRO__INHERIT_BITS \
	(LOCALMACRO__OI | LOCALMACRO__CI | LOCALMACRO__IO)

/* "APPLIES TO" OF A FOLDER ENTRY, THE SEVEN CHOICES OF WINDOWS' DIALOG */
static const S_APPLIES_NAME G_APPLIES[] = {
	{ "all", LOCALMACRO__OI | LOCALMACRO__CI },
	{ "this", 0 },
	{ "this_subfolders", LOCALMACRO__CI },
	{ "this_files", LOCALMACRO__OI },
	{ "children", LOCALMACRO__OI | LOCALMACRO__CI | LOCALMACRO__IO },
	{ "subfolders", LOCALMACRO__CI | LOCALMACRO__IO },
	{ "files", LOCALMACRO__OI | LOCALMACRO__IO },
	{ NULL, 0 }
};

/* GENERIC_ALL, GENERIC_READ... AS THE FILE RIGHTS THEY STAND FOR */
static DWORD
	ACL_MAP_GENERIC(DWORD MASK)
{
	GENERIC_MAPPING	MAPPING;

	MAPPING.GenericRead = FILE_GENERIC_READ;
	MAPPING.GenericWrite = FILE_GENERIC_WRITE;
	MAPPING.GenericExecute = FILE_GENERIC_EXECUTE;
	MAPPING.GenericAll = FILE_ALL_ACCESS;
	MapGenericMask(&MASK, &MAPPING);
	return (MASK);
}

/* THE PRESET A MASK MATCHES, OR "special" */
static const char *
	LOCALFUNCTION__ACL_RIGHTS_KEY(DWORD MASK, BYTE FLAGS, int IS_DIR)
{
	MASK = ACL_MAP_GENERIC(MASK);

	if (MASK == RIGHTS_FULL)
		return ("full");

	if (MASK == RIGHTS_MODIFY)
		return ("modify");

	if (MASK == RIGHTS_READ_EXECUTE)
	{
		if (IS_DIR && ((FLAGS & LOCALMACRO__INHERIT_BITS) == LOCALMACRO__CI))
			return ("list");

		return ("read_execute");
	}

	if (MASK == RIGHTS_READ)
		return ("read");

	if ((MASK == RIGHTS_WRITE) || (MASK == FILE_GENERIC_WRITE))
		return ("write");

	if (MASK == RIGHTS_READ_WRITE)
		return ("read_write");

	return ("special");
}

static const char *
	LOCALFUNCTION__ACL_APPLIES_KEY(BYTE FLAGS, int IS_DIR)
{
	int	INDEX;

	if (!IS_DIR)
		return ("this");

	FLAGS &= LOCALMACRO__INHERIT_BITS;

	for (INDEX = 0; G_APPLIES[INDEX].KEY != NULL; INDEX++)
		if (G_APPLIES[INDEX].FLAGS == FLAGS)
			return (G_APPLIES[INDEX].KEY);

	return ("this");
}

/* MASK AND FLAGS FOR A NEW ENTRY FROM THE PAGE'S rights / applies / mask */
static int
	LOCALFUNCTION__ACL_PARSE_ENTRY(
		wv_value *ARGS,
		int IS_DIR,
		DWORD *MASK,
		BYTE *FLAGS
	)
{
	const char	*RIGHTS;
	const char	*APPLIES;
	int			INDEX;

	RIGHTS = ARG_STRING(ARGS, "rights");
	APPLIES = ARG_STRING(ARGS, "applies");
	*MASK = 0;
	*FLAGS = LOCALMACRO__OI | LOCALMACRO__CI;

	for (INDEX = 0; (RIGHTS != NULL) && (G_RIGHTS[INDEX].KEY != NULL); INDEX++)
		if (strcmp(G_RIGHTS[INDEX].KEY, RIGHTS) == 0)
			*MASK = G_RIGHTS[INDEX].MASK;

	if (*MASK == 0)
	{
		/* "special": THE PAGE SENDS THE ORIGINAL MASK BACK UNCHANGED */
		*MASK = (DWORD)ARG_INT(ARGS, "mask", 0);
	}

	for (INDEX = 0; (APPLIES != NULL) && (G_APPLIES[INDEX].KEY != NULL);
		 INDEX++)
	{
		if (strcmp(G_APPLIES[INDEX].KEY, APPLIES) == 0)
			*FLAGS = G_APPLIES[INDEX].FLAGS;
	}

	if ((RIGHTS != NULL) && (strcmp(RIGHTS, "list") == 0))
		*FLAGS = LOCALMACRO__CI; /* LIST FOLDER CONTENTS: FOLDERS ONLY */

	if (!IS_DIR)
		*FLAGS = 0; /* A FILE HAS NO CHILDREN TO PASS ANYTHING ON TO */

	if (*MASK == 0)
		return (-1);

	return (0);
}
/* ********************* [^] RIGHTS AND APPLIES TO [^] ********************** */

/* ************************ [v] BACKUPS AND UNDO [v] ************************ */
#define LOCALMACRO__BACKUP_MAX 256

typedef struct S_ACL_BACKUP
{
	WCHAR	*PATH;
	WCHAR	*SDDL;
}	S_ACL_BACKUP;

static S_ACL_BACKUP	G_ACL_BACKUPS[LOCALMACRO__BACKUP_MAX];
static int			G_ACL_BACKUP_COUNT;
static WCHAR		G_ACL_BACKUP_LOG[MAX_PATH];

/* %PROGRAMDATA%\USRMNGR\acl_backup.log, CREATING THE FOLDER */
static const WCHAR *
	ACL_LOG_PATH(void)
{
	WCHAR	FOLDER[MAX_PATH];
	DWORD	LENGTH;

	if (G_ACL_BACKUP_LOG[0] != L'\0')
		return (G_ACL_BACKUP_LOG);

	LENGTH = GetEnvironmentVariableW(L"ProgramData", FOLDER, MAX_PATH);

	if ((LENGTH == 0) || (LENGTH > MAX_PATH - 40))
		lstrcpyW(FOLDER, L"C:\\ProgramData");

	lstrcatW(FOLDER, L"\\USRMNGR");
	CreateDirectoryW(FOLDER, NULL);
	_snwprintf(G_ACL_BACKUP_LOG, MAX_PATH, L"%s\\acl_backup.log", FOLDER);
	G_ACL_BACKUP_LOG[MAX_PATH - 1] = L'\0';
	return (G_ACL_BACKUP_LOG);
}

/* ONE LINE PER CHANGE: TIME <TAB> PATH <TAB> OLD OWNER AND DACL AS SDDL */
static void
	LOCALFUNCTION__ACL_LOG(const WCHAR *PATH, const WCHAR *SDDL)
{
	HANDLE		FILE_HANDLE;
	SYSTEMTIME	NOW;
	WCHAR		LINE[64];
	char		*PARTS[3];
	char		STAMP[64];
	DWORD		WRITTEN;
	int			INDEX;

	FILE_HANDLE = CreateFileW(
		ACL_LOG_PATH(),
		FILE_APPEND_DATA,
		FILE_SHARE_READ,
		NULL,
		OPEN_ALWAYS,
		FILE_ATTRIBUTE_NORMAL,
		NULL
	);

	if (FILE_HANDLE == INVALID_HANDLE_VALUE)
		return ;

	GetLocalTime(&NOW);
	_snwprintf(
		LINE,
		64,
		L"%04u-%02u-%02u %02u:%02u:%02u",
		NOW.wYear,
		NOW.wMonth,
		NOW.wDay,
		NOW.wHour,
		NOW.wMinute,
		NOW.wSecond
	);
	LINE[63] = L'\0';
	PARTS[0] = WIDE_TO_UTF8(LINE);
	PARTS[1] = WIDE_TO_UTF8(PATH);
	PARTS[2] = WIDE_TO_UTF8(SDDL);

	for (INDEX = 0; INDEX < 3; INDEX++)
	{
		if (PARTS[INDEX] != NULL)
		{
			WriteFile(
				FILE_HANDLE,
				PARTS[INDEX],
				(DWORD)strlen(PARTS[INDEX]),
				&WRITTEN,
				NULL
			);
		}

		if (INDEX < 2)
			snprintf(STAMP, sizeof(STAMP), "\t");
		else
			snprintf(STAMP, sizeof(STAMP), "\r\n");

		WriteFile(FILE_HANDLE, STAMP, (DWORD)strlen(STAMP), &WRITTEN, NULL);
		free(PARTS[INDEX]);
	}

	CloseHandle(FILE_HANDLE);
}

/* REMEMBERS SD (OWNER + DACL) OF PATH BEFORE A CHANGE */
static void
	LOCALFUNCTION__ACL_BACKUP_PUSH(const WCHAR *PATH, PSECURITY_DESCRIPTOR SD)
{
	WCHAR	*SDDL;
	int		INDEX;

	SDDL = NULL;

	if (
		!ConvertSecurityDescriptorToStringSecurityDescriptorW(
			SD,
			SDDL_REVISION_1,
			OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION,
			&SDDL,
			NULL
		)
	)
		return ;

	LOCALFUNCTION__ACL_LOG(PATH, SDDL);

	if (G_ACL_BACKUP_COUNT == LOCALMACRO__BACKUP_MAX)
	{
		free(G_ACL_BACKUPS[0].PATH);
		free(G_ACL_BACKUPS[0].SDDL);

		for (INDEX = 1; INDEX < LOCALMACRO__BACKUP_MAX; INDEX++)
			G_ACL_BACKUPS[INDEX - 1] = G_ACL_BACKUPS[INDEX];

		G_ACL_BACKUP_COUNT--;
	}

	G_ACL_BACKUPS[G_ACL_BACKUP_COUNT].PATH = _wcsdup(PATH);
	G_ACL_BACKUPS[G_ACL_BACKUP_COUNT].SDDL = _wcsdup(SDDL);
	G_ACL_BACKUP_COUNT++;
	LocalFree(SDDL);
}

/* THE NEWEST BACKUP OF PATH, -1 IF NONE */
static int
	LOCALFUNCTION__ACL_BACKUP_FIND(const WCHAR *PATH)
{
	int	INDEX;

	for (INDEX = G_ACL_BACKUP_COUNT - 1; INDEX >= 0; INDEX--)
	{
		if (
			(G_ACL_BACKUPS[INDEX].PATH != NULL) &&
			(lstrcmpiW(G_ACL_BACKUPS[INDEX].PATH, PATH) == 0)
		)
			return (INDEX);
	}

	return (-1);
}

static void
	LOCALFUNCTION__ACL_BACKUP_DROP(int AT)
{
	int	INDEX;

	if ((AT < 0) || (AT >= G_ACL_BACKUP_COUNT))
		return ;

	free(G_ACL_BACKUPS[AT].PATH);
	free(G_ACL_BACKUPS[AT].SDDL);

	for (INDEX = AT + 1; INDEX < G_ACL_BACKUP_COUNT; INDEX++)
		G_ACL_BACKUPS[INDEX - 1] = G_ACL_BACKUPS[INDEX];

	G_ACL_BACKUP_COUNT--;
}
/* ************************ [^] BACKUPS AND UNDO [^] ************************ */

/* **************************** [v] READING [v] ***************************** */
/*
# XP AND VISTA FUNCTIONS, LOOKED UP AT RUN TIME SO THE EXE STARTS ON
# WINDOWS 2000: GetInheritanceSourceW (THE "INHERITED FROM" COLUMN, EMPTY
# WITHOUT IT) AND TreeResetNamedSecurityInfoW ("REPLACE ALL CHILD
# PERMISSIONS", VISTA AND LATER ONLY).
*/
typedef DWORD (WINAPI *T_INHERITANCE_SOURCE)(
	LPWSTR,
	SE_OBJECT_TYPE,
	SECURITY_INFORMATION,
	BOOL,
	GUID **,
	DWORD,
	PACL,
	PVOID,
	PGENERIC_MAPPING,
	PINHERITED_FROMW
);
typedef DWORD (WINAPI *T_FREE_INHERITED)(PINHERITED_FROMW, USHORT, PVOID);
typedef DWORD (WINAPI *T_TREE_RESET)(
	LPWSTR,
	SE_OBJECT_TYPE,
	SECURITY_INFORMATION,
	PSID,
	PSID,
	PACL,
	PACL,
	BOOL,
	PVOID,
	int,
	PVOID
);

static FARPROC
	LOCALFUNCTION__ADVAPI(const char *NAME)
{
	HMODULE	ADVAPI;

	ADVAPI = GetModuleHandleW(L"advapi32.dll");

	if (ADVAPI == NULL)
		return (NULL);

	return (GetProcAddress(ADVAPI, NAME));
}

/* THE PAGE'S "path" AS A FULL PATH WITHOUT A TRAILING SLASH, IF IT EXISTS */
static WCHAR *
	LOCALFUNCTION__ACL_PATH(
		wv_value *ARGS,
		int *IS_DIR,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR	*ASKED;
	WCHAR	*FULL;
	DWORD	LENGTH;
	DWORD	ATTRIBUTES;

	ASKED = ARG_WIDE(ARGS, "path");

	if ((ASKED == NULL) || (ASKED[0] == L'\0'))
	{
		free(ASKED);
		FAIL_TEXT(ERR, ERR_SIZE, "No file or folder given");
		return (NULL);
	}

	LENGTH = GetFullPathNameW(ASKED, 0, NULL, NULL);
	FULL = NULL;

	if (LENGTH > 0)
		FULL = (WCHAR *)malloc((LENGTH + 1) * sizeof(WCHAR));

	if (
		(FULL == NULL) ||
		(GetFullPathNameW(ASKED, LENGTH + 1, FULL, NULL) == 0)
	)
	{
		free(ASKED);
		free(FULL);
		FAIL(ERR, ERR_SIZE, "That path is not valid", GetLastError());
		return (NULL);
	}

	free(ASKED);
	LENGTH = (DWORD)wcslen(FULL);

	while ((LENGTH > 3) && (FULL[LENGTH - 1] == L'\\'))
		FULL[--LENGTH] = L'\0';

	ATTRIBUTES = GetFileAttributesW(FULL);

	if (ATTRIBUTES == INVALID_FILE_ATTRIBUTES)
	{
		FAIL(ERR, ERR_SIZE, "Cannot open that file or folder", GetLastError());
		free(FULL);
		return (NULL);
	}

	*IS_DIR = (ATTRIBUTES & FILE_ATTRIBUTE_DIRECTORY) != 0;
	return (FULL);
}

/*
# OWNER AND DACL OF PATH. FREE *SD WITH LocalFree().
# - DENIED: RETRIED THROUGH A HANDLE OPENED WITH BACKUP SEMANTICS, WHICH THE
#   WORKER'S SeBackupPrivilege LETS THROUGH.
*/
static DWORD
	LOCALFUNCTION__ACL_READ(
		const WCHAR *PATH,
		PSECURITY_DESCRIPTOR *SD,
		PSID *OWNER,
		PACL *DACL
	)
{
	DWORD	STATUS;
	HANDLE	FILE_HANDLE;

	*SD = NULL;
	STATUS = GetNamedSecurityInfoW(
		(LPWSTR)PATH,
		SE_FILE_OBJECT,
		OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION,
		OWNER,
		NULL,
		DACL,
		NULL,
		SD
	);

	if (STATUS != ERROR_ACCESS_DENIED)
		return (STATUS);

	FILE_HANDLE = CreateFileW(
		PATH,
		READ_CONTROL,
		FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
		NULL,
		OPEN_EXISTING,
		FILE_FLAG_BACKUP_SEMANTICS,
		NULL
	);

	if (FILE_HANDLE == INVALID_HANDLE_VALUE)
		return (STATUS);

	STATUS = GetSecurityInfo(
		FILE_HANDLE,
		SE_FILE_OBJECT,
		OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION,
		OWNER,
		NULL,
		DACL,
		NULL,
		SD
	);
	CloseHandle(FILE_HANDLE);
	return (STATUS);
}

static int
	LOCALFUNCTION__ACL_IS_PROTECTED(PSECURITY_DESCRIPTOR SD)
{
	SECURITY_DESCRIPTOR_CONTROL	CONTROL;
	DWORD						REVISION;

	if (!GetSecurityDescriptorControl(SD, &CONTROL, &REVISION))
		return (0);

	return ((CONTROL & SE_DACL_PROTECTED) != 0);
}

/* WRITES THE WHOLE STATE OF PATH, THE ANSWER OF EVERY acl.* COMMAND */
static int
	LOCALFUNCTION__ACL_STATE(
		const WCHAR *PATH,
		int IS_DIR,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	PSECURITY_DESCRIPTOR	SD;
	PSID					OWNER;
	PACL					DACL;
	DWORD					STATUS;
	DWORD					INDEX;
	ACE_HEADER				*ACE;
	ACCESS_ALLOWED_ACE		*ENTRY;
	INHERITED_FROMW			*FROM;
	GENERIC_MAPPING			MAPPING;
	T_INHERITANCE_SOURCE	SOURCE;
	T_FREE_INHERITED		RELEASE;

	OWNER = NULL;
	DACL = NULL;
	FROM = NULL;
	RELEASE = NULL;
	STATUS = LOCALFUNCTION__ACL_READ(PATH, &SD, &OWNER, &DACL);

	if (STATUS != ERROR_SUCCESS)
		return (FAIL(ERR, ERR_SIZE, "Reading the permissions", STATUS));

	if ((DACL != NULL) && (DACL->AceCount > 0))
	{
		/* WHERE EACH INHERITED ENTRY COMES FROM: "INHERITED FROM" COLUMN */
		FROM =
			(INHERITED_FROMW *)calloc(DACL->AceCount, sizeof(INHERITED_FROMW));
		MAPPING.GenericRead = FILE_GENERIC_READ;
		MAPPING.GenericWrite = FILE_GENERIC_WRITE;
		MAPPING.GenericExecute = FILE_GENERIC_EXECUTE;
		MAPPING.GenericAll = FILE_ALL_ACCESS;
		SOURCE = (T_INHERITANCE_SOURCE)(void *)LOCALFUNCTION__ADVAPI(
			"GetInheritanceSourceW"
		);
		RELEASE = (T_FREE_INHERITED)(void *)LOCALFUNCTION__ADVAPI(
			"FreeInheritedFromArray"
		);

		if (
			(FROM != NULL) &&
			(
				(SOURCE == NULL) ||
				(RELEASE == NULL) ||
				(
					SOURCE(
						(LPWSTR)PATH,
						SE_FILE_OBJECT,
						DACL_SECURITY_INFORMATION,
						IS_DIR,
						NULL,
						0,
						DACL,
						NULL,
						&MAPPING,
						FROM
					) != ERROR_SUCCESS
				)
			)
		)
		{
			free(FROM);
			FROM = NULL;
		}
	}

	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "path");
	JSON_WSTRING(REPLY, PATH);
	JSON_KEY(REPLY, "is_dir");
	JSON_BOOL(REPLY, IS_DIR);
	JSON_KEY(REPLY, "owner");

	if (OWNER != NULL)
		JSON_ACCOUNT(REPLY, OWNER);
	else
		JSON_NULL(REPLY);

	JSON_KEY(REPLY, "protected");
	JSON_BOOL(REPLY, LOCALFUNCTION__ACL_IS_PROTECTED(SD));
	JSON_KEY(REPLY, "null_dacl");
	JSON_BOOL(REPLY, DACL == NULL);
	JSON_KEY(REPLY, "can_undo");
	JSON_BOOL(REPLY, LOCALFUNCTION__ACL_BACKUP_FIND(PATH) >= 0);
	JSON_KEY(REPLY, "backup_log");
	JSON_WSTRING(REPLY, ACL_LOG_PATH());
	JSON_KEY(REPLY, "entries");
	JSON_ARRAY_BEGIN(REPLY);

	for (INDEX = 0; (DACL != NULL) && (INDEX < DACL->AceCount); INDEX++)
	{
		if (!GetAce(DACL, INDEX, (LPVOID *)&ACE))
			continue ;

		JSON_OBJECT_BEGIN(REPLY);
		JSON_KEY(REPLY, "index");
		JSON_INT(REPLY, INDEX);
		JSON_KEY(REPLY, "flags");
		JSON_INT(REPLY, ACE->AceFlags);
		JSON_KEY(REPLY, "inherited");
		JSON_BOOL(REPLY, (ACE->AceFlags & INHERITED_ACE) != 0);
		JSON_KEY(REPLY, "inherited_from");

		if ((FROM != NULL) && (FROM[INDEX].AncestorName != NULL))
			JSON_WSTRING(REPLY, FROM[INDEX].AncestorName);
		else
			JSON_NULL(REPLY);

		JSON_KEY(REPLY, "applies");
		JSON_STRING(
			REPLY,
			LOCALFUNCTION__ACL_APPLIES_KEY(ACE->AceFlags, IS_DIR)
		);
		JSON_KEY(REPLY, "no_propagate");
		JSON_BOOL(REPLY, (ACE->AceFlags & NO_PROPAGATE_INHERIT_ACE) != 0);

		if (
			(ACE->AceType == ACCESS_ALLOWED_ACE_TYPE) ||
			(ACE->AceType == ACCESS_DENIED_ACE_TYPE)
		)
		{
			/* ALLOWED AND DENIED ACES SHARE ONE LAYOUT */
			ENTRY = (ACCESS_ALLOWED_ACE *)ACE;
			JSON_KEY(REPLY, "type");

			if (ACE->AceType == ACCESS_ALLOWED_ACE_TYPE)
				JSON_STRING(REPLY, "allow");
			else
				JSON_STRING(REPLY, "deny");

			JSON_KEY(REPLY, "mask");
			JSON_INT(REPLY, ENTRY->Mask);
			JSON_KEY(REPLY, "rights");
			JSON_STRING(
				REPLY,
				LOCALFUNCTION__ACL_RIGHTS_KEY(
					ENTRY->Mask,
					ACE->AceFlags,
					IS_DIR
				)
			);
			JSON_KEY(REPLY, "account");
			JSON_ACCOUNT(REPLY, (PSID)&ENTRY->SidStart);
		}
		else
		{
			/* OBJECT AND CALLBACK ACES: SHOWN, KEPT, NEVER EDITED HERE */
			JSON_KEY(REPLY, "type");
			JSON_STRING(REPLY, "other");
			JSON_KEY(REPLY, "ace_type");
			JSON_INT(REPLY, ACE->AceType);
		}

		JSON_OBJECT_END(REPLY);
	}

	JSON_ARRAY_END(REPLY);
	JSON_OBJECT_END(REPLY);

	if (FROM != NULL)
	{
		RELEASE(FROM, DACL->AceCount, NULL);
		free(FROM);
	}

	LocalFree(SD);
	return (0);
}

/* ARGS: path */
static int
	CMD_ACL_GET(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	WCHAR	*PATH;
	int		IS_DIR;
	int		RESULT;

	PATH = LOCALFUNCTION__ACL_PATH(ARGS, &IS_DIR, ERR, ERR_SIZE);

	if (PATH == NULL)
		return (-1);

	RESULT = LOCALFUNCTION__ACL_STATE(PATH, IS_DIR, REPLY, ERR, ERR_SIZE);
	free(PATH);
	return (RESULT);
}
/* **************************** [^] READING [^] ***************************** */

/* **************************** [v] WRITING [v] ***************************** */
static int
	LOCALFUNCTION__ACL_IS_DENY_TYPE(BYTE TYPE)
{
	return (
		(TYPE == ACCESS_DENIED_ACE_TYPE) ||
		(TYPE == ACCESS_DENIED_OBJECT_ACE_TYPE) ||
		(TYPE == ACCESS_DENIED_CALLBACK_ACE_TYPE) ||
		(TYPE == ACCESS_DENIED_CALLBACK_OBJECT_ACE_TYPE)
	);
}

/* ONE NEW ENTRY TO PUT IN, FOR LOCALFUNCTION__ACL_REBUILD */
typedef struct S_ACL_ADD
{
	BYTE	TYPE;
	BYTE	FLAGS;
	DWORD	MASK;
	PSID	SID;
}	S_ACL_ADD;

/*
# A NEW DACL FROM OLD, IN THE ORDER WINDOWS EXPECTS (CANONICAL ORDER):
# - DENY ENTRIES FIRST, THEN ALLOW ENTRIES, ADD AT THE END OF ITS GROUP.
# - SKIP: THE INDEX OF AN ENTRY TO LEAVE OUT (-1 FOR NONE).
# - INHERITED ENTRIES ARE LEFT OUT (WINDOWS RE-ADDS THEM FROM THE PARENT),
#   OR WITH CONVERT KEPT AS ENTRIES OF THEIR OWN - "TURN OFF INHERITANCE,
#   KEEP A COPY". FREE THE RESULT WITH free().
*/
static PACL
	LOCALFUNCTION__ACL_REBUILD(
		PACL OLD,
		int SKIP,
		const S_ACL_ADD *ADD,
		int CONVERT
	)
{
	PACL		NEW;
	ACE_HEADER	*ACE;
	ACE_HEADER	*COPY;
	DWORD		SIZE;
	DWORD		INDEX;
	int			PASS;
	int			INHERITED;
	BOOL		ADDED;
	BYTE		REVISION;

	SIZE = sizeof(ACL) + 16;
	REVISION = ACL_REVISION;

	for (INDEX = 0; (OLD != NULL) && (INDEX < OLD->AceCount); INDEX++)
		if (GetAce(OLD, INDEX, (LPVOID *)&ACE))
			SIZE += ACE->AceSize;

	if ((OLD != NULL) && (OLD->AclRevision > REVISION))
		REVISION = OLD->AclRevision;

	if (ADD != NULL)
		SIZE += sizeof(ACCESS_ALLOWED_ACE) + GetLengthSid(ADD->SID);

	SIZE = (SIZE + 3) & ~(DWORD)3;
	NEW = (PACL)malloc(SIZE);

	if ((NEW == NULL) || !InitializeAcl(NEW, SIZE, REVISION))
	{
		free(NEW);
		return (NULL);
	}

	for (PASS = 0; PASS < 2; PASS++)
	{
		for (INDEX = 0; (OLD != NULL) && (INDEX < OLD->AceCount); INDEX++)
		{
			if (((int)INDEX == SKIP) || !GetAce(OLD, INDEX, (LPVOID *)&ACE))
				continue ;

			INHERITED = (ACE->AceFlags & INHERITED_ACE) != 0;

			if (
				(INHERITED && !CONVERT) ||
				(LOCALFUNCTION__ACL_IS_DENY_TYPE(ACE->AceType) != (PASS == 0))
			)
				continue ;

			if (!AddAce(NEW, REVISION, MAXDWORD, ACE, ACE->AceSize))
			{
				free(NEW);
				return (NULL);
			}

			if (INHERITED && GetAce(NEW, NEW->AceCount - 1, (LPVOID *)&COPY))
				COPY->AceFlags &= ~INHERITED_ACE;
		}

		if (
			(ADD != NULL) &&
			((ADD->TYPE == ACCESS_DENIED_ACE_TYPE) == (PASS == 0))
		)
		{
			if (ADD->TYPE == ACCESS_DENIED_ACE_TYPE)
				ADDED = AddAccessDeniedAceEx(
					NEW,
					REVISION,
					ADD->FLAGS,
					ADD->MASK,
					ADD->SID
				);
			else
				ADDED = AddAccessAllowedAceEx(
					NEW,
					REVISION,
					ADD->FLAGS,
					ADD->MASK,
					ADD->SID
				);

			if (!ADDED)
			{
				free(NEW);
				return (NULL);
			}
		}
	}

	return (NEW);
}

/* THE SECURITY_INFORMATION BIT THAT TURNS INHERITANCE OFF (1) OR ON (0) */
static SECURITY_INFORMATION
	LOCALFUNCTION__ACL_PROTECT_BIT(int PROTECT)
{
	if (PROTECT)
		return (PROTECTED_DACL_SECURITY_INFORMATION);

	return (UNPROTECTED_DACL_SECURITY_INFORMATION);
}

/* PUTS DACL ON PATH, KEEPING OR SETTING "PROTECTED" (INHERITANCE OFF) */
static DWORD
	LOCALFUNCTION__ACL_WRITE(const WCHAR *PATH, PACL DACL, int PROTECT)
{
	return (SetNamedSecurityInfoW(
		(LPWSTR)PATH,
		SE_FILE_OBJECT,
		DACL_SECURITY_INFORMATION | LOCALFUNCTION__ACL_PROTECT_BIT(PROTECT),
		NULL,
		NULL,
		DACL,
		NULL
	));
}

/*
# IS ENTRY INDEX STILL THE ONE THE PAGE SHOWED? THE PAGE SENDS
# expect: { sid, mask, flags } SO A CHANGE MADE ELSEWHERE IN THE MEANTIME
# IS NOT OVERWRITTEN BY MISTAKE.
*/
static int
	LOCALFUNCTION__ACL_MATCHES(PACL DACL, int INDEX, wv_value *EXPECT)
{
	ACE_HEADER			*ACE;
	ACCESS_ALLOWED_ACE	*ENTRY;
	char				*SID;
	const char			*WANT;
	int					SAME;

	if (
		(DACL == NULL) ||
		(INDEX < 0) ||
		((DWORD)INDEX >= DACL->AceCount) ||
		!GetAce(DACL, (DWORD)INDEX, (LPVOID *)&ACE)
	)
		return (0);

	if (
		(ACE->AceType != ACCESS_ALLOWED_ACE_TYPE) &&
		(ACE->AceType != ACCESS_DENIED_ACE_TYPE)
	)
		return (0);

	if (ACE->AceFlags & INHERITED_ACE)
		return (0);

	ENTRY = (ACCESS_ALLOWED_ACE *)ACE;
	SID = SID_TO_TEXT((PSID)&ENTRY->SidStart);
	WANT = ARG_STRING(EXPECT, "sid");
	SAME = (SID != NULL) && (WANT != NULL) && (strcmp(SID, WANT) == 0) &&
		((DWORD)ARG_INT(EXPECT, "mask", -1) == ENTRY->Mask) &&
		(ARG_INT(EXPECT, "flags", -1) == ACE->AceFlags);
	free(SID);
	return (SAME);
}

/*
# THE ONE ROUTINE BEHIND acl.save, acl.delete AND acl.inheritance.
# - INDEX: THE ENTRY TO REPLACE OR REMOVE, -1 FOR NONE.
# - ADD:   THE NEW ENTRY, OR NULL.
# - PROTECT: -1 KEEPS INHERITANCE AS IT IS, 0 TURNS IT ON, 1 OFF.
*/
static int
	LOCALFUNCTION__ACL_CHANGE(
		wv_value *ARGS,
		int INDEX,
		S_ACL_ADD *ADD,
		int PROTECT,
		int CONVERT,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR					*PATH;
	PSECURITY_DESCRIPTOR	SD;
	PSID					OWNER;
	PACL					DACL;
	PACL					NEW;
	DWORD					STATUS;
	int						IS_DIR;
	int						RESULT;

	PATH = LOCALFUNCTION__ACL_PATH(ARGS, &IS_DIR, ERR, ERR_SIZE);

	if (PATH == NULL)
		return (-1);

	SD = NULL;
	NEW = NULL;
	RESULT = 0;
	STATUS = LOCALFUNCTION__ACL_READ(PATH, &SD, &OWNER, &DACL);

	if (STATUS != ERROR_SUCCESS)
	{
		RESULT = FAIL(ERR, ERR_SIZE, "Reading the permissions", STATUS);
		goto LOCALLABEL__DONE;
	}

	if (
		(INDEX >= 0) &&
		!LOCALFUNCTION__ACL_MATCHES(DACL, INDEX, wv_get(ARGS, "expect"))
	)
	{
		RESULT = FAIL_TEXT(
			ERR,
			ERR_SIZE,
			"These permissions were changed in the meantime. They have been "
			"reloaded; please try again."
		);
		goto LOCALLABEL__DONE;
	}

	if (ADD != NULL)
	{
		if (!IS_DIR)
			ADD->FLAGS = 0;
	}

	if (PROTECT < 0)
		PROTECT = LOCALFUNCTION__ACL_IS_PROTECTED(SD);

	NEW = LOCALFUNCTION__ACL_REBUILD(DACL, INDEX, ADD, CONVERT);

	if (NEW == NULL)
	{
		RESULT =
			FAIL(ERR, ERR_SIZE, "Building the new permissions", GetLastError());
		goto LOCALLABEL__DONE;
	}

	LOCALFUNCTION__ACL_BACKUP_PUSH(PATH, SD);
	STATUS = LOCALFUNCTION__ACL_WRITE(PATH, NEW, PROTECT);

	if (STATUS != ERROR_SUCCESS)
	{
		LOCALFUNCTION__ACL_BACKUP_DROP(LOCALFUNCTION__ACL_BACKUP_FIND(PATH));

		if (STATUS == ERROR_ACCESS_DENIED)
			RESULT = FAIL(
				ERR,
				ERR_SIZE,
				"Saving the permissions (take ownership first)",
				STATUS
			);
		else
			RESULT = FAIL(ERR, ERR_SIZE, "Saving the permissions", STATUS);

		goto LOCALLABEL__DONE;
	}

LOCALLABEL__DONE:
	if (RESULT != 0)
	{
		/* EITHER WAY THE PAGE GETS THE CURRENT STATE BACK TO SHOW */
		LOCALFUNCTION__ACL_STATE(PATH, IS_DIR, REPLY, ERR + strlen(ERR), 0);
	}
	else
		RESULT = LOCALFUNCTION__ACL_STATE(PATH, IS_DIR, REPLY, ERR, ERR_SIZE);

	free(NEW);

	if (SD != NULL)
		LocalFree(SD);

	free(PATH);
	return (RESULT);
}

/*
# GIVES SID AT LEAST MASK ON A FOLDER, FOR IT, ITS SUBFOLDERS AND FILES (THE
# PERMISSIONS TAB'S "ALL"). AN ALLOW ENTRY THAT ALREADY HAS ALL OF MASK FOR
# ALL OF THAT (OR NO DACL: EVERYONE HAS EVERYTHING) LEAVES THE FOLDER AS IT
# IS. OTHERWISE WINDOWS ADDS MASK TO SID'S OWN ENTRY (GRANT_ACCESS): NEVER
# LESS THAN BEFORE, NEVER A DENY TAKEN AWAY. THE OLD PERMISSIONS GO ON THE
# UNDO LIST LIKE ANY OTHER CHANGE. *CHANGED: 1 WHEN THE FOLDER CHANGED.
# 0 OR A WINDOWS ERROR.
*/
static DWORD
	ACL_GRANT(const WCHAR *PATH, PSID SID, DWORD MASK, int *CHANGED)
{
	EXPLICIT_ACCESSW		ACCESS;
	PSECURITY_DESCRIPTOR	SD;
	ACCESS_ALLOWED_ACE		*ACE;
	PSID					OWNER;
	PACL					DACL;
	PACL					NEW;
	DWORD					STATUS;
	DWORD					INDEX;
	BYTE					ALL;
	int						HAS;

	*CHANGED = 0;
	STATUS = LOCALFUNCTION__ACL_READ(PATH, &SD, &OWNER, &DACL);

	if (STATUS != ERROR_SUCCESS)
		return (STATUS);

	ALL = LOCALMACRO__CI | LOCALMACRO__OI;
	HAS = (DACL == NULL);

	for (INDEX = 0; (DACL != NULL) && (INDEX < DACL->AceCount) && !HAS; INDEX++)
	{
		if (
			!GetAce(DACL, INDEX, (LPVOID *)&ACE) ||
			(ACE->Header.AceType != ACCESS_ALLOWED_ACE_TYPE) ||
			!EqualSid(SID, (PSID)&ACE->SidStart)
		)
			continue ;

		HAS = ((ACL_MAP_GENERIC(ACE->Mask) & MASK) == MASK) &&
			((ACE->Header.AceFlags & ALL) == ALL) &&
			!(ACE->Header.AceFlags & LOCALMACRO__IO);
	}

	NEW = NULL;

	if (!HAS)
	{
		memset(&ACCESS, 0, sizeof(ACCESS));
		ACCESS.grfAccessPermissions = MASK;
		ACCESS.grfAccessMode = GRANT_ACCESS;
		ACCESS.grfInheritance = SUB_CONTAINERS_AND_OBJECTS_INHERIT;
		BuildTrusteeWithSidW(&ACCESS.Trustee, SID);
		STATUS = SetEntriesInAclW(1, &ACCESS, DACL, &NEW);
	}

	if (!HAS && (STATUS == ERROR_SUCCESS))
	{
		LOCALFUNCTION__ACL_BACKUP_PUSH(PATH, SD);
		STATUS = LOCALFUNCTION__ACL_WRITE(PATH, NEW, -1);

		if (STATUS == ERROR_SUCCESS)
			*CHANGED = 1;
	}

	if (NEW != NULL)
		LocalFree(NEW);

	if (SD != NULL)
		LocalFree(SD);

	return (STATUS);
}

/*
# ADDS AN ENTRY (index -1) OR REPLACES ENTRY index.
# ARGS: path, index, expect, sid, type ("allow"/"deny"), rights, applies, mask
*/
static int
	CMD_ACL_SAVE(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	S_ACL_ADD	ADD;
	const char	*TYPE;
	int			RESULT;

	ADD.SID = TEXT_TO_SID(ARG_STRING(ARGS, "sid"));

	if (ADD.SID == NULL)
		return (FAIL_TEXT(ERR, ERR_SIZE, "Pick an account first"));

	TYPE = ARG_STRING(ARGS, "type");
	ADD.TYPE = ACCESS_ALLOWED_ACE_TYPE;

	if ((TYPE != NULL) && (strcmp(TYPE, "deny") == 0))
		ADD.TYPE = ACCESS_DENIED_ACE_TYPE;

	if (LOCALFUNCTION__ACL_PARSE_ENTRY(ARGS, 1, &ADD.MASK, &ADD.FLAGS) != 0)
	{
		LocalFree(ADD.SID);
		return (FAIL_TEXT(ERR, ERR_SIZE, "Pick the permissions to give"));
	}

	RESULT = LOCALFUNCTION__ACL_CHANGE(
		ARGS,
		(int)ARG_INT(ARGS, "index", -1),
		&ADD,
		-1,
		0,
		REPLY,
		ERR,
		ERR_SIZE
	);
	LocalFree(ADD.SID);
	return (RESULT);
}

/* ARGS: path, index, expect */
static int
	CMD_ACL_DELETE(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	int	INDEX;

	INDEX = (int)ARG_INT(ARGS, "index", -1);

	if (INDEX < 0)
		return (FAIL_TEXT(ERR, ERR_SIZE, "Pick an entry to remove"));

	return (LOCALFUNCTION__ACL_CHANGE(
		ARGS,
		INDEX,
		NULL,
		-1,
		0,
		REPLY,
		ERR,
		ERR_SIZE
	));
}

/*
# ARGS: path, enabled, keep
# - enabled: true  -> INHERIT FROM THE PARENT AGAIN, KEEP OWN ENTRIES.
# - enabled: false -> STOP INHERITING; keep: true COPIES THE INHERITED
#   ENTRIES AS OWN ONES, keep: false DROPS THEM.
*/
static int
	CMD_ACL_INHERITANCE(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	int	ENABLED;

	ENABLED = ARG_BOOL(ARGS, "enabled", 1);

	if (ENABLED)
		return (LOCALFUNCTION__ACL_CHANGE(
			ARGS,
			-1,
			NULL,
			0,
			0,
			REPLY,
			ERR,
			ERR_SIZE
		));

	return (LOCALFUNCTION__ACL_CHANGE(
		ARGS,
		-1,
		NULL,
		1,
		ARG_BOOL(ARGS, "keep", 1),
		REPLY,
		ERR,
		ERR_SIZE
	));
}

/* ARGS: path, sid. NEEDS SeTakeOwnership/SeRestore, WHICH THE WORKER HAS */
static int
	CMD_ACL_OWNER(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	WCHAR					*PATH;
	PSECURITY_DESCRIPTOR	SD;
	PSID					OWNER;
	PSID					NEW_OWNER;
	PACL					DACL;
	DWORD					STATUS;
	int						IS_DIR;
	int						RESULT;

	NEW_OWNER = TEXT_TO_SID(ARG_STRING(ARGS, "sid"));

	if (NEW_OWNER == NULL)
		return (FAIL_TEXT(ERR, ERR_SIZE, "Pick an account first"));

	PATH = LOCALFUNCTION__ACL_PATH(ARGS, &IS_DIR, ERR, ERR_SIZE);

	if (PATH == NULL)
	{
		LocalFree(NEW_OWNER);
		return (-1);
	}

	RESULT = 0;

	if (LOCALFUNCTION__ACL_READ(PATH, &SD, &OWNER, &DACL) == ERROR_SUCCESS)
	{
		LOCALFUNCTION__ACL_BACKUP_PUSH(PATH, SD);
		LocalFree(SD);
	}

	STATUS = SetNamedSecurityInfoW(
		PATH,
		SE_FILE_OBJECT,
		OWNER_SECURITY_INFORMATION,
		NEW_OWNER,
		NULL,
		NULL,
		NULL
	);

	if (STATUS != ERROR_SUCCESS)
	{
		LOCALFUNCTION__ACL_BACKUP_DROP(LOCALFUNCTION__ACL_BACKUP_FIND(PATH));
		RESULT = FAIL(ERR, ERR_SIZE, "Changing the owner", STATUS);
	}
	else
		RESULT = LOCALFUNCTION__ACL_STATE(PATH, IS_DIR, REPLY, ERR, ERR_SIZE);

	LocalFree(NEW_OWNER);
	free(PATH);
	return (RESULT);
}

/*
# ARGS: path. "REPLACE ALL CHILD OBJECT PERMISSION ENTRIES": EVERY FILE AND
# FOLDER BELOW LOSES ITS OWN ENTRIES AND INHERITS FROM THIS FOLDER. THE
# CHILDREN'S OLD PERMISSIONS ARE NOT BACKED UP: THE PAGE ASKS FIRST.
*/
static int
	CMD_ACL_RESET_CHILDREN(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR					*PATH;
	PSECURITY_DESCRIPTOR	SD;
	PSID					OWNER;
	PACL					DACL;
	PACL					OWN;
	T_TREE_RESET			RESET;
	DWORD					STATUS;
	int						IS_DIR;
	int						PROTECT;
	int						RESULT;

	PATH = LOCALFUNCTION__ACL_PATH(ARGS, &IS_DIR, ERR, ERR_SIZE);

	if (PATH == NULL)
		return (-1);

	if (!IS_DIR)
	{
		free(PATH);
		return (FAIL_TEXT(ERR, ERR_SIZE, "A file has no children"));
	}

	STATUS = LOCALFUNCTION__ACL_READ(PATH, &SD, &OWNER, &DACL);

	if (STATUS != ERROR_SUCCESS)
	{
		free(PATH);
		return (FAIL(ERR, ERR_SIZE, "Reading the permissions", STATUS));
	}

	PROTECT = LOCALFUNCTION__ACL_IS_PROTECTED(SD);
	OWN = LOCALFUNCTION__ACL_REBUILD(DACL, -1, NULL, 0);
	LOCALFUNCTION__ACL_BACKUP_PUSH(PATH, SD);
	STATUS = ERROR_NOT_ENOUGH_MEMORY;
	RESET = (T_TREE_RESET)(void *)LOCALFUNCTION__ADVAPI(
		"TreeResetNamedSecurityInfoW"
	);

	if ((OWN != NULL) && (RESET == NULL))
		STATUS = ERROR_CALL_NOT_IMPLEMENTED; /* BEFORE VISTA */

	if ((OWN != NULL) && (RESET != NULL))
		STATUS = RESET(
			PATH,
			SE_FILE_OBJECT,
			DACL_SECURITY_INFORMATION | LOCALFUNCTION__ACL_PROTECT_BIT(PROTECT),
			NULL,
			NULL,
			OWN,
			NULL,
			FALSE,
			NULL,
			ProgressInvokeNever,
			NULL
		);

	RESULT = 0;

	if (STATUS != ERROR_SUCCESS)
		RESULT = FAIL(ERR, ERR_SIZE, "Resetting the children", STATUS);
	else
		RESULT = LOCALFUNCTION__ACL_STATE(PATH, IS_DIR, REPLY, ERR, ERR_SIZE);

	free(OWN);
	LocalFree(SD);
	free(PATH);
	return (RESULT);
}

/* ARGS: path. PUTS BACK THE OWNER AND PERMISSIONS OF BEFORE THE LAST CHANGE */
static int
	CMD_ACL_UNDO(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	WCHAR					*PATH;
	PSECURITY_DESCRIPTOR	SD;
	PSID					OWNER;
	PACL					DACL;
	BOOL					PRESENT;
	BOOL					DEFAULTED;
	SECURITY_INFORMATION	INFO;
	DWORD					STATUS;
	int						IS_DIR;
	int						AT;
	int						RESULT;

	PATH = LOCALFUNCTION__ACL_PATH(ARGS, &IS_DIR, ERR, ERR_SIZE);

	if (PATH == NULL)
		return (-1);

	AT = LOCALFUNCTION__ACL_BACKUP_FIND(PATH);

	if (AT < 0)
	{
		free(PATH);
		return (FAIL_TEXT(ERR, ERR_SIZE, "Nothing to undo for this item"));
	}

	SD = NULL;
	OWNER = NULL;
	DACL = NULL;

	if (
		!ConvertStringSecurityDescriptorToSecurityDescriptorW(
			G_ACL_BACKUPS[AT].SDDL, SDDL_REVISION_1, &SD, NULL
		)
	)
	{
		free(PATH);
		return (FAIL(ERR, ERR_SIZE, "Reading the backup", GetLastError()));
	}

	GetSecurityDescriptorOwner(SD, &OWNER, &DEFAULTED);
	GetSecurityDescriptorDacl(SD, &PRESENT, &DACL, &DEFAULTED);
	INFO = DACL_SECURITY_INFORMATION |
		LOCALFUNCTION__ACL_PROTECT_BIT(LOCALFUNCTION__ACL_IS_PROTECTED(SD));

	if (OWNER != NULL)
		INFO |= OWNER_SECURITY_INFORMATION;

	STATUS = SetNamedSecurityInfoW(
		PATH,
		SE_FILE_OBJECT,
		INFO,
		OWNER,
		NULL,
		DACL,
		NULL
	);
	LocalFree(SD);

	if (STATUS != ERROR_SUCCESS)
	{
		free(PATH);
		return (FAIL(ERR, ERR_SIZE, "Undoing the change", STATUS));
	}

	LOCALFUNCTION__ACL_BACKUP_DROP(AT);
	RESULT = LOCALFUNCTION__ACL_STATE(PATH, IS_DIR, REPLY, ERR, ERR_SIZE);
	free(PATH);
	return (RESULT);
}
/* **************************** [^] WRITING [^] ***************************** */

#endif /* ACL_H */
