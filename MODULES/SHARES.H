/******************************************************************************\
# H - SHARES                                     #       Maximum Tension       #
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
|*|                                  SHARES                                  |*|
|*|__________________________________________________________________________|*|
|*|             ________                                                     |*|
|*| NETWORK SHARES (SMB) OF THIS PC: LIST THEM WITH WHO MAY USE THEM, SHARE  |*|
|*| A FOLDER FOR ONE ACCOUNT, CHANGE WHO HAS ACCESS, TURN SMB ENCRYPTION ON  |*|
|*| OR OFF AND STOP SHARING. THE SAME JOB AS THE OLD USRMNGR.bat, MINUS THE  |*|
|*| FIREWALL. SHARE ACCESS IS CHECKED ON TOP OF THE FOLDER'S OWN             |*|
|*| PERMISSIONS: SOMEONE NEEDS BOTH.                                         |*|
|*|__________________________________________________________________________|*|
|*'..........................................................................'*|
|* :                                                                        : *|
|* :  v [PAGE (JAVASCRIPT)]                                                 : *|
|* : 1|                                                                     : *|
|* : 2| await usrmngr.call("shares.list", {});                              : *|
|* : 3| await usrmngr.call("shares.create", { path: "D:\\Shared",           : *|
|* : 4|     name: "Shared$", sid: "S-1-5-21-...", rights: "full",           : *|
|* : 5|     encrypt: true });                                               : *|
|* : 6| await usrmngr.call("shares.access", { name: "Shared$",              : *|
|* : 7|     sid: "S-1-1-0", rights: null });                                : *|
|* : 8| await usrmngr.call("shares.delete", { name: "Shared$" });           : *|
|* : 9|                                                                     : *|
|* :                                                                        : *|
|* '........................................................................' *|
\******************************************************************************/

#ifndef SHARES_H
#define SHARES_H 202611 /* VERSION */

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
 * static void				JSON_ACCOUNT(S_JSON *, PSID);
 * static PSID				TEXT_TO_SID(const char *);
 * static char				*SID_TO_TEXT(PSID);
 * static void				ERROR_TEXT(DWORD, char *, size_t);
 * static const char		*ARG_STRING(wv_value *, const char *);
 * static WCHAR				*ARG_WIDE(wv_value *, const char *);
 * static int				ARG_BOOL(wv_value *, const char *, int);
 */
#include "ACL.H"
/******* """""""
 * static DWORD	ACL_MAP_GENERIC(DWORD);
 * static DWORD	ACL_GRANT(const WCHAR *, PSID, DWORD, int *);
 * #define RIGHTS_FULL
 * #define RIGHTS_MODIFY
 * #define RIGHTS_READ_EXECUTE
 */
#include <lm.h>
/******* """"""
 * NET_API_STATUS	NetShareEnum(
 * 	LMSTR, DWORD, LPBYTE *, DWORD, LPDWORD, LPDWORD, LPDWORD
 * );
 * NET_API_STATUS	NetShareAdd(LMSTR, DWORD, LPBYTE, LPDWORD);
 * NET_API_STATUS	NetShareGetInfo(LMSTR, LMSTR, DWORD, LPBYTE *);
 * NET_API_STATUS	NetShareSetInfo(LMSTR, LMSTR, DWORD, LPBYTE, LPDWORD);
 * NET_API_STATUS	NetShareDel(LMSTR, LMSTR, DWORD);
 * NET_API_STATUS	NetApiBufferFree(LPVOID);
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* *************************** [v] CONSTANTS [v] **************************** */
/* OLDER MINGW HEADERS STOP BEFORE WINDOWS 8 ADDED SMB ENCRYPTION */
#ifndef SHI1005_FLAGS_ENCRYPT_DATA
#define SHI1005_FLAGS_ENCRYPT_DATA 0X8000
#endif /* !SHI1005_FLAGS_ENCRYPT_DATA */

/* THE THREE SHARE PERMISSIONS OF WINDOWS' "ADVANCED SHARING" DIALOG */
#define SHARE_FULL 0X1F01FF
#define SHARE_CHANGE 0X1301BF
#define SHARE_READ 0X1200A9

static DWORD
	LOCALFUNCTION__SHARE_MASK(const char *RIGHTS)
{
	if (RIGHTS == NULL)
		return (0);

	if (strcmp(RIGHTS, "full") == 0)
		return (SHARE_FULL);

	if (strcmp(RIGHTS, "change") == 0)
		return (SHARE_CHANGE);

	if (strcmp(RIGHTS, "read") == 0)
		return (SHARE_READ);

	return (0);
}

/*
# THE FOLDER PERMISSION THAT GOES WITH A SHARE PERMISSION: FULL CONTROL,
# MODIFY (CHANGE) OR READ & EXECUTE (READ), AS THE PERMISSIONS TAB NAMES THEM
*/
static DWORD
	LOCALFUNCTION__SHARE_FOLDER_MASK(const char *RIGHTS)
{
	DWORD	MASK;

	MASK = LOCALFUNCTION__SHARE_MASK(RIGHTS);

	if (MASK == SHARE_FULL)
		return (RIGHTS_FULL);

	if (MASK == SHARE_CHANGE)
		return (RIGHTS_MODIFY);

	if (MASK == SHARE_READ)
		return (RIGHTS_READ_EXECUTE);

	return (0);
}

/*
# 1 = AN ACCOUNT THAT STANDS FOR EVERYONE OR NEARLY: EVERYONE, ANONYMOUS,
# AUTHENTICATED USERS, INTERACTIVE, NETWORK, USERS, GUESTS, DOMAIN USERS AND
# DOMAIN GUESTS. WINDOWS GIVES "EVERYONE: FULL CONTROL" ON EVERY NEW SHARE,
# SO THE FOLDER IS NEVER OPENED TO THEM THIS WAY.
*/
static int
	LOCALFUNCTION__SHARE_BROAD(PSID SID)
{
	static const char *BROAD[] = { "S-1-1-0",      "S-1-5-7", "S-1-5-11",
								   "S-1-5-4",      "S-1-5-2", "S-1-5-32-545",
								   "S-1-5-32-546", NULL };
	char	*TEXT;
	size_t	LENGTH;
	int		INDEX;
	int		RESULT;

	TEXT = SID_TO_TEXT(SID);

	if (TEXT == NULL)
		return (1);

	RESULT = 0;

	for (INDEX = 0; BROAD[INDEX] != NULL; INDEX++)
		if (strcmp(TEXT, BROAD[INDEX]) == 0)
			RESULT = 1;

	LENGTH = strlen(TEXT);

	if (
		(strncmp(TEXT, "S-1-5-21-", 9) == 0) &&
		(LENGTH > 4) &&
		(
			(strcmp(TEXT + LENGTH - 4, "-513") == 0) ||
			(strcmp(TEXT + LENGTH - 4, "-514") == 0)
		)
	)
		RESULT = 1;

	free(TEXT);
	return (RESULT);
}

/*
# "folder" IN A REPLY: THE SAME PERMISSION ON THE SHARED FOLDER ITSELF, SO
# THE PERSON CAN REALLY USE WHAT THE SHARE LETS THEM IN TO. "added", "had"
# (ALREADY ENOUGH), "broad" (NOT FOR EVERYONE-LIKE GROUPS) OR "failed" WITH
# "folder_error".
*/
static void
	LOCALFUNCTION__SHARE_FOLDER(
		S_JSON *REPLY,
		const WCHAR *PATH,
		PSID SID,
		const char *RIGHTS
	)
{
	char	WHY[512];
	DWORD	STATUS;
	int		CHANGED;

	JSON_KEY(REPLY, "folder");

	if (LOCALFUNCTION__SHARE_BROAD(SID))
	{
		JSON_STRING(REPLY, "broad");
		return ;
	}

	STATUS = ACL_GRANT(
		PATH,
		SID,
		LOCALFUNCTION__SHARE_FOLDER_MASK(RIGHTS),
		&CHANGED
	);

	if (STATUS != ERROR_SUCCESS)
	{
		ERROR_TEXT(STATUS, WHY, sizeof(WHY));
		JSON_STRING(REPLY, "failed");
		JSON_KEY(REPLY, "folder_error");
		JSON_STRING(REPLY, WHY);
		return ;
	}

	if (CHANGED)
		JSON_STRING(REPLY, "added");
	else
		JSON_STRING(REPLY, "had");
}

static const char *
	LOCALFUNCTION__SHARE_RIGHTS(DWORD MASK)
{
	MASK = ACL_MAP_GENERIC(MASK);

	if (MASK == SHARE_FULL)
		return ("full");

	if (MASK == SHARE_CHANGE)
		return ("change");

	if ((MASK == SHARE_READ) || (MASK == FILE_GENERIC_READ))
		return ("read");

	return ("special");
}
/* *************************** [^] CONSTANTS [^] **************************** */

/* ********************** [v] SECURITY DESCRIPTORS [v] ********************** */
/* A SELF-RELATIVE SECURITY DESCRIPTOR AROUND DACL. FREE IT WITH free() */
static PSECURITY_DESCRIPTOR
	LOCALFUNCTION__SHARE_MAKE_SD(PACL DACL)
{
	SECURITY_DESCRIPTOR		ABSOLUTE_SD;
	PSECURITY_DESCRIPTOR	RELATIVE_SD;
	DWORD					SIZE;

	if (
		!InitializeSecurityDescriptor(
			&ABSOLUTE_SD, SECURITY_DESCRIPTOR_REVISION
		) ||
		!SetSecurityDescriptorDacl(&ABSOLUTE_SD, TRUE, DACL, FALSE)
	)
		return (NULL);

	SIZE = 0;
	MakeSelfRelativeSD(&ABSOLUTE_SD, NULL, &SIZE);
	RELATIVE_SD = (PSECURITY_DESCRIPTOR)malloc(SIZE);

	if (
		(RELATIVE_SD == NULL) ||
		!MakeSelfRelativeSD(&ABSOLUTE_SD, RELATIVE_SD, &SIZE)
	)
	{
		free(RELATIVE_SD);
		return (NULL);
	}

	return (RELATIVE_SD);
}

/* ONE NEW DACL: OLD WITH SID SET TO MASK, OR TAKEN OUT WHEN MASK IS 0 */
static DWORD
	LOCALFUNCTION__SHARE_SET_ENTRY(PACL OLD, PSID SID, DWORD MASK, PACL *NEW)
{
	EXPLICIT_ACCESS_W	ACCESS;

	memset(&ACCESS, 0, sizeof(ACCESS));
	ACCESS.grfAccessPermissions = MASK;
	ACCESS.grfAccessMode = REVOKE_ACCESS;

	if (MASK != 0)
		ACCESS.grfAccessMode = SET_ACCESS;

	ACCESS.grfInheritance = NO_INHERITANCE;
	ACCESS.Trustee.TrusteeForm = TRUSTEE_IS_SID;
	ACCESS.Trustee.TrusteeType = TRUSTEE_IS_UNKNOWN;
	ACCESS.Trustee.ptstrName = (LPWSTR)SID;
	return (SetEntriesInAclW(1, &ACCESS, OLD, NEW));
}

/* [{"account":{...},"type":"allow","rights":"full"}, ...] OF A SHARE */
static void
	LOCALFUNCTION__SHARE_JSON_ACCESS(S_JSON *REPLY, PSECURITY_DESCRIPTOR SD)
{
	PACL				DACL;
	BOOL				PRESENT;
	BOOL				DEFAULTED;
	DWORD				INDEX;
	ACE_HEADER			*ACE;
	ACCESS_ALLOWED_ACE	*ENTRY;
	PSID				EVERYONE;

	DACL = NULL;
	PRESENT = FALSE;
	JSON_ARRAY_BEGIN(REPLY);

	if (
		(SD == NULL) ||
		!GetSecurityDescriptorDacl(SD, &PRESENT, &DACL, &DEFAULTED) ||
		!PRESENT ||
		(DACL == NULL)
	)
	{
		/* NO DESCRIPTOR OR A NULL DACL: EVERYONE MAY DO EVERYTHING */
		EVERYONE = TEXT_TO_SID("S-1-1-0");
		JSON_OBJECT_BEGIN(REPLY);
		JSON_KEY(REPLY, "account");
		JSON_ACCOUNT(REPLY, EVERYONE);
		JSON_KEY(REPLY, "type");
		JSON_STRING(REPLY, "allow");
		JSON_KEY(REPLY, "rights");
		JSON_STRING(REPLY, "full");
		JSON_OBJECT_END(REPLY);
		LocalFree(EVERYONE);
		JSON_ARRAY_END(REPLY);
		return ;
	}

	for (INDEX = 0; INDEX < DACL->AceCount; INDEX++)
	{
		if (
			!GetAce(DACL, INDEX, (LPVOID *)&ACE) ||
			(
				(ACE->AceType != ACCESS_ALLOWED_ACE_TYPE) &&
				(ACE->AceType != ACCESS_DENIED_ACE_TYPE)
			)
		)
			continue ;

		ENTRY = (ACCESS_ALLOWED_ACE *)ACE;
		JSON_OBJECT_BEGIN(REPLY);
		JSON_KEY(REPLY, "account");
		JSON_ACCOUNT(REPLY, (PSID)&ENTRY->SidStart);
		JSON_KEY(REPLY, "type");

		if (ACE->AceType == ACCESS_ALLOWED_ACE_TYPE)
			JSON_STRING(REPLY, "allow");
		else
			JSON_STRING(REPLY, "deny");

		JSON_KEY(REPLY, "rights");
		JSON_STRING(REPLY, LOCALFUNCTION__SHARE_RIGHTS(ENTRY->Mask));
		JSON_OBJECT_END(REPLY);
	}

	JSON_ARRAY_END(REPLY);
}
/* ********************** [^] SECURITY DESCRIPTORS [^] ********************** */

/* **************************** [v] COMMANDS [v] **************************** */
static int
	LOCALFUNCTION__SHARE_ENCRYPTED(const WCHAR *NAME)
{
	SHARE_INFO_1005	*INFO;
	int				ON;

	INFO = NULL;
	ON = 0;

	if (
		NetShareGetInfo(
			NULL, (LPWSTR)NAME, 1005, (LPBYTE *)&INFO
		) == NERR_Success
	)
	{
		ON = (INFO->shi1005_flags & SHI1005_FLAGS_ENCRYPT_DATA) != 0;
		NetApiBufferFree(INFO);
	}

	return (ON);
}

static NET_API_STATUS
	LOCALFUNCTION__SHARE_SET_ENCRYPTED(const WCHAR *NAME, int ON)
{
	SHARE_INFO_1005	*INFO;
	SHARE_INFO_1005	NEW;
	NET_API_STATUS	STATUS;
	DWORD			PARAMETER;

	INFO = NULL;
	STATUS = NetShareGetInfo(NULL, (LPWSTR)NAME, 1005, (LPBYTE *)&INFO);

	if (STATUS != NERR_Success)
		return (STATUS);

	if (ON)
		NEW.shi1005_flags = INFO->shi1005_flags | SHI1005_FLAGS_ENCRYPT_DATA;
	else
		NEW.shi1005_flags =
			INFO->shi1005_flags & ~(DWORD)SHI1005_FLAGS_ENCRYPT_DATA;

	NetApiBufferFree(INFO);
	return (NetShareSetInfo(NULL, (LPWSTR)NAME, 1005, (LPBYTE)&NEW, &PARAMETER)
	);
}

/* EVERY FOLDER SHARE THAT IS NOT ONE OF WINDOWS' OWN (C$, ADMIN$, IPC$) */
static int
	CMD_SHARES_LIST(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	SHARE_INFO_502	*SHARES;
	DWORD			READ;
	DWORD			TOTAL;
	DWORD			RESUME;
	DWORD			INDEX;
	NET_API_STATUS	STATUS;

	(void)ARGS;
	RESUME = 0;
	JSON_ARRAY_BEGIN(REPLY);

	do
	{
		SHARES = NULL;
		STATUS = NetShareEnum(
			NULL,
			502,
			(LPBYTE *)&SHARES,
			MAX_PREFERRED_LENGTH,
			&READ,
			&TOTAL,
			&RESUME
		);

		if ((STATUS != NERR_Success) && (STATUS != ERROR_MORE_DATA))
			break ;

		for (INDEX = 0; INDEX < READ; INDEX++)
		{
			if (
				((SHARES[INDEX].shi502_type & 0XFF) != STYPE_DISKTREE) ||
				(SHARES[INDEX].shi502_type & STYPE_SPECIAL)
			)
				continue ;

			JSON_OBJECT_BEGIN(REPLY);
			JSON_KEY(REPLY, "name");
			JSON_WSTRING(REPLY, SHARES[INDEX].shi502_netname);
			JSON_KEY(REPLY, "path");
			JSON_WSTRING(REPLY, SHARES[INDEX].shi502_path);
			JSON_KEY(REPLY, "remark");
			JSON_WSTRING(REPLY, WTEXT_OR(SHARES[INDEX].shi502_remark, L""));
			JSON_KEY(REPLY, "connected");
			JSON_INT(REPLY, SHARES[INDEX].shi502_current_uses);
			JSON_KEY(REPLY, "encrypted");
			JSON_BOOL(
				REPLY,
				LOCALFUNCTION__SHARE_ENCRYPTED(SHARES[INDEX].shi502_netname)
			);
			JSON_KEY(REPLY, "access");
			LOCALFUNCTION__SHARE_JSON_ACCESS(
				REPLY,
				SHARES[INDEX].shi502_security_descriptor
			);
			JSON_OBJECT_END(REPLY);
		}

		NetApiBufferFree(SHARES);
	} while (STATUS == ERROR_MORE_DATA);

	JSON_ARRAY_END(REPLY);

	if ((STATUS != NERR_Success) && (STATUS != ERROR_MORE_DATA))
		return (FAIL(ERR, ERR_SIZE, "Reading the shares", STATUS));

	return (0);
}

/*
# ARGS: path, name, sid, rights ("full"/"change"/"read"), encrypt, remark,
# folder (THE SAME PERMISSION ON THE FOLDER TOO). -> {"folder":...}
*/
static int
	CMD_SHARES_CREATE(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	SHARE_INFO_502			INFO;
	WCHAR					*PATH;
	WCHAR					*NAME;
	WCHAR					*REMARK;
	PSID					SID;
	PACL					DACL;
	PSECURITY_DESCRIPTOR	SD;
	DWORD					MASK;
	DWORD					PARAMETER;
	DWORD					STATUS;
	int						RESULT;

	PATH = ARG_WIDE(ARGS, "path");
	NAME = ARG_WIDE(ARGS, "name");
	REMARK = ARG_WIDE(ARGS, "remark");
	SID = TEXT_TO_SID(ARG_STRING(ARGS, "sid"));
	MASK = LOCALFUNCTION__SHARE_MASK(ARG_STRING(ARGS, "rights"));
	DACL = NULL;
	SD = NULL;
	RESULT = 0;

	if ((PATH == NULL) || (NAME == NULL) || (NAME[0] == L'\0'))
	{
		RESULT = FAIL_TEXT(ERR, ERR_SIZE, "A folder and a name are needed");
		goto LOCALLABEL__DONE;
	}

	if ((SID == NULL) || (MASK == 0))
	{
		RESULT =
			FAIL_TEXT(ERR, ERR_SIZE, "Pick who may use the share, and how");
		goto LOCALLABEL__DONE;
	}

	if (
		!(GetFileAttributesW(PATH) & FILE_ATTRIBUTE_DIRECTORY) ||
		(GetFileAttributesW(PATH) == INVALID_FILE_ATTRIBUTES)
	)
	{
		RESULT = FAIL_TEXT(ERR, ERR_SIZE, "That folder does not exist");
		goto LOCALLABEL__DONE;
	}

	STATUS = LOCALFUNCTION__SHARE_SET_ENTRY(NULL, SID, MASK, &DACL);
	SD = NULL;

	if (STATUS == ERROR_SUCCESS)
	{
		SD = LOCALFUNCTION__SHARE_MAKE_SD(DACL);

		if (SD == NULL)
			STATUS = GetLastError();
	}

	if (SD == NULL)
	{
		RESULT = FAIL(ERR, ERR_SIZE, "Building the share's access", STATUS);
		goto LOCALLABEL__DONE;
	}

	memset(&INFO, 0, sizeof(INFO));
	INFO.shi502_netname = NAME;
	INFO.shi502_type = STYPE_DISKTREE;
	INFO.shi502_remark = REMARK;
	INFO.shi502_max_uses = (DWORD)-1;
	INFO.shi502_path = PATH;
	INFO.shi502_security_descriptor = SD;
	STATUS = NetShareAdd(NULL, 502, (LPBYTE)&INFO, &PARAMETER);

	if (STATUS != NERR_Success)
	{
		RESULT = FAIL(ERR, ERR_SIZE, "Sharing the folder", STATUS);
		goto LOCALLABEL__DONE;
	}

	if (ARG_BOOL(ARGS, "encrypt", 1))
	{
		STATUS = LOCALFUNCTION__SHARE_SET_ENCRYPTED(NAME, 1);

		if (STATUS != NERR_Success)
		{
			RESULT = FAIL(
				ERR,
				ERR_SIZE,
				"The folder is shared, but encryption could not be turned on",
				STATUS
			);
		}
	}

	JSON_OBJECT_BEGIN(REPLY);

	if (ARG_BOOL(ARGS, "folder", 0))
		LOCALFUNCTION__SHARE_FOLDER(
			REPLY,
			PATH,
			SID,
			ARG_STRING(ARGS, "rights")
		);

	JSON_OBJECT_END(REPLY);
LOCALLABEL__DONE:
	free(SD);

	if (DACL != NULL)
		LocalFree(DACL);

	if (SID != NULL)
		LocalFree(SID);

	free(PATH);
	free(NAME);
	free(REMARK);
	return (RESULT);
}

/*
# ARGS: name, sid, rights ("full"/"change"/"read", or null to remove),
# folder (GIVE THE SAME ON THE FOLDER TOO: ONLY EVER MORE, SO TAKING AWAY
# OR LOWERING ON THE SHARE LEAVES THE FOLDER AS IT IS). -> {"folder":...}
*/
static int
	CMD_SHARES_ACCESS(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	SHARE_INFO_502			*CURRENT;
	SHARE_INFO_1501			NEW;
	WCHAR					*NAME;
	PSID					SID;
	PACL					OLD;
	PACL					DACL;
	PSECURITY_DESCRIPTOR	SD;
	BOOL					PRESENT;
	BOOL					DEFAULTED;
	DWORD					PARAMETER;
	DWORD					STATUS;
	int						RESULT;

	NAME = ARG_WIDE(ARGS, "name");
	SID = TEXT_TO_SID(ARG_STRING(ARGS, "sid"));
	CURRENT = NULL;
	DACL = NULL;
	SD = NULL;
	OLD = NULL;
	RESULT = 0;

	if ((NAME == NULL) || (SID == NULL))
	{
		RESULT = FAIL_TEXT(ERR, ERR_SIZE, "Pick a share and an account");
		goto LOCALLABEL__DONE;
	}

	STATUS = NetShareGetInfo(NULL, NAME, 502, (LPBYTE *)&CURRENT);

	if (STATUS != NERR_Success)
	{
		RESULT = FAIL(ERR, ERR_SIZE, "Reading the share", STATUS);
		goto LOCALLABEL__DONE;
	}

	PRESENT = FALSE;

	if (
		(CURRENT->shi502_security_descriptor != NULL) &&
		GetSecurityDescriptorDacl(
			CURRENT->shi502_security_descriptor, &PRESENT, &OLD, &DEFAULTED
		) &&
		!PRESENT
	)
		OLD = NULL;

	if (OLD == NULL)
	{
		/* EVERYONE HAD FULL ACCESS: START FROM THAT, AS WINDOWS DOES */
		PSID	EVERYONE;
		PACL	START;

		EVERYONE = TEXT_TO_SID("S-1-1-0");
		START = NULL;
		LOCALFUNCTION__SHARE_SET_ENTRY(NULL, EVERYONE, SHARE_FULL, &START);
		LocalFree(EVERYONE);
		STATUS = LOCALFUNCTION__SHARE_SET_ENTRY(
			START,
			SID,
			LOCALFUNCTION__SHARE_MASK(ARG_STRING(ARGS, "rights")),
			&DACL
		);

		if (START != NULL)
			LocalFree(START);
	}
	else
	{
		STATUS = LOCALFUNCTION__SHARE_SET_ENTRY(
			OLD,
			SID,
			LOCALFUNCTION__SHARE_MASK(ARG_STRING(ARGS, "rights")),
			&DACL
		);
	}

	SD = NULL;

	if (STATUS == ERROR_SUCCESS)
	{
		SD = LOCALFUNCTION__SHARE_MAKE_SD(DACL);

		if (SD == NULL)
			STATUS = GetLastError();
	}

	if (SD == NULL)
	{
		RESULT = FAIL(ERR, ERR_SIZE, "Building the share's access", STATUS);
		goto LOCALLABEL__DONE;
	}

	NEW.shi1501_reserved = 0;
	NEW.shi1501_security_descriptor = SD;
	STATUS = NetShareSetInfo(NULL, NAME, 1501, (LPBYTE)&NEW, &PARAMETER);

	if (STATUS != NERR_Success)
	{
		RESULT = FAIL(ERR, ERR_SIZE, "Changing the share's access", STATUS);
		goto LOCALLABEL__DONE;
	}

	JSON_OBJECT_BEGIN(REPLY);

	if (
		ARG_BOOL(ARGS, "folder", 0) &&
		(LOCALFUNCTION__SHARE_MASK(ARG_STRING(ARGS, "rights")) != 0)
	)
		LOCALFUNCTION__SHARE_FOLDER(
			REPLY,
			CURRENT->shi502_path,
			SID,
			ARG_STRING(ARGS, "rights")
		);

	JSON_OBJECT_END(REPLY);
LOCALLABEL__DONE:
	free(SD);

	if (DACL != NULL)
		LocalFree(DACL);

	if (CURRENT != NULL)
		NetApiBufferFree(CURRENT);

	if (SID != NULL)
		LocalFree(SID);

	free(NAME);
	return (RESULT);
}

/* ARGS: name, on */
static int
	CMD_SHARES_ENCRYPT(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	WCHAR			*NAME;
	NET_API_STATUS	STATUS;

	NAME = ARG_WIDE(ARGS, "name");
	STATUS = NERR_NetNameNotFound;

	if (NAME != NULL)
		STATUS =
			LOCALFUNCTION__SHARE_SET_ENCRYPTED(NAME, ARG_BOOL(ARGS, "on", 1));

	free(NAME);

	if (STATUS != NERR_Success)
		return (FAIL(ERR, ERR_SIZE, "Changing encryption", STATUS));

	JSON_BOOL(REPLY, 1);
	return (0);
}

/* ARGS: name. THE FOLDER AND ITS FILES STAY; ONLY THE SHARING STOPS */
static int
	CMD_SHARES_DELETE(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	WCHAR			*NAME;
	NET_API_STATUS	STATUS;

	NAME = ARG_WIDE(ARGS, "name");
	STATUS = NERR_NetNameNotFound;

	if (NAME != NULL)
		STATUS = NetShareDel(NULL, NAME, 0);

	free(NAME);

	if (STATUS != NERR_Success)
		return (FAIL(ERR, ERR_SIZE, "Stopping the share", STATUS));

	JSON_BOOL(REPLY, 1);
	return (0);
}
/* **************************** [^] COMMANDS [^] **************************** */

#endif /* SHARES_H */
