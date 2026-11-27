/******************************************************************************\
# H - POPUPS                                     #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/11/27 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - MIT       :: Update - 2026/11/27 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/
/******************************************************************************\
|* __________________________________________________________________________ *|
|*|                                  POPUPS                                  |*|
|*|__________________________________________________________________________|*|
|*|             ________                                                     |*|
|*| THE DIALOGS OF THE PAGE AS REAL WINDOWS OF THEIR OWN, SO THEY CAN BE     |*|
|*| MOVED OUT OF THE MAIN WINDOW LIKE WINDOWS 7'S DIALOGS. THE PAGE CALLS    |*|
|*| window.open("", "usrmngr_dialog_<N>") AND WE GIVE WEBVIEW2 A             |*|
|*| TRANSPARENT, FRAMELESS WINDOW OF OUR OWN FOR IT. THE NEW PAGE IS         |*|
|*| about:blank OF THE SAME ORIGIN, SO THE MAIN PAGE MOVES THE DIALOG'S      |*|
|*| ELEMENTS INTO IT AND KEEPS RUNNING ALL OF ITS CODE: THE POPUP ONLY SHOWS |*|
|*| THEM. EACH POPUP IS MODAL: ITS OWNER (THE MAIN WINDOW OR THE DIALOG      |*|
|*| UNDER IT) IS DISABLED UNTIL IT CLOSES. ANY OTHER window.open() IS        |*|
|*| REFUSED.                                                                 |*|
|*|__________________________________________________________________________|*|
|*'..........................................................................'*|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| POPUPS_HOOK(&WINDOW, &DROP_HANDLER);                                : *|
|* : 3| POPUPS_COMMAND("pop:move:usrmngr_dialog_1");                        : *|
|* : 4| POPUPS_COMMAND("pop:size:usrmngr_dialog_1:420:260");                : *|
|* : 5|                                                                     : *|
|* :                                                                        : *|
|* :  v [PAGE (JAVASCRIPT)]                                                 : *|
|* : 1|                                                                     : *|
|* : 2| POPUP = window.open("", "usrmngr_dialog_1", "popup,width=420");     : *|
|* : 3| window.webview.on("popup_ready", function (NAME) {});               : *|
|* : 4| window.webview.on("popup_close", function (NAME) {});               : *|
|* : 5| POPUP.close();                                                      : *|
|* : 6|                                                                     : *|
|* :                                                                        : *|
|* '........................................................................' *|
\******************************************************************************/

#ifndef POPUPS_H
#define POPUPS_H 202611 /* VERSION */

/* **************************** [v] INCLUDES [v] **************************** */
#include "../WEBVIEW/WEBVIEW.H"
/******* """"""""""""""""""""""
 * struct webview;
 * typedef struct webview2_struct	webview2;
 * WEBVIEW_API int					webview_emit(
 * 	struct webview *, const char *, const char *
 * );
 * WEBVIEW_API int					webview_backend(struct webview *);
 * static UINT						webview_window_dpi(HWND);
 * static int						iid_eq(REFIID, const IID *);
 */
#include <stdio.h>
/******* """""""""
 * int	snprintf(char *, size_t, const char *, ...);
 */
#include <stdlib.h>
/******* """"""""""
 * void	*calloc(size_t, size_t);
 * void	free(void *);
 * int	atoi(const char *);
 */
#include <string.h>
/******* """"""""""
 * void		*memcpy(void *, const void *, size_t);
 * void		*memset(void *, int, size_t);
 * char		*strchr(const char *, int);
 * int		strcmp(const char *, const char *);
 * int		strncmp(const char *, const char *, size_t);
 * size_t	strlen(const char *);
 * int		wcscmp(const wchar_t *, const wchar_t *);
 * size_t	wcslen(const wchar_t *);
 * int		wcsncmp(const wchar_t *, const wchar_t *, size_t);
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* ***************************** [v] STATE [v] ****************************** */
#define LOCALMACRO__PREFIX L"usrmngr_dialog_"
#define LOCALMACRO__CLASS L"USRMNGR_POPUP"
#define LOCALMACRO__CLOSE (WM_APP + 1) /* DESTROY IT, OUTSIDE ANY EVENT */
#define LOCALMACRO__NAME_MAX 64

typedef struct S_POPUP S_POPUP;

/* THE WEBVIEW2 NAMES ARE LONG */
typedef ICoreWebView2CreateCoreWebView2ControllerCompletedHandler T_CREATED;
typedef ICoreWebView2WindowCloseRequestedEventHandler T_CLOSING;
typedef ICoreWebView2NewWindowRequestedEventArgs T_NEW_ARGS;
typedef ICoreWebView2NewWindowRequestedEventHandler T_NEW_HANDLER;
typedef ICoreWebView2WebMessageReceivedEventHandler T_MESSAGE_HANDLER;

struct S_POPUP
{
	T_CREATED				CREATED;
	T_CLOSING				CLOSING;
	LONG					REF;
	HWND					WINDOW;
	HWND					OWNER;
	T_NEW_ARGS				*ARGS;
	ICoreWebView2Deferral	*DEFERRAL;
	ICoreWebView2Controller	*CONTROLLER;
	ICoreWebView2			*VIEW;
	EventRegistrationToken	CLOSE_TOKEN;
	EventRegistrationToken	DROP_TOKEN;
	int						SHOWN;
	char					NAME[LOCALMACRO__NAME_MAX];
	S_POPUP					*NEXT; /* THE ONE UNDER IT */
};

static struct webview			*G_POPUP_MAIN;
static T_MESSAGE_HANDLER		*G_POPUP_DROP;
static S_POPUP					*G_POPUP_TOP; /* THE DIALOG ON TOP, OR NULL */
static int						G_POPUP_HOOKED;
static EventRegistrationToken	G_POPUP_TOKEN;
/* ***************************** [^] STATE [^] ****************************** */

/* *************************** [v] ONE POPUP [v] **************************** */
static ULONG
	LOCALFUNCTION__POPUP_ADDREF(S_POPUP *POPUP)
{
	return ((ULONG)InterlockedIncrement(&POPUP->REF));
}

static ULONG
	LOCALFUNCTION__POPUP_RELEASE(S_POPUP *POPUP)
{
	LONG	LEFT;

	LEFT = InterlockedDecrement(&POPUP->REF);

	if (LEFT == 0)
		free(POPUP);

	return ((ULONG)LEFT);
}

static S_POPUP *
	LOCALFUNCTION__POPUP_FIND(const char *NAME)
{
	S_POPUP	*POPUP;

	for (POPUP = G_POPUP_TOP; POPUP != NULL; POPUP = POPUP->NEXT)
		if (strcmp(POPUP->NAME, NAME) == 0)
			return (POPUP);

	return (NULL);
}

/* SAYS SOMETHING ABOUT A POPUP TO THE MAIN PAGE: {"name": ...} AS A STRING */
static void
	LOCALFUNCTION__POPUP_EMIT(const char *EVENT, const char *NAME)
{
	char	JSON[LOCALMACRO__NAME_MAX + 8];

	snprintf(JSON, sizeof(JSON), "\"%s\"", NAME);
	webview_emit(G_POPUP_MAIN, EVENT, JSON);
}

/* SIZE IN PAGE PIXELS -> WINDOW PIXELS, CENTRED OVER ITS OWNER */
static void
	LOCALFUNCTION__POPUP_PLACE(
		S_POPUP *POPUP,
		int WIDTH,
		int HEIGHT,
		int CENTRE
	)
{
	RECT	AROUND;
	RECT	NOW;
	UINT	DPI;
	int		X;
	int		Y;

	DPI = webview_window_dpi(G_POPUP_MAIN->priv.hwnd);
	WIDTH = MulDiv(WIDTH, (int)DPI, 96);
	HEIGHT = MulDiv(HEIGHT, (int)DPI, 96);

	if (CENTRE || !GetWindowRect(POPUP->WINDOW, &NOW))
	{
		GetWindowRect(POPUP->OWNER, &AROUND);
		X = AROUND.left + ((AROUND.right - AROUND.left) - WIDTH) / 2;
		Y = AROUND.top + ((AROUND.bottom - AROUND.top) - HEIGHT) / 2;
	}
	else
	{
		/* A NEW SIZE KEEPS THE SAME CENTRE */
		X = NOW.left + ((NOW.right - NOW.left) - WIDTH) / 2;
		Y = NOW.top + ((NOW.bottom - NOW.top) - HEIGHT) / 2;
	}

	SetWindowPos(
		POPUP->WINDOW,
		NULL,
		X,
		Y,
		WIDTH,
		HEIGHT,
		SWP_NOZORDER | SWP_NOACTIVATE
	);
}

/*
# PER PIXEL ALPHA, THE SAME RECIPE AS WEBVIEW_WINDOW_ALPHA OF THE LIBRARY
# (WV_TRANSPARENT.INL): LAYERED WITH A KEY NOTHING PAINTS, AN EMPTY BLUR
# REGION FOR THE ALPHA CHANNEL, NO WINDOWS 11 BACKDROP, NO ROUNDING BY
# WINDOWS, WM_ERASEBKGND PAINTS NOTHING AND THE BROWSER'S BACKGROUND IS
# TRANSPARENT. THE PAGE DRAWS THE FRAME, ITS ROUND CORNERS AND ITS SHADOW.
*/
static void
	LOCALFUNCTION__POPUP_ALPHA(HWND WINDOW)
{
	typedef HRESULT (WINAPI *T_BLUR)(HWND, const DWM_BLURBEHIND *);
	typedef HRESULT (WINAPI *T_ATTRIBUTE)(HWND, DWORD, LPCVOID, DWORD);
	HMODULE			DWM;
	T_BLUR			BLUR;
	T_ATTRIBUTE		ATTRIBUTE;
	DWM_BLURBEHIND	BEHIND;
	HRGN			REGION;
	int				VALUE;

	SetLayeredWindowAttributes(WINDOW, RGB(255, 0, 255), 255, LWA_COLORKEY);
	DWM = LoadLibraryW(L"dwmapi.dll");

	if (DWM == NULL)
		return ;

	BLUR = (T_BLUR)(void *)GetProcAddress(DWM, "DwmEnableBlurBehindWindow");
	ATTRIBUTE =
		(T_ATTRIBUTE)(void *)GetProcAddress(DWM, "DwmSetWindowAttribute");

	if (BLUR != NULL)
	{
		REGION = CreateRectRgn(0, 0, -1, -1);
		memset(&BEHIND, 0, sizeof(BEHIND));
		BEHIND.dwFlags = DWM_BB_ENABLE | DWM_BB_BLURREGION;
		BEHIND.fEnable = TRUE;
		BEHIND.hRgnBlur = REGION;
		BLUR(WINDOW, &BEHIND);

		if (REGION != NULL)
			DeleteObject(REGION);
	}

	if (ATTRIBUTE != NULL)
	{
		VALUE = 1; /* DWMSBT_NONE: NO WINDOWS 11 BACKDROP BEHIND THE PIXELS */
		ATTRIBUTE(WINDOW, 38, &VALUE, sizeof(VALUE));
		VALUE = 1; /* DWMWCP_DONOTROUND: THE PAGE ROUNDS ITS OWN CORNERS */
		ATTRIBUTE(WINDOW, 33, &VALUE, sizeof(VALUE));
	}

	/* NOT FREED: THE WINDOW GOES ON USING IT, AS IN THE LIBRARY */
}

/* THE CONTROLLER FILLS THE WINDOW */
static void
	LOCALFUNCTION__POPUP_BOUNDS(S_POPUP *POPUP)
{
	RECT	CLIENT;

	if (POPUP->CONTROLLER == NULL)
		return ;

	GetClientRect(POPUP->WINDOW, &CLIENT);
	POPUP->CONTROLLER->lpVtbl->put_Bounds(POPUP->CONTROLLER, CLIENT);
}

/* OUT OF THE STACK, OWNER BACK ON, BROWSER CLOSED, WINDOW GONE */
static void
	LOCALFUNCTION__POPUP_DESTROY(S_POPUP *POPUP)
{
	S_POPUP	**LINK;

	for (LINK = &G_POPUP_TOP; *LINK != NULL; LINK = &(*LINK)->NEXT)
	{
		if (*LINK == POPUP)
		{
			*LINK = POPUP->NEXT;
			break ;
		}
	}

	/* THE OWNER FIRST: THEN WINDOWS GIVES IT THE FOCUS, NOT ANOTHER APP */
	if (POPUP->SHOWN)
	{
		EnableWindow(POPUP->OWNER, TRUE);
		SetForegroundWindow(POPUP->OWNER);
	}

	if (POPUP->VIEW != NULL)
	{
		POPUP->VIEW->lpVtbl->remove_WindowCloseRequested(
			POPUP->VIEW,
			POPUP->CLOSE_TOKEN
		);
		POPUP->VIEW->lpVtbl->Release(POPUP->VIEW);
		POPUP->VIEW = NULL;
	}

	if (POPUP->CONTROLLER != NULL)
	{
		POPUP->CONTROLLER->lpVtbl->Close(POPUP->CONTROLLER);
		POPUP->CONTROLLER->lpVtbl->Release(POPUP->CONTROLLER);
		POPUP->CONTROLLER = NULL;
	}

	SetWindowLongPtrW(POPUP->WINDOW, GWLP_USERDATA, 0);
	DestroyWindow(POPUP->WINDOW);
	LOCALFUNCTION__POPUP_RELEASE(POPUP); /* THE STACK'S REFERENCE */
}

static LRESULT CALLBACK
	LOCALFUNCTION__POPUP_PROC(HWND WINDOW, UINT MESSAGE, WPARAM WP, LPARAM LP)
{
	S_POPUP	*POPUP;

	POPUP = (S_POPUP *)GetWindowLongPtrW(WINDOW, GWLP_USERDATA);

	if (POPUP == NULL)
		return (DefWindowProcW(WINDOW, MESSAGE, WP, LP));

	switch (MESSAGE)
	{
		case WM_ERASEBKGND:
		{
			return (1); /* NOTHING SOLID BEHIND THE TRANSPARENT PAGE */
		}
		case WM_SIZE:
		{
			LOCALFUNCTION__POPUP_BOUNDS(POPUP);
			return (0);
		}
		case WM_ACTIVATE:
		{
			if ((LOWORD(WP) != WA_INACTIVE) && (POPUP->CONTROLLER != NULL))
				POPUP->CONTROLLER->lpVtbl->MoveFocus(
					POPUP->CONTROLLER,
					COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC
				);

			break ;
		}
		case WM_CLOSE:
		{
			/* ALT+F4: THE PAGE DECIDES, LIKE ITS OWN CLOSE BUTTON */
			LOCALFUNCTION__POPUP_EMIT("popup_close", POPUP->NAME);
			return (0);
		}
		case LOCALMACRO__CLOSE:
		{
			LOCALFUNCTION__POPUP_DESTROY(POPUP);
			return (0);
		}
	}

	return (DefWindowProcW(WINDOW, MESSAGE, WP, LP));
}
/* *************************** [^] ONE POPUP [^] **************************** */

/* ************************ [v] WEBVIEW2 EVENTS [v] ************************* */
/* THE TWO HANDLERS LIVE INSIDE S_POPUP: THEIR COUNT IS THE POPUP'S COUNT */
#define LOCALMACRO__FROM(POINTER, MEMBER) \
	((S_POPUP *)((char *)(POINTER) - offsetof(S_POPUP, MEMBER)))

static ULONG STDMETHODCALLTYPE
	LOCALFUNCTION__CREATED_ADDREF(T_CREATED *SELF)
{
	return (LOCALFUNCTION__POPUP_ADDREF(LOCALMACRO__FROM(SELF, CREATED)));
}

static ULONG STDMETHODCALLTYPE
	LOCALFUNCTION__CREATED_RELEASE(T_CREATED *SELF)
{
	return (LOCALFUNCTION__POPUP_RELEASE(LOCALMACRO__FROM(SELF, CREATED)));
}

static HRESULT STDMETHODCALLTYPE
	LOCALFUNCTION__CREATED_QUERY(T_CREATED *SELF, REFIID IID, void **OBJECT)
{
	if (
		iid_eq(IID, &IID_IUnknown) ||
		iid_eq(
			IID, &IID_ICoreWebView2CreateCoreWebView2ControllerCompletedHandler
		)
	)
	{
		*OBJECT = SELF;
		LOCALFUNCTION__CREATED_ADDREF(SELF);
		return (S_OK);
	}

	*OBJECT = NULL;
	return (E_NOINTERFACE);
}

static ULONG STDMETHODCALLTYPE
	LOCALFUNCTION__CLOSING_ADDREF(T_CLOSING *SELF)
{
	return (LOCALFUNCTION__POPUP_ADDREF(LOCALMACRO__FROM(SELF, CLOSING)));
}

static ULONG STDMETHODCALLTYPE
	LOCALFUNCTION__CLOSING_RELEASE(T_CLOSING *SELF)
{
	return (LOCALFUNCTION__POPUP_RELEASE(LOCALMACRO__FROM(SELF, CLOSING)));
}

static HRESULT STDMETHODCALLTYPE
	LOCALFUNCTION__CLOSING_QUERY(T_CLOSING *SELF, REFIID IID, void **OBJECT)
{
	if (
		iid_eq(IID, &IID_IUnknown) ||
		iid_eq(IID, &IID_ICoreWebView2WindowCloseRequestedEventHandler)
	)
	{
		*OBJECT = SELF;
		LOCALFUNCTION__CLOSING_ADDREF(SELF);
		return (S_OK);
	}

	*OBJECT = NULL;
	return (E_NOINTERFACE);
}

/* window.close() IN THE POPUP, OR popup.close() FROM THE MAIN PAGE */
static HRESULT STDMETHODCALLTYPE
	LOCALFUNCTION__CLOSING_INVOKE(
		T_CLOSING *SELF,
		ICoreWebView2 *SENDER,
		IUnknown *ARGS
	)
{
	S_POPUP	*POPUP;

	(void)SENDER;
	(void)ARGS;
	POPUP = LOCALMACRO__FROM(SELF, CLOSING);
	PostMessageW(POPUP->WINDOW, LOCALMACRO__CLOSE, 0, 0);
	return (S_OK);
}

/* NO WINDOW AFTER ALL: window.open() GETS A CLOSED ONE, THE PAGE FALLS BACK */
static void
	LOCALFUNCTION__POPUP_GIVE_UP(S_POPUP *POPUP)
{
	if (POPUP->ARGS != NULL)
	{
		POPUP->ARGS->lpVtbl->put_Handled(POPUP->ARGS, TRUE);
		POPUP->ARGS->lpVtbl->Release(POPUP->ARGS);
		POPUP->ARGS = NULL;
	}

	if (POPUP->DEFERRAL != NULL)
	{
		POPUP->DEFERRAL->lpVtbl->Complete(POPUP->DEFERRAL);
		POPUP->DEFERRAL->lpVtbl->Release(POPUP->DEFERRAL);
		POPUP->DEFERRAL = NULL;
	}

	PostMessageW(POPUP->WINDOW, LOCALMACRO__CLOSE, 0, 0);
}

/* THE SETTINGS THE MAIN WINDOW HAS TOO */
static void
	LOCALFUNCTION__POPUP_SETTINGS(S_POPUP *POPUP)
{
	ICoreWebView2Settings	*SETTINGS;
	ICoreWebView2Settings3	*SETTINGS_3;

	SETTINGS = NULL;
	SETTINGS_3 = NULL;

	if (
		FAILED(POPUP->VIEW->lpVtbl->get_Settings(POPUP->VIEW, &SETTINGS)) ||
		(SETTINGS == NULL)
	)
		return ;

	SETTINGS->lpVtbl->put_IsZoomControlEnabled(SETTINGS, FALSE);
	SETTINGS->lpVtbl->put_IsStatusBarEnabled(SETTINGS, FALSE);
#ifndef USRMNGR_DEBUG
	SETTINGS->lpVtbl->put_AreDevToolsEnabled(SETTINGS, FALSE);
#endif /* !USRMNGR_DEBUG */
	/* F5 WOULD RELOAD THE EMPTY PAGE AND TAKE THE DIALOG WITH IT */
	if (
		SUCCEEDED(
			SETTINGS->lpVtbl->QueryInterface(
				SETTINGS, &IID_ICoreWebView2Settings3, (void **)&SETTINGS_3
			)
		) &&
		(SETTINGS_3 != NULL)
	)
	{
		SETTINGS_3->lpVtbl->put_AreBrowserAcceleratorKeysEnabled(
			SETTINGS_3,
			FALSE
		);
		SETTINGS_3->lpVtbl->Release(SETTINGS_3);
	}

	SETTINGS->lpVtbl->Release(SETTINGS);
}

static HRESULT STDMETHODCALLTYPE
	LOCALFUNCTION__CREATED_INVOKE(
		T_CREATED *SELF,
		HRESULT RESULT,
		ICoreWebView2Controller *CONTROLLER
	)
{
	S_POPUP						*POPUP;
	ICoreWebView2Controller2	*CONTROLLER_2;
	COREWEBVIEW2_COLOR			CLEAR;

	POPUP = LOCALMACRO__FROM(SELF, CREATED);

	if (
		FAILED(RESULT) ||
		(CONTROLLER == NULL) ||
		GetWindowLongPtrW(POPUP->WINDOW, GWLP_USERDATA) == 0
	)
	{
		LOCALFUNCTION__POPUP_GIVE_UP(POPUP);
		return (S_OK);
	}

	POPUP->CONTROLLER = CONTROLLER;
	CONTROLLER->lpVtbl->AddRef(CONTROLLER);

	if (FAILED(CONTROLLER->lpVtbl->get_CoreWebView2(CONTROLLER, &POPUP->VIEW)))
		POPUP->VIEW = NULL;

	if (POPUP->VIEW == NULL)
	{
		LOCALFUNCTION__POPUP_GIVE_UP(POPUP);
		return (S_OK);
	}

	CONTROLLER_2 = NULL;

	if (
		SUCCEEDED(
			CONTROLLER->lpVtbl->QueryInterface(
				CONTROLLER,
				&IID_ICoreWebView2Controller2,
				(void **)&CONTROLLER_2
			)
		) &&
		(CONTROLLER_2 != NULL)
	)
	{
		CLEAR.A = 0;
		CLEAR.R = 255;
		CLEAR.G = 255;
		CLEAR.B = 255;
		CONTROLLER_2->lpVtbl->put_DefaultBackgroundColor(CONTROLLER_2, CLEAR);
		CONTROLLER_2->lpVtbl->Release(CONTROLLER_2);
	}

	LOCALFUNCTION__POPUP_SETTINGS(POPUP);
	LOCALFUNCTION__POPUP_BOUNDS(POPUP);
	POPUP->VIEW->lpVtbl->add_WindowCloseRequested(
		POPUP->VIEW,
		&POPUP->CLOSING,
		&POPUP->CLOSE_TOKEN
	);

	if (G_POPUP_DROP != NULL)
		POPUP->VIEW->lpVtbl->add_WebMessageReceived(
			POPUP->VIEW,
			G_POPUP_DROP,
			&POPUP->DROP_TOKEN
		);

	/* window.open() IN THE MAIN PAGE NOW ANSWERS WITH THIS BROWSER */
	POPUP->ARGS->lpVtbl->put_NewWindow(POPUP->ARGS, POPUP->VIEW);
	POPUP->ARGS->lpVtbl->put_Handled(POPUP->ARGS, TRUE);
	POPUP->DEFERRAL->lpVtbl->Complete(POPUP->DEFERRAL);
	POPUP->DEFERRAL->lpVtbl->Release(POPUP->DEFERRAL);
	POPUP->DEFERRAL = NULL;
	POPUP->ARGS->lpVtbl->Release(POPUP->ARGS);
	POPUP->ARGS = NULL;
	/* MODAL: THE OWNER WAITS. THE PAGE IS STILL EMPTY, SO NOTHING SHOWS YET */
	POPUP->SHOWN = 1;
	EnableWindow(POPUP->OWNER, FALSE);
	CONTROLLER->lpVtbl->put_IsVisible(CONTROLLER, TRUE);
	ShowWindow(POPUP->WINDOW, SW_SHOW);
	SetForegroundWindow(POPUP->WINDOW);
	CONTROLLER->lpVtbl->MoveFocus(
		CONTROLLER,
		COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC
	);
	LOCALFUNCTION__POPUP_EMIT("popup_ready", POPUP->NAME);
	return (S_OK);
}

static ICoreWebView2CreateCoreWebView2ControllerCompletedHandlerVtbl
	G_POPUP_CREATED_VTBL = { &LOCALFUNCTION__CREATED_QUERY,
							 &LOCALFUNCTION__CREATED_ADDREF,
							 &LOCALFUNCTION__CREATED_RELEASE,
							 &LOCALFUNCTION__CREATED_INVOKE };

static ICoreWebView2WindowCloseRequestedEventHandlerVtbl
	G_POPUP_CLOSING_VTBL = { &LOCALFUNCTION__CLOSING_QUERY,
							 &LOCALFUNCTION__CLOSING_ADDREF,
							 &LOCALFUNCTION__CLOSING_RELEASE,
							 &LOCALFUNCTION__CLOSING_INVOKE };

/* THE WINDOW CLASS, ONCE */
static int
	LOCALFUNCTION__POPUP_CLASS(void)
{
	static int	DONE;
	WNDCLASSEXW	CLASS;

	if (DONE)
		return (1);

	memset(&CLASS, 0, sizeof(CLASS));
	CLASS.cbSize = sizeof(CLASS);
	CLASS.lpfnWndProc = &LOCALFUNCTION__POPUP_PROC;
	CLASS.hInstance = GetModuleHandleW(NULL);
	CLASS.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
	CLASS.lpszClassName = LOCALMACRO__CLASS;
	CLASS.hIcon =
		(HICON)SendMessageW(G_POPUP_MAIN->priv.hwnd, WM_GETICON, ICON_BIG, 0);
	CLASS.hIconSm =
		(HICON)SendMessageW(G_POPUP_MAIN->priv.hwnd, WM_GETICON, ICON_SMALL, 0);
	DONE = (RegisterClassExW(&CLASS) != 0);
	return (DONE);
}

/* 1 = A NAME OF OURS ("usrmngr_dialog_<N>"), COPIED TO NAME */
static int
	LOCALFUNCTION__POPUP_NAME(T_NEW_ARGS *ARGS, char *NAME)
{
	ICoreWebView2NewWindowRequestedEventArgs2	*ARGS_2;
	LPWSTR										WIDE;
	int											OK;
	int											INDEX;

	ARGS_2 = NULL;
	WIDE = NULL;
	OK = 0;

	if (
		SUCCEEDED(
			ARGS->lpVtbl->QueryInterface(
				ARGS,
				&IID_ICoreWebView2NewWindowRequestedEventArgs2,
				(void **)&ARGS_2
			)
		) &&
		(ARGS_2 != NULL) &&
		SUCCEEDED(ARGS_2->lpVtbl->get_Name(ARGS_2, &WIDE)) &&
		(WIDE != NULL) &&
		(wcsncmp(WIDE, LOCALMACRO__PREFIX, wcslen(LOCALMACRO__PREFIX)) == 0) &&
		(wcslen(WIDE) < LOCALMACRO__NAME_MAX)
	)
	{
		OK = 1;

		for (INDEX = 0; WIDE[INDEX] != L'\0'; INDEX++)
		{
			if (
				(WIDE[INDEX] < 32) ||
				(WIDE[INDEX] > 126) ||
				(WIDE[INDEX] == '"') ||
				(WIDE[INDEX] == '\\')
			)
				OK = 0;

			NAME[INDEX] = (char)WIDE[INDEX];
		}

		NAME[INDEX] = '\0';
	}

	if (WIDE != NULL)
		CoTaskMemFree(WIDE);

	if (ARGS_2 != NULL)
		ARGS_2->lpVtbl->Release(ARGS_2);

	return (OK);
}

/* 1 = THE NEW PAGE IS about:blank (A DIALOG), NOT A WEB ADDRESS */
static int
	LOCALFUNCTION__POPUP_BLANK(T_NEW_ARGS *ARGS)
{
	LPWSTR	URI;
	int		BLANK;

	URI = NULL;
	BLANK = 0;

	if (SUCCEEDED(ARGS->lpVtbl->get_Uri(ARGS, &URI)) && (URI != NULL))
		BLANK = ((URI[0] == L'\0') || (wcscmp(URI, L"about:blank") == 0));

	if (URI != NULL)
		CoTaskMemFree(URI);

	return (BLANK);
}

/* THE SIZE window.open() ASKED FOR, IN PAGE PIXELS */
static void
	LOCALFUNCTION__POPUP_ASKED(T_NEW_ARGS *ARGS, int *WIDTH, int *HEIGHT)
{
	ICoreWebView2WindowFeatures	*FEATURES;
	BOOL						HAS_SIZE;
	UINT32						VALUE;

	*WIDTH = 420;
	*HEIGHT = 220;
	FEATURES = NULL;

	if (
		FAILED(ARGS->lpVtbl->get_WindowFeatures(ARGS, &FEATURES)) ||
		(FEATURES == NULL)
	)
		return ;

	HAS_SIZE = FALSE;
	FEATURES->lpVtbl->get_HasSize(FEATURES, &HAS_SIZE);

	if (HAS_SIZE)
	{
		if (
			SUCCEEDED(FEATURES->lpVtbl->get_Width(FEATURES, &VALUE)) &&
			(VALUE > 0) &&
			(VALUE < 4000)
		)
			*WIDTH = (int)VALUE;

		if (
			SUCCEEDED(FEATURES->lpVtbl->get_Height(FEATURES, &VALUE)) &&
			(VALUE > 0) &&
			(VALUE < 4000)
		)
			*HEIGHT = (int)VALUE;
	}

	FEATURES->lpVtbl->Release(FEATURES);
}

/* window.open() IN THE MAIN PAGE */
static HRESULT STDMETHODCALLTYPE
	LOCALFUNCTION__NEW_WINDOW_INVOKE(
		T_NEW_HANDLER *SELF,
		ICoreWebView2 *SENDER,
		T_NEW_ARGS *ARGS
	)
{
	S_POPUP		*POPUP;
	webview2	*EDGE;
	int			WIDTH;
	int			HEIGHT;

	(void)SELF;
	(void)SENDER;
	/* ANYTHING BUT OUR DIALOGS: NO WINDOW AT ALL */
	ARGS->lpVtbl->put_Handled(ARGS, TRUE);
	EDGE = G_POPUP_MAIN->priv.webview2;

	if (
		(EDGE == NULL) ||
		(EDGE->env == NULL) ||
		!LOCALFUNCTION__POPUP_CLASS() ||
		!LOCALFUNCTION__POPUP_BLANK(ARGS)
	)
		return (S_OK);

	POPUP = (S_POPUP *)calloc(1, sizeof(S_POPUP));

	if (POPUP == NULL)
		return (S_OK);

	if (
		!LOCALFUNCTION__POPUP_NAME(ARGS, POPUP->NAME) ||
		(LOCALFUNCTION__POPUP_FIND(POPUP->NAME) != NULL)
	)
	{
		free(POPUP);
		return (S_OK);
	}

	POPUP->CREATED.lpVtbl = &G_POPUP_CREATED_VTBL;
	POPUP->CLOSING.lpVtbl = &G_POPUP_CLOSING_VTBL;
	POPUP->REF = 1; /* THE STACK'S */
	POPUP->OWNER = G_POPUP_MAIN->priv.hwnd;

	if (G_POPUP_TOP != NULL)
		POPUP->OWNER = G_POPUP_TOP->WINDOW;

	POPUP->WINDOW = CreateWindowExW(
		WS_EX_LAYERED,
		LOCALMACRO__CLASS,
		L"",
		WS_POPUP | WS_CLIPCHILDREN | WS_SYSMENU,
		0,
		0,
		100,
		100,
		POPUP->OWNER,
		NULL,
		GetModuleHandleW(NULL),
		NULL
	);

	if (POPUP->WINDOW == NULL)
	{
		free(POPUP);
		return (S_OK);
	}

	SetWindowLongPtrW(POPUP->WINDOW, GWLP_USERDATA, (LONG_PTR)POPUP);
	LOCALFUNCTION__POPUP_ALPHA(POPUP->WINDOW);
	LOCALFUNCTION__POPUP_ASKED(ARGS, &WIDTH, &HEIGHT);
	LOCALFUNCTION__POPUP_PLACE(POPUP, WIDTH, HEIGHT, 1);
	POPUP->NEXT = G_POPUP_TOP;
	G_POPUP_TOP = POPUP;

	/* WEBVIEW2 WAITS FOR OUR BROWSER UNTIL THE DEFERRAL IS COMPLETE */
	if (
		FAILED(ARGS->lpVtbl->GetDeferral(ARGS, &POPUP->DEFERRAL)) ||
		(POPUP->DEFERRAL == NULL)
	)
	{
		POPUP->DEFERRAL = NULL;
		PostMessageW(POPUP->WINDOW, LOCALMACRO__CLOSE, 0, 0);
		return (S_OK);
	}

	POPUP->ARGS = ARGS;
	ARGS->lpVtbl->AddRef(ARGS);

	if (
		FAILED(
			EDGE->env->lpVtbl->CreateCoreWebView2Controller(
				EDGE->env, POPUP->WINDOW, &POPUP->CREATED
			)
		)
	)
		LOCALFUNCTION__POPUP_GIVE_UP(POPUP);

	return (S_OK);
}

static HRESULT STDMETHODCALLTYPE
	LOCALFUNCTION__NEW_WINDOW_QUERY(
		T_NEW_HANDLER *SELF,
		REFIID IID,
		void **OBJECT
	)
{
	if (
		iid_eq(IID, &IID_IUnknown) ||
		iid_eq(IID, &IID_ICoreWebView2NewWindowRequestedEventHandler)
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
	LOCALFUNCTION__NEW_WINDOW_REF(T_NEW_HANDLER *SELF)
{
	(void)SELF;
	return (1);
}

static ICoreWebView2NewWindowRequestedEventHandlerVtbl G_POPUP_NEW_VTBL = {
	&LOCALFUNCTION__NEW_WINDOW_QUERY,
	&LOCALFUNCTION__NEW_WINDOW_REF,
	&LOCALFUNCTION__NEW_WINDOW_REF,
	&LOCALFUNCTION__NEW_WINDOW_INVOKE
};

static ICoreWebView2NewWindowRequestedEventHandler G_POPUP_NEW_HANDLER = {
	&G_POPUP_NEW_VTBL
};
/* ************************ [^] WEBVIEW2 EVENTS [^] ************************* */

/* ****************************** [v] API [v] ******************************* */
/*
# CALLED FROM THE MESSAGE LOOP UNTIL THE BROWSER EXISTS. DROP: THE HANDLER
# OF "usrmngr:drop", SO FILES CAN BE DROPPED ON A DIALOG TOO. 1 = HOOKED
*/
static int
	POPUPS_HOOK(struct webview *MAIN, T_MESSAGE_HANDLER *DROP)
{
	webview2	*EDGE;

	if (G_POPUP_HOOKED)
		return (1);

	if (webview_backend(MAIN) != 1)
		return (0);

	EDGE = MAIN->priv.webview2;

	if ((EDGE == NULL) || (EDGE->webview == NULL) || (EDGE->env == NULL))
		return (0);

	G_POPUP_MAIN = MAIN;
	G_POPUP_DROP = DROP;

	if (
		SUCCEEDED(
			EDGE->webview->lpVtbl->add_NewWindowRequested(
				EDGE->webview, &G_POPUP_NEW_HANDLER, &G_POPUP_TOKEN
			)
		)
	)
		G_POPUP_HOOKED = 1;

	return (G_POPUP_HOOKED);
}

/*
# "pop:move:<NAME>"              ITS TITLE BAR WAS PRESSED: WINDOWS MOVES IT
# "pop:size:<NAME>:<W>:<H>"      ITS PAGE NEEDS THIS SIZE (PAGE PIXELS)
# RUNS ON THE UI THREAD. 1 = IT WAS A "pop:" COMMAND
*/
static int
	POPUPS_COMMAND(const char *COMMAND)
{
	char		NAME[LOCALMACRO__NAME_MAX];
	const char	*AT;
	const char	*END;
	S_POPUP		*POPUP;
	POINT		CURSOR;
	int			BUTTON;
	size_t		LENGTH;

	if (strncmp(COMMAND, "pop:", 4) != 0)
		return (0);

	AT = strchr(COMMAND + 4, ':');

	if (AT == NULL)
		return (1);

	AT++;
	END = strchr(AT, ':');
	LENGTH = strlen(AT);

	if (END != NULL)
		LENGTH = (size_t)(END - AT);

	if (LENGTH >= sizeof(NAME))
		return (1);

	memcpy(NAME, AT, LENGTH);
	NAME[LENGTH] = '\0';
	POPUP = LOCALFUNCTION__POPUP_FIND(NAME);

	if ((POPUP == NULL) || !POPUP->SHOWN)
		return (1);

	if (strncmp(COMMAND, "pop:move:", 9) == 0)
	{
		BUTTON = VK_LBUTTON;

		if (GetSystemMetrics(SM_SWAPBUTTON))
			BUTTON = VK_RBUTTON;

		if (!(GetAsyncKeyState(BUTTON) & 0X8000))
			return (1);

		GetCursorPos(&CURSOR);
		ReleaseCapture();
		SendMessageW(
			POPUP->WINDOW,
			WM_NCLBUTTONDOWN,
			HTCAPTION,
			MAKELPARAM(CURSOR.x, CURSOR.y)
		);
	}
	else if (
		(strncmp(COMMAND, "pop:size:", 9) == 0) &&
		(END != NULL) &&
		(strchr(END + 1, ':') != NULL)
	)
		LOCALFUNCTION__POPUP_PLACE(
			POPUP,
			atoi(END + 1),
			atoi(strchr(END + 1, ':') + 1),
			0
		);

	return (1);
}
/* ****************************** [^] API [^] ******************************* */

#endif /* !POPUPS_H */
