/******************************************************************************\
# JS - script                                    #       Maximum Tension       #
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

/*
** THE PAGE: THREE TABS OVER ONE BRIDGE. usrmngr.call(COMMAND, ARGS) RUNS A
** COMMAND OF MODULES/COMMANDS.H AND ANSWERS {ok, error, data, worker}.
*/

const	html = document.documentElement;
const	app_window = by_id("app_window");
const	title_bar = by_id("title_bar");
const	title_text = by_id("title_text");
const	max_button = by_id("max_button");
const	info_bar = by_id("info_bar");
const	info_text = by_id("info_text");
const	status_mode = by_id("status_mode");
const	status_text = by_id("status_text");
const	modal_layer = by_id("modal_layer");
const	users_body = by_id("users_body");
const	path_input = by_id("path_input");
const	account_list = by_id("account_list");
const	account_search = by_id("account_search");
const	drop_zone = by_id("drop_zone");
const	drop_hint = by_id("drop_hint");
const	acl_view = by_id("acl_view");
const	acl_list = by_id("acl_list");
const	acl_body = by_id("acl_body");
const	acl_inherit = by_id("acl_inherit");
const	shares_body = by_id("shares_body");

const	drag_type = "application/x-usrmngr-sid";
const	sid_users = "S-1-5-32-545";

const	rights_names = {
	full: "Full control",
	modify: "Modify",
	read_execute: "Read & execute",
	list: "List folder contents",
	read: "Read",
	write: "Write",
	read_write: "Read & write",
	special: "Special permissions"
};

const	applies_names = {
	all: "This folder, subfolders and files",
	this: "This folder only",
	this_subfolders: "This folder and subfolders",
	this_files: "This folder and files",
	children: "Subfolders and files only",
	subfolders: "Subfolders only",
	files: "Files only"
};

const	share_rights_names = {
	full: "Full Control",
	change: "Change",
	read: "Read",
	special: "Special"
};

var		state = { worker: "none", error: "", glass: false, alpha: false, popups: false, drop: true, me: "" };
var		accounts = null;
var		selected_user = null;
var		acl = null;
var		selected_entry = null;
var		shares = [];
var		selected_share = null;
var		dialog_drop = null;
var		last_title_down = 0;
var		popup_count = 0; /* DIALOGS OPEN IN WINDOWS OF THEIR OWN */
var		popup_serial = 0;
var		popup_waits = {}; /* NAME -> RESOLVE, UNTIL main.c SAYS IT IS READY */
var		popup_closers = {}; /* NAME -> CLOSE THE DIALOG (ALT+F4 ON IT) */

/* SMALL HELPERS */

function
	by_id(id)
{
	return (document.getElementById(id));
}

function
	make(tag, class_name, text)
{
	const	node = document.createElement(tag);

	if (class_name)
		node.className = class_name;

	if (typeof(text) !== "undefined" && text !== null)
		node.textContent = String(text);

	return (node);
}

function
	clear(node)
{
	while (node.firstChild)
		node.removeChild(node.firstChild);
}

function
	say(text, is_error)
{
	status_text.textContent = text || "";
	status_text.classList.toggle("error_text", !!is_error);
}

function
	can_change()
{
	return (state.worker === "running" || state.worker === "self");
}

function
	icon(kind)
{
	if (kind === "user")
		return (make("span", "account_icon icon_user"));

	if (kind === "group")
		return (make("span", "account_icon icon_group"));

	return (make("span", "account_icon icon_unknown"));
}

/* "Name (DOMAIN\Name)", THE WAY WINDOWS 7'S SECURITY TAB WRITES ACCOUNTS */
function
	account_label(account)
{
	if (!account)
		return ("?");

	if (account.domain && account.kind !== "unknown")
		return (account.name + " (" + account.domain + "\\" + account.name + ")");

	return (account.name);
}

/* EVERY ACCOUNT PERMISSIONS CAN BE GIVEN TO: USERS, GROUPS, WELL KNOWN */
function
	all_accounts()
{
	var		list = [];

	if (!accounts)
		return (list);

	accounts.users.forEach(
		function(user)
		{
			list.push({ sid: user.sid, name: user.name, domain: accounts.computer, kind: "user" });
		}
	);
	accounts.groups.forEach(
		function(group)
		{
			list.push({ sid: group.sid, name: group.name, domain: "", kind: "group" });
		}
	);
	accounts.well_known.forEach(
		function(account)
		{
			list.push({ sid: account.sid, name: account.name, domain: "", kind: "group" });
		}
	);
	return (list);
}

function
	find_account(sid)
{
	const	list = all_accounts();
	var		index;

	for (index = 0; index < list.length; index++)
	{
		if (list[index].sid === sid)
			return (list[index]);
	}
	return (null);
}

function
	format_date(seconds)
{
	if (!seconds)
		return ("Never");

	return (new Date(seconds * 1000).toLocaleString());
}

/* THE BRIDGE */

async function
	call(command, args)
{
	var		res;

	try
	{
		res = await usrmngr.call(command, args || {});
	}
	catch (error)
	{
		res = { ok: false, error: String(error), data: null };
	}
	if (res && res.worker && res.worker !== state.worker)
	{
		state.worker = res.worker;
		show_mode();
	}
	return (res);
}

/* A COMMAND WHOSE ERROR GETS A MESSAGE BOX */
async function
	run(command, args, done_text)
{
	const	res = await call(command, args);

	if (!res.ok)
	{
		say(res.error, true);
		await message_box("User Manager", res.error, "error");
	}
	else if (done_text)
		say(done_text);

	return (res);
}

/* DIALOGS */

/*
** A WINDOWS 7 DIALOG. build(body) FILLS IT; buttons ARE {text, value,
** is_default}. RESOLVES WITH THE CLICKED value, OR null FOR CLOSE AND ESC.
** before_close(value) MAY ANSWER false TO KEEP THE DIALOG OPEN.
*/
function
	dialog(title, build, buttons, before_close)
{
	return (new Promise(
		function(resolve)
		{
			const	win = make("div", "window active dialog_window");
			const	bar = make("div", "title-bar");
			const	controls = make("div", "title-bar-controls");
			const	close = make("button");
			const	body = make("div", "window-body has-space dialog_body");
			const	footer = make("div", "dialog_buttons");
			var		busy = false;
			var		popup = null;
			var		closed = false;

			win.setAttribute("role", "dialog");
			win.setAttribute("aria-modal", "true");
			close.type = "button";
			close.setAttribute("aria-label", "Close");
			controls.appendChild(close);
			bar.appendChild(make("div", "title-bar-text", title));
			bar.appendChild(controls);
			win.appendChild(bar);
			build(body);
			buttons.forEach(
				function(spec)
				{
					const	button = make("button", spec.is_default ? "default" : "", spec.text);

					button.type = "button";
					button.addEventListener(
						"click",
						function()
						{
							finish(spec.value);
						}
					);
					footer.appendChild(button);
				}
			);
			body.appendChild(footer);
			win.appendChild(body);
			close.addEventListener(
				"click",
				function()
				{
					finish(null);
				}
			);

			async function
				finish(value)
			{
				var		keep;

				if (busy)
					return ;

				if (before_close && value !== null)
				{
					busy = true;
					footer.querySelectorAll("button").forEach(
						function(button)
						{
							button.disabled = true;
						}
					);
					keep = await before_close(value);
					footer.querySelectorAll("button").forEach(
						function(button)
						{
							button.disabled = false;
						}
					);
					busy = false;
					if (keep === false)
						return ;
				}
				closed = true;
				if (popup)
					close_popup(popup, on_key);
				else
				{
					document.removeEventListener("keydown", on_key, true);
					win.remove();
					if (!modal_layer.firstChild)
						modal_layer.hidden = true;
				}
				resolve(value);
			}

			function
				on_key(event)
			{
				var		main_button;

				/* A DIALOG IN THE PAGE: ONLY THE TOP ONE. IN A POPUP: ITS OWN KEYS */
				if (!popup && modal_layer.lastChild !== win)
					return ;

				if (event.key === "Escape")
				{
					event.preventDefault();
					finish(null);
				}
				else if (
					event.key === "Enter" &&
					event.target.tagName !== "BUTTON" &&
					event.target.tagName !== "TEXTAREA"
				)
				{
					main_button = buttons.find(
						function(spec)
						{
							return (spec.is_default);
						}
					);
					if (main_button)
					{
						event.preventDefault();
						finish(main_button.value);
					}
				}
			}

			show_dialog(
				win,
				title,
				on_key,
				function()
				{
					finish(null);
				}
			).then(
				function(view)
				{
					const	first = body.querySelector("input:not([type=checkbox]), select, textarea");

					popup = view;
					if (closed && popup)
					{
						close_popup(popup, on_key);
						return ;
					}
					if (first)
						first.focus();
					else
						footer.querySelector("button").focus();
				}
			);
		}
	));
}

/*
** DIALOGS IN WINDOWS OF THEIR OWN, SO THEY CAN BE MOVED OUT OF THE MAIN
** WINDOW. window.open() GIVES AN EMPTY PAGE OF THE SAME ORIGIN IN A WINDOW
** main.c MADE (MODULES/POPUPS.H); THE DIALOG'S ELEMENTS MOVE INTO IT AND ALL
** THEIR CODE STAYS HERE. NO ALPHA, OR NO WINDOW: THE DIALOG STAYS IN THE PAGE.
*/
async function
	show_dialog(win, title, on_key, on_close)
{
	var		view = null;

	if (state.popups && typeof(window.open) === "function")
		view = await open_popup(win, title);
	if (!view)
	{
		document.addEventListener("keydown", on_key, true);
		modal_layer.appendChild(win);
		modal_layer.hidden = false;
		return (null);
	}
	view.document.addEventListener("keydown", on_key, true);
	popup_closers[view.name] = on_close;
	return (view);
}

/* A STYLE SIZE OF THE PAGE IN PIXELS, LIKE --edge */
function
	css_pixels(name)
{
	return (parseFloat(getComputedStyle(html).getPropertyValue(name)) || 0);
}

/* THE WINDOW SIZE A DIALOG NEEDS: ITSELF AND THE EDGE AROUND IT */
function
	dialog_size(win)
{
	const	edge = css_pixels("--edge");
	var		box;

	modal_layer.classList.add("measuring");
	modal_layer.hidden = false;
	modal_layer.appendChild(win);
	box = win.getBoundingClientRect();
	win.remove();
	modal_layer.classList.remove("measuring");
	modal_layer.hidden = !modal_layer.firstChild;
	return ({ width: Math.ceil(box.width + edge * 2), height: Math.ceil(box.height + edge * 2) });
}

async function
	open_popup(win, title)
{
	const	name = "usrmngr_dialog_" + (++popup_serial);
	const	size = dialog_size(win);
	const	ready = new Promise(
		function(resolve)
		{
			popup_waits[name] = resolve;
			setTimeout(
				function()
				{
					resolve(false);
				},
				5000
			);
		}
	);
	var		page = null;

	try
	{
		page = window.open("", name, "popup=yes,width=" + size.width + ",height=" + size.height);
	}
	catch (error)
	{
		page = null;
	}
	if (!page)
	{
		delete popup_waits[name];
		return (null);
	}
	if (!(await ready))
	{
		delete popup_waits[name];
		try
		{
			page.close();
		}
		catch (error) {}
		return (null);
	}
	delete popup_waits[name];
	try
	{
		fill_popup(page, win, title, name);
	}
	catch (error)
	{
		try
		{
			page.close();
		}
		catch (error_2) {}
		return (null);
	}
	popup_count++;
	page.focus();
	return ({ name: name, window: page, document: page.document });
}

/* THE EMPTY PAGE GETS THE STYLES AND THE DIALOG; ITS EVENTS COME BACK HERE */
function
	fill_popup(page, win, title, name)
{
	const	doc = page.document;
	const	edge = css_pixels("--edge");
	var		observer;

	doc.title = title;
	doc.documentElement.lang = "en";
	doc.documentElement.className = "popup_page";
	if (!doc.head)
		doc.documentElement.appendChild(doc.createElement("head"));
	if (!doc.body)
		doc.documentElement.appendChild(doc.createElement("body"));
	document.querySelectorAll("head style").forEach(
		function(style)
		{
			doc.head.appendChild(doc.importNode(style, true));
		}
	);
	doc.body.appendChild(doc.adoptNode(win));
	win.querySelector(".title-bar").addEventListener(
		"mousedown",
		function(event)
		{
			if (event.button !== 0 || event.target.closest(".title-bar-controls"))
				return ;

			window.webview.send("pop:move:" + name);
		}
	);
	doc.addEventListener("contextmenu", block_menu);
	popup_drop_start(page);
	/* A DIALOG THAT GROWS (AN ERROR LINE, A LONGER LIST) GROWS ITS WINDOW */
	if (typeof(page.ResizeObserver) === "function")
	{
		observer = new page.ResizeObserver(
			function()
			{
				const	box = win.getBoundingClientRect();

				window.webview.send("pop:size:" + name + ":" + Math.ceil(box.width + edge * 2) + ":" + Math.ceil(box.height + edge * 2));
			}
		);
		observer.observe(win);
	}
}

/* FILES DROPPED ON A DIALOG: THE POPUP'S OWN BROWSER TELLS main.c WHERE */
function
	popup_drop_start(page)
{
	page.document.addEventListener(
		"dragover",
		function(event)
		{
			if (drag_types(event).indexOf("Files") < 0)
				return ;

			event.preventDefault();
			event.dataTransfer.dropEffect = "copy";
		}
	);
	page.document.addEventListener(
		"drop",
		function(event)
		{
			event.preventDefault();
			if (!event.dataTransfer.files || event.dataTransfer.files.length === 0)
				return ;

			if (
				!page.chrome ||
				!page.chrome.webview ||
				!page.chrome.webview.postMessageWithAdditionalObjects
			)
				return ;

			page.chrome.webview.postMessageWithAdditionalObjects("usrmngr:drop", event.dataTransfer.files);
		}
	);
}

function
	close_popup(popup, on_key)
{
	popup.document.removeEventListener("keydown", on_key, true);
	delete popup_closers[popup.name];
	popup_count--;
	try
	{
		popup.window.close();
	}
	catch (error) {}
}

function
	popups_start()
{
	window.webview.on(
		"popup_ready",
		function(name)
		{
			if (popup_waits[name])
				popup_waits[name](true);
		}
	);
	window.webview.on(
		"popup_close",
		function(name)
		{
			if (popup_closers[name])
				popup_closers[name]();
		}
	);
}

function
	message_box(title, text, kind)
{
	return (dialog(
		title,
		function(body)
		{
			const	row = make("div", "message_row");

			row.appendChild(make("span", "message_icon " + (kind || "info")));
			row.appendChild(make("p", "", text));
			body.appendChild(row);
		},
		[{ text: "OK", value: true, is_default: true }]
	));
}

async function
	confirm_box(title, text, yes_text)
{
	const	answer = await dialog(
		title,
		function(body)
		{
			const	row = make("div", "message_row");

			row.appendChild(make("span", "message_icon warning"));
			row.appendChild(make("p", "", text));
			body.appendChild(row);
		},
		[
			{ text: yes_text || "Yes", value: true, is_default: true },
			{ text: "Cancel", value: false }
		]
	);

	return (answer === true);
}

/* FORM PIECES. IDS START WITH dlg_ SO THEY NEVER CLASH WITH THE PAGE */

function
	field(grid, label_text, control)
{
	const	label = make("label", "", label_text);

	label.htmlFor = control.id;
	grid.appendChild(label);
	grid.appendChild(control);
	return (control);
}

function
	text_input(id, value, type)
{
	const	input = make("input");

	input.id = id;
	input.type = type || "text";
	input.value = value || "";
	input.spellcheck = false;
	return (input);
}

function
	select_input(id, options, selected)
{
	const	select = make("select");

	select.id = id;
	options.forEach(
		function(option)
		{
			const	node = make("option", "", option.text);

			node.value = option.value;
			if (option.value === selected)
				node.selected = true;

			select.appendChild(node);
		}
	);
	return (select);
}

/* 7.css DRAWS A CHECKBOX ONLY WITH ITS LABEL RIGHT AFTER IT */
function
	check_input(parent, id, text, checked)
{
	const	row = make("div", "check_row");
	const	input = make("input");
	const	label = make("label", "", text);

	input.type = "checkbox";
	input.id = id;
	input.checked = !!checked;
	label.htmlFor = id;
	row.appendChild(input);
	row.appendChild(label);
	parent.appendChild(row);
	return (input);
}

function
	account_options(kinds)
{
	return (all_accounts().filter(
		function(account)
		{
			return (!kinds || kinds.indexOf(account.kind) >= 0);
		}
	).map(
		function(account)
		{
			return ({ value: account.sid, text: account_label(account) });
		}
	));
}

/* THE FRAMELESS WINDOW */

function
	window_start()
{
	title_bar.addEventListener(
		"mousedown",
		function(event)
		{
			const	now = Date.now();

			if (event.button !== 0 || event.target.closest(".title-bar-controls"))
				return ;

			/* THE MOVE LOOP EATS THE SECOND CLICK, SO A DOUBLE CLICK IS TIMED HERE */
			if (now - last_title_down < 400)
			{
				last_title_down = 0;
				window.webview.send("win:max");
				return ;
			}
			last_title_down = now;
			window.webview.send("win:move");
		}
	);
	document.querySelectorAll("[data-win]").forEach(
		function(button)
		{
			button.addEventListener(
				"click",
				function()
				{
					window.webview.send("win:" + button.dataset.win);
				}
			);
		}
	);
	document.querySelectorAll(".edge").forEach(
		function(edge)
		{
			edge.addEventListener(
				"mousedown",
				function(event)
				{
					if (event.button === 0)
						window.webview.send("win:size:" + edge.dataset.hit);
				}
			);
		}
	);
	window.webview.on("state", apply_state);
	window.addEventListener(
		"resize",
		function()
		{
			window.webview.send("win:state");
		}
	);
}

function
	apply_state(data)
{
	if (!data)
		return ;

	state.worker = data.worker;
	state.error = data.error || "";
	state.glass = !!data.glass;
	state.alpha = !!data.alpha;
	state.popups = !!data.popups;
	state.updated = data.updated || null;
	state.drop = data.worker !== "self";
	state.me = data.me || "";
	html.dataset.maximized = data.maximized ? "1" : "0";
	max_button.setAttribute("aria-label", data.maximized ? "Restore" : "Maximize");
	html.dataset.glass = state.glass ? "1" : "0";
	html.dataset.alpha = state.alpha ? "1" : "0";
	app_window.classList.toggle("glass", state.glass);
	send_glass();
	show_mode();
}

/* WHERE THE GLASS GOES: THE FRAME, IN WINDOW PIXELS, WITH ITS ROUND CORNER */
function
	send_glass()
{
	const	ratio = window.devicePixelRatio || 1;
	const	box = app_window.getBoundingClientRect();
	var		corner = css_pixels("--corner");

	if (!state.alpha)
		return ;

	if (html.dataset.maximized === "1")
		corner = 0;

	window.webview.send("win:glass:" + [box.left, box.top, box.width, box.height, corner].map(
		function(value)
		{
			return (Math.round(value * ratio));
		}
	).join(","));
}

function
	show_mode()
{
	status_mode.textContent = can_change() ? "Administrator" : "Read-only";
	info_bar.hidden = can_change();
	if (state.worker === "declined")
		info_text.textContent = "Read-only: administrator rights were not given, so changes will fail.";
	else if (state.worker === "failed")
		info_text.textContent = "Read-only: the administrator helper stopped" + (state.error ? " (" + state.error + ")" : "") + ".";
	else
		info_text.textContent = "Read-only: not running as administrator.";

	drop_hint.textContent = state.drop ?
		"or use File… / Folder… above" :
		"Started as administrator: Windows does not allow dropping from Explorer here. Use File… / Folder… above.";
}

async function
	elevate()
{
	say("Asking for administrator rights…");
	apply_state(await usrmngr.elevate());
	if (can_change())
	{
		say("Administrator rights given");
		await load_accounts();
	}
	else
		say(state.error || "Administrator rights were not given", true);
}

/* TABS */

function
	current_tab()
{
	const	tab = document.querySelector("[role=tab][aria-selected=true]");

	return (tab ? tab.getAttribute("aria-controls") : "tab_users");
}

function
	select_tab(panel_id)
{
	document.querySelectorAll("[role=tab]").forEach(
		function(tab)
		{
			const	is_it = tab.getAttribute("aria-controls") === panel_id;

			tab.setAttribute("aria-selected", is_it ? "true" : "false");
			by_id(tab.getAttribute("aria-controls")).hidden = !is_it;
		}
	);
	if (panel_id === "tab_shares")
		load_shares();
}

function
	tabs_start()
{
	document.querySelectorAll("[role=tab]").forEach(
		function(tab)
		{
			tab.addEventListener(
				"click",
				function()
				{
					select_tab(tab.getAttribute("aria-controls"));
				}
			);
		}
	);
}

/* USERS */

async function
	load_accounts()
{
	const	res = await call("accounts.list");

	if (!res.ok)
	{
		say(res.error, true);
		return ;
	}
	accounts = res.data;
	title_text.textContent = "User Manager - " + accounts.computer;
	accounts.users.sort(
		function(a, b)
		{
			return (a.name.localeCompare(b.name));
		}
	);
	accounts.groups.sort(
		function(a, b)
		{
			return (a.name.localeCompare(b.name));
		}
	);
	render_users();
	render_account_list();
}

function
	find_user(name)
{
	if (!accounts || !name)
		return (null);

	return (accounts.users.find(
		function(user)
		{
			return (user.name.toLowerCase() === name.toLowerCase());
		}
	) || null);
}

function
	user_status(user)
{
	if (!user.enabled)
		return ("Disabled");

	if (user.locked)
		return ("Locked out");

	return ("Enabled");
}

function
	render_users()
{
	clear(users_body);
	accounts.users.forEach(
		function(user)
		{
			const	row = make("tr");
			const	name_cell = make("td");

			name_cell.appendChild(icon("user"));
			name_cell.appendChild(document.createTextNode(user.name + (user.me ? " (you)" : "")));
			row.appendChild(name_cell);
			row.appendChild(make("td", "", user.full_name));
			row.appendChild(make("td", "", user.description));
			row.appendChild(make("td", "", user_status(user)));
			row.appendChild(make("td", "", user.admin ? "Yes" : "No"));
			row.appendChild(make("td", "", user.hidden ? "Hidden" : "Shown"));
			row.appendChild(make("td", "", format_date(user.last_logon)));
			if (!user.enabled)
				row.classList.add("dimmed");

			if (selected_user === user.name)
				row.classList.add("highlighted");

			row.addEventListener(
				"click",
				function()
				{
					selected_user = user.name;
					render_users();
				}
			);
			row.addEventListener(
				"dblclick",
				function()
				{
					user_dialog(user);
				}
			);
			users_body.appendChild(row);
		}
	);
	update_user_buttons();
}

function
	update_user_buttons()
{
	const	user = find_user(selected_user);

	by_id("user_edit").disabled = !user;
	by_id("user_password").disabled = !user;
	by_id("user_toggle").disabled = !user || user.me;
	by_id("user_toggle").textContent = (user && !user.enabled) ? "Enable" : "Disable";
	by_id("user_delete").disabled = !user || user.me;
}

/* NEW USER (user = null) OR PROPERTIES OF ONE */
async function
	user_dialog(user)
{
	const	is_new = !user;
	var		inputs = {};
	var		group_boxes = [];

	await dialog(
		is_new ? "New User" : user.name + " Properties",
		function(body)
		{
			const	grid = make("div", "form_grid");
			const	options = make("div", "dialog_body");
			const	groups = make("div", "groups_box has-scrollbar");

			inputs.name = field(grid, "User name:", text_input("dlg_name", is_new ? "" : user.name));
			inputs.full_name = field(grid, "Full name:", text_input("dlg_full", is_new ? "" : user.full_name));
			inputs.description = field(grid, "Description:", text_input("dlg_description", is_new ? "" : user.description));
			if (is_new)
			{
				inputs.password = field(grid, "Password:", text_input("dlg_password", "", "password"));
				inputs.confirm = field(grid, "Confirm password:", text_input("dlg_confirm", "", "password"));
			}
			body.appendChild(grid);
			inputs.must_change = check_input(options, "dlg_must", "User must change password at next logon", !is_new && user.must_change);
			inputs.cant_change = check_input(options, "dlg_cant", "User cannot change password", is_new ? true : user.cant_change);
			inputs.never_expires = check_input(options, "dlg_never", "Password never expires", is_new ? true : user.never_expires);
			inputs.disabled = check_input(options, "dlg_disabled", "Account is disabled", !is_new && !user.enabled);
			inputs.hidden = check_input(options, "dlg_hidden", "Hide from the sign-in screen", !is_new && user.hidden);
			if (!is_new && user.locked)
				inputs.unlock = check_input(options, "dlg_unlock", "Unlock the account (it is locked out)", true);

			if (!is_new && user.me)
				inputs.disabled.disabled = true;

			body.appendChild(options);
			body.appendChild(make("p", "pane_title", "Member of:"));
			accounts.groups.forEach(
				function(group, index)
				{
					const	member = is_new ? group.sid === sid_users : user.groups.indexOf(group.sid) >= 0;

					group_boxes.push({ sid: group.sid, box: check_input(groups, "dlg_group_" + index, group.name, member) });
				}
			);
			body.appendChild(groups);
		},
		[
			{ text: "OK", value: true, is_default: true },
			{ text: "Cancel", value: false }
		],
		async function(value)
		{
			var		args;
			var		res;

			if (!value)
				return (true);

			args = {
				full_name: inputs.full_name.value,
				description: inputs.description.value,
				must_change: inputs.must_change.checked,
				cant_change: inputs.cant_change.checked,
				never_expires: inputs.never_expires.checked,
				enabled: !inputs.disabled.checked,
				hidden: inputs.hidden.checked,
				groups: group_boxes.filter(
					function(item)
					{
						return (item.box.checked);
					}
				).map(
					function(item)
					{
						return (item.sid);
					}
				)
			};
			if (is_new)
			{
				if (inputs.password.value !== inputs.confirm.value)
				{
					await message_box("New User", "The passwords do not match.", "warning");
					return (false);
				}
				args.name = inputs.name.value.trim();
				args.password = inputs.password.value;
				res = await run("users.create", args, "User " + args.name + " created");
			}
			else
			{
				args.name = user.name;
				args.new_name = inputs.name.value.trim();
				if (inputs.unlock)
					args.unlock = inputs.unlock.checked;

				res = await run("users.update", args, "User " + args.new_name + " saved");
			}
			if (res.ok || is_new)
			{
				selected_user = is_new ? args.name : args.new_name;
				await load_accounts();
			}
			return (res.ok);
		}
	);
}

async function
	password_dialog(user)
{
	var		first;
	var		second;

	await dialog(
		"Set Password for " + user.name,
		function(body)
		{
			const	grid = make("div", "form_grid");

			first = field(grid, "New password:", text_input("dlg_new_password", "", "password"));
			second = field(grid, "Confirm password:", text_input("dlg_new_confirm", "", "password"));
			body.appendChild(grid);
			if (user.me)
				body.appendChild(make("p", "hint", "This is your own account. Files you encrypted with EFS and saved credentials can become unreadable after a reset."));
		},
		[
			{ text: "OK", value: true, is_default: true },
			{ text: "Cancel", value: false }
		],
		async function(value)
		{
			if (!value)
				return (true);

			if (first.value !== second.value)
			{
				await message_box("Set Password", "The passwords do not match.", "warning");
				return (false);
			}
			return ((await run("users.password", { name: user.name, password: first.value }, "Password set for " + user.name)).ok);
		}
	);
}

async function
	toggle_user()
{
	const	user = find_user(selected_user);

	if (!user)
		return ;

	await run("users.update", { name: user.name, enabled: !user.enabled }, user.name + (user.enabled ? " disabled" : " enabled"));
	await load_accounts();
}

async function
	delete_user()
{
	const	user = find_user(selected_user);

	if (
		!user ||
		!await confirm_box("Delete User", "Delete the user \"" + user.name + "\"?\n\nTheir profile folder and files stay on the disk. Permissions given to this account stay too, as an unknown account.", "Delete")
	)
		return ;

	if ((await run("users.delete", { name: user.name }, "User " + user.name + " deleted")).ok)
	{
		selected_user = null;
		await load_accounts();
	}
}

function
	users_start()
{
	by_id("user_new").addEventListener(
		"click",
		function()
		{
			user_dialog(null);
		}
	);
	by_id("user_edit").addEventListener(
		"click",
		function()
		{
			const	user = find_user(selected_user);

			if (user)
				user_dialog(user);
		}
	);
	by_id("user_password").addEventListener(
		"click",
		function()
		{
			const	user = find_user(selected_user);

			if (user)
				password_dialog(user);
		}
	);
	by_id("user_toggle").addEventListener("click", toggle_user);
	by_id("user_delete").addEventListener("click", delete_user);
	by_id("users_refresh").addEventListener("click", load_accounts);
	by_id("elevate_button").addEventListener("click", elevate);
}

/* PERMISSIONS */

function
	render_account_list()
{
	const	filter = account_search.value.trim().toLowerCase();

	clear(account_list);
	all_accounts().forEach(
		function(account)
		{
			const	item = make("li");

			if (filter && account.name.toLowerCase().indexOf(filter) < 0)
				return ;

			item.setAttribute("role", "option");
			item.draggable = true;
			item.title = "Drag onto the permissions list, or double-click";
			item.appendChild(icon(account.kind));
			item.appendChild(make("span", "account_name", account.name));
			if (account.domain)
				item.appendChild(make("span", "account_domain", account.domain));

			item.addEventListener(
				"dragstart",
				function(event)
				{
					event.dataTransfer.setData(drag_type, account.sid);
					event.dataTransfer.setData("text/plain", account.name);
					event.dataTransfer.effectAllowed = "link";
				}
			);
			item.addEventListener(
				"click",
				function()
				{
					account_list.querySelectorAll("[aria-selected]").forEach(
						function(other)
						{
							other.removeAttribute("aria-selected");
						}
					);
					item.setAttribute("aria-selected", "true");
				}
			);
			item.addEventListener(
				"dblclick",
				function()
				{
					if (acl)
						entry_dialog(null, account.sid);
				}
			);
			account_list.appendChild(item);
		}
	);
}

async function
	open_path(path)
{
	var		res;

	path = (path || "").trim();
	if (!path)
		return ;

	path_input.value = path;
	say("Reading the permissions of " + path + "…");
	res = await call("acl.get", { path: path });
	if (!res.ok)
	{
		say(res.error, true);
		await message_box("Permissions", res.error, "error");
		return ;
	}
	set_acl(res.data);
	say("");
}

function
	set_acl(data)
{
	if (!data || !data.path)
		return ;

	acl = data;
	path_input.value = data.path;
	if (selected_entry !== null && selected_entry >= acl.entries.length)
		selected_entry = null;

	render_acl();
}

/* WHAT A CHANGE COMMAND ANSWERED: THE NEW STATE, EVEN WHEN IT FAILED */
async function
	acl_change(command, args, done_text)
{
	const	res = await run(command, Object.assign({ path: acl.path }, args), done_text);

	if (res.data && res.data.path)
	{
		selected_entry = null;
		set_acl(res.data);
	}
	return (res.ok);
}

function
	entry_type_text(entry)
{
	if (entry.type === "allow")
		return ("Allow");

	if (entry.type === "deny")
		return ("Deny");

	return ("Special");
}

function
	render_acl()
{
	drop_zone.hidden = !!acl;
	acl_view.hidden = !acl;
	if (!acl)
		return ;

	by_id("object_icon").className = "object_icon " + (acl.is_dir ? "icon_folder" : "icon_file");
	by_id("object_path").textContent = acl.path;
	by_id("object_path").title = acl.path;
	by_id("owner_name").textContent = acl.owner ? account_label(acl.owner) : "Unable to display the current owner";
	acl_inherit.checked = !acl.protected;
	by_id("acl_undo").disabled = !acl.can_undo;
	by_id("acl_reset").hidden = !acl.is_dir;
	clear(acl_body);
	if (acl.null_dacl)
	{
		const	row = make("tr", "empty_row");
		const	cell = make("td", "", "No permissions are set: everyone has full control. Adding an entry restricts access to the entries in this list.");

		cell.colSpan = 5;
		row.appendChild(cell);
		acl_body.appendChild(row);
	}
	acl.entries.forEach(
		function(entry, index)
		{
			const	row = make("tr");
			const	name_cell = make("td");

			row.appendChild(make("td", "", entry_type_text(entry)));
			if (entry.account)
			{
				name_cell.appendChild(icon(entry.account.kind));
				name_cell.appendChild(document.createTextNode(account_label(entry.account)));
			}
			else
				name_cell.textContent = "(entry type " + entry.ace_type + ")";

			row.appendChild(name_cell);
			row.appendChild(make("td", "", entry.rights ? rights_names[entry.rights] : ""));
			row.appendChild(make("td", "", entry.inherited ? (entry.inherited_from || "Parent Object") : "<not inherited>"));
			row.appendChild(make("td", "", acl.is_dir ? applies_names[entry.applies] : "This file"));
			if (entry.inherited)
			{
				row.classList.add("dimmed");
				row.title = "Inherited: change it on " + (entry.inherited_from || "the parent folder") + ", or turn off inheritance below";
			}
			if (selected_entry === index)
				row.classList.add("highlighted");

			row.addEventListener(
				"click",
				function()
				{
					selected_entry = index;
					render_acl();
				}
			);
			row.addEventListener(
				"dblclick",
				function()
				{
					if (!entry.inherited && entry.type !== "other")
						entry_dialog(entry, null);
				}
			);
			acl_body.appendChild(row);
		}
	);
	update_acl_buttons();
}

function
	update_acl_buttons()
{
	const	entry = (acl && selected_entry !== null) ? acl.entries[selected_entry] : null;
	const	editable = !!entry && !entry.inherited && entry.type !== "other";

	by_id("acl_edit").disabled = !editable;
	by_id("acl_remove").disabled = !editable;
}

/* ADD (entry = null) OR EDIT ONE PERMISSION ENTRY */
async function
	entry_dialog(entry, preset_sid)
{
	var		account_select;
	var		type_select;
	var		rights_select;
	var		applies_select;
	var		rights_options;

	if (!acl)
		return ;

	rights_options = [
		{ value: "full", text: rights_names.full },
		{ value: "modify", text: rights_names.modify },
		{ value: "read_execute", text: rights_names.read_execute }
	];
	if (acl.is_dir)
		rights_options.push({ value: "list", text: rights_names.list });

	rights_options.push({ value: "read", text: rights_names.read });
	rights_options.push({ value: "write", text: rights_names.write });
	rights_options.push({ value: "read_write", text: rights_names.read_write });
	if (entry && entry.rights === "special")
		rights_options.push({ value: "special", text: "Special (keep as it is)" });

	await dialog(
		(entry ? "Permission Entry for " : "Add Permission for ") + acl.path,
		function(body)
		{
			const	grid = make("div", "form_grid");
			var		options = account_options(null);
			var		sid = entry ? entry.account.sid : preset_sid;

			/* AN ACCOUNT NOT IN THE LIST (A DELETED ONE): KEEP IT SELECTABLE */
			if (sid && !find_account(sid))
				options.unshift({ value: sid, text: entry ? account_label(entry.account) : sid });

			account_select = field(grid, "Principal:", select_input("dlg_account", options, sid || ""));
			type_select = field(grid, "Type:", select_input("dlg_type", [
				{ value: "allow", text: "Allow" },
				{ value: "deny", text: "Deny" }
			], entry ? entry.type : "allow"));
			rights_select = field(grid, "Permissions:", select_input("dlg_rights", rights_options, entry ? entry.rights : "modify"));
			if (acl.is_dir)
			{
				applies_select = field(grid, "Applies to:", select_input("dlg_applies", Object.keys(applies_names).map(
					function(key)
					{
						return ({ value: key, text: applies_names[key] });
					}
				), entry ? entry.applies : "all"));
			}
			body.appendChild(grid);
			if (entry)
				body.appendChild(make("p", "hint", "This replaces only this entry. Other entries of the same account stay."));
		},
		[
			{ text: "OK", value: true, is_default: true },
			{ text: "Cancel", value: false }
		],
		async function(value)
		{
			var		args;

			if (!value)
				return (true);

			args = {
				index: entry ? entry.index : -1,
				sid: account_select.value,
				type: type_select.value,
				rights: rights_select.value,
				applies: applies_select ? applies_select.value : "this",
				mask: entry ? entry.mask : 0
			};
			if (entry)
				args.expect = { sid: entry.account.sid, mask: entry.mask, flags: entry.flags };

			return (await acl_change("acl.save", args, "Permissions saved"));
		}
	);
}

async function
	remove_entry()
{
	const	entry = (acl && selected_entry !== null) ? acl.entries[selected_entry] : null;

	if (
		!entry ||
		!await confirm_box("Remove Permission", "Remove the " + entry_type_text(entry).toLowerCase() + " entry for " + account_label(entry.account) + "?", "Remove")
	)
		return ;

	await acl_change("acl.delete", {
		index: entry.index,
		expect: { sid: entry.account.sid, mask: entry.mask, flags: entry.flags }
	}, "Permission removed");
}

/* THE CHECKBOX ASKS THE SAME QUESTION WINDOWS 7 ASKED */
async function
	toggle_inheritance()
{
	var		answer;

	if (!acl)
		return ;

	if (acl_inherit.checked)
	{
		await acl_change("acl.inheritance", { enabled: true }, "Inheritance turned on");
		return ;
	}
	answer = await dialog(
		"Windows Security",
		function(body)
		{
			const	row = make("div", "message_row");

			row.appendChild(make("span", "message_icon warning"));
			row.appendChild(make("p", "", "You are stopping this object from inheriting permissions from its parent.\n\nCopy: keep the inherited permissions as entries of its own.\nRemove: drop them, keeping only the entries set on this object."));
			body.appendChild(row);
		},
		[
			{ text: "Copy", value: "copy", is_default: true },
			{ text: "Remove", value: "remove" },
			{ text: "Cancel", value: null }
		]
	);
	if (!answer)
	{
		acl_inherit.checked = true;
		return ;
	}
	await acl_change("acl.inheritance", { enabled: false, keep: answer === "copy" }, "Inheritance turned off");
}

async function
	owner_dialog()
{
	var		select;

	if (!acl)
		return ;

	await dialog(
		"Change Owner",
		function(body)
		{
			const	grid = make("div", "form_grid");

			select = field(grid, "New owner:", select_input("dlg_owner", account_options(["user", "group"]), acl.owner ? acl.owner.sid : ""));
			body.appendChild(grid);
			body.appendChild(make("p", "hint", "The owner can always change the permissions, even when an entry denies it."));
		},
		[
			{ text: "OK", value: true, is_default: true },
			{ text: "Cancel", value: false }
		],
		async function(value)
		{
			if (!value)
				return (true);

			return (await acl_change("acl.owner", { sid: select.value }, "Owner changed"));
		}
	);
}

async function
	reset_children()
{
	if (
		!acl ||
		!await confirm_box("Replace Child Permissions", "Every file and folder inside\n" + acl.path + "\nloses its own permission entries and inherits from this folder.\n\nThis can take a while on big folders, and it cannot be undone from here.", "Replace")
	)
		return ;

	say("Replacing the permissions of everything inside " + acl.path + "…");
	await acl_change("acl.reset_children", {}, "Child permissions replaced");
}

async function
	browse(kind)
{
	const	path = await usrmngr.browse(kind, kind === "folder" ? "Choose a folder" : "Choose a file");

	return (path);
}

function
	permissions_start()
{
	by_id("path_open").addEventListener(
		"click",
		function()
		{
			open_path(path_input.value);
		}
	);
	path_input.addEventListener(
		"keydown",
		function(event)
		{
			if (event.key === "Enter")
				open_path(path_input.value);
		}
	);
	by_id("path_file").addEventListener(
		"click",
		async function()
		{
			const	path = await browse("file");

			if (path)
				open_path(path);
		}
	);
	by_id("path_folder").addEventListener(
		"click",
		async function()
		{
			const	path = await browse("folder");

			if (path)
				open_path(path);
		}
	);
	account_search.addEventListener("input", render_account_list);
	by_id("acl_add").addEventListener(
		"click",
		function()
		{
			const	picked = account_list.querySelector("[aria-selected]");
			const	index = picked ? Array.prototype.indexOf.call(account_list.children, picked) : -1;
			const	shown = all_accounts().filter(
				function(account)
				{
					const	filter = account_search.value.trim().toLowerCase();

					return (!filter || account.name.toLowerCase().indexOf(filter) >= 0);
				}
			);

			entry_dialog(null, index >= 0 ? shown[index].sid : null);
		}
	);
	by_id("acl_edit").addEventListener(
		"click",
		function()
		{
			if (acl && selected_entry !== null)
				entry_dialog(acl.entries[selected_entry], null);
		}
	);
	by_id("acl_remove").addEventListener("click", remove_entry);
	by_id("acl_undo").addEventListener(
		"click",
		function()
		{
			acl_change("acl.undo", {}, "Last change undone");
		}
	);
	by_id("acl_reset").addEventListener("click", reset_children);
	by_id("owner_change").addEventListener("click", owner_dialog);
	acl_inherit.addEventListener("change", toggle_inheritance);
}

/* DRAG AND DROP: FILES FROM EXPLORER, ACCOUNTS FROM THE LIST */

function
	drag_types(event)
{
	return (Array.prototype.slice.call(event.dataTransfer.types || []));
}

function
	drag_highlight(target)
{
	drop_zone.classList.toggle("drag_over", target === drop_zone);
	acl_list.classList.toggle("drag_over", target === acl_list);
}

function
	drop_start()
{
	document.addEventListener(
		"dragover",
		function(event)
		{
			const	types = drag_types(event);
			const	files = types.indexOf("Files") >= 0;
			const	account = types.indexOf(drag_type) >= 0;

			if (!files && !account)
				return ;

			/* WITHOUT THIS WEBVIEW2 WOULD OPEN THE DROPPED FILE AS A PAGE */
			event.preventDefault();
			event.dataTransfer.dropEffect = files ? "copy" : "link";
			if (files)
				drag_highlight(event.target.closest(".drop_zone") || (acl ? acl_list : drop_zone));
			else
				drag_highlight(acl && event.target.closest("#acl_view") ? acl_list : null);
		}
	);
	document.addEventListener(
		"dragleave",
		function(event)
		{
			if (!event.relatedTarget)
				drag_highlight(null);
		}
	);
	document.addEventListener(
		"drop",
		function(event)
		{
			const	sid = event.dataTransfer.getData(drag_type);

			event.preventDefault();
			drag_highlight(null);
			if (event.dataTransfer.files && event.dataTransfer.files.length > 0)
			{
				if (
					!window.chrome ||
					!window.chrome.webview ||
					!window.chrome.webview.postMessageWithAdditionalObjects
				)
				{
					message_box("Drag and Drop", "This WebView2 runtime is too old to tell where a dropped file is. Update Microsoft Edge WebView2, or use File… / Folder….", "warning");
					return ;
				}
				window.chrome.webview.postMessageWithAdditionalObjects("usrmngr:drop", event.dataTransfer.files);
				return ;
			}
			if (sid && acl && event.target.closest("#acl_view"))
				entry_dialog(null, sid);
		}
	);
	window.webview.on(
		"dropped",
		function(paths)
		{
			if (!paths || !paths.length)
			{
				message_box("Drag and Drop", "Windows did not give the path of the dropped item. Try File… / Folder… instead.", "warning");
				return ;
			}
			if (dialog_drop)
			{
				dialog_drop(paths[0]);
				return ;
			}
			select_tab("tab_permissions");
			open_path(paths[0]);
		}
	);
}

/* SHARES */

function
	access_text(share)
{
	return (share.access.map(
		function(item)
		{
			return ((item.type === "deny" ? "Deny " : "") + item.account.name + ": " + share_rights_names[item.rights]);
		}
	).join(", "));
}

function
	find_share(name)
{
	return (shares.find(
		function(share)
		{
			return (share.name === name);
		}
	) || null);
}

async function
	load_shares()
{
	const	res = await call("shares.list");

	if (!res.ok)
	{
		say(res.error, true);
		return ;
	}
	shares = res.data || [];
	render_shares();
}

function
	render_shares()
{
	clear(shares_body);
	if (!shares.length)
	{
		const	row = make("tr", "empty_row");
		const	cell = make("td", "", "No folders are shared yet.");

		cell.colSpan = 5;
		row.appendChild(cell);
		shares_body.appendChild(row);
	}
	shares.forEach(
		function(share)
		{
			const	row = make("tr");
			const	name_cell = make("td");

			name_cell.appendChild(make("span", "object_icon icon_folder"));
			name_cell.appendChild(document.createTextNode(share.name));
			row.appendChild(name_cell);
			row.appendChild(make("td", "", share.path));
			row.appendChild(make("td", "", access_text(share)));
			row.appendChild(make("td", "", share.encrypted ? "Yes" : "No"));
			row.appendChild(make("td", "", share.connected));
			if (selected_share === share.name)
				row.classList.add("highlighted");

			row.addEventListener(
				"click",
				function()
				{
					selected_share = share.name;
					render_shares();
				}
			);
			row.addEventListener(
				"dblclick",
				function()
				{
					access_dialog(share);
				}
			);
			shares_body.appendChild(row);
		}
	);
	update_share_buttons();
}

function
	update_share_buttons()
{
	const	share = find_share(selected_share);

	by_id("share_access").disabled = !share;
	by_id("share_encrypt").disabled = !share;
	by_id("share_encrypt").textContent = (share && share.encrypted) ? "Stop encrypting" : "Encrypt";
	by_id("share_folder").disabled = !share;
	by_id("share_delete").disabled = !share;
}

/* SELECTS THE TEXT OF A NODE AND COPIES IT: THE CLIPBOARD API NEEDS HTTPS */
function
	copy_text(node)
{
	const	doc = node.ownerDocument; /* THE PAGE, OR A DIALOG'S WINDOW */
	const	range = doc.createRange();
	const	selection = doc.defaultView.getSelection();

	range.selectNodeContents(node);
	selection.removeAllRanges();
	selection.addRange(range);
	doc.execCommand("copy");
	selection.removeAllRanges();
	say("Copied");
}

/* HOW THE OTHER PC CONNECTS, THE SAME LINES THE OLD .bat PRINTED */
function
	connect_info(share_name, sid)
{
	const	account = find_account(sid);
	const	user = account ? account.name : "USER";
	const	computer = accounts ? accounts.computer : "PC";
	const	lines = [
		"\\\\" + computer + "\\" + share_name,
		"cmdkey /add:" + computer + " /user:" + computer + "\\" + user + " /pass",
		"net use Z: \\\\" + computer + "\\" + share_name + " /persistent:yes"
	];

	return (dialog(
		"Shared",
		function(body)
		{
			body.appendChild(make("p", "", "The folder is shared as:"));
			lines.forEach(
				function(line, index)
				{
					const	row = make("div", "form_row");
					const	code = make("div", "code_line", line);
					const	button = make("button", "", "Copy");

					code.style.flex = "1";
					button.type = "button";
					button.addEventListener(
						"click",
						function()
						{
							copy_text(code);
						}
					);
					row.appendChild(code);
					row.appendChild(button);
					body.appendChild(row);
					if (index === 0)
						body.appendChild(make("p", "", "On the other PC, in Command Prompt (it asks for the password):"));
				}
			);
			body.appendChild(make("p", "hint", "If the other PC cannot reach it, check that File and Printer Sharing is allowed in the firewall."));
		},
		[{ text: "OK", value: true, is_default: true }]
	));
}

async function
	share_dialog(start_path)
{
	var		path;
	var		name;
	var		account;
	var		rights;
	var		encrypt;
	var		ntfs;
	var		name_touched = false;
	var		created = null;

	function
		suggest_name()
	{
		const	parts = path.value.replace(/[\\\/]+$/, "").split(/[\\\/]/);
		const	leaf = (parts[parts.length - 1] || "Share").replace(/[^\w\-.]/g, "");

		if (!name_touched)
			name.value = (leaf || "Share") + "$";
	}

	await dialog(
		"Share a Folder",
		function(body)
		{
			const	grid = make("div", "form_grid");
			const	folder_row = make("div", "form_row");
			const	browse_button = make("button", "", "Browse…");
			const	others = accounts.users.filter(
				function(user)
				{
					return (!user.builtin && !user.me);
				}
			);
			const	first_user = others.find(
				function(user)
				{
					return (user.enabled);
				}
			) || others[0];

			path = text_input("dlg_share_path", start_path || "");
			browse_button.type = "button";
			browse_button.addEventListener(
				"click",
				async function()
				{
					const	picked = await browse("folder");

					if (picked)
					{
						path.value = picked;
						suggest_name();
					}
				}
			);
			folder_row.id = "dlg_share_path_row";
			folder_row.appendChild(path);
			folder_row.appendChild(browse_button);
			grid.appendChild(make("label", "", "Folder:"));
			grid.appendChild(folder_row);
			name = field(grid, "Share name:", text_input("dlg_share_name", ""));
			account = field(grid, "Who can connect:", select_input("dlg_share_account", account_options(["user", "group"]), first_user ? first_user.sid : ""));
			rights = field(grid, "Share permission:", select_input("dlg_share_rights", [
				{ value: "full", text: "Full Control" },
				{ value: "change", text: "Change" },
				{ value: "read", text: "Read" }
			], "full"));
			body.appendChild(grid);
			encrypt = check_input(body, "dlg_share_encrypt", "Encrypt the connection (SMB 3)", true);
			ntfs = check_input(body, "dlg_share_ntfs", "Also give this account Modify permission on the folder", true);
			body.appendChild(make("p", "hint", "A $ at the end of the name hides the share from network browsing. Drop a folder here to fill in the path."));
			path.addEventListener("input", suggest_name);
			name.addEventListener(
				"input",
				function()
				{
					name_touched = true;
				}
			);
			dialog_drop = function(dropped)
			{
				path.value = dropped;
				suggest_name();
			};
			if (start_path)
				suggest_name();
		},
		[
			{ text: "Share", value: true, is_default: true },
			{ text: "Cancel", value: false }
		],
		async function(value)
		{
			var		res;

			if (!value)
				return (true);

			res = await run("shares.create", {
				path: path.value.trim(),
				name: name.value.trim(),
				sid: account.value,
				rights: rights.value,
				encrypt: encrypt.checked
			}, "Folder shared as " + name.value.trim());
			if (!res.ok)
				return (false);

			if (ntfs.checked)
			{
				await run("acl.save", {
					path: path.value.trim(),
					index: -1,
					sid: account.value,
					type: "allow",
					rights: "modify",
					applies: "all"
				});
			}
			created = { name: name.value.trim(), sid: account.value };
			return (true);
		}
	);
	dialog_drop = null;
	if (created)
	{
		selected_share = created.name;
		await load_shares();
		await connect_info(created.name, created.sid);
	}
}

/* WHO CAN CONNECT TO ONE SHARE */
async function
	access_dialog(share)
{
	var		table_body;
	var		add_account;
	var		add_rights;

	async function
		change(sid, rights)
	{
		const	res = await run("shares.access", { name: share.name, sid: sid, rights: rights }, "Share access changed");

		if (res.ok)
		{
			await load_shares();
			share = find_share(share.name) || share;
			fill();
		}
	}

	function
		fill()
	{
		clear(table_body);
		share.access.forEach(
			function(item)
			{
				const	row = make("tr");
				const	name_cell = make("td");
				const	rights_cell = make("td");
				const	remove_cell = make("td");
				const	select = select_input("", [
					{ value: "full", text: "Full Control" },
					{ value: "change", text: "Change" },
					{ value: "read", text: "Read" }
				], item.rights);
				const	remove = make("button", "", "Remove");

				name_cell.appendChild(icon(item.account.kind));
				name_cell.appendChild(document.createTextNode(account_label(item.account)));
				select.addEventListener(
					"change",
					function()
					{
						change(item.account.sid, select.value);
					}
				);
				remove.type = "button";
				remove.addEventListener(
					"click",
					function()
					{
						change(item.account.sid, null);
					}
				);
				rights_cell.appendChild(select);
				remove_cell.appendChild(remove);
				row.appendChild(name_cell);
				row.appendChild(rights_cell);
				row.appendChild(remove_cell);
				table_body.appendChild(row);
			}
		);
	}

	await dialog(
		"Access to " + share.name,
		function(body)
		{
			const	table = make("table", "list_table access_table");
			const	head = make("thead");
			const	head_row = make("tr");
			const	add_row = make("div", "form_row");
			const	add_button = make("button", "", "Add");

			["Name", "Permission", ""].forEach(
				function(text)
				{
					head_row.appendChild(make("th", "", text));
				}
			);
			head.appendChild(head_row);
			table.appendChild(head);
			table_body = make("tbody");
			table.appendChild(table_body);
			body.appendChild(table);
			add_account = select_input("dlg_add_account", account_options(["user", "group"]), "");
			add_rights = select_input("dlg_add_rights", [
				{ value: "full", text: "Full Control" },
				{ value: "change", text: "Change" },
				{ value: "read", text: "Read" }
			], "full");
			add_button.type = "button";
			add_button.addEventListener(
				"click",
				function()
				{
					change(add_account.value, add_rights.value);
				}
			);
			add_account.style.flex = "1";
			add_row.appendChild(add_account);
			add_row.appendChild(add_rights);
			add_row.appendChild(add_button);
			body.appendChild(add_row);
			body.appendChild(make("p", "hint", "Changes apply right away. The folder's own permissions are on the Permissions tab."));
			fill();
		},
		[{ text: "Close", value: true, is_default: true }]
	);
}

async function
	toggle_encrypt()
{
	const	share = find_share(selected_share);

	if (!share)
		return ;

	await run("shares.encrypt", { name: share.name, on: !share.encrypted }, share.encrypted ? "Encryption turned off" : "Encryption turned on");
	await load_shares();
}

async function
	delete_share()
{
	const	share = find_share(selected_share);

	if (
		!share ||
		!await confirm_box("Stop Sharing", "Stop sharing \"" + share.name + "\"?\n\nThe folder and its files stay. " + (share.connected ? share.connected + " connected user(s) will lose access." : ""), "Stop sharing")
	)
		return ;

	if ((await run("shares.delete", { name: share.name }, "Stopped sharing " + share.name)).ok)
	{
		selected_share = null;
		await load_shares();
	}
}

function
	shares_start()
{
	by_id("share_new").addEventListener(
		"click",
		function()
		{
			share_dialog("");
		}
	);
	by_id("share_access").addEventListener(
		"click",
		function()
		{
			const	share = find_share(selected_share);

			if (share)
				access_dialog(share);
		}
	);
	by_id("share_encrypt").addEventListener("click", toggle_encrypt);
	by_id("share_folder").addEventListener(
		"click",
		function()
		{
			const	share = find_share(selected_share);

			if (!share)
				return ;

			select_tab("tab_permissions");
			open_path(share.path);
		}
	);
	by_id("share_delete").addEventListener("click", delete_share);
	by_id("shares_refresh").addEventListener("click", load_shares);
}

/* NO BROWSER MENU ON RIGHT CLICK; TEXT FIELDS KEEP THEIR CUT, COPY, PASTE */

function
	context_menu_start()
{
	document.addEventListener("contextmenu", block_menu);
}

/* THE PAGE AND EVERY DIALOG'S WINDOW USE THE SAME ONE */
function
	block_menu(event)
{
	if (!event.target.closest("input, textarea, .code_line"))
		event.preventDefault();
}

/* KEYBOARD: F5 REFRESHES, DELETE REMOVES, ENTER OPENS (OUTSIDE DIALOGS) */

function
	keys_start()
{
	document.addEventListener(
		"keydown",
		function(event)
		{
			const	tab = current_tab();
			const	typing = event.target.tagName === "INPUT" || event.target.tagName === "SELECT";

			if (!modal_layer.hidden || popup_count > 0)
				return ;

			if (event.key === "F5")
			{
				event.preventDefault();
				if (tab === "tab_users")
					load_accounts();
				else if (tab === "tab_shares")
					load_shares();
				else if (acl)
					open_path(acl.path);

				return ;
			}
			if (typing)
				return ;

			if (event.key === "Delete")
			{
				if (tab === "tab_users")
					delete_user();
				else if (tab === "tab_permissions")
					remove_entry();
				else
					delete_share();
			}
			else if (event.key === "Enter" && tab === "tab_users")
			{
				if (find_user(selected_user))
					user_dialog(find_user(selected_user));
			}
		}
	);
}

async function
	main()
{
	window_start();
	tabs_start();
	users_start();
	permissions_start();
	shares_start();
	drop_start();
	keys_start();
	context_menu_start();
	popups_start();
	render_acl();
	apply_state(await usrmngr.state());
	await load_accounts();
	if (state.updated && !status_text.textContent)
		say("Updated to " + state.updated);
	if (!status_text.textContent)
		say("Ready");
}

main();
