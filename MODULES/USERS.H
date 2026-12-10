/******************************************************************************\
# H - USERS                                      #       Maximum Tension       #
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
|*|                                  USERS                                   |*|
|*|__________________________________________________________________________|*|
|*|             ________                                                     |*|
|*| LOCAL WINDOWS ACCOUNTS: LIST THE USERS, GROUPS AND WELL KNOWN ACCOUNTS,  |*|
|*| CREATE, EDIT, RENAME AND DELETE USERS, SET PASSWORDS, CHANGE GROUP       |*|
|*| MEMBERSHIP AND HIDE AN ACCOUNT FROM THE SIGN-IN SCREEN. EVERY COMMAND    |*|
|*| TAKES THE PAGE'S ARGUMENTS AND WRITES ITS ANSWER AS JSON.                |*|
|*|__________________________________________________________________________|*|
|*'..........................................................................'*|
|* :                                                                        : *|
|* :  v [PAGE (JAVASCRIPT)]                                                 : *|
|* : 1|                                                                     : *|
|* : 2| await usrmngr.call("accounts.list", {});                            : *|
|* : 3| await usrmngr.call("users.create", { name: "share",                 : *|
|* : 4|     password: "...", groups: ["S-1-5-32-545"], hidden: true });     : *|
|* : 5| await usrmngr.call("users.update", { name: "share",                 : *|
|* : 6|     enabled: false });                                              : *|
|* : 7| await usrmngr.call("users.password", { name: "share",               : *|
|* : 8|     password: "..." });                                             : *|
|* : 9| await usrmngr.call("users.delete", { name: "share" });              : *|
|* :10|                                                                     : *|
|* :                                                                        : *|
|* '........................................................................' *|
\******************************************************************************/

#ifndef USERS_H
#define USERS_H 202611 /* VERSION */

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
 * static char				*SID_TO_TEXT(PSID);
 * static PSID				TEXT_TO_SID(const char *);
 * static char				*WIDE_TO_UTF8(const WCHAR *);
 * static const char		*ARG_STRING(wv_value *, const char *);
 * static WCHAR				*ARG_WIDE(wv_value *, const char *);
 * static int				ARG_HAS(wv_value *, const char *);
 * static int				ARG_BOOL(wv_value *, const char *, int);
 */
#include <lm.h>
/******* """"""
 * NET_API_STATUS	NetUserEnum(
 * 	LPCWSTR, DWORD, DWORD, LPBYTE *, DWORD, LPDWORD, LPDWORD, PDWORD
 * );
 * NET_API_STATUS	NetUserAdd(LPCWSTR, DWORD, LPBYTE, LPDWORD);
 * NET_API_STATUS	NetUserGetInfo(LPCWSTR, LPCWSTR, DWORD, LPBYTE *);
 * NET_API_STATUS	NetUserSetInfo(LPCWSTR, LPCWSTR, DWORD, LPBYTE, LPDWORD);
 * NET_API_STATUS	NetUserDel(LPCWSTR, LPCWSTR);
 * NET_API_STATUS	NetLocalGroupEnum(
 * 	LPCWSTR, DWORD, LPBYTE *, DWORD, LPDWORD, LPDWORD, PDWORD_PTR
 * );
 * NET_API_STATUS	NetLocalGroupGetMembers(
 * 	LPCWSTR, LPCWSTR, DWORD, LPBYTE *, DWORD, LPDWORD, LPDWORD, PDWORD_PTR
 * );
 * NET_API_STATUS	NetLocalGroupAddMembers(
 * 	LPCWSTR, LPCWSTR, DWORD, LPBYTE, DWORD
 * );
 * NET_API_STATUS	NetLocalGroupDelMembers(
 * 	LPCWSTR, LPCWSTR, DWORD, LPBYTE, DWORD
 * );
 * NET_API_STATUS	NetApiBufferFree(LPVOID);
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* *************************** [v] CONSTANTS [v] **************************** */
/* A VALUE NAMED AFTER THE USER, SET TO 0, HIDES IT FROM THE SIGN-IN SCREEN */
#define LOCALMACRO__HIDE_KEY \
	L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Winlogon\\"\
	L"SpecialAccounts\\UserList"

#define SID_ADMINISTRATORS "S-1-5-32-544"
#define SID_USERS "S-1-5-32-545"

/* THE SIGNED-IN USER WHO STARTED THE APP: NEVER DELETED, DISABLED OR DEMOTED */
static char	G_PROTECTED_SID[256];
/* *************************** [^] CONSTANTS [^] **************************** */

/* ************************** [v] LOCAL GROUPS [v] ************************** */
typedef struct S_LOCAL_GROUP
{
	WCHAR	NAME[GNLEN + 1];
	WCHAR	*COMMENT;
	char	*SID;
	char	**MEMBERS;
	int		MEMBER_COUNT;
}	S_LOCAL_GROUP;

typedef struct S_GROUP_LIST
{
	S_LOCAL_GROUP	*ITEMS;
	int				COUNT;
}	S_GROUP_LIST;

static void
	LOCALFUNCTION__GROUPS_FREE(S_GROUP_LIST *LIST)
{
	int	INDEX;
	int	MEMBER;

	for (INDEX = 0; INDEX < LIST->COUNT; INDEX++)
	{
		for (MEMBER = 0; MEMBER < LIST->ITEMS[INDEX].MEMBER_COUNT; MEMBER++)
			free(LIST->ITEMS[INDEX].MEMBERS[MEMBER]);

		free(LIST->ITEMS[INDEX].MEMBERS);
		free(LIST->ITEMS[INDEX].COMMENT);
		free(LIST->ITEMS[INDEX].SID);
	}

	free(LIST->ITEMS);
	LIST->ITEMS = NULL;
	LIST->COUNT = 0;
}

/* NEW SID OF AN ACCOUNT BY NAME (free() IT), NULL IF WINDOWS DOESN'T KNOW IT */
static PSID
	LOCALFUNCTION__NAME_TO_SID(const WCHAR *NAME)
{
	BYTE			*SID;
	DWORD			SID_SIZE;
	WCHAR			DOMAIN_NAME[260];
	DWORD			DOMAIN_NAME_SIZE;
	SID_NAME_USE	USE;

	SID_SIZE = SECURITY_MAX_SID_SIZE;
	DOMAIN_NAME_SIZE = 260;
	SID = (BYTE *)malloc(SID_SIZE);

	if (SID == NULL)
		return (NULL);

	if (
		!LookupAccountNameW(
			NULL, NAME, SID, &SID_SIZE, DOMAIN_NAME, &DOMAIN_NAME_SIZE, &USE
		)
	)
	{
		free(SID);
		return (NULL);
	}

	return ((PSID)SID);
}

/* A LOCAL USER'S SID: "COMPUTER\NAME", SO A DOMAIN ACCOUNT IS NEVER PICKED */
static PSID
	LOCALFUNCTION__USER_SID(const WCHAR *NAME)
{
	WCHAR	FULL[MAX_COMPUTERNAME_LENGTH + UNLEN + 4];
	WCHAR	COMPUTER[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD	SIZE;

	SIZE = MAX_COMPUTERNAME_LENGTH + 1;

	if (!GetComputerNameW(COMPUTER, &SIZE))
		return (LOCALFUNCTION__NAME_TO_SID(NAME));

	_snwprintf(FULL, sizeof(FULL) / sizeof(WCHAR), L"%s\\%s", COMPUTER, NAME);
	FULL[sizeof(FULL) / sizeof(WCHAR) - 1] = L'\0';
	return (LOCALFUNCTION__NAME_TO_SID(FULL));
}

/* EVERY LOCAL GROUP WITH ITS SID, DESCRIPTION AND THE SIDS OF ITS MEMBERS */
static NET_API_STATUS
	LOCALFUNCTION__GROUPS_LOAD(S_GROUP_LIST *LIST)
{
	LOCALGROUP_INFO_1			*GROUPS;
	LOCALGROUP_MEMBERS_INFO_0	*MEMBERS;
	DWORD						READ;
	DWORD						TOTAL;
	DWORD						MEMBER_READ;
	DWORD						MEMBER_TOTAL;
	DWORD_PTR					RESUME;
	DWORD_PTR					MEMBER_RESUME;
	NET_API_STATUS				STATUS;
	NET_API_STATUS				MEMBER_STATUS;
	DWORD						INDEX;
	DWORD						MEMBER;
	S_LOCAL_GROUP				*GROUP;
	PSID						SID;
	void						*GROWN;

	LIST->ITEMS = NULL;
	LIST->COUNT = 0;
	RESUME = 0;

	do
	{
		GROUPS = NULL;
		STATUS = NetLocalGroupEnum(
			NULL,
			1,
			(LPBYTE *)&GROUPS,
			MAX_PREFERRED_LENGTH,
			&READ,
			&TOTAL,
			&RESUME
		);

		if ((STATUS != NERR_Success) && (STATUS != ERROR_MORE_DATA))
			break ;

		GROWN = realloc(
			LIST->ITEMS,
			(size_t)(LIST->COUNT + READ) * sizeof(S_LOCAL_GROUP)
		);

		if (GROWN == NULL)
		{
			NetApiBufferFree(GROUPS);
			return (ERROR_NOT_ENOUGH_MEMORY);
		}

		LIST->ITEMS = (S_LOCAL_GROUP *)GROWN;

		for (INDEX = 0; INDEX < READ; INDEX++)
		{
			GROUP = &LIST->ITEMS[LIST->COUNT++];
			memset(GROUP, 0, sizeof(*GROUP));
			lstrcpynW(GROUP->NAME, GROUPS[INDEX].lgrpi1_name, GNLEN + 1);
			GROUP->COMMENT =
				_wcsdup(WTEXT_OR(GROUPS[INDEX].lgrpi1_comment, L""));
			SID = LOCALFUNCTION__NAME_TO_SID(GROUP->NAME);
			GROUP->SID = SID_TO_TEXT(SID);
			free(SID);
			MEMBER_RESUME = 0;

			do
			{
				MEMBERS = NULL;
				MEMBER_STATUS = NetLocalGroupGetMembers(
					NULL,
					GROUP->NAME,
					0,
					(LPBYTE *)&MEMBERS,
					MAX_PREFERRED_LENGTH,
					&MEMBER_READ,
					&MEMBER_TOTAL,
					&MEMBER_RESUME
				);

				if (
					(MEMBER_STATUS != NERR_Success) &&
					(MEMBER_STATUS != ERROR_MORE_DATA)
				)
					break ;

				GROWN = realloc(
					GROUP->MEMBERS,
					(size_t)(GROUP->MEMBER_COUNT + MEMBER_READ + 1) *
						sizeof(char *)
				);

				if (GROWN != NULL)
				{
					GROUP->MEMBERS = (char **)GROWN;

					for (MEMBER = 0; MEMBER < MEMBER_READ; MEMBER++)
					{
						GROUP->MEMBERS[GROUP->MEMBER_COUNT++] =
							SID_TO_TEXT(MEMBERS[MEMBER].lgrmi0_sid);
					}
				}

				NetApiBufferFree(MEMBERS);
			} while (MEMBER_STATUS == ERROR_MORE_DATA);
		}

		NetApiBufferFree(GROUPS);
	} while (STATUS == ERROR_MORE_DATA);

	if (STATUS == ERROR_MORE_DATA)
		return (NERR_Success);

	return (STATUS);
}

static int
	LOCALFUNCTION__GROUP_HAS(const S_LOCAL_GROUP *GROUP, const char *SID)
{
	int	INDEX;

	for (INDEX = 0; INDEX < GROUP->MEMBER_COUNT; INDEX++)
	{
		if (
			(GROUP->MEMBERS[INDEX] != NULL) &&
			(strcmp(GROUP->MEMBERS[INDEX], SID) == 0)
		)
			return (1);
	}

	return (0);
}

/* IS SID LISTED IN THE PAGE'S ARRAY OF SID STRINGS */
static int
	LOCALFUNCTION__ARRAY_HAS(wv_value *ARRAY, const char *SID)
{
	int			INDEX;
	const char	*ITEM;

	for (INDEX = 0; INDEX < wv_count(ARRAY); INDEX++)
	{
		ITEM = wv_string(wv_at(ARRAY, INDEX));

		if ((ITEM != NULL) && (strcmp(ITEM, SID) == 0))
			return (1);
	}

	return (0);
}

/* ADD (ADD = 1) OR REMOVE A USER FROM ONE LOCAL GROUP */
static NET_API_STATUS
	LOCALFUNCTION__GROUP_MEMBER(const WCHAR *GROUP, PSID USER, int ADD)
{
	LOCALGROUP_MEMBERS_INFO_0	INFO;
	NET_API_STATUS				STATUS;

	INFO.lgrmi0_sid = USER;

	if (ADD)
	{
		STATUS = NetLocalGroupAddMembers(NULL, GROUP, 0, (LPBYTE)&INFO, 1);

		if (STATUS == ERROR_MEMBER_IN_ALIAS)
			STATUS = NERR_Success;
	}
	else
	{
		STATUS = NetLocalGroupDelMembers(NULL, GROUP, 0, (LPBYTE)&INFO, 1);

		if (STATUS == ERROR_MEMBER_NOT_IN_ALIAS)
			STATUS = NERR_Success;
	}

	return (STATUS);
}

/*
# MAKES THE USER A MEMBER OF EXACTLY THE GROUPS IN WANTED (SID STRINGS).
# - REFUSES TO TAKE THE PROTECTED USER OUT OF ADMINISTRATORS.
*/
static int
	LOCALFUNCTION__GROUPS_SYNC(
		PSID USER,
		wv_value *WANTED,
		char *ERR,
		size_t ERR_SIZE
	)
{
	S_GROUP_LIST	LIST;
	NET_API_STATUS	STATUS;
	char			*USER_TEXT;
	char			WHAT[400];
	char			*NAME;
	int				INDEX;
	int				HAS;
	int				WANT;
	int				RESULT;

	RESULT = 0;
	USER_TEXT = SID_TO_TEXT(USER);

	if (USER_TEXT == NULL)
		return (FAIL_TEXT(ERR, ERR_SIZE, "Could not read the user's SID"));

	STATUS = LOCALFUNCTION__GROUPS_LOAD(&LIST);

	if (STATUS != NERR_Success)
	{
		free(USER_TEXT);
		LOCALFUNCTION__GROUPS_FREE(&LIST);
		return (FAIL(ERR, ERR_SIZE, "Reading the groups", STATUS));
	}

	if (
		(strcmp(USER_TEXT, G_PROTECTED_SID) == 0) &&
		!LOCALFUNCTION__ARRAY_HAS(WANTED, SID_ADMINISTRATORS)
	)
	{
		for (INDEX = 0; INDEX < LIST.COUNT; INDEX++)
		{
			if (
				(LIST.ITEMS[INDEX].SID != NULL) &&
				(strcmp(LIST.ITEMS[INDEX].SID, SID_ADMINISTRATORS) == 0) &&
				LOCALFUNCTION__GROUP_HAS(&LIST.ITEMS[INDEX], USER_TEXT)
			)
			{
				RESULT = FAIL_TEXT(
					ERR,
					ERR_SIZE,
					"This is your own account: leaving Administrators would "
					"lock you out of this app"
				);
			}
		}
	}

	for (INDEX = 0; (INDEX < LIST.COUNT) && (RESULT == 0); INDEX++)
	{
		if (LIST.ITEMS[INDEX].SID == NULL)
			continue ;

		HAS = LOCALFUNCTION__GROUP_HAS(&LIST.ITEMS[INDEX], USER_TEXT);
		WANT = LOCALFUNCTION__ARRAY_HAS(WANTED, LIST.ITEMS[INDEX].SID);

		if (HAS == WANT)
			continue ;

		STATUS =
			LOCALFUNCTION__GROUP_MEMBER(LIST.ITEMS[INDEX].NAME, USER, WANT);

		if (STATUS != NERR_Success)
		{
			NAME = WIDE_TO_UTF8(LIST.ITEMS[INDEX].NAME);

			if (WANT)
				snprintf(
					WHAT,
					sizeof(WHAT),
					"Joining group \"%s\"",
					TEXT_OR(NAME, "?")
				);
			else
				snprintf(
					WHAT,
					sizeof(WHAT),
					"Leaving group \"%s\"",
					TEXT_OR(NAME, "?")
				);

			free(NAME);
			RESULT = FAIL(ERR, ERR_SIZE, WHAT, STATUS);
		}
	}

	LOCALFUNCTION__GROUPS_FREE(&LIST);
	free(USER_TEXT);
	return (RESULT);
}
/* ************************** [^] LOCAL GROUPS [^] ************************** */

/* ***************** [v] HIDDEN FROM THE SIGN-IN SCREEN [v] ***************** */
/* RegOpenKeyEx, NOT RegGetValue: THAT ONE CAME WITH VISTA */
static int
	LOCALFUNCTION__IS_HIDDEN(const WCHAR *NAME)
{
	HKEY	KEY;
	DWORD	VALUE;
	DWORD	SIZE;
	DWORD	TYPE;
	LONG	STATUS;

	if (
		RegOpenKeyExW(
			HKEY_LOCAL_MACHINE, LOCALMACRO__HIDE_KEY, 0, KEY_READ, &KEY
		) != ERROR_SUCCESS
	)
		return (0);

	SIZE = sizeof(VALUE);
	STATUS = RegQueryValueExW(KEY, NAME, NULL, &TYPE, (BYTE *)&VALUE, &SIZE);
	RegCloseKey(KEY);

	if (
		(STATUS != ERROR_SUCCESS) ||
		(TYPE != REG_DWORD) ||
		(SIZE != sizeof(VALUE))
	)
		return (0);

	return (VALUE == 0);
}

static LSTATUS
	LOCALFUNCTION__SET_HIDDEN(const WCHAR *NAME, int HIDDEN)
{
	HKEY	KEY;
	DWORD	ZERO;
	LSTATUS	STATUS;

	ZERO = 0;

	if (HIDDEN)
	{
		STATUS = RegCreateKeyExW(
			HKEY_LOCAL_MACHINE,
			LOCALMACRO__HIDE_KEY,
			0,
			NULL,
			0,
			KEY_SET_VALUE,
			NULL,
			&KEY,
			NULL
		);

		if (STATUS != ERROR_SUCCESS)
			return (STATUS);

		STATUS = RegSetValueExW(
			KEY,
			NAME,
			0,
			REG_DWORD,
			(const BYTE *)&ZERO,
			sizeof(ZERO)
		);
	}
	else
	{
		STATUS = RegOpenKeyExW(
			HKEY_LOCAL_MACHINE,
			LOCALMACRO__HIDE_KEY,
			0,
			KEY_SET_VALUE,
			&KEY
		);

		if (STATUS == ERROR_FILE_NOT_FOUND)
			return (ERROR_SUCCESS);

		if (STATUS != ERROR_SUCCESS)
			return (STATUS);

		STATUS = RegDeleteValueW(KEY, NAME);

		if (STATUS == ERROR_FILE_NOT_FOUND)
			STATUS = ERROR_SUCCESS;
	}

	RegCloseKey(KEY);
	return (STATUS);
}
/* ***************** [^] HIDDEN FROM THE SIGN-IN SCREEN [^] ***************** */

/* ************************* [v] ACCOUNTS.LIST [v] ************************** */
/* BUILT IN: ADMINISTRATOR, GUEST, DEFAULTACCOUNT, WDAGUTILITYACCOUNT */
static int
	LOCALFUNCTION__IS_BUILTIN_RID(DWORD RID)
{
	return ((RID == 500) || (RID == 501) || (RID == 503) || (RID == 504));
}

static void
	LOCALFUNCTION__JSON_USER(
		S_JSON *REPLY,
		const USER_INFO_3 *USER,
		const S_GROUP_LIST *GROUPS
	)
{
	PSID	SID;
	char	*SID_TEXT;
	int		INDEX;
	int		ADMIN;

	SID = LOCALFUNCTION__USER_SID(USER->usri3_name);
	SID_TEXT = SID_TO_TEXT(SID);
	free(SID);
	ADMIN = 0;
	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "name");
	JSON_WSTRING(REPLY, USER->usri3_name);
	JSON_KEY(REPLY, "full_name");
	JSON_WSTRING(REPLY, WTEXT_OR(USER->usri3_full_name, L""));
	JSON_KEY(REPLY, "description");
	JSON_WSTRING(REPLY, WTEXT_OR(USER->usri3_comment, L""));
	JSON_KEY(REPLY, "sid");
	JSON_STRING(REPLY, SID_TEXT);
	JSON_KEY(REPLY, "rid");
	JSON_INT(REPLY, USER->usri3_user_id);
	JSON_KEY(REPLY, "enabled");
	JSON_BOOL(REPLY, !(USER->usri3_flags & UF_ACCOUNTDISABLE));
	JSON_KEY(REPLY, "locked");
	JSON_BOOL(REPLY, (USER->usri3_flags & UF_LOCKOUT) != 0);
	JSON_KEY(REPLY, "never_expires");
	JSON_BOOL(REPLY, (USER->usri3_flags & UF_DONT_EXPIRE_PASSWD) != 0);
	JSON_KEY(REPLY, "cant_change");
	JSON_BOOL(REPLY, (USER->usri3_flags & UF_PASSWD_CANT_CHANGE) != 0);
	JSON_KEY(REPLY, "must_change");
	JSON_BOOL(REPLY, USER->usri3_password_expired != 0);
	JSON_KEY(REPLY, "hidden");
	JSON_BOOL(REPLY, LOCALFUNCTION__IS_HIDDEN(USER->usri3_name));
	JSON_KEY(REPLY, "builtin");
	JSON_BOOL(REPLY, LOCALFUNCTION__IS_BUILTIN_RID(USER->usri3_user_id));
	JSON_KEY(REPLY, "me");
	JSON_BOOL(
		REPLY,
		(SID_TEXT != NULL) && (strcmp(SID_TEXT, G_PROTECTED_SID) == 0)
	);
	JSON_KEY(REPLY, "last_logon");
	JSON_INT(REPLY, USER->usri3_last_logon);
	JSON_KEY(REPLY, "groups");
	JSON_ARRAY_BEGIN(REPLY);

	for (INDEX = 0; (INDEX < GROUPS->COUNT) && (SID_TEXT != NULL); INDEX++)
	{
		if (
			(GROUPS->ITEMS[INDEX].SID != NULL) &&
			LOCALFUNCTION__GROUP_HAS(&GROUPS->ITEMS[INDEX], SID_TEXT)
		)
		{
			JSON_STRING(REPLY, GROUPS->ITEMS[INDEX].SID);

			if (strcmp(GROUPS->ITEMS[INDEX].SID, SID_ADMINISTRATORS) == 0)
				ADMIN = 1;
		}
	}

	JSON_ARRAY_END(REPLY);
	JSON_KEY(REPLY, "admin");
	JSON_BOOL(REPLY, ADMIN);
	JSON_OBJECT_END(REPLY);
	free(SID_TEXT);
}

/* ACCOUNTS PERMISSIONS ARE OFTEN GIVEN TO THAT ARE NEITHER USERS NOR GROUPS */
static const char *G_WELL_KNOWN[] = { "S-1-1-0", /* EVERYONE */
									  "S-1-5-11", /* AUTHENTICATED USERS */
									  "S-1-5-18", /* SYSTEM */
									  "S-1-3-0", /* CREATOR OWNER */
									  "S-1-5-4", /* INTERACTIVE */
									  "S-1-5-2", /* NETWORK */
									  NULL };

/*
# {"computer", "me", "users":[...], "groups":[...], "well_known":[...]}
# - ONE CALL GIVES THE PAGE EVERYTHING FOR BOTH TABS.
*/
static int
	CMD_ACCOUNTS_LIST(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	S_GROUP_LIST	GROUPS;
	USER_INFO_3		*USERS;
	DWORD			READ;
	DWORD			TOTAL;
	DWORD			RESUME;
	NET_API_STATUS	STATUS;
	DWORD			INDEX;
	int				GROUP;
	int				MEMBER;
	WCHAR			COMPUTER[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD			SIZE;
	PSID			SID;

	(void)ARGS;
	STATUS = LOCALFUNCTION__GROUPS_LOAD(&GROUPS);

	if (STATUS != NERR_Success)
	{
		LOCALFUNCTION__GROUPS_FREE(&GROUPS);
		return (FAIL(ERR, ERR_SIZE, "Reading the local groups", STATUS));
	}

	SIZE = MAX_COMPUTERNAME_LENGTH + 1;

	if (!GetComputerNameW(COMPUTER, &SIZE))
		COMPUTER[0] = L'\0';

	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "computer");
	JSON_WSTRING(REPLY, COMPUTER);
	JSON_KEY(REPLY, "me");
	JSON_STRING(REPLY, G_PROTECTED_SID);
	JSON_KEY(REPLY, "users");
	JSON_ARRAY_BEGIN(REPLY);
	RESUME = 0;

	do
	{
		USERS = NULL;
		STATUS = NetUserEnum(
			NULL,
			3,
			FILTER_NORMAL_ACCOUNT,
			(LPBYTE *)&USERS,
			MAX_PREFERRED_LENGTH,
			&READ,
			&TOTAL,
			&RESUME
		);

		if ((STATUS != NERR_Success) && (STATUS != ERROR_MORE_DATA))
			break ;

		for (INDEX = 0; INDEX < READ; INDEX++)
			LOCALFUNCTION__JSON_USER(REPLY, &USERS[INDEX], &GROUPS);

		NetApiBufferFree(USERS);
	} while (STATUS == ERROR_MORE_DATA);

	JSON_ARRAY_END(REPLY);

	if (STATUS != NERR_Success)
	{
		LOCALFUNCTION__GROUPS_FREE(&GROUPS);
		return (FAIL(ERR, ERR_SIZE, "Reading the users", STATUS));
	}

	JSON_KEY(REPLY, "groups");
	JSON_ARRAY_BEGIN(REPLY);

	for (GROUP = 0; GROUP < GROUPS.COUNT; GROUP++)
	{
		JSON_OBJECT_BEGIN(REPLY);
		JSON_KEY(REPLY, "name");
		JSON_WSTRING(REPLY, GROUPS.ITEMS[GROUP].NAME);
		JSON_KEY(REPLY, "description");
		JSON_WSTRING(REPLY, GROUPS.ITEMS[GROUP].COMMENT);
		JSON_KEY(REPLY, "sid");
		JSON_STRING(REPLY, GROUPS.ITEMS[GROUP].SID);
		JSON_KEY(REPLY, "members");
		JSON_ARRAY_BEGIN(REPLY);

		for (MEMBER = 0; MEMBER < GROUPS.ITEMS[GROUP].MEMBER_COUNT; MEMBER++)
			JSON_STRING(REPLY, GROUPS.ITEMS[GROUP].MEMBERS[MEMBER]);

		JSON_ARRAY_END(REPLY);
		JSON_OBJECT_END(REPLY);
	}

	JSON_ARRAY_END(REPLY);
	JSON_KEY(REPLY, "well_known");
	JSON_ARRAY_BEGIN(REPLY);

	for (INDEX = 0; G_WELL_KNOWN[INDEX] != NULL; INDEX++)
	{
		SID = TEXT_TO_SID(G_WELL_KNOWN[INDEX]);

		if (SID != NULL)
		{
			JSON_ACCOUNT(REPLY, SID);
			LocalFree(SID);
		}
	}

	JSON_ARRAY_END(REPLY);
	JSON_OBJECT_END(REPLY);
	LOCALFUNCTION__GROUPS_FREE(&GROUPS);
	return (0);
}
/* ************************* [^] ACCOUNTS.LIST [^] ************************** */

/* ************************ [v] CHANGING A USER [v] ************************* */
/* SETS OR CLEARS FLAG IN THE USER'S FLAGS, ONLY WHEN THE PAGE SENT KEY */
static void
	LOCALFUNCTION__FLAG(
		wv_value *ARGS,
		const char *KEY,
		DWORD FLAG,
		int SET_MEANS_FLAG,
		DWORD *FLAGS
	)
{
	int	VALUE;

	if (!ARG_HAS(ARGS, KEY))
		return ;

	VALUE = ARG_BOOL(ARGS, KEY, 0);

	if (!SET_MEANS_FLAG)
		VALUE = !VALUE;

	if (VALUE)
		*FLAGS |= FLAG;
	else
		*FLAGS &= ~FLAG;
}

/* "USER MUST CHANGE PASSWORD AT NEXT LOGON" HAS NO LEVEL OF ITS OWN: LEVEL 4 */
static NET_API_STATUS
	LOCALFUNCTION__SET_MUST_CHANGE(const WCHAR *NAME, int MUST)
{
	USER_INFO_4		*INFO;
	NET_API_STATUS	STATUS;
	DWORD			PARAMETER;

	INFO = NULL;
	STATUS = NetUserGetInfo(NULL, NAME, 4, (LPBYTE *)&INFO);

	if (STATUS != NERR_Success)
		return (STATUS);

	if ((INFO->usri4_password_expired != 0) == (MUST != 0))
	{
		NetApiBufferFree(INFO); /* ALREADY SO: NOTHING TO WRITE */
		return (NERR_Success);
	}

	INFO->usri4_password_expired = (MUST != 0);
	INFO->usri4_password = NULL; /* NULL KEEPS THE PASSWORD */
	STATUS = NetUserSetInfo(NULL, NAME, 4, (LPBYTE)INFO, &PARAMETER);
	NetApiBufferFree(INFO);
	return (STATUS);
}

static int
	LOCALFUNCTION__CHECK_PASSWORD_FLAGS(
		wv_value *ARGS,
		char *ERR,
		size_t ERR_SIZE
	)
{
	if (
		ARG_BOOL(ARGS, "must_change", 0) &&
		(ARG_BOOL(ARGS, "never_expires", 0) || ARG_BOOL(ARGS, "cant_change", 0))
	)
	{
		return (FAIL_TEXT(
			ERR,
			ERR_SIZE,
			"\"Must change password at next logon\" cannot be combined with "
			"\"Password never expires\" or \"User cannot change password\""
		));
	}

	return (0);
}

/*
# CREATES A LOCAL USER.
# ARGS: name, password, full_name, description, enabled, never_expires,
#       cant_change, must_change, hidden, groups (ARRAY OF GROUP SIDS)
*/
static int
	CMD_USERS_CREATE(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	USER_INFO_1		INFO;
	USER_INFO_1011	FULL_NAME;
	WCHAR			*NAME;
	WCHAR			*PASSWORD;
	WCHAR			*FULL;
	WCHAR			*COMMENT;
	PSID			SID;
	NET_API_STATUS	STATUS;
	DWORD			PARAMETER;
	DWORD			FLAGS;
	int				RESULT;

	if (LOCALFUNCTION__CHECK_PASSWORD_FLAGS(ARGS, ERR, ERR_SIZE) != 0)
		return (-1);

	NAME = ARG_WIDE(ARGS, "name");
	PASSWORD = ARG_WIDE(ARGS, "password");
	FULL = ARG_WIDE(ARGS, "full_name");
	COMMENT = ARG_WIDE(ARGS, "description");
	RESULT = 0;

	if ((NAME == NULL) || (NAME[0] == L'\0') || (wcslen(NAME) > 20))
	{
		RESULT = FAIL_TEXT(
			ERR,
			ERR_SIZE,
			"The user name must be 1 to 20 characters"
		);
		goto LOCALLABEL__DONE;
	}

	FLAGS = UF_SCRIPT | UF_NORMAL_ACCOUNT;
	LOCALFUNCTION__FLAG(ARGS, "enabled", UF_ACCOUNTDISABLE, 0, &FLAGS);
	LOCALFUNCTION__FLAG(
		ARGS,
		"never_expires",
		UF_DONT_EXPIRE_PASSWD,
		1,
		&FLAGS
	);
	LOCALFUNCTION__FLAG(ARGS, "cant_change", UF_PASSWD_CANT_CHANGE, 1, &FLAGS);
	memset(&INFO, 0, sizeof(INFO));
	INFO.usri1_name = NAME;
	INFO.usri1_password = PASSWORD;

	if (PASSWORD == NULL)
		INFO.usri1_password = L"";

	INFO.usri1_priv = USER_PRIV_USER;
	INFO.usri1_comment = COMMENT;
	INFO.usri1_flags = FLAGS;
	STATUS = NetUserAdd(NULL, 1, (LPBYTE)&INFO, &PARAMETER);

	if (STATUS != NERR_Success)
	{
		RESULT = FAIL(ERR, ERR_SIZE, "Creating the user", STATUS);
		goto LOCALLABEL__DONE;
	}

	/* FROM HERE ON THE USER EXISTS: A ERR SAYS WHAT DID NOT GET SET */
	if ((FULL != NULL) && (FULL[0] != L'\0'))
	{
		FULL_NAME.usri1011_full_name = FULL;
		NetUserSetInfo(NULL, NAME, 1011, (LPBYTE)&FULL_NAME, &PARAMETER);
	}

	if (ARG_BOOL(ARGS, "must_change", 0))
		LOCALFUNCTION__SET_MUST_CHANGE(NAME, 1);

	if (ARG_BOOL(ARGS, "hidden", 0))
		LOCALFUNCTION__SET_HIDDEN(NAME, 1);

	if (ARG_HAS(ARGS, "groups"))
	{
		SID = LOCALFUNCTION__USER_SID(NAME);

		if (SID == NULL)
		{
			RESULT = FAIL_TEXT(
				ERR,
				ERR_SIZE,
				"The user was created, but its groups could not be set"
			);
		}
		else if (
			LOCALFUNCTION__GROUPS_SYNC(
				SID, wv_get(ARGS, "groups"), ERR, ERR_SIZE
			) != 0
		)
			RESULT = -1;

		free(SID);
	}

	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "name");
	JSON_WSTRING(REPLY, NAME);
	JSON_OBJECT_END(REPLY);
LOCALLABEL__DONE:
	if (PASSWORD != NULL)
		SecureZeroMemory(PASSWORD, wcslen(PASSWORD) * sizeof(WCHAR));

	free(NAME);
	free(PASSWORD);
	free(FULL);
	free(COMMENT);
	return (RESULT);
}

/*
# CHANGES A USER. ONLY THE FIELDS THE PAGE SENDS ARE TOUCHED.
# ARGS: name, new_name, full_name, description, enabled, unlock,
#       never_expires, cant_change, must_change, hidden, groups
*/
static int
	CMD_USERS_UPDATE(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	USER_INFO_1		*CURRENT;
	USER_INFO_1008	FLAGS_INFO;
	USER_INFO_1011	FULL_NAME;
	USER_INFO_1007	COMMENT_INFO;
	USER_INFO_0		RENAME;
	WCHAR			*NAME;
	WCHAR			*TEXT;
	PSID			SID;
	char			*SID_TEXT;
	NET_API_STATUS	STATUS;
	DWORD			PARAMETER;
	DWORD			FLAGS;
	int				RESULT;
	int				IS_ME;
	int				HIDDEN;

	if (LOCALFUNCTION__CHECK_PASSWORD_FLAGS(ARGS, ERR, ERR_SIZE) != 0)
		return (-1);

	RESULT = 0;
	CURRENT = NULL;
	NAME = ARG_WIDE(ARGS, "name");
	SID = NULL;

	if (NAME != NULL)
		SID = LOCALFUNCTION__USER_SID(NAME);

	SID_TEXT = SID_TO_TEXT(SID);
	IS_ME = (SID_TEXT != NULL) && (strcmp(SID_TEXT, G_PROTECTED_SID) == 0);

	if (SID == NULL)
	{
		RESULT = FAIL_TEXT(ERR, ERR_SIZE, "No such user");
		goto LOCALLABEL__DONE;
	}

	if (IS_ME && ARG_HAS(ARGS, "enabled") && !ARG_BOOL(ARGS, "enabled", 1))
	{
		RESULT = FAIL_TEXT(
			ERR,
			ERR_SIZE,
			"This is your own account: it cannot be disabled from here"
		);
		goto LOCALLABEL__DONE;
	}

	STATUS = NetUserGetInfo(NULL, NAME, 1, (LPBYTE *)&CURRENT);

	if (STATUS != NERR_Success)
	{
		RESULT = FAIL(ERR, ERR_SIZE, "Reading the user", STATUS);
		goto LOCALLABEL__DONE;
	}

	FLAGS = CURRENT->usri1_flags;
	LOCALFUNCTION__FLAG(ARGS, "enabled", UF_ACCOUNTDISABLE, 0, &FLAGS);
	LOCALFUNCTION__FLAG(
		ARGS,
		"never_expires",
		UF_DONT_EXPIRE_PASSWD,
		1,
		&FLAGS
	);
	LOCALFUNCTION__FLAG(ARGS, "cant_change", UF_PASSWD_CANT_CHANGE, 1, &FLAGS);

	if (ARG_BOOL(ARGS, "unlock", 0))
		FLAGS &= ~UF_LOCKOUT;

	if (FLAGS != CURRENT->usri1_flags)
	{
		FLAGS_INFO.usri1008_flags = FLAGS;
		STATUS =
			NetUserSetInfo(NULL, NAME, 1008, (LPBYTE)&FLAGS_INFO, &PARAMETER);

		if (STATUS != NERR_Success)
		{
			RESULT = FAIL(ERR, ERR_SIZE, "Changing the options", STATUS);
			goto LOCALLABEL__DONE;
		}
	}

	if (ARG_HAS(ARGS, "full_name"))
	{
		TEXT = ARG_WIDE(ARGS, "full_name");
		FULL_NAME.usri1011_full_name = TEXT;
		STATUS =
			NetUserSetInfo(NULL, NAME, 1011, (LPBYTE)&FULL_NAME, &PARAMETER);
		free(TEXT);

		if (STATUS != NERR_Success)
		{
			RESULT = FAIL(ERR, ERR_SIZE, "Changing the full name", STATUS);
			goto LOCALLABEL__DONE;
		}
	}

	if (ARG_HAS(ARGS, "description"))
	{
		TEXT = ARG_WIDE(ARGS, "description");
		COMMENT_INFO.usri1007_comment = TEXT;
		STATUS =
			NetUserSetInfo(NULL, NAME, 1007, (LPBYTE)&COMMENT_INFO, &PARAMETER);
		free(TEXT);

		if (STATUS != NERR_Success)
		{
			RESULT = FAIL(ERR, ERR_SIZE, "Changing the description", STATUS);
			goto LOCALLABEL__DONE;
		}
	}

	if (ARG_HAS(ARGS, "must_change"))
	{
		STATUS = LOCALFUNCTION__SET_MUST_CHANGE(
			NAME,
			ARG_BOOL(ARGS, "must_change", 0)
		);

		if (STATUS != NERR_Success)
		{
			RESULT = FAIL(
				ERR,
				ERR_SIZE,
				"Changing \"must change password\"",
				STATUS
			);
			goto LOCALLABEL__DONE;
		}
	}

	if (
		ARG_HAS(ARGS, "groups") &&
		(
			LOCALFUNCTION__GROUPS_SYNC(
				SID, wv_get(ARGS, "groups"), ERR, ERR_SIZE
			) != 0
		)
	)
	{
		RESULT = -1;
		goto LOCALLABEL__DONE;
	}

	HIDDEN = LOCALFUNCTION__IS_HIDDEN(NAME);

	if (ARG_HAS(ARGS, "hidden"))
	{
		HIDDEN = ARG_BOOL(ARGS, "hidden", 0);
		LOCALFUNCTION__SET_HIDDEN(NAME, HIDDEN);
	}

	/* RENAMING LAST: EVERYTHING ABOVE STILL USED THE OLD NAME */
	TEXT = ARG_WIDE(ARGS, "new_name");

	if ((TEXT != NULL) && (TEXT[0] != L'\0') && (lstrcmpiW(TEXT, NAME) != 0))
	{
		RENAME.usri0_name = TEXT;
		STATUS = NetUserSetInfo(NULL, NAME, 0, (LPBYTE)&RENAME, &PARAMETER);

		if (STATUS != NERR_Success)
			RESULT = FAIL(ERR, ERR_SIZE, "Renaming the user", STATUS);
		else if (HIDDEN)
		{
			LOCALFUNCTION__SET_HIDDEN(NAME, 0);
			LOCALFUNCTION__SET_HIDDEN(TEXT, 1);
		}
	}

	free(TEXT);
	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "sid");
	JSON_STRING(REPLY, SID_TEXT);
	JSON_OBJECT_END(REPLY);
LOCALLABEL__DONE:
	if (CURRENT != NULL)
		NetApiBufferFree(CURRENT);

	free(SID_TEXT);
	free(SID);
	free(NAME);
	return (RESULT);
}

/* ARGS: name, password */
static int
	CMD_USERS_PASSWORD(
		wv_value *ARGS,
		S_JSON *REPLY,
		char *ERR,
		size_t ERR_SIZE
	)
{
	USER_INFO_1003	INFO;
	WCHAR			*NAME;
	WCHAR			*PASSWORD;
	NET_API_STATUS	STATUS;
	DWORD			PARAMETER;

	NAME = ARG_WIDE(ARGS, "name");
	PASSWORD = ARG_WIDE(ARGS, "password");
	INFO.usri1003_password = PASSWORD;

	if (PASSWORD == NULL)
		INFO.usri1003_password = L"";

	STATUS = NERR_UserNotFound;

	if (NAME != NULL)
		STATUS = NetUserSetInfo(NULL, NAME, 1003, (LPBYTE)&INFO, &PARAMETER);

	if (PASSWORD != NULL)
		SecureZeroMemory(PASSWORD, wcslen(PASSWORD) * sizeof(WCHAR));

	free(NAME);
	free(PASSWORD);

	if (STATUS != NERR_Success)
		return (FAIL(ERR, ERR_SIZE, "Setting the password", STATUS));

	JSON_BOOL(REPLY, 1);
	return (0);
}

/* ARGS: name. THE PROFILE FOLDER STAYS, AS IT DOES IN WINDOWS' OWN TOOLS */
static int
	CMD_USERS_DELETE(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	WCHAR			*NAME;
	PSID			SID;
	char			*SID_TEXT;
	NET_API_STATUS	STATUS;
	int				RESULT;

	RESULT = 0;
	NAME = ARG_WIDE(ARGS, "name");
	SID = NULL;

	if (NAME != NULL)
		SID = LOCALFUNCTION__USER_SID(NAME);

	SID_TEXT = SID_TO_TEXT(SID);

	if ((SID_TEXT != NULL) && (strcmp(SID_TEXT, G_PROTECTED_SID) == 0))
	{
		RESULT = FAIL_TEXT(
			ERR,
			ERR_SIZE,
			"This is your own account: it cannot be deleted from here"
		);
	}
	else
	{
		STATUS = NERR_UserNotFound;

		if (NAME != NULL)
			STATUS = NetUserDel(NULL, NAME);

		if (STATUS != NERR_Success)
			RESULT = FAIL(ERR, ERR_SIZE, "Deleting the user", STATUS);
		else
		{
			LOCALFUNCTION__SET_HIDDEN(NAME, 0);
			JSON_BOOL(REPLY, 1);
		}
	}

	free(SID_TEXT);
	free(SID);
	free(NAME);
	return (RESULT);
}
/* ************************ [^] CHANGING A USER [^] ************************* */

#endif /* USERS_H */
