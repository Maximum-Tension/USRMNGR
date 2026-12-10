/******************************************************************************\
# C - USRMNGR                                    #       Maximum Tension       #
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
|*|                          USRMNGR (USER MANAGER)                          |*|
|*|__________________________________________________________________________|*|
|*|             ________                                                     |*|
|*| A WINDOWS 7 STYLE MANAGER FOR LOCAL USERS, NTFS PERMISSIONS AND NETWORK  |*|
|*| SHARES, BUILT ON WEBVIEW-C. THE WINDOW RUNS AS THE SIGNED-IN USER SO     |*|
|*| FILES CAN BE DRAGGED IN FROM EXPLORER; CHANGES GO THROUGH AN ELEVATED    |*|
|*| COPY OF THE SAME EXE (SEE MODULES/WORKER.H). THE PAGE IS COMPILED IN     |*|
|*| FROM frontend\ BY MAKE.bat, SO THE RESULT IS ONE EXE WITH NOTHING NEXT   |*|
|*| TO IT.                                                                   |*|
|*|__________________________________________________________________________|*|
|*'..........................................................................'*|
|* :                                                                        : *|
|* :  v [PAGE (JAVASCRIPT)]                                                 : *|
|* : 1|                                                                     : *|
|* : 2| await usrmngr.call("accounts.list", {});                            : *|
|* : 3| await usrmngr.state();                                              : *|
|* : 4| await usrmngr.elevate();                                            : *|
|* : 5| await usrmngr.browse("folder", "Pick");                             : *|
|* : 6| await usrmngr.setting("language", "tr");                            : *|
|* : 7| await usrmngr.update_check();                                       : *|
|* : 8| window.webview.send("win:move");                                    : *|
|* : 9| window.webview.send("app:restart");                                 : *|
|* :10| window.webview.send("win:glass:16,16,1068,688,8");                  : *|
|* :11| window.webview.on("dropped", fn);                                   : *|
|* :12|                                                                     : *|
|* :                                                                        : *|
|* '........................................................................' *|
\******************************************************************************/

/* **************************** [v] INCLUDES [v] **************************** */
/* BEFORE windows.h, OR IT BRINGS THE OLD winsock.h (MODULES/NETWORK.H) */
#include <winsock2.h>
/******* """"""""""""
 * int	WSAStartup(WORD, LPWSADATA);
 * int	WSACleanup(void);
 */
#include "WEBVIEW/WEBVIEW.H"
/******* """""""""""""""""""
 * struct webview;
 * typedef struct webview2_struct	webview2;
 * #define WEBVIEW_ON
 * #define WEBVIEW_OFF
 * #define WEBVIEW_WINDOW_ALPHA
 * #define WEBVIEW_WINDOW_GLASS
 * #define WEBVIEW_WINDOW_OPAQUE
 * #define WEBVIEW_BACKEND_ALLOW_IE
 * #define WEBVIEW_BACKEND_IE
 * #define WEBVIEW_CGLASS_BACKDROP
 * WEBVIEW_API int					webview_init(struct webview *);
 * WEBVIEW_API int					webview_loop(struct webview *, int);
 * WEBVIEW_API void					webview_exit(struct webview *);
 * WEBVIEW_API void					webview_terminate(struct webview *);
 * WEBVIEW_API int					webview_set_html(
 * 	struct webview *, const char *
 * );
 * WEBVIEW_API int					webview_bind(
 * 	struct webview *, const char *, webview_bind_fn, void *
 * );
 * WEBVIEW_API int					webview_return(
 * 	struct webview *, const char *, int, const char *
 * );
 * WEBVIEW_API void					webview_dispatch(
 * 	struct webview *, webview_dispatch_fn, void *
 * );
 * WEBVIEW_API int					webview_emit(
 * 	struct webview *, const char *, const char *
 * );
 * WEBVIEW_API void					webview_dialog(
 * 	struct webview *,
 * 	enum webview_dialog_type,
 * 	int,
 * 	const char *,
 * 	const char *,
 * 	char *,
 * 	size_t
 * );
 * WEBVIEW_API int					webview_backend(struct webview *);
 * WEBVIEW_API void					webview_set_backend_policy(int);
 * WEBVIEW_API int					webview_log_file(const char *);
 * static int						WebView2Enable(void);
 * WEBVIEW_API const char			*webview_glass_blocked(void);
 * WEBVIEW_API void					webview_set_glass_dark(int);
 * WEBVIEW_API void					webview_prefer_transparent(int);
 * WEBVIEW_API int					webview_runtime_transparency_broken(void);
 * WEBVIEW_API int					webview_window_transparency(
 * 	struct webview *, int
 * );
 * WEBVIEW_API void					webview_window_set_corner_radius(
 * 	struct webview *, int
 * );
 * WEBVIEW_API int					webview_compositor_glass_start(
 * 	struct webview *, int
 * );
 * WEBVIEW_API int					webview_compositor_glass_set(
 * 	struct webview *, float, float, float
 * );
 * WEBVIEW_API int					webview_compositor_glass_rects(
 * 	struct webview *, const char *
 * );
 * WEBVIEW_API const char			*webview_compositor_glass_status(void);
 * WEBVIEW_API void					webview_compositor_glass_stop(
 * 	struct webview *
 * );
 * static int						iid_eq(REFIID, const IID *);
 */
#include "WEBVIEW/WV_VALUE.H"
/******* """"""""""""""""""""
 * typedef struct wv_value	wv_value;
 * static wv_value			*wv_parse(const char *);
 * static char				*wv_json(const wv_value *);
 * static void				wv_free(wv_value *);
 * static wv_value			*wv_at(const wv_value *, int);
 * static const char		*wv_string(const wv_value *);
 */
#include "MODULES/WORKER.H"
/******* """"""""""""""""""
 * typedef struct S_JSON	S_JSON;
 * static char				G_PROTECTED_SID[256];
 * static int				G_WORKER_STATE;
 * static char				G_WORKER_ERROR[512];
 * static int				WORKER_START(void);
 * static char				*WORKER_CALL(const char *);
 * static void				WORKER_STOP(void);
 * static int				WORKER_MAIN(int, WCHAR **);
 * static void				WORKER_LOCK(void);
 * static void				WORKER_UNLOCK(void);
 * static void				WORKER_PRIVILEGES(void);
 * static const char		*WORKER_STATE_NAME(void);
 * static char				*COMMAND_RUN(const char *);
 * static char				*CURRENT_USER_SID(void);
 * static int				PROCESS_IS_ELEVATED(void);
 * static void				JSON_INIT(S_JSON *);
 * static void				JSON_FREE(S_JSON *);
 * static void				JSON_KEY(S_JSON *, const char *);
 * static void				JSON_STRING(S_JSON *, const char *);
 * static void				JSON_WSTRING(S_JSON *, const WCHAR *);
 * static void				JSON_BOOL(S_JSON *, int);
 * static void				JSON_NULL(S_JSON *);
 * static void				JSON_RAW(S_JSON *, const char *);
 * static const char		*JSON_TEXT(S_JSON *);
 */
#include "MODULES/POPUPS.H"
/******* """"""""""""""""""
 * static int	POPUPS_HOOK(
 * 	struct webview *, ICoreWebView2WebMessageReceivedEventHandler *
 * );
 * static int	POPUPS_COMMAND(const char *);
 */
#include "MODULES/UPDATER.H"
/******* """""""""""""""""""
 * #define UPDATER_FLAG
 * #define UPDATER_NAME
 * #define UPDATER_VERSION
 * int	UPDATER_AT_START(void);
 * void	UPDATER_CLEAN(int);
 * int	UPDATER_CHECK(char *, size_t);
 */
#include "MODULES/SETTINGS.H"
/******* """"""""""""""""""""
 * typedef				S_SETTINGS;
 * static S_SETTINGS	G_SETTINGS;
 * static void			SETTINGS_LOAD(void);
 * static int			SETTINGS_SET(const char *, const char *);
 * static void			SETTINGS_JSON(S_JSON *);
 */
#include <commctrl.h>
/******* """"""""""""
 * BOOL		SetWindowSubclass(HWND, SUBCLASSPROC, UINT_PTR, DWORD_PTR);
 * LRESULT	DefSubclassProc(HWND, UINT, WPARAM, LPARAM);
 */
#include "FRONTEND.H"
/******* """"""""""""
 * #define FRONTEND_INDEX_HTML
 * #define FRONTEND_7_CSS
 * #define FRONTEND_STYLE_CSS
 * #define FRONTEND_LANG_JS
 * #define FRONTEND_SCRIPT_JS
 * #define FRONTEND_CLASSIC_CSS
 */
/* AN OLD MAKE.bat THAT DOES NOT TURN classic.css INTO C YET: NO STYLE */
#ifndef FRONTEND_CLASSIC_CSS
#define FRONTEND_CLASSIC_CSS ""
#endif /* !FRONTEND_CLASSIC_CSS */
/* **************************** [^] INCLUDES [^] **************************** */

/* ************************** [v] WINDOWS 2000 [v] ************************** */
/*
# SOME MINGW KITS' C RUNTIME (LINKED IN BY -static) CALLS EncodePointer AND
# DecodePointer, WHICH CAME WITH XP SP2: ON WINDOWS 2000 THE EXE WOULD NOT
# EVEN START. THESE TWO TAKE THEIR NAMES IN THIS EXE, SO THE LINKER USES
# THEM AND NOT kernel32's. THEY CALL THE REAL ONES WHEN WINDOWS HAS THEM,
# AND GIVE THE POINTER BACK AS IT IS WHEN NOT (BOTH THE SAME WAY, SO WHAT
# ONE ENCODES THE OTHER STILL DECODES). A KIT THAT DOES NOT CALL THEM NEVER
# USES THESE. 32-BIT ONLY: THERE IS NO 64-BIT WINDOWS 2000.
*/
#ifdef __i386__
typedef PVOID (WINAPI *T_POINTER_CODE)(PVOID);

PVOID WINAPI LOCALFUNCTION__ENCODE_POINTER(PVOID) __asm__("_EncodePointer@4");
PVOID WINAPI LOCALFUNCTION__DECODE_POINTER(PVOID) __asm__("_DecodePointer@4");

static PVOID
	LOCALFUNCTION__POINTER_CODE(const char *NAME, PVOID POINTER)
{
	T_POINTER_CODE	REAL;

	REAL = (T_POINTER_CODE)(void *)
		GetProcAddress(GetModuleHandleW(L"kernel32.dll"), NAME);

	if (REAL == NULL)
		return (POINTER);

	return (REAL(POINTER));
}

PVOID WINAPI
	LOCALFUNCTION__ENCODE_POINTER(PVOID POINTER)
{
	return (LOCALFUNCTION__POINTER_CODE("EncodePointer", POINTER));
}

PVOID WINAPI
	LOCALFUNCTION__DECODE_POINTER(PVOID POINTER)
{
	return (LOCALFUNCTION__POINTER_CODE("DecodePointer", POINTER));
}

/* WHAT A dllimport CALL READS ITS ADDRESS FROM */
void *G__IMP_ENCODE_POINTER__ __asm__("__imp__EncodePointer@4"
) = (void *)&LOCALFUNCTION__ENCODE_POINTER;
void *G__IMP_DECODE_POINTER__ __asm__("__imp__DecodePointer@4"
) = (void *)&LOCALFUNCTION__DECODE_POINTER;
#endif /* __i386__ */

/*
# 1 ON WINDOWS 7 OR LATER: VerifyVersionInfoW, THE DOCUMENTED WAY (WHAT
# IsWindows7OrGreater DOES), THERE SINCE WINDOWS 2000.
*/
static int
	LOCALFUNCTION__WINDOWS_7_OR_LATER(void)
{
	OSVERSIONINFOEXW	VERSION;
	DWORDLONG			MASK;

	memset(&VERSION, 0, sizeof(VERSION));
	VERSION.dwOSVersionInfoSize = sizeof(VERSION);
	VERSION.dwMajorVersion = 6;
	VERSION.dwMinorVersion = 1;
	MASK = 0;
	MASK = VerSetConditionMask(MASK, VER_MAJORVERSION, VER_GREATER_EQUAL);
	MASK = VerSetConditionMask(MASK, VER_MINORVERSION, VER_GREATER_EQUAL);
	return (
		VerifyVersionInfoW(
			&VERSION,
			VER_MAJORVERSION | VER_MINORVERSION,
			MASK
		) != FALSE
	);
}

/*
# WHICH ENGINE, CHECKED IN ORDER:
# 1. THE PLATFORM. WEBVIEW2 NEEDS WINDOWS 7 OR LATER. ON AN OLDER ONE EVEN
#    THE CHECK WOULD LOAD WebView2Loader.dll (VISUAL C++, NEEDS XP SP2'S
#    DecodePointer): WINDOWS 2000 STOPS WITH "ENTRY POINT NOT FOUND". SO
#    BEFORE 7 THE LOADER IS NEVER TOUCHED.
# 2. WEBVIEW2 ITSELF: THE LOADER ASKS THE INSTALLED RUNTIME FOR ITS VERSION.
# 3. A SAFETY NET: WINDOWS' ERROR BOXES ARE OFF WHILE IT LOADS, SO ANYTHING
#    ELSE THAT FAILS TO LOAD IS A QUIET "NO WEBVIEW2" AND IE OPENS.
# 1 = INTERNET EXPLORER. FORCE: -classic ON THE COMMAND LINE.
*/
static int
	LOCALFUNCTION__USE_IE(int FORCE)
{
	UINT	MODE;
	int		FOUND;

	if (FORCE || !LOCALFUNCTION__WINDOWS_7_OR_LATER())
		return (1);

	MODE = SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX);
	SetErrorMode(MODE | SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX);
	FOUND = WebView2Enable();
	SetErrorMode(MODE);
	return (!FOUND);
}
/* ************************** [^] WINDOWS 2000 [^] ************************** */

/* **************************** [v] GLOBALS [v] ***************************** */
static struct webview			G_WINDOW;
static int						G_DROP_HOOKED;
static EventRegistrationToken	G_DROP_TOKEN;
static int						G_SELF_ELEVATED; /*
	STARTED "AS ADMINISTRATOR"
*/
static int						G_ALPHA; /* THE PAGE DRAWS THE ROUND FRAME */
static int						G_CLASSIC; /* NO WEBVIEW2: INTERNET EXPLORER */
static int						G_UPDATED; /*
	STARTED BY THE UPDATER, JUST NOW
*/
/* **************************** [^] GLOBALS [^] ***************************** */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |               DRAG AND DROP FROM EXPLORER                |  \\//  */
/*   \/   #==========================================================#   \/   */
/*
# THE PAGE CALLS chrome.webview.postMessageWithAdditionalObjects(
#   "usrmngr:drop", event.dataTransfer.files) AND WEBVIEW2 HANDS US THE
#   FILES WITH THEIR REAL PATHS - SOMETHING A WEB PAGE NEVER SEES.
# THE THREE INTERFACES CAME AFTER THE SDK HEADERS IN webview\ms.webview2\,
# SO THEY ARE DECLARED HERE. GUIDS AND METHOD ORDER ARE FROM THE CURRENT
# WebView2.h (RUNTIME 1.0.1774 OR NEWER).
*/
static const GUID G_IID_WEB_MESSAGE_ARGS_2 = {
	0X06FC7AB7,
	0XC90C,
	0X4297,
	{ 0X93, 0X89, 0X33, 0XCA, 0X01, 0XCF, 0X6D, 0X5E }
};
static const GUID G_IID_FILE = {
	0XF2C19559,
	0X6BC1,
	0X4583,
	{ 0XA7, 0X57, 0X90, 0X02, 0X1B, 0XE9, 0XAF, 0XEC }
};

typedef struct S_WV2_FILE S_WV2_FILE;
typedef struct S_WV2_COLLECTION S_WV2_COLLECTION;
typedef struct S_WV2_MESSAGE_ARGS_2 S_WV2_MESSAGE_ARGS_2;

typedef struct S_WV2_FILE_VTBL
{
	HRESULT	(STDMETHODCALLTYPE *QueryInterface)(S_WV2_FILE *, REFIID, void **);
	ULONG	(STDMETHODCALLTYPE *AddRef)(S_WV2_FILE *);
	ULONG	(STDMETHODCALLTYPE *Release)(S_WV2_FILE *);
	HRESULT	(STDMETHODCALLTYPE *get_Path)(S_WV2_FILE *, LPWSTR *);
}	S_WV2_FILE_VTBL;

struct S_WV2_FILE
{
	const S_WV2_FILE_VTBL	*lpVtbl;
};

typedef struct S_WV2_COLLECTION_VTBL
{
	HRESULT	(STDMETHODCALLTYPE *QueryInterface)(
		S_WV2_COLLECTION *, REFIID, void **
	);
	ULONG	(STDMETHODCALLTYPE *AddRef)(S_WV2_COLLECTION *);
	ULONG	(STDMETHODCALLTYPE *Release)(S_WV2_COLLECTION *);
	HRESULT	(STDMETHODCALLTYPE *get_Count)(S_WV2_COLLECTION *, UINT32 *);
	HRESULT	(STDMETHODCALLTYPE *GetValueAtIndex)(
		S_WV2_COLLECTION *, UINT32, IUnknown **
	);
}	S_WV2_COLLECTION_VTBL;

struct S_WV2_COLLECTION
{
	const S_WV2_COLLECTION_VTBL	*lpVtbl;
};

typedef struct S_WV2_MESSAGE_ARGS_2_VTBL
{
	HRESULT	(STDMETHODCALLTYPE *QueryInterface)(
		S_WV2_MESSAGE_ARGS_2 *, REFIID, void **
	);
	ULONG	(STDMETHODCALLTYPE *AddRef)(S_WV2_MESSAGE_ARGS_2 *);
	ULONG	(STDMETHODCALLTYPE *Release)(S_WV2_MESSAGE_ARGS_2 *);
	HRESULT	(STDMETHODCALLTYPE *get_Source)(S_WV2_MESSAGE_ARGS_2 *, LPWSTR *);
	HRESULT	(STDMETHODCALLTYPE *get_WebMessageAsJson)(
		S_WV2_MESSAGE_ARGS_2 *, LPWSTR *
	);
	HRESULT	(STDMETHODCALLTYPE *TryGetWebMessageAsString)(
		S_WV2_MESSAGE_ARGS_2 *, LPWSTR *
	);
	HRESULT	(STDMETHODCALLTYPE *get_AdditionalObjects)(
		S_WV2_MESSAGE_ARGS_2 *, S_WV2_COLLECTION **
	);
}	S_WV2_MESSAGE_ARGS_2_VTBL;

struct S_WV2_MESSAGE_ARGS_2
{
	const S_WV2_MESSAGE_ARGS_2_VTBL	*lpVtbl;
};

/* RUNS ON THE UI THREAD AFTER THE EVENT HANDLER HAS RETURNED */
static void
	LOCALFUNCTION__EMIT_DROPPED(struct webview *WINDOW, void *ARGUMENT)
{
	webview_emit(WINDOW, "dropped", (const char *)ARGUMENT);
	free(ARGUMENT);
}

/* THE PATHS OF THE DROPPED FILES AND FOLDERS, AS A JSON ARRAY OF STRINGS */
static char *
	LOCALFUNCTION__DROPPED_PATHS(ICoreWebView2WebMessageReceivedEventArgs *ARGS)
{
	S_WV2_MESSAGE_ARGS_2	*ARGS_2;
	S_WV2_COLLECTION		*LIST;
	IUnknown				*ITEM;
	S_WV2_FILE				*WV2_FILE;
	LPWSTR					PATH;
	UINT32					COUNT;
	UINT32					INDEX;
	S_JSON					JSON;
	char					*TEXT;

	ARGS_2 = NULL;
	LIST = NULL;
	COUNT = 0;
	JSON_INIT(&JSON);
	JSON_ARRAY_BEGIN(&JSON);

	if (
		SUCCEEDED(
			ARGS->lpVtbl->QueryInterface(
				ARGS, &G_IID_WEB_MESSAGE_ARGS_2, (void **)&ARGS_2
			)
		) &&
		SUCCEEDED(ARGS_2->lpVtbl->get_AdditionalObjects(ARGS_2, &LIST)) &&
		(LIST != NULL)
	)
	{
		LIST->lpVtbl->get_Count(LIST, &COUNT);

		for (INDEX = 0; INDEX < COUNT; INDEX++)
		{
			ITEM = NULL;
			WV2_FILE = NULL;
			PATH = NULL;

			if (
				SUCCEEDED(LIST->lpVtbl->GetValueAtIndex(LIST, INDEX, &ITEM)) &&
				(ITEM != NULL) &&
				SUCCEEDED(
					ITEM->lpVtbl->QueryInterface(
						ITEM, &G_IID_FILE, (void **)&WV2_FILE
					)
				) &&
				SUCCEEDED(WV2_FILE->lpVtbl->get_Path(WV2_FILE, &PATH)) &&
				(PATH != NULL)
			)
				JSON_WSTRING(&JSON, PATH);

			if (PATH != NULL)
				CoTaskMemFree(PATH);

			if (WV2_FILE != NULL)
				WV2_FILE->lpVtbl->Release(WV2_FILE);

			if (ITEM != NULL)
				ITEM->lpVtbl->Release(ITEM);
		}
	}

	JSON_ARRAY_END(&JSON);

	if (LIST != NULL)
		LIST->lpVtbl->Release(LIST);

	if (ARGS_2 != NULL)
		ARGS_2->lpVtbl->Release(ARGS_2);

	TEXT = _strdup(JSON_TEXT(&JSON));
	JSON_FREE(&JSON);
	return (TEXT);
}

static HRESULT STDMETHODCALLTYPE
	LOCALFUNCTION__DROP_INVOKE(
		ICoreWebView2WebMessageReceivedEventHandler *SELF,
		ICoreWebView2 *SENDER,
		ICoreWebView2WebMessageReceivedEventArgs *ARGS
	)
{
	LPWSTR	MESSAGE;
	char	*PATHS;

	(void)SELF;
	(void)SENDER;
	MESSAGE = NULL;

	if (
		FAILED(ARGS->lpVtbl->TryGetWebMessageAsString(ARGS, &MESSAGE)) ||
		(MESSAGE == NULL)
	)
		return (S_OK);

	if (wcscmp(MESSAGE, L"usrmngr:drop") == 0)
	{
		PATHS = LOCALFUNCTION__DROPPED_PATHS(ARGS);

		if (PATHS != NULL)
			webview_dispatch(&G_WINDOW, &LOCALFUNCTION__EMIT_DROPPED, PATHS);
	}

	CoTaskMemFree(MESSAGE);
	return (S_OK);
}

static HRESULT STDMETHODCALLTYPE
	LOCALFUNCTION__DROP_QUERY(
		ICoreWebView2WebMessageReceivedEventHandler *SELF,
		REFIID IID,
		void **OBJECT
	)
{
	if (
		iid_eq(IID, &IID_IUnknown) ||
		iid_eq(IID, &IID_ICoreWebView2WebMessageReceivedEventHandler)
	)
	{
		*OBJECT = SELF;
		return (S_OK);
	}

	*OBJECT = NULL;
	return (E_NOINTERFACE);
}

/* ONE STATIC OBJECT THAT LIVES AS LONG AS THE PROGRAM: NO COUNTING NEEDED */
static ULONG STDMETHODCALLTYPE
	LOCALFUNCTION__DROP_REF(ICoreWebView2WebMessageReceivedEventHandler *SELF)
{
	(void)SELF;
	return (1);
}

static ICoreWebView2WebMessageReceivedEventHandlerVtbl G_DROP_VTBL = {
	&LOCALFUNCTION__DROP_QUERY,
	&LOCALFUNCTION__DROP_REF,
	&LOCALFUNCTION__DROP_REF,
	&LOCALFUNCTION__DROP_INVOKE
};

static ICoreWebView2WebMessageReceivedEventHandler G_DROP_HANDLER = {
	&G_DROP_VTBL
};

/* CALLED FROM THE MESSAGE LOOP UNTIL THE BROWSER EXISTS, THEN ONCE MORE */
static void
	LOCALFUNCTION__HOOK_DROP(void)
{
	webview2	*EDGE;

	if (G_DROP_HOOKED || (webview_backend(&G_WINDOW) != 1))
		return ;

	EDGE = G_WINDOW.priv.webview2;

	if ((EDGE == NULL) || (EDGE->webview == NULL))
		return ;

	if (
		SUCCEEDED(
			EDGE->webview->lpVtbl->add_WebMessageReceived(
				EDGE->webview, &G_DROP_HANDLER, &G_DROP_TOKEN
			)
		)
	)
		G_DROP_HOOKED = 1;
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |               DRAG AND DROP FROM EXPLORER                |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                  BINDINGS FOR THE PAGE                   |  \\//  */
/*   \/   #==========================================================#   \/   */
typedef struct S_CALL
{
	struct webview	*WINDOW;
	char			*SEQ;
	char			*REQUEST;
}	S_CALL;

/* WHO RUNS THE COMMANDS, AS THE PAGE NAMES IT */
static const char *
	LOCALFUNCTION__WORKER_NAME(void)
{
	if (G_SELF_ELEVATED)
		return ("self");

	return (WORKER_STATE_NAME());
}

/* ADDS "worker":"..." TO AN ANSWER, SO THE PAGE NOTICES A DEAD WORKER */
static char *
	LOCALFUNCTION__WITH_STATE(char *ANSWER)
{
	char	*WITH;
	size_t	SIZE;

	if ((ANSWER == NULL) || (ANSWER[0] != '{'))
		return (ANSWER);

	SIZE = strlen(ANSWER) + 64;
	WITH = (char *)malloc(SIZE);

	if (WITH == NULL)
		return (ANSWER);

	snprintf(
		WITH,
		SIZE,
		"{\"worker\":\"%s\",%s",
		LOCALFUNCTION__WORKER_NAME(),
		ANSWER + 1
	);
	free(ANSWER);
	return (WITH);
}

/*
# A "here." CHANGE THAT WORKED GOES TO THE HELPER'S LOG (MODULES/LOGS.H):
# THIS WINDOW MAY NOT WRITE THERE. WITH THE WINDOW AS ADMINISTRATOR IT WAS
# ALREADY WRITTEN BY COMMAND_RUN.
*/
static void
	LOCALFUNCTION__LOG_HERE(const char *REQUEST, const char *ANSWER)
{
	wv_value	*ASKED;
	wv_value	*DONE;
	const char	*NAME;
	char		*ARGS;
	char		*BY;
	char		*ANSWER_TOO;
	WCHAR		ME[512];
	S_JSON		JSON;

	if (G_SELF_ELEVATED || (ANSWER == NULL))
		return ;

	DONE = wv_parse(ANSWER);
	ASKED = wv_parse(REQUEST);
	NAME = wv_string(wv_get(ASKED, "cmd"));

	if (wv_bool(wv_get(DONE, "ok")) && LOGS_IS_CHANGE(NAME))
	{
		LOGS_ME(ME, 512);
		BY = WIDE_TO_UTF8(ME);
		ARGS = wv_json(wv_get(ASKED, "args"));
		JSON_INIT(&JSON);
		JSON_OBJECT_BEGIN(&JSON);
		JSON_KEY(&JSON, "cmd");
		JSON_STRING(&JSON, "logs.add");
		JSON_KEY(&JSON, "args");
		JSON_OBJECT_BEGIN(&JSON);
		JSON_KEY(&JSON, "cmd");
		JSON_STRING(&JSON, NAME);
		JSON_KEY(&JSON, "by");
		JSON_STRING(&JSON, TEXT_OR(BY, ""));
		JSON_KEY(&JSON, "args");
		JSON_RAW(&JSON, TEXT_OR(ARGS, "{}"));
		JSON_OBJECT_END(&JSON);
		JSON_OBJECT_END(&JSON);
		ANSWER_TOO = WORKER_CALL(JSON_TEXT(&JSON));
		free(ANSWER_TOO);
		JSON_FREE(&JSON);
		free(ARGS);
		free(BY);
	}

	wv_free(ASKED);
	wv_free(DONE);
}

/*
# EACH CALL GETS ITS OWN THREAD: SLOW ONES (RESETTING A BIG FOLDER TREE)
# NEVER FREEZE THE WINDOW. THE WORKER LOCK KEEPS THEM IN ORDER.
*/
static DWORD WINAPI
	LOCALFUNCTION__CALL_THREAD(LPVOID PARAMETER)
{
	S_CALL	*CALL;
	char	*ANSWER;

	CALL = (S_CALL *)PARAMETER;
	ANSWER = NULL;

	/*
	# "here." COMMANDS STAY IN THIS PROCESS: WINDOWS KEEPS CONNECTIONS, SAVED
	# PASSWORDS AND PRINTER CONNECTIONS PER SIGN-IN, AND THE HELPER IS ANOTHER
	# ONE (MAYBE EVEN ANOTHER USER)
	*/
	if (strncmp(CALL->REQUEST, "{\"cmd\":\"here.", 13) == 0)
	{
		ANSWER = COMMAND_RUN(CALL->REQUEST);
		LOCALFUNCTION__LOG_HERE(CALL->REQUEST, ANSWER);
	}
	else
		ANSWER = WORKER_CALL(CALL->REQUEST);

	if (ANSWER == NULL)
	{
		/* NO WORKER: RUN IT HERE. READING WORKS, MOST CHANGES WILL NOT */
		WORKER_LOCK();
		ANSWER = COMMAND_RUN(CALL->REQUEST);
		WORKER_UNLOCK();
	}

	ANSWER = LOCALFUNCTION__WITH_STATE(ANSWER);
	webview_return(
		CALL->WINDOW,
		CALL->SEQ,
		0,
		TEXT_OR(ANSWER, "{\"ok\":false,\"error\":\"Out of memory\"}")
	);
	free(ANSWER);
	free(CALL->SEQ);
	free(CALL->REQUEST);
	free(CALL);
	return (0);
}

/* usrmngr.call(command, args) -> Promise OF {ok, error, data, worker} */
static void
	LOCALFUNCTION__BIND_CALL(
		struct webview *WINDOW,
		const char *SEQ,
		const char *ARGUMENTS,
		void *USERDATA
	)
{
	wv_value	*LIST;
	char		*ARGS_TEXT;
	S_JSON		REQUEST;
	S_CALL		*CALL;
	HANDLE		THREAD;

	(void)USERDATA;
	LIST = wv_parse(ARGUMENTS);
	ARGS_TEXT = wv_json(wv_at(LIST, 1));
	JSON_INIT(&REQUEST);
	JSON_OBJECT_BEGIN(&REQUEST);
	JSON_KEY(&REQUEST, "cmd");
	JSON_STRING(&REQUEST, wv_string(wv_at(LIST, 0)));
	JSON_KEY(&REQUEST, "args");

	if ((ARGS_TEXT != NULL) && (ARGS_TEXT[0] == '{'))
		JSON_RAW(&REQUEST, ARGS_TEXT);
	else
		JSON_RAW(&REQUEST, "{}");

	JSON_OBJECT_END(&REQUEST);
	free(ARGS_TEXT);
	wv_free(LIST);
	CALL = (S_CALL *)malloc(sizeof(S_CALL));

	if (CALL == NULL)
	{
		JSON_FREE(&REQUEST);
		webview_return(
			WINDOW,
			SEQ,
			0,
			"{\"ok\":false,\"error\":\"Out of memory\"}"
		);
		return ;
	}

	CALL->WINDOW = WINDOW;
	CALL->SEQ = _strdup(SEQ);
	CALL->REQUEST = _strdup(JSON_TEXT(&REQUEST));
	JSON_FREE(&REQUEST);
	THREAD = CreateThread(NULL, 0, &LOCALFUNCTION__CALL_THREAD, CALL, 0, NULL);

	if (THREAD == NULL)
	{
		LOCALFUNCTION__CALL_THREAD(CALL);
		return ;
	}

	CloseHandle(THREAD);
}

/*
# 1 = THERE IS GLASS BEHIND THE FRAME: THE COMPOSITOR'S PANE (ROUND WINDOW),
# OR WINDOWS' OWN GLASS (SQUARE WINDOW, WHEN THE RUNTIME HAS NO ALPHA)
*/
static int
	LOCALFUNCTION__GLASS_ON(void)
{
	if (G_CLASSIC)
		return (0);

	if (!G_ALPHA)
		return (webview_glass_blocked() == NULL);

	return (strncmp(webview_compositor_glass_status(), "on:", 3) == 0);
}

/*
# {"worker", "error", "glass", "alpha", "classic", "popups", "drop", "me",
# "updated", "version", "settings", "maximized"}
*/
static char *
	LOCALFUNCTION__STATE_JSON(void)
{
	S_JSON	JSON;
	char	*TEXT;

	JSON_INIT(&JSON);
	JSON_OBJECT_BEGIN(&JSON);
	JSON_KEY(&JSON, "worker");
	JSON_STRING(&JSON, LOCALFUNCTION__WORKER_NAME());
	JSON_KEY(&JSON, "error");
	JSON_STRING(&JSON, G_WORKER_ERROR);
	JSON_KEY(&JSON, "glass");
	JSON_BOOL(&JSON, LOCALFUNCTION__GLASS_ON());
	JSON_KEY(&JSON, "alpha");
	JSON_BOOL(&JSON, G_ALPHA);
	JSON_KEY(&JSON, "classic");
	JSON_BOOL(&JSON, G_CLASSIC);
	JSON_KEY(&JSON, "popups");
	JSON_BOOL(&JSON, G_ALPHA && G_POPUP_HOOKED);
	JSON_KEY(&JSON, "drop");
	JSON_BOOL(&JSON, G_DROP_HOOKED && !G_SELF_ELEVATED);
	JSON_KEY(&JSON, "me");
	JSON_STRING(&JSON, G_PROTECTED_SID);
	JSON_KEY(&JSON, "updated");

	if (G_UPDATED)
		JSON_STRING(&JSON, UPDATER_NAME " " UPDATER_VERSION);
	else
		JSON_NULL(&JSON);

	JSON_KEY(&JSON, "version");
	JSON_STRING(&JSON, UPDATER_VERSION);
	JSON_KEY(&JSON, "settings");
	SETTINGS_JSON(&JSON);
	JSON_KEY(&JSON, "maximized");
	JSON_BOOL(&JSON, IsZoomed(G_WINDOW.priv.hwnd) != 0);
	JSON_OBJECT_END(&JSON);
	TEXT = _strdup(JSON_TEXT(&JSON));
	JSON_FREE(&JSON);
	return (TEXT);
}

static void
	LOCALFUNCTION__BIND_STATE(
		struct webview *WINDOW,
		const char *SEQ,
		const char *ARGUMENTS,
		void *USERDATA
	)
{
	char	*STATE;

	(void)ARGUMENTS;
	(void)USERDATA;
	STATE = LOCALFUNCTION__STATE_JSON();
	webview_return(WINDOW, SEQ, 0, TEXT_OR(STATE, "null"));
	free(STATE);
}

/* WORK THAT SHOWS A DIALOG WAITS UNTIL THE WEBVIEW2 EVENT HAS RETURNED */
typedef struct S_DEFERRED
{
	char	*SEQ;
	char	*ARGUMENTS;
}	S_DEFERRED;

static S_DEFERRED *
	LOCALFUNCTION__DEFER(const char *SEQ, const char *ARGUMENTS)
{
	S_DEFERRED	*DEFERRED;

	DEFERRED = (S_DEFERRED *)malloc(sizeof(S_DEFERRED));

	if (DEFERRED != NULL)
	{
		DEFERRED->SEQ = _strdup(SEQ);
		DEFERRED->ARGUMENTS = _strdup(TEXT_OR(ARGUMENTS, "[]"));
	}

	return (DEFERRED);
}

static void
	LOCALFUNCTION__DEFERRED_FREE(S_DEFERRED *DEFERRED)
{
	free(DEFERRED->SEQ);
	free(DEFERRED->ARGUMENTS);
	free(DEFERRED);
}

static void
	LOCALFUNCTION__RUN_ELEVATE(struct webview *WINDOW, void *ARGUMENT)
{
	S_DEFERRED	*DEFERRED;
	char		*STATE;

	DEFERRED = (S_DEFERRED *)ARGUMENT;

	if (!G_SELF_ELEVATED)
		WORKER_START();

	STATE = LOCALFUNCTION__STATE_JSON();
	webview_return(WINDOW, DEFERRED->SEQ, 0, TEXT_OR(STATE, "null"));
	free(STATE);
	LOCALFUNCTION__DEFERRED_FREE(DEFERRED);
}

/* usrmngr.elevate() -> THE NEW STATE, AFTER ANOTHER UAC PROMPT */
static void
	LOCALFUNCTION__BIND_ELEVATE(
		struct webview *WINDOW,
		const char *SEQ,
		const char *ARGUMENTS,
		void *USERDATA
	)
{
	S_DEFERRED	*DEFERRED;

	(void)USERDATA;
	DEFERRED = LOCALFUNCTION__DEFER(SEQ, ARGUMENTS);

	if (DEFERRED == NULL)
	{
		webview_return(WINDOW, SEQ, 1, "\"Out of memory\"");
		return ;
	}

	webview_dispatch(WINDOW, &LOCALFUNCTION__RUN_ELEVATE, DEFERRED);
}

static void
	LOCALFUNCTION__RUN_BROWSE(struct webview *WINDOW, void *ARGUMENT)
{
	S_DEFERRED	*DEFERRED;
	wv_value	*LIST;
	const char	*KIND;
	const char	*TITLE;
	char		RESULT[4096];
	int			FLAGS;
	int			TYPE;
	S_JSON		JSON;

	DEFERRED = (S_DEFERRED *)ARGUMENT;
	LIST = wv_parse(DEFERRED->ARGUMENTS);
	KIND = wv_string(wv_at(LIST, 0));
	TITLE = wv_string(wv_at(LIST, 1));
	RESULT[0] = '\0';
	FLAGS = WEBVIEW_DIALOG_FLAG_FILE;
	TYPE = WEBVIEW_DIALOG_TYPE_OPEN;

	if ((KIND != NULL) && (strcmp(KIND, "folder") == 0))
		FLAGS = WEBVIEW_DIALOG_FLAG_DIRECTORY;
	else if ((KIND != NULL) && (strcmp(KIND, "save") == 0))
		TYPE = WEBVIEW_DIALOG_TYPE_SAVE;

	webview_dialog(
		WINDOW,
		TYPE,
		FLAGS,
		TEXT_OR(TITLE, "Open"),
		NULL,
		RESULT,
		sizeof(RESULT)
	);
	JSON_INIT(&JSON);

	if (RESULT[0] != '\0')
		JSON_STRING(&JSON, RESULT);
	else
		JSON_NULL(&JSON);

	webview_return(WINDOW, DEFERRED->SEQ, 0, JSON_TEXT(&JSON));
	JSON_FREE(&JSON);
	wv_free(LIST);
	LOCALFUNCTION__DEFERRED_FREE(DEFERRED);
}

/* usrmngr.browse("file" | "folder" | "save", title) -> A PATH, OR null */
static void
	LOCALFUNCTION__BIND_BROWSE(
		struct webview *WINDOW,
		const char *SEQ,
		const char *ARGUMENTS,
		void *USERDATA
	)
{
	S_DEFERRED	*DEFERRED;

	(void)USERDATA;
	DEFERRED = LOCALFUNCTION__DEFER(SEQ, ARGUMENTS);

	if (DEFERRED == NULL)
	{
		webview_return(WINDOW, SEQ, 0, "null");
		return ;
	}

	webview_dispatch(WINDOW, &LOCALFUNCTION__RUN_BROWSE, DEFERRED);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                  BINDINGS FOR THE PAGE                   |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                   THE FRAMELESS WINDOW                   |  \\//  */
/*   \/   #==========================================================#   \/   */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                    SETTINGS AND ABOUT                    |  \\//  */
/*   \/   #==========================================================#   \/   */
/* THE WEB ADDRESSES THE ABOUT TAB OPENS: FIXED HERE, NEVER FROM THE PAGE */
#define LOCALMACRO__GITHUB L"https://github.com/Maximum-Tension/USRMNGR"
#define LOCALMACRO__MAIL L"mailto:help@maximum-tension.com"

/*
# "Check for updates" FOUND ONE: THIS EXE STARTS AGAIN, AND THE NEW ONE
# UPDATES AT ITS START, THE ONLY TIME THE UPDATER EVER INSTALLS ANYTHING
*/
static void
	LOCALFUNCTION__RESTART(struct webview *WINDOW)
{
	STARTUPINFOW		START;
	PROCESS_INFORMATION	PROCESS;
	WCHAR				EXE[MAX_PATH];
	WCHAR				LINE[MAX_PATH + 4];

	if (GetModuleFileNameW(NULL, EXE, MAX_PATH) == 0)
		return ;

	swprintf(LINE, MAX_PATH + 4, L"\"%ls\"", EXE);
	memset(&START, 0, sizeof(START));
	START.cb = sizeof(START);

	if (
		!CreateProcessW(
			EXE, LINE, NULL, NULL, FALSE, 0, NULL, NULL, &START, &PROCESS
		)
	)
		return ;

	CloseHandle(PROCESS.hThread);
	CloseHandle(PROCESS.hProcess);
	webview_terminate(WINDOW);
}

/* F12 IS OFF IN A RELEASE BUILD: THE SETTINGS TAB TURNS IT ON AND OPENS IT */
static void
	LOCALFUNCTION__DEVTOOLS(struct webview *WINDOW)
{
	webview2				*EDGE;
	ICoreWebView2Settings	*SETTINGS;

	EDGE = WINDOW->priv.webview2;

	if (
		(webview_backend(WINDOW) != 1) ||
		(EDGE == NULL) ||
		(EDGE->webview == NULL)
	)
		return ;

	if (FAILED(EDGE->webview->lpVtbl->get_Settings(EDGE->webview, &SETTINGS)))
		SETTINGS = NULL;

	if (SETTINGS != NULL)
	{
		SETTINGS->lpVtbl->put_AreDevToolsEnabled(SETTINGS, TRUE);
		SETTINGS->lpVtbl->Release(SETTINGS);
	}

	EDGE->webview->lpVtbl->OpenDevToolsWindow(EDGE->webview);
}

/* "app:search:TEXT": A WEB SEARCH IN THE DEFAULT BROWSER (A PRINTER DRIVER) */
static void
	LOCALFUNCTION__WEB_SEARCH(const char *TEXT)
{
	static const char	HEX[] = "0123456789ABCDEF";
	char				URL[1024];
	wchar_t				WIDE[1024];
	size_t				AT;
	unsigned char		BYTE;

	strcpy(URL, "https://www.google.com/search?q=");
	AT = strlen(URL);

	while ((*TEXT != '\0') && (AT + 4 < sizeof(URL)))
	{
		BYTE = (unsigned char)*TEXT++;

		if (
			((BYTE >= 'A') && (BYTE <= 'Z')) ||
			((BYTE >= 'a') && (BYTE <= 'z')) ||
			((BYTE >= '0') && (BYTE <= '9')) ||
			(BYTE == '-') ||
			(BYTE == '.')
		)
			URL[AT++] = (char)BYTE;
		else if (BYTE == ' ')
			URL[AT++] = '+';
		else
		{
			URL[AT++] = '%';
			URL[AT++] = HEX[BYTE >> 4];
			URL[AT++] = HEX[BYTE & 0XF];
		}
	}

	URL[AT] = '\0';

	if (MultiByteToWideChar(CP_UTF8, 0, URL, -1, WIDE, 1024) > 0)
		ShellExecuteW(NULL, L"open", WIDE, NULL, NULL, SW_SHOWNORMAL);
}

/* "app:restart", "app:devtools", "app:github", "app:mail", "app:search:" */
static void
	LOCALFUNCTION__APP_COMMAND(struct webview *WINDOW, const char *WHAT)
{
	if (strcmp(WHAT, "restart") == 0)
		LOCALFUNCTION__RESTART(WINDOW);
	else if (strcmp(WHAT, "devtools") == 0)
		LOCALFUNCTION__DEVTOOLS(WINDOW);
	else if (strcmp(WHAT, "github") == 0)
		ShellExecuteW(
			NULL,
			L"open",
			LOCALMACRO__GITHUB,
			NULL,
			NULL,
			SW_SHOWNORMAL
		);
	else if (strcmp(WHAT, "mail") == 0)
		ShellExecuteW(
			NULL,
			L"open",
			LOCALMACRO__MAIL,
			NULL,
			NULL,
			SW_SHOWNORMAL
		);
	else if (strncmp(WHAT, "search:", 7) == 0)
		LOCALFUNCTION__WEB_SEARCH(WHAT + 7);
}

/* THE GLASS FOLLOWS ITS SETTING (ONLY WHEN THE PAGE DRAWS THE FRAME) */
static void
	LOCALFUNCTION__APPLY_GLASS(struct webview *WINDOW)
{
	if (!G_ALPHA)
		return ;

	if (G_SETTINGS.GLASS)
	{
		webview_compositor_glass_set(WINDOW, 8.0f, 1.25f, 1.0f);
		webview_compositor_glass_start(WINDOW, WEBVIEW_CGLASS_BACKDROP);
	}
	else
		webview_compositor_glass_stop(WINDOW);
}

/* usrmngr.setting(name, value) -> THE NEW STATE */
static void
	LOCALFUNCTION__BIND_SETTING(
		struct webview *WINDOW,
		const char *SEQ,
		const char *ARGUMENTS,
		void *USERDATA
	)
{
	wv_value	*LIST;
	const char	*NAME;
	const char	*VALUE;
	char		*STATE;

	(void)USERDATA;
	LIST = wv_parse(ARGUMENTS);
	NAME = TEXT_OR(wv_string(wv_at(LIST, 0)), "");
	VALUE = TEXT_OR(wv_string(wv_at(LIST, 1)), "");

	if (SETTINGS_SET(NAME, VALUE) && (strcmp(NAME, "glass") == 0))
		LOCALFUNCTION__APPLY_GLASS(WINDOW);

	wv_free(LIST);
	STATE = LOCALFUNCTION__STATE_JSON();
	webview_return(WINDOW, SEQ, 0, TEXT_OR(STATE, "null"));
	free(STATE);
}

/* ASKS GITHUB IN THE BACKGROUND; THE WINDOW KEEPS WORKING */
static DWORD WINAPI
	LOCALFUNCTION__CHECK_THREAD(LPVOID PARAMETER)
{
	S_DEFERRED	*DEFERRED;
	S_JSON		JSON;
	char		TAG[64];
	int			RESULT;

	DEFERRED = (S_DEFERRED *)PARAMETER;
	RESULT = UPDATER_CHECK(TAG, sizeof(TAG));
	JSON_INIT(&JSON);
	JSON_OBJECT_BEGIN(&JSON);
	JSON_KEY(&JSON, "result");
	JSON_INT(&JSON, RESULT);
	JSON_KEY(&JSON, "tag");
	JSON_STRING(&JSON, TAG);
	JSON_OBJECT_END(&JSON);
	webview_return(&G_WINDOW, DEFERRED->SEQ, 0, JSON_TEXT(&JSON));
	JSON_FREE(&JSON);
	free(DEFERRED->SEQ);
	free(DEFERRED->ARGUMENTS);
	free(DEFERRED);
	return (0);
}

/* usrmngr.update_check() -> {result: 0 | 1 | 2, tag} (SEE UPDATER_CHECK) */
static void
	LOCALFUNCTION__BIND_UPDATE_CHECK(
		struct webview *WINDOW,
		const char *SEQ,
		const char *ARGUMENTS,
		void *USERDATA
	)
{
	S_DEFERRED	*DEFERRED;
	HANDLE		THREAD;

	(void)USERDATA;
	DEFERRED = LOCALFUNCTION__DEFER(SEQ, ARGUMENTS);

	if (DEFERRED == NULL)
	{
		webview_return(WINDOW, SEQ, 0, "{\"result\":0,\"tag\":\"\"}");
		return ;
	}

	THREAD =
		CreateThread(NULL, 0, &LOCALFUNCTION__CHECK_THREAD, DEFERRED, 0, NULL);

	if (THREAD == NULL)
	{
		LOCALFUNCTION__CHECK_THREAD(DEFERRED);
		return ;
	}

	CloseHandle(THREAD);
}

/*
# THE WINDOW CAN NOT GET SMALLER THAN THE PAGE NEEDS: ITS TOOLBARS WOULD
# OVERLAP. PAGE PIXELS, WITH THE TRANSPARENT EDGE; WINDOWS ASKS ON EVERY
# RESIZE (WM_GETMINMAXINFO), AFTER THE LIBRARY HAS ANSWERED. ITS PLACE AND
# SIZE ARE SAVED WHEN A MOVE OR RESIZE ENDS, ON MAXIMIZE AND RESTORE, AND
# WHEN IT CLOSES (MODULES/SETTINGS.H), SO IT OPENS THE SAME WAY NEXT TIME.
*/
#define LOCALMACRO__MIN_WIDTH 800
#define LOCALMACRO__MIN_HEIGHT 500

/*
# SetWindowSubclass AND DefSubclassProc BY THEIR NUMBERS (410, 413): THE
# comctl32.dll OF WINDOWS 2000 HAS THEM ONLY UNDER THE NUMBERS, EVERY LATER
# ONE UNDER BOTH. BY NAME, THE EXE WOULD NOT EVEN START THERE.
*/
typedef BOOL (WINAPI *T_SUBCLASS)(HWND, SUBCLASSPROC, UINT_PTR, DWORD_PTR);
typedef LRESULT (WINAPI *T_DEF_SUBCLASS)(HWND, UINT, WPARAM, LPARAM);

static T_DEF_SUBCLASS	G_DEF_SUBCLASS;

static void
	LOCALFUNCTION__SUBCLASS(HWND WINDOW, SUBCLASSPROC PROCEDURE)
{
	HMODULE		COMCTL;
	T_SUBCLASS	SUBCLASS;

	COMCTL = GetModuleHandleW(L"comctl32.dll");

	if (COMCTL == NULL)
		COMCTL = LoadLibraryW(L"comctl32.dll");

	if (COMCTL == NULL)
		return ;

	SUBCLASS = (T_SUBCLASS)(void *)GetProcAddress(COMCTL, (LPCSTR)410);
	G_DEF_SUBCLASS =
		(T_DEF_SUBCLASS)(void *)GetProcAddress(COMCTL, (LPCSTR)413);

	if ((SUBCLASS != NULL) && (G_DEF_SUBCLASS != NULL))
		SUBCLASS(WINDOW, PROCEDURE, 1, 0);
}

static LRESULT CALLBACK
	LOCALFUNCTION__WINDOW_HOOK(
		HWND WINDOW,
		UINT MESSAGE,
		WPARAM WP,
		LPARAM LP,
		UINT_PTR ID,
		DWORD_PTR DATA
	)
{
	static int	DRAGGING;
	LRESULT		RESULT;
	MINMAXINFO	*INFO;
	int			DPI;

	(void)ID;
	(void)DATA;

	if (MESSAGE == WM_DESTROY)
		SETTINGS_WINDOW_SAVE(WINDOW);

	RESULT = G_DEF_SUBCLASS(WINDOW, MESSAGE, WP, LP);

	if (MESSAGE == WM_ENTERSIZEMOVE)
		DRAGGING = 1;
	else if (MESSAGE == WM_EXITSIZEMOVE)
	{
		DRAGGING = 0;
		SETTINGS_WINDOW_SAVE(WINDOW);
	}
	else if (
		(MESSAGE == WM_SIZE) &&
		!DRAGGING &&
		((WP == SIZE_MAXIMIZED) || (WP == SIZE_RESTORED))
	)
		SETTINGS_WINDOW_SAVE(WINDOW);

	if (MESSAGE == WM_GETMINMAXINFO)
	{
		INFO = (MINMAXINFO *)LP;
		DPI = (int)webview_window_dpi(WINDOW);
		INFO->ptMinTrackSize.x = MulDiv(LOCALMACRO__MIN_WIDTH, DPI, 96);
		INFO->ptMinTrackSize.y = MulDiv(LOCALMACRO__MIN_HEIGHT, DPI, 96);
	}

	return (RESULT);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                    SETTINGS AND ABOUT                    |  //\\  */
/* '""""' #==========================================================# '""""' */

/*
# THE PAGE DRAWS A WINDOWS 7 TITLE BAR. ON MOUSEDOWN IT SENDS "win:move"
# (OR "win:size:<HT CODE>" ON AN EDGE) AND WE HAND THE MOUSE TO WINDOWS'
# OWN MOVE/SIZE LOOP, SO SNAP AND AERO SHAKE STILL WORK. THE SAME WAY AS
# EXAMPLE 10 OF THE LIBRARY.
*/
static void
	LOCALFUNCTION__BEGIN_MOVE(struct webview *WINDOW, int HIT)
{
	POINT	CURSOR;
	int		BUTTON;

	BUTTON = VK_LBUTTON;

	if (GetSystemMetrics(SM_SWAPBUTTON))
		BUTTON = VK_RBUTTON;

	if (!(GetAsyncKeyState(BUTTON) & 0X8000))
		return ;

	GetCursorPos(&CURSOR);
	ReleaseCapture();
	SendMessage(
		WINDOW->priv.hwnd,
		WM_NCLBUTTONDOWN,
		(WPARAM)HIT,
		MAKELPARAM(CURSOR.x, CURSOR.y)
	);
}

static void
	LOCALFUNCTION__SEND_STATE(struct webview *WINDOW)
{
	char	*STATE;

	STATE = LOCALFUNCTION__STATE_JSON();

	if (STATE != NULL)
	{
		webview_emit(WINDOW, "state", STATE);
		free(STATE);
	}
}

static void
	LOCALFUNCTION__RUN_COMMAND(struct webview *WINDOW, void *ARGUMENT)
{
	char	*COMMAND;
	HWND	HWND_WINDOW;
	int		HIT;

	COMMAND = (char *)ARGUMENT;
	HWND_WINDOW = WINDOW->priv.hwnd;

	if (strcmp(COMMAND, "win:move") == 0)
		LOCALFUNCTION__BEGIN_MOVE(WINDOW, HTCAPTION);
	else if (strncmp(COMMAND, "win:size:", 9) == 0)
	{
		HIT = atoi(COMMAND + 9);

		if ((HIT >= HTLEFT) && (HIT <= HTBOTTOMRIGHT))
			LOCALFUNCTION__BEGIN_MOVE(WINDOW, HIT);
	}
	else if (strcmp(COMMAND, "win:max") == 0)
	{
		if (IsZoomed(HWND_WINDOW))
			ShowWindow(HWND_WINDOW, SW_RESTORE);
		else
			ShowWindow(HWND_WINDOW, SW_MAXIMIZE);

		LOCALFUNCTION__SEND_STATE(WINDOW);
	}
	else if (strcmp(COMMAND, "win:min") == 0)
		ShowWindow(HWND_WINDOW, SW_MINIMIZE);
	else if (strcmp(COMMAND, "win:state") == 0)
		LOCALFUNCTION__SEND_STATE(WINDOW);
	else if (strcmp(COMMAND, "win:close") == 0)
		webview_terminate(WINDOW);
	else if (strncmp(COMMAND, "app:", 4) == 0)
		LOCALFUNCTION__APP_COMMAND(WINDOW, COMMAND + 4);
	else if (strncmp(COMMAND, "win:glass:", 10) == 0)
	{
		/* "x,y,width,height,radius" OF THE FRAME, IN WINDOW PIXELS */
		if (G_ALPHA)
			webview_compositor_glass_rects(WINDOW, COMMAND + 10);
	}
	else
		POPUPS_COMMAND(COMMAND);

	free(COMMAND);
}

/* window.webview.send(...): EVERYTHING THAT IS NOT A BINDING ENDS UP HERE */
static char *
	LOCALFUNCTION__ON_MESSAGE(struct webview *WINDOW, const char *ARGUMENT)
{
	char	*COPY;

	if (
		(strncmp(ARGUMENT, "win:", 4) != 0) &&
		(strncmp(ARGUMENT, "pop:", 4) != 0) &&
		(strncmp(ARGUMENT, "app:", 4) != 0)
	)
	{
		return (NULL); /* "usrmngr:drop" IS HANDLED BY THE DROP HANDLER */
	}

	COPY = _strdup(ARGUMENT);

	if (COPY != NULL)
		webview_dispatch(WINDOW, &LOCALFUNCTION__RUN_COMMAND, COPY);

	return (NULL);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                   THE FRAMELESS WINDOW                   |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                    THE PAGE AND MAIN                     |  \\//  */
/*   \/   #==========================================================#   \/   */
/* A NEW STRING: TEXT WITH ITS FIRST MARKER REPLACED BY CONTENT */
static char *
	LOCALFUNCTION__REPLACE(
		const char *TEXT,
		const char *MARKER,
		const char *CONTENT
	)
{
	const char	*AT;
	char		*RESULT;
	size_t		BEFORE;
	size_t		SIZE;

	AT = strstr(TEXT, MARKER);

	if (AT == NULL)
		return (_strdup(TEXT));

	BEFORE = (size_t)(AT - TEXT);
	SIZE = strlen(TEXT) - strlen(MARKER) + strlen(CONTENT) + 1;
	RESULT = (char *)malloc(SIZE);

	if (RESULT == NULL)
		return (NULL);

	memcpy(RESULT, TEXT, BEFORE);
	memcpy(RESULT + BEFORE, CONTENT, strlen(CONTENT));
	strcpy(RESULT + BEFORE + strlen(CONTENT), AT + strlen(MARKER));
	return (RESULT);
}

/*
# THE APP'S PICTURE (RESOURCES\icon.png, BUILT IN AS ICON_PNG) AS A data: URL
# FOR THE PAGE: THE TITLE BAR AND THE ABOUT TAB. "" WHEN IT IS NOT THERE
*/
#define LOCALMACRO__BASE64 \
	"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"

static char *
	LOCALFUNCTION__ICON_URL(void)
{
	static const char	HEAD[] = "data:image/png;base64,";
	HRSRC				FOUND;
	HGLOBAL				LOADED;
	const unsigned char	*DATA;
	DWORD				SIZE;
	DWORD				INDEX;
	DWORD				BITS;
	char				*URL;
	char				*AT;

	FOUND = FindResourceW(NULL, L"ICON_PNG", (LPCWSTR)RT_RCDATA);
	LOADED = NULL;

	if (FOUND != NULL)
		LOADED = LoadResource(NULL, FOUND);

	if (LOADED == NULL)
		return (_strdup(""));

	DATA = (const unsigned char *)LockResource(LOADED);
	SIZE = SizeofResource(NULL, FOUND);
	URL = (char *)malloc(sizeof(HEAD) + ((SIZE + 2) / 3) * 4 + 1);

	if ((DATA == NULL) || (URL == NULL))
	{
		free(URL);
		return (_strdup(""));
	}

	memcpy(URL, HEAD, sizeof(HEAD) - 1);
	AT = URL + sizeof(HEAD) - 1;

	for (INDEX = 0; INDEX < SIZE; INDEX += 3)
	{
		BITS = (DWORD)DATA[INDEX] << 16;

		if (INDEX + 1 < SIZE)
			BITS |= (DWORD)DATA[INDEX + 1] << 8;

		if (INDEX + 2 < SIZE)
			BITS |= DATA[INDEX + 2];

		*AT++ = LOCALMACRO__BASE64[(BITS >> 18) & 63];
		*AT++ = LOCALMACRO__BASE64[(BITS >> 12) & 63];
		*AT++ = '=';
		*AT++ = '=';

		if (INDEX + 1 < SIZE)
			AT[-2] = LOCALMACRO__BASE64[(BITS >> 6) & 63];

		if (INDEX + 2 < SIZE)
			AT[-1] = LOCALMACRO__BASE64[BITS & 63];
	}

	*AT = '\0';
	return (URL);
}

/*
# THE WINDOW IN FRONT OF THE OTHERS. THE UAC PROMPT FOR THE HELPER TAKES THE
# FOREGROUND AWAY FROM THIS PROCESS, AND WINDOWS THEN OPENS A NEW WINDOW
# BEHIND THE OTHERS (ITS TASKBAR BUTTON FLASHES). JOINING THE INPUT OF THE
# WINDOW IN FRONT FOR A MOMENT LETS SetForegroundWindow WORK.
*/
static void
	LOCALFUNCTION__TO_FRONT(HWND WINDOW)
{
	HWND	FRONT;
	DWORD	FRONT_THREAD;
	DWORD	MY_THREAD;
	int		JOINED;

	FRONT = GetForegroundWindow();

	if (FRONT == WINDOW)
		return ;

	FRONT_THREAD = 0;

	if (FRONT != NULL)
		FRONT_THREAD = GetWindowThreadProcessId(FRONT, NULL);

	MY_THREAD = GetCurrentThreadId();
	JOINED = 0;

	if ((FRONT_THREAD != 0) && (FRONT_THREAD != MY_THREAD))
		JOINED = AttachThreadInput(MY_THREAD, FRONT_THREAD, TRUE);

	BringWindowToTop(WINDOW);
	SetForegroundWindow(WINDOW);
	SetActiveWindow(WINDOW);

	if (JOINED)
		AttachThreadInput(MY_THREAD, FRONT_THREAD, FALSE);
}

/*
# THE INTERNET EXPLORER CONTROL GETS THE PAGE AS A data: URL, AND webview-c
# DECODES EVERY %XX IN IT. THE PAGE IS NOT URL-ESCAPED, SO EACH % BECOMES %25
# HERE: THE DECODING GIVES THE PAGE BACK AS IT WAS. A NEW STRING (FREE IT),
# NULL WHEN OUT OF MEMORY.
*/
static char *
	LOCALFUNCTION__ESCAPE_PERCENT(const char *PAGE)
{
	const char	*AT;
	char		*COPY;
	char		*TO;
	size_t		EXTRA;

	EXTRA = 0;

	for (AT = PAGE; *AT != '\0'; AT++)
		if (*AT == '%')
			EXTRA += 2;

	COPY = (char *)malloc(strlen(PAGE) + EXTRA + 1);

	if (COPY == NULL)
		return (NULL);

	TO = COPY;

	for (AT = PAGE; *AT != '\0'; AT++)
	{
		*TO++ = *AT;

		if (*AT == '%')
		{
			*TO++ = '2';
			*TO++ = '5';
		}
	}

	*TO = '\0';
	return (COPY);
}

/*
# index.html WITH 7.css, style.css, lang.js, script.js AND THE APP'S PICTURE
# PUT IN ITS MARKERS
*/
static char *
	LOCALFUNCTION__BUILD_PAGE(void)
{
	const char	*MARKERS[5];
	const char	*CONTENTS[5];
	char		*PAGE;
	char		*NEXT;
	char		*ICON;
	int			INDEX;

	ICON = LOCALFUNCTION__ICON_URL();
	MARKERS[0] = "/*@7_CSS@*/";
	CONTENTS[0] = FRONTEND_7_CSS;
	MARKERS[1] = "/*@STYLE_CSS@*/";
	CONTENTS[1] = FRONTEND_STYLE_CSS;

	if (G_CLASSIC)
	{
		/* INTERNET EXPLORER: THE WINDOWS 2000 LOOK, NOT 7.css */
		CONTENTS[0] = FRONTEND_CLASSIC_CSS;
		CONTENTS[1] = "";
	}

	MARKERS[2] = "/*@LANG_JS@*/";
	CONTENTS[2] = FRONTEND_LANG_JS;
	MARKERS[3] = "/*@SCRIPT_JS@*/";
	CONTENTS[3] = FRONTEND_SCRIPT_JS;
	MARKERS[4] = "/*@ICON_PNG@*/";
	CONTENTS[4] = TEXT_OR(ICON, "");
	PAGE = _strdup(FRONTEND_INDEX_HTML);

	for (INDEX = 0; (INDEX < 5) && (PAGE != NULL); INDEX++)
	{
		NEXT = LOCALFUNCTION__REPLACE(PAGE, MARKERS[INDEX], CONTENTS[INDEX]);
		free(PAGE);
		PAGE = NEXT;
	}

	free(ICON);
	return (PAGE);
}

int
	main(void)
{
	WCHAR	**ARGV;
	int		ARGC;
	int		STATUS;
	int		UPDATED;
	int		NO_UPDATE;
	int		FORCE_CLASSIC;
	int		DEBUG_MODE;
	int		INDEX;
	char	*ME;
	char	*PAGE;
	char	*ESCAPED;

	ARGV = CommandLineToArgvW(GetCommandLineW(), &ARGC);

	if ((ARGV != NULL) && (ARGC >= 2) && (wcscmp(ARGV[1], L"--worker") == 0))
	{
		STATUS = WORKER_MAIN(ARGC, ARGV);
		LocalFree(ARGV);
		return (STATUS);
	}

	UPDATED = 0;
	NO_UPDATE = 0;
	FORCE_CLASSIC = 0;
	DEBUG_MODE = 0;

	for (INDEX = 1; (ARGV != NULL) && (INDEX < ARGC); INDEX++)
		if (lstrcmpiW(ARGV[INDEX], UPDATER_FLAG) == 0)
			UPDATED = 1; /* THIS EXE JUST TOOK THE OLD ONE'S PLACE */
		else if (lstrcmpiW(ARGV[INDEX], L"-noupdate") == 0)
			NO_UPDATE = 1;
		else if (lstrcmpiW(ARGV[INDEX], L"-classic") == 0)
			FORCE_CLASSIC = 1; /* THE INTERNET EXPLORER WINDOW, TO TRY IT */
		else if (lstrcmpiW(ARGV[INDEX], L"-debug") == 0)
			DEBUG_MODE = 1;

	/*
	# -debug: THE WEB LIBRARY'S LOG IN USRMNGR_LOG.txt NEXT TO THE EXE (WHICH
	# ENGINE, WHAT IT TRANSLATED FOR IE, WHAT FAILED) AND F12 IN THE WINDOW
	# (IN IE, webview-c'S OWN CONSOLE). FOR FINDING A PROBLEM, NO REBUILD.
	*/
	if (DEBUG_MODE)
		webview_log_file("USRMNGR_LOG.txt");

	if (ARGV != NULL)
		LocalFree(ARGV);

	/*
	# THE AUTO UPDATER, ONLY HERE: THE NORMAL START, NEVER THE WORKER AND
	# NEVER WHILE THE WINDOW IS OPEN. RIGHT AFTER AN UPDATE IT DOES NOT LOOK
	# AGAIN, SO A BROKEN RELEASE CAN NOT GO ROUND. SEE MODULES/UPDATER.H.
	*/
	SETTINGS_LOAD();
	UPDATER_CLEAN(UPDATED);

	if (!UPDATED && !NO_UPDATE && G_SETTINGS.UPDATES && UPDATER_AT_START())
		return (0); /* THE NEW EXE RUNS NOW */

	G_UPDATED = UPDATED; /* THE PAGE SAYS "UPDATED TO ..." */
	ME = CURRENT_USER_SID();
	snprintf(G_PROTECTED_SID, sizeof(G_PROTECTED_SID), "%s", TEXT_OR(ME, ""));
	free(ME);
	/*
	# STARTED "AS ADMINISTRATOR" ALREADY: NO WORKER NEEDED, BUT WINDOWS
	# WILL NOT LET EXPLORER DROP FILES IN. THE PAGE SAYS SO.
	*/
	/* ShellExecuteEx MAY HAND THE UAC LAUNCH TO SHELL EXTENSIONS: COM FIRST */
	CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
	G_SELF_ELEVATED = PROCESS_IS_ELEVATED();

	if (G_SELF_ELEVATED)
		WORKER_PRIVILEGES();
	else
		WORKER_START();

	/*
	# WEBVIEW2 WHEN IT IS THERE (LOCALFUNCTION__USE_IE). WITHOUT IT (BEFORE
	# WINDOWS 7, NOT INSTALLED, A BROKEN LOADER) THE INTERNET EXPLORER CONTROL
	# INSTEAD OF AN ERROR: THE LIBRARY TRANSLATES THE PAGE'S JAVASCRIPT,
	# classic.css DRAWS IT. ASKED HERE, BEFORE THE WINDOW: IE GETS A NORMAL
	# FRAME, NOT A TRANSPARENT ONE.
	*/
	/* DECIDED HERE ONCE: THE LIBRARY IS TOLD, SO IT DOES NOT PROBE AGAIN */
	G_CLASSIC = LOCALFUNCTION__USE_IE(FORCE_CLASSIC);

	if (G_CLASSIC)
		webview_set_backend_policy(WEBVIEW_BACKEND_IE);
	else
		webview_set_backend_policy(WEBVIEW_BACKEND_ALLOW_IE);

	memset(&G_WINDOW, 0, sizeof(G_WINDOW));
	G_WINDOW.title = "User Manager";
	G_WINDOW.width = 1100;
	G_WINDOW.height = 720;
	G_WINDOW.resizable = 1;
	G_WINDOW.external_invoke_cb = &LOCALFUNCTION__ON_MESSAGE;
	/*
	# PER PIXEL ALPHA: THE PAGE DRAWS THE WINDOWS 7 FRAME WITH ITS ROUND
	# CORNERS AND SHADOW, AND THE COMPOSITOR BLURS WHAT IS BEHIND IT. THE
	# EDGE AROUND THE FRAME IS TRANSPARENT; DRAGGING IT RESIZES THE WINDOW.
	*/
	G_WINDOW.window.transparent = WEBVIEW_WINDOW_ALPHA;
	G_WINDOW.window.frameless = 1;
	G_WINDOW.window.center = 1;
	G_WINDOW.window.corner_radius = -1; /* SQUARE: THE PAGE ROUNDS IT */
	G_WINDOW.browser.accelerator_keys = WEBVIEW_OFF;
	G_WINDOW.browser.zoom_control = WEBVIEW_OFF;
	G_WINDOW.browser.status_bar = WEBVIEW_OFF;
#ifdef USRMNGR_DEBUG /* F12 AND RIGHT CLICK > INSPECT */
	G_WINDOW.browser.devtools = WEBVIEW_ON;
#else /* !USRMNGR_DEBUG */
	G_WINDOW.browser.devtools = WEBVIEW_OFF;
#endif /* USRMNGR_DEBUG */
	if (DEBUG_MODE)
		G_WINDOW.browser.devtools = WEBVIEW_ON;

	if (G_CLASSIC)
	{
		G_WINDOW.window.transparent = WEBVIEW_WINDOW_OPAQUE;
		G_WINDOW.window.frameless = 0;
		G_WINDOW.window.corner_radius = 0;
	}

	webview_set_glass_dark(0);
	webview_prefer_transparent(!G_CLASSIC);
	STATUS = webview_init(&G_WINDOW);

	if (STATUS != 0)
	{
		if (STATUS == -2)
			MessageBoxW(
				NULL,
				L"This program needs the Microsoft Edge WebView2 Runtime.",
				L"User Manager",
				MB_ICONERROR
			);
		else
			MessageBoxW(
				NULL,
				L"The window could not be created.",
				L"User Manager",
				MB_ICONERROR
			);

		WORKER_STOP();
		return (1);
	}

	G_CLASSIC = !webview_backend(&G_WINDOW); /* WHAT THE LIBRARY PICKED */
	G_ALPHA = !G_CLASSIC && !webview_runtime_transparency_broken();
	/* THE PAGE IS NOT DRAWN YET: THE JUMP TO THE SAVED PLACE IS NOT SEEN */
	SETTINGS_WINDOW_RESTORE(
		G_WINDOW.priv.hwnd,
		MulDiv(
			LOCALMACRO__MIN_WIDTH,
			(int)webview_window_dpi(G_WINDOW.priv.hwnd),
			96
		),
		MulDiv(
			LOCALMACRO__MIN_HEIGHT,
			(int)webview_window_dpi(G_WINDOW.priv.hwnd),
			96
		)
	);
	LOCALFUNCTION__SUBCLASS(G_WINDOW.priv.hwnd, &LOCALFUNCTION__WINDOW_HOOK);
	LOCALFUNCTION__TO_FRONT(G_WINDOW.priv.hwnd);

	if (G_ALPHA)
		LOCALFUNCTION__APPLY_GLASS(&G_WINDOW);
	else if (!G_CLASSIC)
	{
		/* WEBVIEW2 144 AND 145 PAINT NO ALPHA: WINDOWS' GLASS, SQUARE PAGE */
		G_WINDOW.window.transparent = WEBVIEW_WINDOW_GLASS;
		webview_window_transparency(&G_WINDOW, WEBVIEW_WINDOW_GLASS);
		webview_window_set_corner_radius(&G_WINDOW, 8);
	}

	webview_bind(&G_WINDOW, "usrmngr.call", &LOCALFUNCTION__BIND_CALL, NULL);
	webview_bind(&G_WINDOW, "usrmngr.state", &LOCALFUNCTION__BIND_STATE, NULL);
	webview_bind(
		&G_WINDOW,
		"usrmngr.setting",
		&LOCALFUNCTION__BIND_SETTING,
		NULL
	);
	webview_bind(
		&G_WINDOW,
		"usrmngr.update_check",
		&LOCALFUNCTION__BIND_UPDATE_CHECK,
		NULL
	);
	webview_bind(
		&G_WINDOW,
		"usrmngr.elevate",
		&LOCALFUNCTION__BIND_ELEVATE,
		NULL
	);
	webview_bind(
		&G_WINDOW,
		"usrmngr.browse",
		&LOCALFUNCTION__BIND_BROWSE,
		NULL
	);
	PAGE = LOCALFUNCTION__BUILD_PAGE();

	if (G_CLASSIC && (PAGE != NULL))
	{
		ESCAPED = LOCALFUNCTION__ESCAPE_PERCENT(PAGE);
		free(PAGE);
		PAGE = ESCAPED;
	}

	webview_set_html(&G_WINDOW, TEXT_OR(PAGE, "<p>Out of memory</p>"));
	free(PAGE);

	while (webview_loop(&G_WINDOW, 1) == 0)
	{
		LOCALFUNCTION__HOOK_DROP();
		POPUPS_HOOK(&G_WINDOW, &G_DROP_HANDLER);
	}

	webview_exit(&G_WINDOW);
	WORKER_STOP();
	return (0);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                    THE PAGE AND MAIN                     |  //\\  */
/* '""""' #==========================================================# '""""' */
