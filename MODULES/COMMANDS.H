/******************************************************************************\
# H - COMMANDS                                   #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/11/27 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - MIT       :: Update - 2026/12/10 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/
/******************************************************************************\
|* __________________________________________________________________________ *|
|*|                                 COMMANDS                                 |*|
|*|__________________________________________________________________________|*|
|*|             ________                                                     |*|
|*| THE TABLE OF EVERY COMMAND THE PAGE CAN CALL, AND THE ONE FUNCTION THAT  |*|
|*| RUNS A REQUEST AND WRAPS ITS ANSWER. THE ELEVATED WORKER CALLS IT FOR    |*|
|*| EACH MESSAGE ON ITS PIPE; WITHOUT A WORKER THE WINDOW CALLS IT ITSELF,   |*|
|*| WHICH CAN STILL READ EVERYTHING BUT CANNOT CHANGE MUCH.                  |*|
|*|__________________________________________________________________________|*|
|*'..........................................................................'*|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| char    *ANSWER;                                                    : *|
|* : 3|                                                                     : *|
|* : 4| ANSWER = COMMAND_RUN(                                               : *|
|* : 5|     "{\"cmd\":\"acl.get\",\"args\":{\"path\":\"C:\\\\\"}}");        : *|
|* : 6| free(ANSWER);                                                       : *|
|* : 7|                                                                     : *|
|* :                                                                        : *|
|* '........................................................................' *|
\******************************************************************************/

#ifndef COMMANDS_H
#define COMMANDS_H 202611 /* VERSION */

/* **************************** [v] INCLUDES [v] **************************** */
#include "COMMON.H"
/******* """"""""""
 * typedef struct S_JSON	S_JSON;
 * static void				JSON_INIT(S_JSON *);
 * static void				JSON_FREE(S_JSON *);
 * static void				JSON_OBJECT_BEGIN(S_JSON *);
 * static void				JSON_OBJECT_END(S_JSON *);
 * static void				JSON_KEY(S_JSON *, const char *);
 * static void				JSON_STRING(S_JSON *, const char *);
 * static void				JSON_WSTRING(S_JSON *, const WCHAR *);
 * static void				JSON_INT(S_JSON *, long long);
 * static void				JSON_BOOL(S_JSON *, int);
 * static void				JSON_RAW(S_JSON *, const char *);
 * static const char		*JSON_TEXT(S_JSON *);
 * static int				FAIL_TEXT(char *, size_t, const char *);
 * static int				PROCESS_IS_ELEVATED(void);
 */
#include "USERS.H"
/******* """""""""
 * static int	CMD_ACCOUNTS_LIST(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_USERS_CREATE(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_USERS_UPDATE(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_USERS_PASSWORD(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_USERS_DELETE(wv_value *, S_JSON *, char *, size_t);
 */
#include "ACL.H"
/******* """""""
 * static const WCHAR	*ACL_LOG_PATH(void);
 * static int			CMD_ACL_GET(wv_value *, S_JSON *, char *, size_t);
 * static int			CMD_ACL_SAVE(wv_value *, S_JSON *, char *, size_t);
 * static int			CMD_ACL_DELETE(wv_value *, S_JSON *, char *, size_t);
 * static int			CMD_ACL_INHERITANCE(
 * 	wv_value *, S_JSON *, char *, size_t
 * );
 * static int			CMD_ACL_OWNER(wv_value *, S_JSON *, char *, size_t);
 * static int			CMD_ACL_RESET_CHILDREN(
 * 	wv_value *, S_JSON *, char *, size_t
 * );
 * static int			CMD_ACL_UNDO(wv_value *, S_JSON *, char *, size_t);
 */
#include "SHARES.H"
/******* """"""""""
 * static int	CMD_SHARES_LIST(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_SHARES_CREATE(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_SHARES_ACCESS(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_SHARES_ENCRYPT(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_SHARES_DELETE(wv_value *, S_JSON *, char *, size_t);
 */
#include "NETWORK.H"
/******* """""""""""
 * static int	CMD_HERE_USES_LIST(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_HERE_USES_DELETE(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_HERE_USES_CONNECT(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_HERE_SERVER_SIGNOUT(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_HERE_CREDENTIALS_ADD(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_HERE_CREDENTIALS_DELETE(
 * 	wv_value *, S_JSON *, char *, size_t
 * );
 * static int	CMD_SESSIONS_LIST(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_SESSIONS_DISCONNECT(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_FILES_CLOSE(wv_value *, S_JSON *, char *, size_t);
 */
#include "PRINTERS.H"
/******* """"""""""""
 * static int	CMD_HERE_PRINTERS_LIST(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_HERE_PRINTERS_REMOTE(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_HERE_PRINTERS_CONNECT(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_HERE_PRINTERS_DISCONNECT(
 * 	wv_value *, S_JSON *, char *, size_t
 * );
 * static int	CMD_HERE_PRINTERS_DEFAULT(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_HERE_PRINTERS_WINDOW(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_PRINTERS_SHARE(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_PRINTERS_DELETE(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_PRINTERS_FIX(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_PRINTERS_ADD(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_PRINTERS_DRIVER(wv_value *, S_JSON *, char *, size_t);
 */
#include "MAIL.H"
/******* """"""""
 * static int	CMD_HERE_MAIL_LIST(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_HERE_MAIL_SAVE(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_HERE_MAIL_DELETE(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_HERE_MAIL_CLOSE(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_HERE_MAIL_OPEN(wv_value *, S_JSON *, char *, size_t);
 */
#include "COMPUTER.H"
/******* """"""""""""
 * static int	CMD_COMPUTER_INFO(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_COMPUTER_NAME(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_COMPUTER_TEXT(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_COMPUTER_SUPPORT(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_COMPUTER_NOTICE(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_COMPUTER_RDP(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_COMPUTER_IP(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_COMPUTER_TIME(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_COMPUTER_SMB1(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_COMPUTER_SMB1_SET(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_COMPUTER_RESTART(wv_value *, S_JSON *, char *, size_t);
 */
#include "LOGS.H"
/******* """"""""
 * static int	LOGS_IS_CHANGE(const char *);
 * static void	LOGS_ACTION(const char *, wv_value *, const char *);
 * static void	LOGS_AFTER_SHARE(wv_value *);
 * static void	LOGS_ME(WCHAR *, DWORD);
 * static int	CMD_LOGS_READ(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_LOGS_SETTINGS(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_LOGS_CONFIGURE(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_LOGS_ADD(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_LOGS_EXPORT(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_LOGS_IGNORE(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_LOGS_STOP(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_HERE_FILE_SAVE(wv_value *, S_JSON *, char *, size_t);
 * static int	CMD_HERE_OPEN_FOLDER(wv_value *, S_JSON *, char *, size_t);
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* *************************** [v] THE TABLE [v] **************************** */
typedef int (*T_COMMAND)(
	wv_value *ARGS,
	S_JSON *REPLY,
	char *ERR,
	size_t ERR_SIZE
);

typedef struct S_COMMAND
{
	const char	*NAME;
	T_COMMAND	RUN;
}	S_COMMAND;

/* WHO RUNS THE COMMANDS: SHOWN IN THE STATUS BAR */
static int
	CMD_SYS_INFO(wv_value *ARGS, S_JSON *REPLY, char *ERR, size_t ERR_SIZE)
{
	(void)ARGS;
	(void)ERR;
	(void)ERR_SIZE;
	JSON_OBJECT_BEGIN(REPLY);
	JSON_KEY(REPLY, "elevated");
	JSON_BOOL(REPLY, PROCESS_IS_ELEVATED());
	JSON_KEY(REPLY, "pid");
	JSON_INT(REPLY, GetCurrentProcessId());
	JSON_KEY(REPLY, "backup_log");
	JSON_WSTRING(REPLY, ACL_LOG_PATH());
	JSON_OBJECT_END(REPLY);
	return (0);
}

static const S_COMMAND G_COMMANDS[] = {
	{ "sys.info", &CMD_SYS_INFO },
	{ "accounts.list", &CMD_ACCOUNTS_LIST },
	{ "users.create", &CMD_USERS_CREATE },
	{ "users.update", &CMD_USERS_UPDATE },
	{ "users.password", &CMD_USERS_PASSWORD },
	{ "users.delete", &CMD_USERS_DELETE },
	{ "acl.get", &CMD_ACL_GET },
	{ "acl.save", &CMD_ACL_SAVE },
	{ "acl.delete", &CMD_ACL_DELETE },
	{ "acl.inheritance", &CMD_ACL_INHERITANCE },
	{ "acl.owner", &CMD_ACL_OWNER },
	{ "acl.reset_children", &CMD_ACL_RESET_CHILDREN },
	{ "acl.undo", &CMD_ACL_UNDO },
	{ "shares.list", &CMD_SHARES_LIST },
	{ "shares.create", &CMD_SHARES_CREATE },
	{ "shares.access", &CMD_SHARES_ACCESS },
	{ "shares.encrypt", &CMD_SHARES_ENCRYPT },
	{ "shares.delete", &CMD_SHARES_DELETE },
	{ "sessions.list", &CMD_SESSIONS_LIST },
	{ "sessions.disconnect", &CMD_SESSIONS_DISCONNECT },
	{ "files.close", &CMD_FILES_CLOSE },
	{ "printers.share", &CMD_PRINTERS_SHARE },
	{ "printers.delete", &CMD_PRINTERS_DELETE },
	{ "printers.fix", &CMD_PRINTERS_FIX },
	{ "printers.add", &CMD_PRINTERS_ADD },
	{ "printers.driver", &CMD_PRINTERS_DRIVER },
	{ "logs.read", &CMD_LOGS_READ },
	{ "logs.settings", &CMD_LOGS_SETTINGS },
	{ "logs.configure", &CMD_LOGS_CONFIGURE },
	{ "logs.add", &CMD_LOGS_ADD },
	{ "logs.export", &CMD_LOGS_EXPORT },
	{ "logs.ignore", &CMD_LOGS_IGNORE },
	{ "logs.stop", &CMD_LOGS_STOP },
	{ "computer.info", &CMD_COMPUTER_INFO },
	{ "computer.name", &CMD_COMPUTER_NAME },
	{ "computer.text", &CMD_COMPUTER_TEXT },
	{ "computer.support", &CMD_COMPUTER_SUPPORT },
	{ "computer.notice", &CMD_COMPUTER_NOTICE },
	{ "computer.rdp", &CMD_COMPUTER_RDP },
	{ "computer.ip", &CMD_COMPUTER_IP },
	{ "computer.time", &CMD_COMPUTER_TIME },
	{ "computer.smb1", &CMD_COMPUTER_SMB1 },
	{ "computer.smb1.set", &CMD_COMPUTER_SMB1_SET },
	{ "computer.restart", &CMD_COMPUTER_RESTART },
	/* "here.": ALWAYS IN THE WINDOW'S PROCESS, NEVER THE HELPER (main.c) */
	{ "here.uses.list", &CMD_HERE_USES_LIST },
	{ "here.uses.delete", &CMD_HERE_USES_DELETE },
	{ "here.uses.connect", &CMD_HERE_USES_CONNECT },
	{ "here.server.signout", &CMD_HERE_SERVER_SIGNOUT },
	{ "here.credentials.add", &CMD_HERE_CREDENTIALS_ADD },
	{ "here.credentials.delete", &CMD_HERE_CREDENTIALS_DELETE },
	{ "here.printers.list", &CMD_HERE_PRINTERS_LIST },
	{ "here.printers.remote", &CMD_HERE_PRINTERS_REMOTE },
	{ "here.printers.connect", &CMD_HERE_PRINTERS_CONNECT },
	{ "here.printers.disconnect", &CMD_HERE_PRINTERS_DISCONNECT },
	{ "here.printers.default", &CMD_HERE_PRINTERS_DEFAULT },
	{ "here.printers.window", &CMD_HERE_PRINTERS_WINDOW },
	{ "here.mail.list", &CMD_HERE_MAIL_LIST },
	{ "here.mail.save", &CMD_HERE_MAIL_SAVE },
	{ "here.mail.delete", &CMD_HERE_MAIL_DELETE },
	{ "here.mail.close", &CMD_HERE_MAIL_CLOSE },
	{ "here.mail.open", &CMD_HERE_MAIL_OPEN },
	{ "here.file.save", &CMD_HERE_FILE_SAVE },
	{ "here.open.folder", &CMD_HERE_OPEN_FOLDER },
	{ NULL, NULL }
};
/* *************************** [^] THE TABLE [^] **************************** */

/* ********************** [v] RUNNING ONE REQUEST [v] *********************** */
/*
# THE PROCESS THAT CAN WRITE THE LOG (THE HELPER, OR A WINDOW STARTED AS
# ADMINISTRATOR) KEEPS A LINE FOR EVERY CHANGE IT MAKES. THE NORMAL WINDOW
# SENDS ITS OWN "here." CHANGES TO THE HELPER INSTEAD (main.c).
*/
static void
	LOCALFUNCTION__COMMAND_LOG(const char *NAME, wv_value *ARGS)
{
	static int	ELEVATED = -1;

	if (ELEVATED < 0)
		ELEVATED = PROCESS_IS_ELEVATED();

	if (!ELEVATED || !LOGS_IS_CHANGE(NAME))
		return ;

	LOGS_ACTION(NAME, ARGS, NULL);

	if (strcmp(NAME, "shares.create") == 0)
		LOGS_AFTER_SHARE(ARGS);
}

/* A NEW COPY OF TEXT, OR OF A FIXED ANSWER WHEN MEMORY IS GONE */
static char *
	LOCALFUNCTION__COMMAND_COPY(const char *TEXT)
{
	char	*COPY;

	COPY = _strdup(TEXT);

	if (COPY == NULL)
		COPY = _strdup("{\"ok\":false,\"error\":\"Out of memory\"}");

	return (COPY);
}

/*
# {"cmd":"...","args":{...}} IN, {"ok":...,"error":...,"data":...} OUT.
# THE ANSWER IS A NEW STRING: free() IT.
*/
static char *
	COMMAND_RUN(const char *REQUEST)
{
	wv_value	*PARSED;
	const char	*NAME;
	S_JSON		REPLY;
	S_JSON		ANSWER;
	char		ERR[1024];
	char		*COPY;
	int			INDEX;
	int			RESULT;

	PARSED = wv_parse(REQUEST);
	NAME = wv_string(wv_get(PARSED, "cmd"));
	JSON_INIT(&REPLY);
	ERR[0] = '\0';
	RESULT = FAIL_TEXT(ERR, sizeof(ERR), "Unknown command");

	for (INDEX = 0; (NAME != NULL) && (G_COMMANDS[INDEX].NAME != NULL); INDEX++)
	{
		if (strcmp(G_COMMANDS[INDEX].NAME, NAME) == 0)
		{
			ERR[0] = '\0';
			RESULT = G_COMMANDS[INDEX]
						 .RUN(wv_get(PARSED, "args"), &REPLY, ERR, sizeof(ERR));

			if (RESULT == 0)
				LOCALFUNCTION__COMMAND_LOG(NAME, wv_get(PARSED, "args"));

			break ;
		}
	}

	JSON_INIT(&ANSWER);
	JSON_OBJECT_BEGIN(&ANSWER);
	JSON_KEY(&ANSWER, "ok");
	JSON_BOOL(&ANSWER, RESULT == 0);

	if (RESULT != 0)
	{
		JSON_KEY(&ANSWER, "error");

		if (ERR[0] != '\0')
			JSON_STRING(&ANSWER, ERR);
		else
			JSON_STRING(&ANSWER, "Failed");
	}

	JSON_KEY(&ANSWER, "data");

	if (REPLY.LENGTH > 0)
		JSON_RAW(&ANSWER, JSON_TEXT(&REPLY));
	else
		JSON_RAW(&ANSWER, "null");

	JSON_OBJECT_END(&ANSWER);
	COPY = LOCALFUNCTION__COMMAND_COPY(JSON_TEXT(&ANSWER));
	JSON_FREE(&ANSWER);
	JSON_FREE(&REPLY);
	wv_free(PARSED);
	return (COPY);
}
/* ********************** [^] RUNNING ONE REQUEST [^] *********************** */

#endif /* COMMANDS_H */
