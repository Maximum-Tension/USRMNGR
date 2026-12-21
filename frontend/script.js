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
# : License - MIT       :: Update - 2026/12/16 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

/*
** THE PAGE: FIVE TABS OVER ONE BRIDGE. usrmngr.call(COMMAND, ARGS) RUNS A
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

/* THE NAMES OF RIGHTS AND OF WHERE THEY APPLY: KEYS OF lang.js, FOR lang_text() */
const	rights_names = {
	full: 340,
	modify: 341,
	read_execute: 342,
	list: 343,
	read: 344,
	write: 345,
	read_write: 346,
	special: 347
};

const	applies_names = {
	all: 350,
	this: 351,
	this_subfolders: 352,
	this_files: 353,
	children: 354,
	subfolders: 355,
	files: 356
};

const	share_rights_names = {
	full: 511,
	change: 512,
	read: 513,
	special: 328
};

var		state = { worker: "none", error: "", glass: false, alpha: false, classic: false, popups: false, drop: true, me: "" };
var		accounts = null;
var		selected_user = null;
var		acl = null;
var		selected_entry = null;
var		shares = [];
var		selected_share = null;
var		dialog_drop = null;
var		last_title_down = 0;
var		update_answer = null; /* WHAT "Check for updates" FOUND LAST */
var		popup_count = 0; /* DIALOGS OPEN IN WINDOWS OF THEIR OWN */
var		popup_serial = 0;
var		popup_waits = {}; /* NAME -> RESOLVE, UNTIL main.c SAYS IT IS READY */
var		popup_closers = {}; /* NAME -> CLOSE THE DIALOG (ALT+F4 ON IT) */
var		log_notice_error = ""; /* WHY THE SECURITY LOG COULD NOT BE READ */
var		log_job_timer = 0;
var		log_job_was_running = false;
var		no_flex = false; /* IE 9 AND OLDER: SEE old_engine_start() */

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

/*
** A CLASS ON OR OFF BY ITS NAME. IT WORKS ON className ITSELF: IE 7 AND
** OLDER HAVE NO classList OF THEIR OWN
*/
function
	set_class(node, name, on)
{
	const	others = (" " + node.className + " ").replace(" " + name + " ", " ");
	var		value = others.replace(/^\s+|\s+$/g, "");

	if (on)
		value = value ? value + " " + name : name;
	node.className = value;
}

/*
** HIDES OR SHOWS AN ELEMENT. IE 6 MATCHES NO [hidden] IN CSS, AND IE 7 AND
** 8 DO NOT ALWAYS DRAW IT AGAIN WHEN IT CHANGES: THE is_hidden CLASS DOES IT
** THERE (classic.css)
*/
function
	set_hidden(node, flag)
{
	node.hidden = !!flag;
	set_class(node, "is_hidden", !!flag);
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
		return (lang_text(32));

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
	if (res && res.error)
		res.error = message_text(res.error);
	if (res && res.worker && res.worker !== state.worker)
	{
		state.worker = res.worker;
		show_mode();
	}
	return (res);
}

/*
** A COMMAND WHOSE ERROR GETS A MESSAGE BOX. ONE THAT TAKES LONGER THAN
** HALF A SECOND SAYS SO (busy_text, OR "WORKING…") WITH A BUSY CURSOR: A
** FOLDER'S PERMISSIONS GO DOWN TO EVERY FILE IN IT, WHICH TAKES MINUTES ON
** A BIG ONE.
*/
async function
	run(command, args, done_text, busy_text)
{
	const	timer = setTimeout(
		function()
		{
			say(busy_text || lang_text(46));
			html.classList.add("busy");
		},
		500
	);
	var		res;

	try
	{
		res = await call(command, args);
	}
	finally
	{
		clearTimeout(timer);
		html.classList.remove("busy");
	}
	if (!res.ok)
	{
		say(res.error, true);
		await message_box(lang_text(0), res.error, "error");
	}
	else if (done_text)
		say(done_text);

	return (res);
}

/* LANGUAGE (lang.js) */

/* A TEXT OF lang.js BY ITS NUMBER, WITH {0}, {1}... FILLED IN */
function
	lang_text(key)
{
	const	values = Array.prototype.slice.call(arguments, 1);
	var		found = (lang_table[lang] || lang_table.en)[key];

	if (typeof(found) !== "string")
		found = lang_table.en[key];
	if (typeof(found) !== "string")
		return ("#" + key);

	return (found.replace(
		/\{(\d+)\}/g,
		function(all, index)
		{
			if (index >= values.length)
				return (all);

			return (String(values[index]));
		}
	));
}

/* ONE ENTRY OF lang_messages AGAINST A TEXT; {0} MATCHES ANYTHING */
function
	message_match(table, message)
{
	var		key;
	var		pattern;
	var		found;

	if (typeof(table[message]) === "string")
		return (table[message]);

	for (key in table)
	{
		if (key.indexOf("{0}") < 0)
			continue ;

		pattern = new RegExp("^" + key.replace(/[.*+?^$()|[\]\\]/g, "\\$&").replace("{0}", "(.*)") + "$");
		found = pattern.exec(message);
		if (found)
			return (table[key].replace("{0}", found[1]));
	}
	return (null);
}

/*
** WHAT main.c OR THE HELPER SAID, IN THE PAGE'S LANGUAGE: THE WHOLE TEXT, OR
** THE PART BEFORE ": " (WINDOWS' OWN MESSAGE AFTER IT IS ALREADY IN ITS
** LANGUAGE). UNKNOWN TEXTS STAY AS THEY ARE.
*/
function
	message_text(message)
{
	const	table = lang_messages[lang];
	var		split;
	var		head;

	if (!table || !message)
		return (message);

	head = message_match(table, message);
	if (head !== null)
		return (head);

	split = message.indexOf(": ");
	if (split < 0)
		return (message);

	head = message_match(table, message.slice(0, split));
	if (head === null)
		return (message);

	return (head + message.slice(split));
}

/* THE SETTING, OR WINDOWS' LANGUAGE WHEN IT IS "AUTOMATIC" */
function
	choose_lang()
{
	var		wanted = "en";

	if (state.settings)
		wanted = state.settings.language || state.settings.windows || "en";
	if (!lang_table[wanted] || wanted === lang)
		return ;

	lang = wanted;
	apply_lang();
}

/* EVERY TEXT OF THE PAGE AGAIN: THE MARKED ONES, THEN WHAT THE SCRIPT WROTE */
function
	apply_lang()
{
	html.lang = lang;
	document.title = lang_text(0);
	document.querySelectorAll("[data-lang]").forEach(
		function(node)
		{
			node.textContent = lang_text(Number(node.dataset.lang));
		}
	);
	document.querySelectorAll("[data-lang-aria]").forEach(
		function(node)
		{
			node.setAttribute("aria-label", lang_text(Number(node.dataset.langAria)));
		}
	);
	document.querySelectorAll("[data-lang-placeholder]").forEach(
		function(node)
		{
			node.placeholder = lang_text(Number(node.dataset.langPlaceholder));
		}
	);
	document.querySelectorAll("[data-lang-title]").forEach(
		function(node)
		{
			node.title = lang_text(Number(node.dataset.langTitle));
		}
	);
	max_button.title = html.dataset.maximized === "1" ? lang_text(10) : lang_text(8);
	if (accounts)
	{
		title_text.textContent = lang_text(28, accounts.computer);
		render_users();
		render_account_list();
	}
	render_acl();
	render_shares();
	render_printers();
	render_sessions();
	render_servers();
	render_mail();
	render_logs();
	render_computer(false);
	render_smb1();
	show_mode();
	show_settings();
}

/* RADIO BUTTONS: 7.css DRAWS ONE ONLY WITH ITS LABEL RIGHT AFTER IT */
function
	radio_input(parent, name, id, text, checked)
{
	const	row = make("div", "check_row");
	const	input = make("input");
	const	label = make("label", "", text);

	input.type = "radio";
	input.name = name;
	input.id = id;
	input.checked = !!checked;
	label.htmlFor = id;
	row.appendChild(input);
	row.appendChild(label);
	parent.appendChild(row);
	return (input);
}

/* "2 h 5 min", "12 min", "40 s" */
function
	duration_text(seconds)
{
	const	hours = Math.floor(seconds / 3600);
	const	minutes = Math.floor((seconds % 3600) / 60);

	if (hours > 0)
		return (lang_text(919, hours, minutes));

	if (minutes > 0)
		return (lang_text(920, minutes));

	return (lang_text(921, seconds));
}

/* "\\HOST" OR "\\HOST\SHARE" -> "HOST" */
function
	host_of(text)
{
	return (String(text || "").replace(/^\\+/, "").split("\\")[0]);
}

/* A LOCAL USER WITH ADMINISTRATOR RIGHTS, BY NAME (FROM THE USERS TAB) */
function
	is_admin_name(name)
{
	if (!accounts || !name)
		return (false);

	return (accounts.users.some(
		function(user)
		{
			return (user.admin && user.name.toLowerCase() === String(name).toLowerCase());
		}
	));
}

/* A ROW THAT HIGHLIGHTS WHEN CLICKED, LIKE THE OTHER LISTS */
function
	list_row(body, cells, is_selected, on_click, on_double)
{
	const	row = make("tr");

	cells.forEach(
		function(cell)
		{
			if (typeof(cell) === "string" || typeof(cell) === "number")
				row.appendChild(make("td", "", String(cell)));
			else
				row.appendChild(cell);
		}
	);
	if (is_selected)
		row.classList.add("highlighted");

	row.addEventListener("click", on_click);
	if (on_double)
		row.addEventListener("dblclick", on_double);

	body.appendChild(row);
	return (row);
}

function
	empty_row(body, columns, key)
{
	const	row = make("tr", "empty_row");
	const	cell = make("td", "", lang_text(key));

	cell.colSpan = columns;
	row.appendChild(cell);
	body.appendChild(row);
}

/* PRINTERS */

var		printers = [];
var		printer_fixes = null;
var		printer_x64 = true;
var		selected_printer = null;

function
	find_printer(name)
{
	return (printers.find(
		function(printer)
		{
			return (printer.name === name);
		}
	) || null);
}

/* THE STATUS BITS OF WINDOWS' PRINTER_STATUS_*, THE ONES PEOPLE MEET */
function
	printer_status(printer)
{
	const	status = printer.status || 0;

	if (printer.connection)
		return ("");

	if (printer.offline || (status & 0x80))
		return (lang_text(864));

	if (status & 0x8)
		return (lang_text(862));

	if (status & 0x10)
		return (lang_text(863));

	if (status & 0x2)
		return (lang_text(861));

	if (status & 0x1)
		return (lang_text(860));

	if (status & 0x400)
		return (lang_text(866));

	if (status & 0x20000)
		return (lang_text(865));

	return (lang_text(17));
}

async function
	load_printers()
{
	const	res = await call("here.printers.list");

	if (!res.ok)
	{
		say(res.error, true);
		return ;
	}
	printers = res.data.printers || [];
	printer_fixes = res.data.fixes || null;
	printer_x64 = !!res.data.x64;
	render_printers();
}

function
	render_printers()
{
	const	body = by_id("printers_body");

	clear(body);
	if (!printers.length)
		empty_row(body, 7, 812);

	printers.forEach(
		function(printer)
		{
			const	name_cell = make("td");

			name_cell.appendChild(make("span", "object_icon icon_printer"));
			name_cell.appendChild(document.createTextNode(printer.name + (printer.default ? " ✓" : "")));
			list_row(
				body,
				[
					name_cell,
					printer.connection ? lang_text(867, host_of(printer.server)) : lang_text(868),
					printer.driver || "",
					printer.port || "",
					printer.shared ? printer.share : "",
					printer_status(printer),
					printer.connection ? "" : String(printer.jobs)
				],
				selected_printer === printer.name,
				function()
				{
					selected_printer = printer.name;
					render_printers();
				},
				function()
				{
					printer_window("queue");
				}
			);
		}
	);
	update_printer_buttons();
}

function
	update_printer_buttons()
{
	const	printer = find_printer(selected_printer);

	by_id("printer_share").disabled = !printer || printer.connection;
	by_id("printer_remove").disabled = !printer;
	by_id("printer_default").disabled = !printer || printer.default;
	by_id("printer_test").disabled = !printer;
	by_id("printer_queue").disabled = !printer;
}

async function
	printer_window(what)
{
	const	printer = find_printer(selected_printer);

	if (printer || what === "add")
		await run("here.printers.window", { what: what, name: printer ? printer.name : "" });
}

async function
	share_printer_dialog()
{
	const	printer = find_printer(selected_printer);
	var		name;
	var		answer;

	if (!printer || printer.connection)
		return ;

	answer = await dialog(
		lang_text(813, printer.name),
		function(body)
		{
			const	grid = make("div", "form_grid");

			body.appendChild(grid);
			name = field(grid, lang_text(525), text_input("dlg_printer_share", printer.share || printer.name.replace(/[\\\/,!]/g, "").slice(0, 80)));
			body.appendChild(make("p", "hint", lang_text(814)));
		},
		[
			{ text: lang_text(521), value: "share", is_default: true },
			{ text: lang_text(504), value: "stop" },
			{ text: lang_text(13), value: null }
		],
		async function(value)
		{
			if (value === "share" && !name.value.trim())
				return (false);

			return ((await run("printers.share", { name: printer.name, share: value === "share" ? name.value.trim() : "" }, value === "share" ? lang_text(815, name.value.trim()) : lang_text(816, printer.name))).ok);
		}
	);
	if (answer)
		await load_printers();
}

async function
	remove_printer()
{
	const	printer = find_printer(selected_printer);
	var		res;

	if (!printer || !await confirm_box(lang_text(817), lang_text(818, printer.name), lang_text(34)))
		return ;

	if (printer.connection)
		res = await run("here.printers.disconnect", { name: printer.name }, lang_text(819, printer.name));
	else
		res = await run("printers.delete", { name: printer.name }, lang_text(819, printer.name));
	if (res.ok)
	{
		selected_printer = null;
		await load_printers();
	}
}

async function
	default_printer()
{
	const	printer = find_printer(selected_printer);

	if (printer && (await run("here.printers.default", { name: printer.name }, lang_text(820, printer.name))).ok)
		await load_printers();
}

/* "Windows 7", "Windows 10" ... FROM 601, 1000 AND THE BUILD */
function
	windows_name(version, build)
{
	const	names = { 601: "7", 602: "8", 603: "8.1" };

	if (version >= 1000)
		return ("Windows " + (build >= 22000 ? "11" : "10"));

	return ("Windows " + (names[version] || String(version / 100)));
}

/* THE HOST SIDE: WHAT WINDOWS 11 TURNED OFF FOR OLDER CLIENTS, BACK ON */
async function
	fixes_dialog()
{
	const	fixes = printer_fixes || {};
	const	boxes = {};
	var		answer;

	answer = await dialog(
		lang_text(821),
		function(body)
		{
			const	list = make("div", "fix_list");

			body.appendChild(make("p", "", lang_text(822)));
			body.appendChild(make("p", "hint", lang_text(823, windows_name(fixes.version || 0, fixes.build || 0), fixes.build || "?")));
			body.appendChild(list);
			[
				["remote_rpc", 824, 825],
				["named_pipes", 826, 827],
				["privacy", 828, 829],
				["firewall", 830, 831],
				["lpd", 832, 833]
			].forEach(
				function(item)
				{
					boxes[item[0]] = check_input(list, "dlg_fix_" + item[0], lang_text(item[1]), item[0] === "lpd" ? fixes.lpd > 0 : !!fixes[item[0]]);
					list.appendChild(make("p", "hint", lang_text(item[2])));
				}
			);
		},
		[
			{ text: lang_text(834), value: true, is_default: true },
			{ text: lang_text(13), value: null }
		],
		async function()
		{
			const	args = {};
			var		res;

			Object.keys(boxes).forEach(
				function(key)
				{
					const	was = key === "lpd" ? fixes.lpd > 0 : !!fixes[key];

					if (boxes[key].checked !== was)
						args[key] = boxes[key].checked;
				}
			);
			if (!Object.keys(args).length)
				return (true);

			say(lang_text(835));
			res = await run("printers.fix", args, lang_text(836));
			if (res.ok && res.data)
				printer_fixes = res.data;

			return (res.ok);
		}
	);
	if (answer)
		await load_printers();
}

/* THE CLIENT SIDE: A HOST'S PRINTER, WITH THE HOST'S DRIVER OR THIS PC'S OWN */
async function
	connect_printer_dialog()
{
	var		remote = null;
	var		parts = {};
	var		answer;

	/* THE DRIVER OF THIS PC CLOSEST TO THE HOST'S: SAME NAME, OR MOST WORDS */
	function
		best_driver(wanted, drivers)
	{
		const	words = String(wanted || "").toLowerCase().split(/[^a-z0-9]+/).filter(Boolean);
		var		best = "";
		var		score = 0;

		drivers.forEach(
			function(driver)
			{
				const	name = driver.toLowerCase();
				var		points = 0;

				if (name === String(wanted || "").toLowerCase())
					points = 1000;
				else
					words.forEach(
						function(word)
						{
							if (name.indexOf(word) >= 0)
								points += word.length > 3 ? 3 : 1;
							else if (/[0-9]/.test(word) && word.length > 4 && name.indexOf(word.slice(0, word.length - 2)) >= 0)
								points += 4; /* THE SAME MODEL FAMILY: P1102 -> "P1100 Series" */
						}
					);
				if (points > score)
				{
					score = points;
					best = driver;
				}
			}
		);
		if (score < 6)
			return ("");

		return (best);
	}

	function
		chosen_share()
	{
		if (!remote)
			return (null);

		return (remote.printers.find(
			function(printer)
			{
				return (printer.share === parts.printer.value);
			}
		) || null);
	}

	/* THE PARTS THAT DEPEND ON THE PRINTER AND THE WAY */
	function
		refresh()
	{
		const	share = chosen_share();
		const	own_driver = !parts.how_windows.checked;

		parts.how_lpr.disabled = !remote || !remote.lpd;
		if (parts.how_lpr.disabled && parts.how_lpr.checked)
			parts.how_share.checked = true;

		parts.driver.disabled = !own_driver;
		set_hidden(parts.driver_row, !own_driver);
		parts.host_driver.textContent = share && share.driver ? lang_text(846, remote.host, share.driver) : (share ? lang_text(870) : "");
		if (share && !parts.name.dataset.typed)
			parts.name.value = lang_text(851, share.share, remote.host);
	}

	function
		fill_drivers(drivers, wanted)
	{
		clear(parts.driver);
		[""].concat(drivers.slice().sort()).forEach(
			function(driver)
			{
				const	option = make("option", "", driver || lang_text(871));

				option.value = driver;
				parts.driver.appendChild(option);
			}
		);
		parts.driver.value = best_driver(wanted, drivers);
	}

	async function
		look()
	{
		const	host = host_of(parts.host.value);
		var		res;

		if (!host)
			return ;

		parts.status.textContent = lang_text(872, host);
		parts.look.disabled = true;
		res = await call("here.printers.remote", { host: host });
		parts.look.disabled = false;
		if (!res.ok)
		{
			remote = null;
			parts.status.textContent = res.error;
			clear(parts.printer);
			refresh();
			return ;
		}
		remote = res.data;
		clear(parts.printer);
		remote.printers.forEach(
			function(printer)
			{
				const	option = make("option", "", printer.share + (printer.driver ? " (" + printer.driver + ")" : ""));

				option.value = printer.share;
				parts.printer.appendChild(option);
			}
		);
		if (!remote.printers.length)
			parts.status.textContent = lang_text(873, remote.host);
		else
			parts.status.textContent = lang_text(874, remote.host, remote.printers.length) + (remote.lpd ? " " + lang_text(875) : "");
		fill_drivers(remote.drivers || [], remote.printers.length ? remote.printers[0].driver : "");
		refresh();
	}

	async function
		install_driver()
	{
		const	share = chosen_share();
		const	installed = await driver_dialog(share ? share.driver : "");

		if (installed)
			await look();
	}

	function
		search_driver()
	{
		const	share = chosen_share();
		const	fixes = printer_fixes || {};
		const	driver = (share && share.driver) || parts.printer.value || "";

		if (driver)
			window.webview.send("app:search:" + driver + " driver " + windows_name(fixes.version || 0, fixes.build || 0) + (printer_x64 ? " 64-bit" : " 32-bit"));
	}

	answer = await dialog(
		lang_text(880),
		function(body)
		{
			const	grid = make("div", "form_grid");
			const	host_row = make("div", "field_with_button");
			const	choices = make("div", "choice_list");
			const	buttons = make("div", "driver_buttons");
			const	driver_grid = make("div", "form_grid");
			const	login = make("div", "form_grid");

			body.appendChild(grid);
			parts.host = text_input("dlg_printer_host", "");
			parts.host.placeholder = "\\\\HOST";
			parts.host.setAttribute("data-own-enter", ""); /* ENTER LOOKS IT UP */
			parts.look = make("button", "", lang_text(881));
			parts.look.type = "button";
			host_row.id = "dlg_printer_host_row";
			host_row.appendChild(parts.host);
			host_row.appendChild(parts.look);
			grid.appendChild(make("label", "", lang_text(902) + ":"));
			grid.appendChild(host_row);
			parts.printer = field(grid, lang_text(837), select_input("dlg_printer_share", [], ""));
			parts.status = make("p", "hint", lang_text(876));
			body.appendChild(parts.status);
			body.appendChild(make("p", "pane_title", lang_text(838)));
			body.appendChild(choices);
			parts.how_windows = radio_input(choices, "dlg_how", "dlg_how_windows", lang_text(839), false);
			choices.appendChild(make("p", "hint", lang_text(840)));
			parts.how_share = radio_input(choices, "dlg_how", "dlg_how_share", lang_text(841), true);
			choices.appendChild(make("p", "hint", lang_text(842)));
			parts.how_lpr = radio_input(choices, "dlg_how", "dlg_how_lpr", lang_text(843), false);
			choices.appendChild(make("p", "hint", lang_text(844)));
			parts.driver_row = make("div");
			parts.driver_row.appendChild(driver_grid);
			parts.driver = field(driver_grid, lang_text(845), select_input("dlg_printer_driver", [], ""));
			parts.host_driver = make("p", "hint", "");
			parts.driver_row.appendChild(parts.host_driver);
			[[847, install_driver], [848, search_driver], [849, function() { printer_window("add"); }]].forEach(
				function(pair)
				{
					const	button = make("button", "", lang_text(pair[0]));

					button.type = "button";
					button.addEventListener("click", pair[1]);
					buttons.appendChild(button);
				}
			);
			parts.driver_row.appendChild(buttons);
			body.appendChild(parts.driver_row);
			body.appendChild(login);
			parts.name = field(login, lang_text(850), text_input("dlg_printer_name", ""));
			parts.user = field(login, lang_text(964), text_input("dlg_printer_user", ""));
			parts.password = field(login, lang_text(205), text_input("dlg_printer_password", "", "password"));
			body.appendChild(make("p", "hint", lang_text(852)));
			parts.look.addEventListener("click", look);
			parts.host.addEventListener(
				"keydown",
				function(event)
				{
					if (event.key !== "Enter")
						return ;

					event.preventDefault();
					event.stopPropagation();
					look();
				}
			);
			parts.name.addEventListener(
				"input",
				function()
				{
					parts.name.dataset.typed = "1";
				}
			);
			[parts.printer, parts.how_windows, parts.how_share, parts.how_lpr].forEach(
				function(node)
				{
					node.addEventListener(
						"change",
						function()
						{
							const	share = chosen_share();

							if (node === parts.printer && share && remote)
								fill_drivers(remote.drivers || [], share.driver);
							refresh();
						}
					);
				}
			);
			fill_drivers([], "");
			refresh();
		},
		[
			{ text: lang_text(968), value: true, is_default: true },
			{ text: lang_text(13), value: null }
		],
		async function()
		{
			const	share = chosen_share();
			const	host = remote ? remote.host : "";
			var		res;

			if (!share)
			{
				await message_box(lang_text(880), lang_text(877), "warning");
				return (false);
			}
			if (!parts.how_windows.checked && !parts.driver.value)
			{
				await message_box(lang_text(880), lang_text(854), "warning");
				return (false);
			}
			if (parts.user.value.trim())
			{
				res = await run("here.credentials.add", { target: host, user: parts.user.value.trim(), password: parts.password.value });
				if (!res.ok)
					return (false);
			}
			if (parts.how_windows.checked)
				res = await run("here.printers.connect", { path: "\\\\" + host + "\\" + share.share }, lang_text(853, share.share));
			else
				res = await run(
					"printers.add",
					{
						name: parts.name.value.trim() || lang_text(851, share.share, host),
						driver: parts.driver.value,
						how: parts.how_lpr.checked ? "lpr" : "share",
						host: host,
						queue: share.share
					},
					lang_text(853, parts.name.value.trim() || share.share)
				);
			return (res.ok);
		}
	);
	if (answer)
		await load_printers();
}

/* A DRIVER FROM A FOLDER: THE .inf, AND THE MODEL NAME WRITTEN IN IT */
async function
	driver_dialog(model)
{
	var		inf;
	var		name;
	var		answer;

	answer = await dialog(
		lang_text(855),
		function(body)
		{
			const	grid = make("div", "form_grid");
			const	row = make("div", "field_with_button");
			const	browse = make("button", "", lang_text(523));

			body.appendChild(grid);
			inf = text_input("dlg_driver_inf", "");
			browse.type = "button";
			row.id = "dlg_driver_inf_row";
			row.appendChild(inf);
			row.appendChild(browse);
			grid.appendChild(make("label", "", lang_text(856)));
			grid.appendChild(row);
			name = field(grid, lang_text(857), text_input("dlg_driver_name", model || ""));
			body.appendChild(make("p", "hint", lang_text(858)));
			browse.addEventListener(
				"click",
				async function()
				{
					const	path = await usrmngr.browse("file", lang_text(856));

					if (path)
						inf.value = path;
				}
			);
		},
		[
			{ text: lang_text(859), value: true, is_default: true },
			{ text: lang_text(13), value: null }
		],
		async function()
		{
			if (!/\.inf$/i.test(inf.value.trim()) || !name.value.trim())
			{
				await message_box(lang_text(855), lang_text(878), "warning");
				return (false);
			}
			return ((await run("printers.driver", { inf: inf.value.trim(), driver: name.value.trim() }, lang_text(879, name.value.trim()))).ok);
		}
	);
	return (!!answer);
}

function
	printers_start()
{
	by_id("printer_connect").addEventListener("click", connect_printer_dialog);
	by_id("printer_share").addEventListener("click", share_printer_dialog);
	by_id("printer_remove").addEventListener("click", remove_printer);
	by_id("printer_default").addEventListener("click", default_printer);
	by_id("printer_test").addEventListener(
		"click",
		function()
		{
			printer_window("test");
		}
	);
	by_id("printer_queue").addEventListener(
		"click",
		function()
		{
			printer_window("queue");
		}
	);
	by_id("printer_fixes").addEventListener("click", fixes_dialog);
	by_id("printers_refresh").addEventListener("click", load_printers);
}

/* COMPUTERS CONNECTED TO THIS PC */

var		sessions = [];
var		open_files = [];
var		selected_session = null; /* "COMPUTER|USER" */
var		selected_file = null;

function
	session_key(session)
{
	return (session.computer + "|" + session.user);
}

async function
	load_sessions()
{
	const	res = await call("sessions.list");

	if (!res.ok)
	{
		say(res.error, true);
		sessions = [];
		open_files = [];
	}
	else
	{
		sessions = res.data.sessions || [];
		open_files = res.data.files || [];
	}
	render_sessions();
}

function
	render_sessions()
{
	const	body = by_id("sessions_body");
	const	files = by_id("files_body");
	const	session = sessions.find(
		function(item)
		{
			return (session_key(item) === selected_session);
		}
	) || null;

	clear(body);
	clear(files);
	if (!sessions.length)
		empty_row(body, 7, 916);

	sessions.forEach(
		function(item)
		{
			const	user_cell = make("td", "", item.guest ? lang_text(923) : item.user);

			if (is_admin_name(item.user))
			{
				user_cell.classList.add("admin_user");
				user_cell.title = lang_text(922);
			}
			list_row(
				body,
				[
					make("td", "", item.name || "-"),
					item.address,
					item.mac || "-",
					user_cell,
					String(item.opens),
					duration_text(item.seconds),
					duration_text(item.idle)
				],
				session_key(item) === selected_session,
				function()
				{
					selected_session = session_key(item);
					selected_file = null;
					render_sessions();
				}
			);
		}
	);
	open_files.filter(
		function(file)
		{
			return (!session || file.user.toLowerCase() === session.user.toLowerCase());
		}
	).forEach(
		function(file)
		{
			list_row(
				files,
				[file.path, file.user, file.write ? lang_text(346) : lang_text(344), String(file.locks)],
				file.id === selected_file,
				function()
				{
					selected_file = file.id;
					render_sessions();
				}
			);
		}
	);
	by_id("session_disconnect").disabled = !session;
	by_id("file_close").disabled = selected_file === null;
}

async function
	disconnect_session()
{
	const	session = sessions.find(
		function(item)
		{
			return (session_key(item) === selected_session);
		}
	);

	if (!session || !await confirm_box(lang_text(917), lang_text(918, session.name || session.address, session.user), lang_text(900)))
		return ;

	if ((await run("sessions.disconnect", { computer: session.computer, user: session.user }, lang_text(924, session.name || session.address))).ok)
	{
		selected_session = null;
		await load_sessions();
	}
}

async function
	close_open_file()
{
	const	file = open_files.find(
		function(item)
		{
			return (item.id === selected_file);
		}
	);

	if (!file || !await confirm_box(lang_text(925), lang_text(926, file.path, file.user), lang_text(901)))
		return ;

	if ((await run("files.close", { id: file.id }, lang_text(927))).ok)
	{
		selected_file = null;
		await load_sessions();
	}
}

function
	sessions_start()
{
	by_id("session_disconnect").addEventListener("click", disconnect_session);
	by_id("file_close").addEventListener("click", close_open_file);
	by_id("sessions_refresh").addEventListener("click", load_sessions);
}

/* SERVERS THIS PC IS CONNECTED TO */

var		uses = [];
var		saved_passwords = [];
var		drives_taken = []; /* "C:", ... (here.uses.list) */
var		selected_use = null;
var		selected_saved = null;

async function
	load_servers()
{
	const	res = await call("here.uses.list");

	if (!res.ok)
	{
		say(res.error, true);
		return ;
	}
	uses = res.data.uses || [];
	saved_passwords = res.data.saved || [];
	drives_taken = res.data.drives || [];
	set_hidden(by_id("servers_elevated"), !res.data.elevated);
	render_servers();
}

/* USE_OK, USE_PAUSED, USE_SESSLOST, USE_NETERR, USE_CONN, USE_RECONN */
function
	use_status(status)
{
	const	keys = [17, 860, 958, 861, 959, 959];

	return (lang_text(keys[status] || 861));
}

function
	render_servers()
{
	const	body = by_id("uses_body");
	const	saved = by_id("saved_body");
	const	use = uses.find(
		function(item)
		{
			return (item.remote === selected_use);
		}
	) || null;

	clear(body);
	clear(saved);
	if (!uses.length)
		empty_row(body, 5, 960);

	uses.forEach(
		function(item)
		{
			const	user_cell = make("td", "", item.user || lang_text(962));

			list_row(
				body,
				[item.server, item.remote, item.local || "", user_cell, use_status(item.status)],
				item.remote === selected_use,
				function()
				{
					selected_use = item.remote;
					render_servers();
				}
			);
		}
	);
	if (!saved_passwords.length)
		empty_row(saved, 2, 963);

	saved_passwords.forEach(
		function(item)
		{
			list_row(
				saved,
				[item.target, item.user],
				item.target === selected_saved,
				function()
				{
					selected_saved = item.target;
					render_servers();
				}
			);
		}
	);
	by_id("use_disconnect").disabled = !use;
	by_id("server_signout").disabled = !use && !selected_saved;
	by_id("saved_forget").disabled = !selected_saved;
}

async function
	disconnect_use()
{
	if (selected_use && (await run("here.uses.delete", { name: selected_use }, lang_text(965, selected_use))).ok)
	{
		selected_use = null;
		await load_servers();
	}
}

async function
	signout_server()
{
	const	use = uses.find(
		function(item)
		{
			return (item.remote === selected_use);
		}
	);
	const	server = use ? use.server : selected_saved;
	var		res;

	if (!server || !await confirm_box(lang_text(951), lang_text(966, server), lang_text(951)))
		return ;

	res = await run("here.server.signout", { server: server }, lang_text(967, server));
	if (res.ok)
	{
		selected_use = null;
		selected_saved = null;
		await load_servers();
	}
}

async function
	forget_saved()
{
	if (selected_saved && (await run("here.credentials.delete", { target: selected_saved }, lang_text(969, selected_saved))).ok)
	{
		selected_saved = null;
		await load_servers();
	}
}

/* CONNECTS AS SOMEONE: THE OLD CONNECTIONS TO THAT SERVER GO FIRST (main.c) */
async function
	connect_server_dialog()
{
	var		remote;
	var		user;
	var		password;
	var		drive;
	var		save;
	var		answer;

	await load_servers(); /* THE LETTERS TAKEN NOW */
	answer = await dialog(
		lang_text(970),
		function(body)
		{
			const	grid = make("div", "form_grid");
			const	letters = [{ value: "", text: lang_text(971) }];
			var		code;

			/* ONLY FREE LETTERS: A TAKEN ONE ENDS IN "ALREADY IN USE" (85) */
			for (code = 90; code >= 68; code--)
			{
				if (drives_taken.indexOf(String.fromCharCode(code) + ":") < 0)
					letters.push({ value: String.fromCharCode(code) + ":", text: String.fromCharCode(code) + ":" });
			}
			body.appendChild(grid);
			remote = field(grid, lang_text(972), text_input("dlg_server_remote", ""));
			remote.placeholder = "\\\\SERVER\\Share";
			user = field(grid, lang_text(964), text_input("dlg_server_user", ""));
			user.placeholder = "SERVER\\user";
			password = field(grid, lang_text(205), text_input("dlg_server_password", "", "password"));
			drive = field(grid, lang_text(973), select_input("dlg_server_drive", letters, ""));
			save = check_input(body, "dlg_server_save", lang_text(974), true);
			body.appendChild(make("p", "hint", lang_text(975)));
		},
		[
			{ text: lang_text(968), value: true, is_default: true },
			{ text: lang_text(13), value: null }
		],
		async function()
		{
			const	address = remote.value.trim().replace(/\//g, "\\").replace(/\\+$/, "");

			return ((await run(
				"here.uses.connect",
				{ remote: address, user: user.value.trim(), password: password.value, local: drive.value, save: save.checked },
				lang_text(976, address)
			)).ok);
		}
	);
	if (answer)
		await load_servers();
}

function
	servers_start()
{
	by_id("server_connect").addEventListener("click", connect_server_dialog);
	by_id("use_disconnect").addEventListener("click", disconnect_use);
	by_id("server_signout").addEventListener("click", signout_server);
	by_id("saved_forget").addEventListener("click", forget_saved);
	by_id("servers_refresh").addEventListener("click", load_servers);
}

/* MAIL ACCOUNTS */

var		mail_accounts = [];
var		mail_apps = {};
var		selected_mail = null;

const	mail_app_names = { outlook: 1012, wlm: 1013, thunderbird: 1014 };
const	mail_exe_names = { outlook: "Outlook", wlm: "Windows Live Mail", thunderbird: "Thunderbird" };

function
	find_mail(id)
{
	return (mail_accounts.find(
		function(account)
		{
			return (account.id === id);
		}
	) || null);
}

async function
	load_mail()
{
	const	res = await call("here.mail.list");

	if (!res.ok)
	{
		say(res.error, true);
		return ;
	}
	mail_accounts = res.data.accounts || [];
	mail_apps = res.data.apps || {};
	set_hidden(by_id("mail_elevated"), !res.data.elevated);
	/* NEW OUTLOOK: ITS ACCOUNTS ARE IN MICROSOFT'S CLOUD, NOT ON THIS PC */
	set_hidden(by_id("mail_new_outlook"), !(res.data.new_outlook && res.data.new_outlook.found));
	by_id("mail_new_outlook").textContent = lang_text(res.data.new_outlook && res.data.new_outlook.running ? 1063 : 1064);
	render_mail();
}

/* ONE LINE FOR EVERY PROGRAM THAT IS OPEN, WITH ITS CLOSE BUTTON */
function
	render_mail_running()
{
	const	bar = by_id("mail_running");
	var		any = false;

	clear(bar);
	Object.keys(mail_app_names).forEach(
		function(app)
		{
			const	button = make("button", "", lang_text(1016, lang_text(mail_app_names[app])));

			if (!mail_apps[app] || !mail_apps[app].running)
				return ;

			any = true;
			button.type = "button";
			button.addEventListener(
				"click",
				function()
				{
					close_mail_app(app);
				}
			);
			bar.appendChild(make("p", "", lang_text(1015, lang_text(mail_app_names[app]))));
			bar.appendChild(button);
		}
	);
	set_hidden(bar, !any);
}

function
	render_mail()
{
	const	body = by_id("mail_body");

	clear(body);
	if (!mail_accounts.length)
		empty_row(body, 6, 1011);

	mail_accounts.forEach(
		function(account)
		{
			const	program = make("td", "", lang_text(mail_app_names[account.app]));

			if (account.profile)
				program.appendChild(make("span", "log_source", " (" + account.profile + ")"));
			list_row(
				body,
				[
					program,
					account.name || account.email,
					account.email,
					account.kind === "exchange" ? lang_text(1060) : account.kind.toUpperCase(),
					account.kind === "exchange" ? lang_text(1061) : account.in_server + ":" + account.in_port,
					account.out_server ? account.out_server + ":" + account.out_port : ""
				],
				selected_mail === account.id,
				function()
				{
					selected_mail = account.id;
					render_mail();
				},
				function()
				{
					edit_mail(account);
				}
			);
		}
	);
	render_mail_running();
	update_mail_buttons();
}

function
	update_mail_buttons()
{
	const	account = find_mail(selected_mail);

	by_id("mail_edit").disabled = !account || account.kind === "exchange";
	by_id("mail_remove").disabled = !account || account.app === "outlook";
	by_id("mail_open").disabled = !account;
}

/* ASKS THE PROGRAM TO CLOSE (AS ITS X BUTTON) AND WAITS FOR IT */
async function
	close_mail_app(app)
{
	const	name = lang_text(mail_app_names[app]);
	var		res;

	say(lang_text(1059, name));
	res = await call("here.mail.close", { app: app });
	if (res.ok && !res.data.running)
		say(lang_text(1017, name));
	else
		await message_box(name, lang_text(1018, name), "warning");
	await load_mail();
	return (res.ok && !res.data.running);
}

/* THE PROGRAM IS OPEN: OFFER TO CLOSE IT. FALSE = IT STAYS OPEN */
async function
	mail_app_closed(app)
{
	const	name = lang_text(mail_app_names[app]);

	if (!mail_apps[app] || !mail_apps[app].running)
		return (true);

	if (!await confirm_box(name, lang_text(1015, name), lang_text(1016, name)))
		return (false);

	return (await close_mail_app(app));
}

/* THE ENCRYPTIONS EACH PROGRAM HAS */
function
	mail_security_options(app)
{
	const	all = [{ value: "none", text: lang_text(1030) }, { value: "ssl", text: lang_text(1031) }, { value: "starttls", text: lang_text(1032) }, { value: "auto", text: lang_text(1033) }];

	if (app === "wlm")
		return (all.slice(0, 2));

	if (app === "thunderbird")
		return (all.slice(0, 3));

	return (all);
}

/* THE USUAL PORT FOR A PROTOCOL AND ITS ENCRYPTION */
function
	mail_port(kind, security)
{
	if (kind === "smtp")
		return (security === "ssl" ? 465 : (security === "starttls" ? 587 : 25));

	if (kind === "pop3")
		return (security === "ssl" ? 995 : 110);

	return (security === "ssl" ? 993 : 143);
}

/* THE EDITOR, FOR AN ACCOUNT (OR A NEW THUNDERBIRD ONE: account.id ENDS WITH "|") */
async function
	edit_mail(account)
{
	const	is_new = account.id.slice(-1) === "|";
	const	parts = {};
	var		answer;

	if (account.kind === "exchange")
	{
		await message_box(lang_text(1060), lang_text(1062, account.email || account.name), "info");
		return ;
	}

	function
		password_input(id, has_one)
	{
		const	input = text_input(id, "", "password");

		input.placeholder = has_one ? lang_text(1041) : lang_text(1042);
		input.autocomplete = "new-password";
		return (input);
	}

	function
		refresh()
	{
		const	own = parts.out_auth.value === "own";

		parts.out_user.disabled = !own;
		if (parts.out_password)
			parts.out_password.disabled = !own;

		if (parts.leave)
			set_hidden(parts.leave.parentNode, parts.kind.value !== "pop3");
	}

	/* A NEW ENCRYPTION MOVES A USUAL PORT TO THE NEW USUAL ONE */
	function
		follow_port(port, security, kind_of)
	{
		var		last = security.value;

		security.addEventListener(
			"change",
			function()
			{
				if (Number(port.value) === mail_port(kind_of(), last))
					port.value = mail_port(kind_of(), security.value);

				last = security.value;
			}
		);
	}

	answer = await dialog(
		is_new ? lang_text(1020) : lang_text(1019) + " - " + lang_text(mail_app_names[account.app]),
		function(body)
		{
			const	columns = make("div", "dialog_columns");
			const	left = make("div");
			const	right = make("div");
			const	top = make("div", "form_grid");
			const	in_grid = make("div", "form_grid");
			const	out_grid = make("div", "form_grid");
			const	security = mail_security_options(account.app);

			body.appendChild(top);
			parts.name = field(top, lang_text(1021), text_input("dlg_mail_name", account.name));
			parts.display = field(top, lang_text(1022), text_input("dlg_mail_display", account.display));
			parts.email = field(top, lang_text(1023), text_input("dlg_mail_email", account.email));
			parts.kind = field(top, lang_text(1024), select_input("dlg_mail_kind", [{ value: "imap", text: "IMAP" }, { value: "pop3", text: "POP3" }], account.kind));
			parts.kind.disabled = !is_new;
			body.appendChild(columns);
			columns.appendChild(left);
			columns.appendChild(right);
			left.appendChild(make("p", "form_part", lang_text(1025)));
			left.appendChild(in_grid);
			parts.in_server = field(in_grid, lang_text(1027), text_input("dlg_mail_in_server", account.in_server));
			parts.in_port = field(in_grid, lang_text(1028), text_input("dlg_mail_in_port", String(account.in_port), "number"));
			parts.in_port.className = "short_input";
			parts.in_security = field(in_grid, lang_text(1029), select_input("dlg_mail_in_security", security, account.in_security));
			parts.in_user = field(in_grid, lang_text(964), text_input("dlg_mail_in_user", account.in_user));
			if (account.app !== "thunderbird")
				parts.password = field(in_grid, lang_text(205), password_input("dlg_mail_password", account.in_password));
			parts.in_spa = check_input(left, "dlg_mail_spa", account.app === "thunderbird" ? lang_text(1035) : lang_text(1034), account.in_spa);
			if (account.leave >= 0 || is_new)
				parts.leave = check_input(left, "dlg_mail_leave", lang_text(1036), account.leave !== 0);
			right.appendChild(make("p", "form_part", lang_text(1026)));
			right.appendChild(out_grid);
			parts.out_server = field(out_grid, lang_text(1027), text_input("dlg_mail_out_server", account.out_server));
			parts.out_port = field(out_grid, lang_text(1028), text_input("dlg_mail_out_port", String(account.out_port), "number"));
			parts.out_port.className = "short_input";
			parts.out_security = field(out_grid, lang_text(1029), select_input("dlg_mail_out_security", security, account.out_security));
			parts.out_auth = field(out_grid, lang_text(1037), select_input("dlg_mail_out_auth", [{ value: "none", text: lang_text(1038) }, { value: "same", text: lang_text(1039) }, { value: "own", text: lang_text(1040) }], account.out_auth));
			parts.out_user = field(out_grid, lang_text(964), text_input("dlg_mail_out_user", account.out_user));
			if (account.app === "outlook")
				parts.out_password = field(out_grid, lang_text(205), password_input("dlg_mail_out_password", account.out_password));
			body.appendChild(make("p", "hint", lang_text({ outlook: 1043, wlm: 1045, thunderbird: 1044 }[account.app])));
			follow_port(
				parts.in_port,
				parts.in_security,
				function()
				{
					return (parts.kind.value);
				}
			);
			follow_port(
				parts.out_port,
				parts.out_security,
				function()
				{
					return ("smtp");
				}
			);
			parts.kind.addEventListener(
				"change",
				function()
				{
					parts.in_port.value = mail_port(parts.kind.value, parts.in_security.value);
					refresh();
				}
			);
			parts.out_auth.addEventListener("change", refresh);
			refresh();
		},
		[
			{ text: lang_text(12), value: true, is_default: true },
			{ text: lang_text(13), value: null }
		],
		async function()
		{
			const	args = { app: account.app, id: account.id };
			var		res;

			if (!parts.email.value.trim() || !parts.in_server.value.trim())
			{
				await message_box(lang_text(1019), lang_text(1058), "warning");
				return (false);
			}
			if (!await mail_app_closed(account.app))
				return (false);

			["name", "display", "email", "in_server", "in_user", "out_server", "out_user"].forEach(
				function(key)
				{
					args[key] = parts[key].value.trim();
				}
			);
			if (!args.name)
				args.name = args.email;
			args.kind = parts.kind.value;
			args.in_port = Number(parts.in_port.value) || mail_port(args.kind, parts.in_security.value);
			args.out_port = Number(parts.out_port.value) || mail_port("smtp", parts.out_security.value);
			args.in_security = parts.in_security.value;
			args.out_security = parts.out_security.value;
			args.out_auth = parts.out_auth.value;
			args.in_spa = parts.in_spa.checked;
			if (parts.leave)
				args.leave = parts.leave.checked;
			if (parts.password && parts.password.value)
				args.password = parts.password.value;
			if (parts.out_password && parts.out_password.value)
				args.out_password = parts.out_password.value;
			res = await run("here.mail.save", args, lang_text(1046, args.name));
			return (res.ok);
		}
	);
	if (answer)
		await load_mail();
}

/* WHICH PROGRAM THE NEW ACCOUNT IS FOR: THUNDERBIRD HERE, THE OTHERS THEIR OWN WAY */
async function
	add_mail()
{
	const	found = Object.keys(mail_app_names).filter(
		function(app)
		{
			return (mail_apps[app] && mail_apps[app].found);
		}
	);
	const	profiles = (mail_apps.thunderbird && mail_apps.thunderbird.profiles) || [];
	const	radios = {};
	var		profile = null;
	var		answer;

	if (!found.length)
	{
		await message_box(lang_text(1050), lang_text(1057), "info");
		return ;
	}
	answer = await dialog(
		lang_text(1050),
		function(body)
		{
			const	list = make("div", "choice_list");
			const	grid = make("div", "form_grid");

			body.appendChild(make("p", "", lang_text(1051)));
			body.appendChild(list);
			found.forEach(
				function(app, index)
				{
					radios[app] = radio_input(list, "dlg_mail_app", "dlg_mail_app_" + app, lang_text(mail_app_names[app]), index === 0);
					list.appendChild(make("p", "hint", lang_text({ thunderbird: 1052, outlook: 1053, wlm: 1054 }[app])));
				}
			);
			if (radios.thunderbird && profiles.length > 1)
			{
				body.appendChild(grid);
				profile = field(grid, lang_text(1055), select_input("dlg_mail_profile", profiles.map(
					function(item)
					{
						return ({ value: item.folder, text: item.name });
					}
				), profiles[0].folder));
			}
		},
		[
			{ text: lang_text(1056), value: true, is_default: true },
			{ text: lang_text(13), value: null }
		]
	);
	if (!answer)
		return ;

	if (radios.thunderbird && radios.thunderbird.checked)
	{
		if (!profiles.length)
			return ;

		await edit_mail(
			{
				app: "thunderbird",
				id: (profile ? profile.value : profiles[0].folder) + "|",
				profile: "",
				name: "",
				display: "",
				email: "",
				kind: "imap",
				in_server: "",
				in_port: 993,
				in_security: "ssl",
				in_user: "",
				in_spa: false,
				in_password: false,
				out_server: "",
				out_port: 465,
				out_security: "ssl",
				out_auth: "same",
				out_user: "",
				out_password: false,
				leave: 1
			}
		);
		return ;
	}
	found.forEach(
		function(app)
		{
			if (radios[app].checked)
				run("here.mail.open", { app: app });
		}
	);
}

async function
	remove_mail()
{
	const	account = find_mail(selected_mail);

	if (!account || account.app === "outlook")
		return ;

	if (!await confirm_box(lang_text(1047), lang_text(1048, account.name || account.email, lang_text(mail_app_names[account.app])), lang_text(34)))
		return ;

	if (!await mail_app_closed(account.app))
		return ;

	if ((await run("here.mail.delete", { app: account.app, id: account.id }, lang_text(1049, account.name || account.email))).ok)
	{
		selected_mail = null;
		await load_mail();
	}
}

function
	mail_start()
{
	by_id("mail_add").addEventListener("click", add_mail);
	by_id("mail_edit").addEventListener(
		"click",
		function()
		{
			const	account = find_mail(selected_mail);

			if (account)
				edit_mail(account);
		}
	);
	by_id("mail_remove").addEventListener("click", remove_mail);
	by_id("mail_open").addEventListener(
		"click",
		function()
		{
			const	account = find_mail(selected_mail);

			if (account)
				run("here.mail.open", { app: account.app });
		}
	);
	by_id("mail_refresh").addEventListener("click", load_mail);
}

/* LOGS */

var		log_rows = [];
var		log_more = false;
var		log_settings = null;
var		selected_log = -1;

const	log_kinds = ["usrmngr", "signins", "accounts", "shares", "files", "inway"];

/* THE LINE THE TABLE SHOWS FOR A CHANGE MADE WITH USRMNGR */
const	log_actions = {
	"users.create": 1300, "users.update": 1301, "users.password": 1302, "users.delete": 1303,
	"acl.save": 1304, "acl.delete": 1305, "acl.inheritance": 1306, "acl.owner": 1307,
	"acl.reset_children": 1308, "acl.undo": 1309, "shares.create": 1310, "shares.access": 1311,
	"shares.encrypt": 1312, "shares.delete": 1313, "sessions.disconnect": 1314, "files.close": 1315,
	"printers.share": 1316, "printers.delete": 1317, "printers.fix": 1318, "printers.add": 1319,
	"printers.driver": 1320, "here.uses.delete": 1321, "here.uses.connect": 1322,
	"here.server.signout": 1323, "here.credentials.add": 1324, "here.credentials.delete": 1325,
	"here.printers.connect": 1326, "here.printers.disconnect": 1327, "here.printers.default": 1328,
	"here.mail.save": 1329, "here.mail.delete": 1330, "logs.configure": 1331,
	"logs.ignore": 1332, "computer.name": 1333, "computer.text": 1334, "computer.support": 1335,
	"computer.notice": 1336, "computer.rdp": 1337, "computer.ip": 1338, "computer.time": 1339,
	"computer.smb1.set": 1340, "computer.restart": 1341
};

/* WINDOWS' EVENTS: A FIXED TEXT, OR A FUNCTION OF THE EVENT'S DATA */
const	log_event_texts = {
	4647: 1141, 4740: 1142, 4767: 1143, 4720: 1144, 4722: 1145, 4725: 1146, 4726: 1147,
	4723: 1148, 4724: 1149, 4738: 1150, 4731: 1152, 4734: 1153, 4735: 1154, 5140: 1157,
	5142: 1158, 5143: 1159, 5144: 1160
};

/* INWAY'S EVENTS (ITS eventlog.h): THE TEXT FOR EACH ID */
const	log_inway_texts = {
	1000: 1169, 1001: 1170, 1002: 1171, 1003: 1172, 1004: 1173, 1005: 1174, 1006: 1175,
	1007: 1176
};

/* "DOMAIN\NAME", WITHOUT THIS PC'S OWN NAME IN FRONT */
function
	log_account(domain, name)
{
	if (!name || name === "-")
		return ("");

	if (!domain || domain === "-" || (accounts && domain.toLowerCase() === String(accounts.computer).toLowerCase()))
		return (name);

	return (domain + "\\" + name);
}

/* "PC\USER" OF USRMNGR'S OWN LOG, THE SAME WAY */
function
	log_by(text)
{
	const	parts = String(text || "").split("\\");

	if (parts.length < 2)
		return (parts[0]);

	return (log_account(parts[0], parts.slice(1).join("\\")));
}

/* A MEMBER OF A LOCAL GROUP COMES AS A SID: ITS NAME FROM THE USERS TAB */
function
	log_member(data)
{
	const	user = accounts && accounts.users.find(
		function(item)
		{
			return (item.sid === data.MemberSid);
		}
	);

	if (user)
		return (user.name);

	if (data.MemberName && data.MemberName !== "-")
		return (data.MemberName);

	return (data.MemberSid || "?");
}

/* WHY A SIGN-IN FAILED: THE NTSTATUS CODES PEOPLE MEET */
function
	log_failure(data)
{
	const	codes = { "0xc000006a": 1136, "0xc0000064": 1137, "0xc0000234": 1138, "0xc0000072": 1139, "0xc0000071": 1140, "0xc0000193": 1140 };
	const	code = String(data.SubStatus && data.SubStatus !== "0x0" ? data.SubStatus : data.Status || "").toLowerCase();

	return (codes[code] ? lang_text(codes[code]) : code);
}

/* WHAT A FILE ACCESS WAS, BY THE STRONGEST RIGHT IN ITS MASK */
function
	log_file_text(mask)
{
	const	value = parseInt(mask, 16) || 0;
	const	order = [[0x10000, 1161], [0x40, 1164], [0x40000, 1165], [0x80000, 1166], [0x2, 1162], [0x4, 1163], [0x1, 1167]];
	var		index;

	for (index = 0; index < order.length; index++)
	{
		if (value & order[index][0])
			return (lang_text(order[index][1]));
	}
	return (mask);
}

/*
** A WINDOWS EVENT AS AN "event" RULE: "ID", OR "ID:CODE" WHEN IT HAS A
** REASON (SubStatus, OR Status WITHOUT ONE). LOGS.H MATCHES IT THE SAME WAY.
*/
function
	log_event_rule(row)
{
	const	data = row.data || {};
	const	usable = function(code)
	{
		return (code && code !== "-" && !/^0x0+$/i.test(code));
	};
	var		code = "";

	if (row.source === "usrmngr" || !row.id)
		return ("");

	if (usable(data.SubStatus))
		code = data.SubStatus;
	else if (usable(data.Status))
		code = data.Status;
	return (String(row.id) + (code ? ":" + code : ""));
}

/* AN "event" RULE IN WORDS: WHAT KIND OF EVENT, AND FROM WHICH COMPUTER */
function
	log_event_rule_text(rule)
{
	const	parts = String(rule).match(/^(\d+)(?::([^@]*))?(?:@(.*))?$/);
	var		text = rule;

	if (!parts)
		return (rule);

	try
	{
		text = describe_log({ source: log_inway_texts[parts[1]] ? "inway" : "windows", id: Number(parts[1]), data: { Status: parts[2] || "", SubStatus: parts[2] || "" } }).text || rule;
	}
	catch (error) {}
	return (parts[3] ? lang_text(1269, text, parts[3]) : text);
}

/* WHAT A ROW CAN BE IGNORED BY: ITS ACCOUNT, FOLDER AND COMPUTER, AS STORED */
function
	log_ignorable(row)
{
	const	data = row.data || {};
	const	entry = row.entry || {};
	const	what = entry.what || {};
	const	join = function(domain, name)
	{
		if (!name || name === "-")
			return ("");

		return (domain && domain !== "-" ? domain + "\\" + name : name);
	};
	const	event = log_event_rule(row);
	var		path = String(data.ObjectName || data.ShareLocalPath || what.path || "").replace(/^\\\?\?\\/, "");
	var		pc;

	/* A FILE: ITS FOLDER; A FOLDER: ITSELF */
	if (row.id === 4663 && /\.[^\\.]{1,6}$/.test(path))
		path = path.replace(/\\[^\\]*$/, "");
	pc = row.source === "usrmngr" ? String(entry.pc || "") : String((data.FromName && data.FromName !== "-" ? data.FromName : "") || (data.WorkstationName && data.WorkstationName !== "-" ? data.WorkstationName : "") || (data.IpAddress && data.IpAddress !== "-" ? data.IpAddress : "") || data.FromIp || "");
	return (
		{
			who: row.source === "usrmngr" ? String(entry.by || "") : (join(data.SubjectDomainName, data.SubjectUserName) || join(data.TargetDomainName, data.TargetUserName)),
			path: /^[a-z]:\\/i.test(path) ? path : "",
			pc: pc,
			event: event,
			event_pc: event && pc ? event + "@" + pc : ""
		}
	);
}

/* "1:02:05", OR "2:05" UNDER AN HOUR, FOR A NUMBER OF SECONDS */
function
	log_clock(seconds)
{
	const	total = Math.max(0, Math.floor(Number(seconds) || 0));
	const	two = function(number)
	{
		return ((number < 10 ? "0" : "") + number);
	};

	if (total >= 3600)
		return (Math.floor(total / 3600) + ":" + two(Math.floor(total / 60) % 60) + ":" + two(total % 60));

	return (Math.floor(total / 60) + ":" + two(total % 60));
}

/*
** ONE OF INWAY'S EVENTS: WHO CONTROLLED THIS PC FROM WHICH COMPUTER, WRONG
** CODES, BANS. ITS DETAIL IS HOW LONG (1002, 1004) OR THE NEXT PC (1007).
*/
function
	describe_inway(row)
{
	const	data = row.data || {};
	const	name = data.FromName && data.FromName !== "-" ? data.FromName : "";
	const	detail = data.Detail && data.Detail !== "-" ? data.Detail : "";
	var		text = log_inway_texts[row.id] ? lang_text(log_inway_texts[row.id]) : lang_text(1168, row.id);

	if (detail && (row.id === 1002 || row.id === 1004))
		text += " (" + log_clock(detail) + ")";
	else if (detail && row.id === 1007)
		text += " → " + detail;
	return (
		{
			who: "INWAY",
			from: name ? name + " (" + (data.FromIp || "") + ")" : String(data.FromIp || ""),
			text: text,
			where: row.computer,
			warning: row.id >= 1003 && row.id <= 1006,
			source: "INWAY"
		}
	);
}

/* {who, from, text, where, warning} FOR ONE ROW OF logs.read */
function
	describe_log(row)
{
	const	data = row.data || {};
	const	logon = { 2: 1130, 3: 1131, 7: 1132, 10: 1133, 11: 1134 };
	const	subject = log_account(data.SubjectDomainName, data.SubjectUserName);
	const	target = log_account(data.TargetDomainName, data.TargetUserName);
	var		what;

	if (row.source === "usrmngr")
	{
		what = (row.entry && row.entry.what) || {};
		return (
			{
				who: log_by(row.entry && row.entry.by),
				from: (row.entry && row.entry.pc) || "",
				text: log_actions[row.entry && row.entry.cmd] ? lang_text(log_actions[row.entry.cmd]) : String(row.entry && row.entry.cmd),
				where: what.path || what.name || what.share || what.remote || what.server || what.target || what.computer || what.email || what.host || what.driver || what.zone || "",
				warning: /delete|signout|restart|smb1/.test(String(row.entry && row.entry.cmd)),
				source: "USRMNGR"
			}
		);
	}
	if (row.source === "inway")
		return (describe_inway(row));

	if (row.id === 4624)
		return ({ who: target, from: data.WorkstationName && data.WorkstationName !== "-" ? data.WorkstationName + " (" + data.IpAddress + ")" : (data.IpAddress && data.IpAddress !== "-" ? data.IpAddress : ""), text: lang_text(logon[data.LogonType] || 1131), where: row.computer, warning: false });

	if (row.id === 4625)
		return ({ who: target, from: data.WorkstationName || data.IpAddress || "", text: lang_text(1135, log_failure(data)), where: row.computer, warning: true });

	if (row.id === 4647)
		return ({ who: target, from: "", text: lang_text(1141), where: row.computer, warning: false });

	if (row.id === 4740)
		return ({ who: target, from: data.TargetDomainName || "", text: lang_text(1142), where: row.computer, warning: true });

	if (row.id === 4781)
		return ({ who: subject, from: "", text: lang_text(1151, data.OldTargetUserName, data.NewTargetUserName), where: data.NewTargetUserName, warning: false });

	if (row.id === 4732 || row.id === 4733)
		return ({ who: subject, from: "", text: lang_text(row.id === 4732 ? 1155 : 1156, log_member(data)), where: target, warning: row.id === 4733 });

	if (row.id >= 5140 && row.id <= 5144)
		return ({ who: subject, from: data.IpAddress && data.IpAddress !== "-" ? data.IpAddress : "", text: lang_text(log_event_texts[row.id]), where: String(data.ShareName || "").replace(/^\\\\\*\\/, "") + (data.ShareLocalPath ? " (" + data.ShareLocalPath.replace(/^\\\?\?\\/, "") + ")" : ""), warning: row.id === 5144 });

	if (row.id === 4663)
		return ({ who: subject, from: data.FromName && data.FromName !== "-" ? data.FromName + " (" + data.FromIp + ")" : (data.FromIp || ""), text: log_file_text(data.AccessMask), where: data.ObjectName || "", warning: (parseInt(data.AccessMask, 16) & 0x10040) !== 0 });

	if (log_event_texts[row.id])
		return ({ who: subject, from: "", text: lang_text(log_event_texts[row.id]), where: target, warning: row.id === 4726 || row.id === 4734 });

	return ({ who: subject || target, from: "", text: lang_text(1168, row.id), where: row.computer, warning: false });
}

function
	log_time(ms)
{
	const	date = new Date(ms);

	return (date.toLocaleString(lang === "tr" ? "tr-TR" : "en-GB", { year: "numeric", month: "2-digit", day: "2-digit", hour: "2-digit", minute: "2-digit", second: "2-digit" }));
}

function
	log_query(before)
{
	const	days = Number(by_id("logs_period").value);
	const	kind = by_id("logs_kind").value;

	return (
		{
			kinds: kind === "all" ? log_kinds : [kind],
			since: days ? new Date(new Date().setHours(0, 0, 0, 0)).getTime() - (days - 1) * 86400000 : 0,
			before: before || 0,
			limit: 300,
			text: by_id("logs_search").value.trim()
		}
	);
}

async function
	load_logs(older)
{
	const	before = older && log_rows.length ? log_rows[log_rows.length - 1].time : 0;
	var		res;

	say(lang_text(1123));
	res = await call("logs.read", log_query(before));
	if (!res.ok)
	{
		say(res.error, true);
		return ;
	}
	say("");
	if (!older)
	{
		log_rows = [];
		selected_log = -1;
	}
	log_rows = log_rows.concat(res.data.events || []);
	log_more = !!res.data.more;
	render_logs();
	show_log_notice(res.data.error || "");
}

function
	render_logs()
{
	const	body = by_id("logs_body");

	clear(body);
	if (!log_rows.length)
		empty_row(body, 5, 1118);

	log_rows.forEach(
		function(row, index)
		{
			const	info = describe_log(row);
			const	tr = list_row(
				body,
				[log_time(row.time), info.who, info.from, info.text, info.where],
				index === selected_log,
				function()
				{
					selected_log = index;
					render_logs();
				},
				ignore_log_dialog
			);

			tr.title = info.source || "Windows";
			if (info.warning)
				tr.classList.add("log_warning");
		}
	);
	by_id("logs_ignore").disabled = !log_rows[selected_log];
	set_hidden(by_id("logs_more"), !log_more);
	by_id("logs_count").textContent = log_rows.length ? lang_text(log_more ? 1120 : 1119, log_rows.length) : "";
}

/* THE FOLDERS' JOB AGAIN IN A MOMENT, WHILE IT RUNS */
async function
	refresh_log_job()
{
	const	res = await call("logs.settings");

	log_job_timer = 0;
	if (res.ok)
		log_settings = res.data;
	show_log_notice(log_notice_error);
}

/*
** THE SHARED FOLDERS' JOB (logs.settings' job): HOW FAR IT IS WITH A STOP
** BUTTON, OR HOW IT ENDED. "" WHEN THERE IS NOTHING TO SAY.
*/
function
	log_job_text(job, bar)
{
	const	stop = make("button", "", lang_text(1259));

	if (!job)
		return ("");

	if (job.running)
	{
		stop.type = "button";
		stop.addEventListener(
			"click",
			async function()
			{
				var		res;

				stop.disabled = true;
				res = await call("logs.stop");
				if (res.ok)
					log_settings = res.data;
				show_log_notice(log_notice_error);
			}
		);
		bar.appendChild(make("p", "", job.waiting ? lang_text(1258) : lang_text(1257, Number(job.files || 0).toLocaleString(), job.left || 1, job.now || "…")));
		bar.appendChild(stop);
		return ("running");
	}
	if (job.error)
		return (lang_text(1261, job.failed_at || "?", message_text(job.error)));

	if (job.stopped)
		return (lang_text(1260));

	return ("");
}

/* WHAT WINDOWS DOES NOT RECORD YET, OR WHY ITS LOG COULD NOT BE READ */
async function
	show_log_notice(error)
{
	const	bar = by_id("logs_notice");
	const	off = [];
	const	button = make("button", "", lang_text(1112));
	var		text = "";
	var		job = "";
	var		old;
	var		res;

	log_notice_error = error || "";
	clear(bar);
	if (!log_settings)
	{
		res = await call("logs.settings");
		if (res.ok)
			log_settings = res.data;
	}
	clearTimeout(log_job_timer);
	log_job_timer = 0;
	if (log_settings)
		job = log_job_text(log_settings.job, bar);
	if (job === "running")
	{
		log_job_was_running = true;
		log_job_timer = setTimeout(refresh_log_job, 1500);
		set_hidden(bar, false);
		return ;
	}
	if (log_job_was_running && !job && log_settings && log_settings.job)
		say(lang_text(1262, Number(log_settings.job.files || 0).toLocaleString()));
	log_job_was_running = false;
	if (log_settings)
	{
		if (!log_settings.audit.signins)
			off.push(lang_text(1107));

		if (!log_settings.audit.accounts)
			off.push(lang_text(1108));

		if (!log_settings.audit.shares)
			off.push(lang_text(1109));

		if (!log_settings.files)
			off.push(lang_text(1106));
	}
	/* A FOLDER STILL HAS THE FIRST VERSION'S ENTRY FOR EVERYONE: SERVICES TOO */
	old = !!(log_settings && log_settings.files && (log_settings.shared || []).some(
		function(item)
		{
			return (item.old);
		}
	));
	if (error)
		text = lang_text(1122, message_text(error));
	else if (job)
		text = job;
	else if (off.length)
		text = lang_text(1121, off.join(", "));
	else if (old)
		text = lang_text(1253);
	button.type = "button";
	button.addEventListener("click", logs_settings_dialog);
	if (text)
	{
		bar.appendChild(make("p", "", text));
		bar.appendChild(button);
	}
	set_hidden(bar, !text);
}

/* "a";"b" WITH ITS QUOTES DOUBLED, SO EXCEL READS IT AS IT IS */
function
	csv_cell(text)
{
	return ("\"" + String(text == null ? "" : text).replace(/"/g, "\"\"") + "\"");
}

async function
	save_logs_csv()
{
	const	lines = [[1113, 1114, 902, 1115, 1116].map(
		function(key)
		{
			return (csv_cell(lang_text(key)));
		}
	).join(";")];
	var		path;

	log_rows.forEach(
		function(row)
		{
			const	info = describe_log(row);

			lines.push([log_time(row.time), info.who, info.from, info.text, info.where].map(csv_cell).join(";"));
		}
	);
	path = await usrmngr.browse("save", lang_text(1111));
	if (!path)
		return ;

	if (!/\.[a-z0-9]+$/i.test(path))
		path += ".csv";
	await run("here.file.save", { path: path, text: lines.join("\r\n") + "\r\n" }, lang_text(1224, path));
}

async function
	logs_settings_dialog()
{
	const	parts = {};
	var		settings;
	var		security_folder;
	var		res;
	var		answer;

	res = await call("logs.settings");
	if (!res.ok)
	{
		await message_box(lang_text(1200), res.error, "error");
		return ;
	}
	settings = res.data;
	security_folder = String((settings.security && settings.security.path) || "").replace(/\\[^\\]*$/, "");
	answer = await dialog(
		lang_text(1200),
		function(body)
		{
			const	own = make("div", "form_grid");
			const	security = make("div", "form_grid");
			const	files = make("div", "form_grid");
			const	folder_row = make("div", "field_with_button");
			const	browse = make("button", "", lang_text(523));
			const	open = make("button", "", lang_text(1225));
			const	security_row = make("div", "field_with_button");
			const	security_browse = make("button", "", lang_text(523));
			const	export_button = make("button", "", lang_text(1223));
			const	export_row = make("div", "driver_buttons");
			const	watched = (settings.shared || []).filter(
				function(item)
				{
					return (item.watched > 0);
				}
			).map(
				function(item)
				{
					return (item.share);
				}
			);

			body.appendChild(make("p", "form_part", lang_text(1201)));
			parts.actions = check_input(body, "dlg_logs_actions", lang_text(1202), settings.actions);
			body.appendChild(own);
			parts.folder = text_input("dlg_logs_folder", settings.folder);
			browse.type = "button";
			open.type = "button";
			folder_row.id = "dlg_logs_folder_row";
			folder_row.appendChild(parts.folder);
			folder_row.appendChild(browse);
			folder_row.appendChild(open);
			own.appendChild(make("label", "", lang_text(1203)));
			own.appendChild(folder_row);
			parts.max_mb = field(own, lang_text(1204), text_input("dlg_logs_max", String(settings.max_mb), "number"));
			parts.max_mb.className = "short_input";
			body.appendChild(make("p", "hint", lang_text(1205)));
			body.appendChild(make("p", "form_part", lang_text(1206)));
			parts.signins = check_input(body, "dlg_logs_signins", lang_text(1207), settings.audit.signins);
			parts.accounts = check_input(body, "dlg_logs_accounts", lang_text(1208), settings.audit.accounts);
			parts.shares = check_input(body, "dlg_logs_shares", lang_text(1209), settings.audit.shares);
			body.appendChild(files);
			parts.files = field(files, lang_text(1210), select_input("dlg_logs_files", [{ value: "0", text: lang_text(1211) }, { value: "1", text: lang_text(1212) }, { value: "2", text: lang_text(1213) }], String(settings.files)));
			body.appendChild(make("p", "hint", lang_text(1214)));
			body.appendChild(make("p", "hint", lang_text(1263)));
			body.appendChild(make("p", "hint", watched.length ? lang_text(1215, watched.join(", ")) : lang_text(1216)));
			body.appendChild(make("p", "form_part", lang_text(1249)));
			parts.ignored = make("div", "ignore_list");
			body.appendChild(parts.ignored);
			show_ignored(parts.ignored, settings.ignore || []);
			body.appendChild(make("p", "form_part", lang_text(1217)));
			body.appendChild(security);
			parts.security_mb = field(security, lang_text(1218), text_input("dlg_logs_security_mb", String((settings.security && settings.security.max_mb) || 20), "number"));
			parts.security_mb.className = "short_input";
			parts.archive = field(security, lang_text(1219), select_input("dlg_logs_archive", [{ value: "0", text: lang_text(1220) }, { value: "1", text: lang_text(1221) }], settings.security && settings.security.archive ? "1" : "0"));
			parts.security_folder = text_input("dlg_logs_security_folder", security_folder);
			security_browse.type = "button";
			security_row.id = "dlg_logs_security_row";
			security_row.appendChild(parts.security_folder);
			security_row.appendChild(security_browse);
			security.appendChild(make("label", "", lang_text(1203)));
			security.appendChild(security_row);
			body.appendChild(make("p", "hint", lang_text(1222)));
			export_button.type = "button";
			export_row.appendChild(export_button);
			body.appendChild(export_row);
			browse.addEventListener(
				"click",
				async function()
				{
					const	path = await usrmngr.browse("folder", lang_text(1203));

					if (path)
						parts.folder.value = path;
				}
			);
			open.addEventListener(
				"click",
				function()
				{
					run("here.open.folder", { path: parts.folder.value });
				}
			);
			security_browse.addEventListener(
				"click",
				async function()
				{
					const	path = await usrmngr.browse("folder", lang_text(1203));

					if (path)
						parts.security_folder.value = path;
				}
			);
			export_button.addEventListener(
				"click",
				async function()
				{
					var		path = await usrmngr.browse("save", lang_text(1223));

					if (!path)
						return ;

					if (!/\.evtx$/i.test(path))
						path += ".evtx";
					await run("logs.export", { path: path }, lang_text(1224, path));
				}
			);
		},
		[
			{ text: lang_text(834), value: true, is_default: true },
			{ text: lang_text(13), value: null }
		],
		async function()
		{
			const	args = {
				actions: parts.actions.checked,
				folder: parts.folder.value.trim(),
				max_mb: Number(parts.max_mb.value) || 10,
				signins: parts.signins.checked,
				accounts: parts.accounts.checked,
				shares: parts.shares.checked,
				security_mb: Number(parts.security_mb.value) || 0,
				archive: parts.archive.value === "1"
			};

			/* A CHANGE, OR THE OLD ENTRY FOR EVERYONE STILL ON A FOLDER */
			if (Number(parts.files.value) !== settings.files || (Number(parts.files.value) && (settings.shared || []).some(
				function(item)
				{
					return (item.old);
				}
			)))
				args.files = Number(parts.files.value);
			/* THE LAST RUN WAS STOPPED OR FAILED: FINISH IT, EVEN UNCHANGED */
			if (settings.job && !settings.job.running && (settings.job.stopped || settings.job.error))
			{
				args.files = Number(parts.files.value);
				args.again = true;
			}
			if (parts.security_folder.value.trim() !== security_folder)
				args.security_folder = parts.security_folder.value.trim();
			say(lang_text(1227));
			res = await run("logs.configure", args, lang_text(1226));
			if (res.ok)
				log_settings = res.data;

			return (res.ok);
		}
	);
	if (answer)
		await load_logs(false);
	else
		show_log_notice(log_notice_error); /* "STOP IGNORING" MAY HAVE STARTED THE JOB */
}

/* THE IGNORE LIST IN THE SETTINGS DIALOG, EACH WITH ITS "STOP IGNORING" */
function
	show_ignored(box, list)
{
	const	kinds = { who: 1254, path: 1255, pc: 1256, event: 1270 };

	clear(box);
	if (!list.length)
		box.appendChild(make("p", "hint", lang_text(1250)));

	list.forEach(
		function(item)
		{
			const	row = make("div", "pane_row");
			const	button = make("button", "", lang_text(1251));

			const	label = make("span", "", lang_text(kinds[item.kind] || 1270) + ": " + (item.kind === "event" ? log_event_rule_text(item.value) : item.value));

			label.title = item.value;
			row.appendChild(label);
			button.type = "button";
			button.addEventListener(
				"click",
				async function()
				{
					const	res = await run("logs.ignore", { kind: item.kind, value: item.value, remove: true }, lang_text(1252, item.value));

					if (!res.ok)
						return ;

					log_settings = res.data;
					show_ignored(box, res.data.ignore || []);
				}
			);
			row.appendChild(button);
			box.appendChild(row);
		}
	);
}

/* IGNORE THE SELECTED ROW'S ACCOUNT, FOLDER OR COMPUTER FROM NOW ON */
async function
	ignore_log_dialog()
{
	const	row = log_rows[selected_log];
	const	radios = {};
	var		values;
	var		value;
	var		answer;

	if (!row)
		return ;

	values = log_ignorable(row);
	answer = await dialog(
		lang_text(1241),
		function(body)
		{
			const	list = make("div", "choice_list");
			const	text = describe_log(row).text;
			const	first = ["who", "path", "pc", "event"].find(
				function(kind)
				{
					return (values[kind]);
				}
			) || "who";

			body.appendChild(make("p", "", lang_text(1242)));
			body.appendChild(list);
			[["who", lang_text(1243)], ["path", lang_text(1244)], ["pc", lang_text(1245)], ["event", lang_text(1267, text)], ["event_pc", lang_text(1268, text, values.pc)]].forEach(
				function(pair)
				{
					radios[pair[0]] = radio_input(list, "dlg_ignore_kind", "dlg_ignore_" + pair[0], pair[1], pair[0] === first);
					radios[pair[0]].disabled = !values[pair[0]];
					radios[pair[0]].addEventListener(
						"change",
						function()
						{
							value.value = values[pair[0]];
						}
					);
				}
			);
			value = text_input("dlg_ignore_value", values[first]);
			body.appendChild(value);
			body.appendChild(make("p", "hint", lang_text(1246)));
		},
		[
			{ text: lang_text(1247), value: true, is_default: true },
			{ text: lang_text(13), value: null }
		],
		async function()
		{
			const	choice = ["who", "path", "pc", "event", "event_pc"].find(
				function(item)
				{
					return (radios[item].checked);
				}
			);
			const	kind = choice === "event_pc" ? "event" : choice;
			const	shown = kind === "event" ? log_event_rule_text(value.value.trim()) : value.value.trim();
			var		res;

			if (!kind || !value.value.trim())
				return (false);

			res = await run("logs.ignore", { kind: kind, value: value.value.trim() }, lang_text(1248, shown));
			if (res.ok)
				log_settings = res.data;

			return (res.ok);
		}
	);
	if (answer)
		await load_logs(false);
}

function
	logs_start()
{
	var		timer = 0;

	by_id("logs_refresh").addEventListener(
		"click",
		function()
		{
			log_settings = null;
			load_logs(false);
		}
	);
	by_id("logs_more").addEventListener(
		"click",
		function()
		{
			load_logs(true);
		}
	);
	by_id("logs_period").addEventListener(
		"change",
		function()
		{
			load_logs(false);
		}
	);
	by_id("logs_kind").addEventListener(
		"change",
		function()
		{
			load_logs(false);
		}
	);
	by_id("logs_search").addEventListener(
		"input",
		function()
		{
			clearTimeout(timer);
			timer = setTimeout(
				function()
				{
					load_logs(false);
				},
				400
			);
		}
	);
	by_id("logs_csv").addEventListener("click", save_logs_csv);
	by_id("logs_ignore").addEventListener("click", ignore_log_dialog);
	by_id("logs_settings").addEventListener("click", logs_settings_dialog);
}

/* THIS COMPUTER (MODULES/COMPUTER.H) */

var		pc_info = null;
var		pc_smb1 = null;
var		pc_smb1_timer = 0;
var		selected_adapter = null; /* ITS id */

async function
	load_computer()
{
	const	res = await call("computer.info");

	if (!res.ok)
	{
		say(res.error, true);
		return ;
	}
	pc_info = res.data;
	render_computer(true);
	load_smb1();
}

/*
** THE TAB FROM pc_info. fill PUTS THE SAVED VALUES IN THE BOXES TOO: NOT ON
** A LANGUAGE CHANGE, WHICH WOULD THROW AWAY WHAT SOMEONE IS TYPING.
*/
function
	render_computer(fill)
{
	const	name = pc_info && pc_info.name;
	const	parts = [];
	var		full;

	if (!pc_info)
		return ;

	by_id("pc_name").value = name.dns || name.netbios;
	full = (name.dns || name.netbios) + (name.suffix ? "." + name.suffix : "");
	if (name.suffix)
		parts.push(lang_text(1473, full));

	if (name.domain)
		parts.push(lang_text(1472, name.domain));
	else if (name.workgroup)
		parts.push(lang_text(1471, name.workgroup));

	if (name.next)
		parts.push(lang_text(1474, name.next));

	by_id("pc_name_hint").textContent = parts.join(" · ");
	if (fill)
	{
		by_id("pc_description").value = pc_info.description || "";
		by_id("pc_owner").value = pc_info.owner || "";
		by_id("pc_organization").value = pc_info.organization || "";
		by_id("pc_manufacturer").value = pc_info.support.manufacturer || "";
		by_id("pc_model").value = pc_info.support.model || "";
		by_id("pc_phone").value = pc_info.support.phone || "";
		by_id("pc_hours").value = pc_info.support.hours || "";
		by_id("pc_url").value = pc_info.support.url || "";
		by_id("pc_notice_caption").value = pc_info.notice.caption || "";
		by_id("pc_notice_text").value = String(pc_info.notice.text || "").replace(/\r\n/g, "\n");
	}
	render_rdp();
	render_adapters();
	render_time(fill);
	render_restart();
}

/* "RESTART NOW" WHEN A NEW NAME OR AN SMB1 CHANGE WAITS FOR IT */
function
	render_restart()
{
	const	reasons = [];

	if (pc_info && pc_info.name.next)
		reasons.push(lang_text(1464, pc_info.name.next));

	if (pc_smb1 && pc_smb1.known && (pc_smb1.restart || pc_smb1.client.pending || pc_smb1.server.pending))
		reasons.push(lang_text(1465));

	by_id("pc_restart_text").textContent = lang_text(1400, reasons.join(", "));
	set_hidden(by_id("pc_restart_bar"), !reasons.length);
}

function
	render_rdp()
{
	const	rdp = pc_info.rdp;
	const	blocked = rdp.policy || !rdp.can_host;
	const	note = by_id("pc_rdp_note");

	by_id("pc_rdp").checked = rdp.enabled;
	by_id("pc_rdp").disabled = blocked;
	by_id("pc_rdp_nla").checked = rdp.nla;
	by_id("pc_rdp_nla").disabled = blocked || !rdp.enabled;
	/* WINDOWS XP HAS NO NETWORK LEVEL AUTHENTICATION */
	set_hidden(by_id("pc_rdp_nla_row"), pc_info.version < 600);
	by_id("pc_rdp_hint").textContent = lang_text(1424, rdp.port);
	note.textContent = rdp.policy ? lang_text(1478) : (!rdp.can_host ? lang_text(1477) : "");
	set_hidden(note, !blocked);
}

async function
	change_rdp()
{
	const	enabled = by_id("pc_rdp").checked;
	const	res = await run("computer.rdp", { enabled: enabled, nla: by_id("pc_rdp_nla").checked }, lang_text(1475));

	if (res.ok && enabled && res.data && res.data.firewall === false)
		await message_box(lang_text(1421), lang_text(1476), "warning");

	await load_computer();
}

function
	find_adapter(id)
{
	return ((pc_info && pc_info.adapters.find(
		function(adapter)
		{
			return (adapter.id === id);
		}
	)) || null);
}

function
	render_adapters()
{
	const	body = by_id("pc_adapters_body");

	clear(body);
	if (!pc_info.adapters.length)
		empty_row(body, 6, 1479);

	pc_info.adapters.forEach(
		function(adapter)
		{
			const	row = list_row(
				body,
				[
					adapter.name,
					adapter.duplicate ? lang_text(1482) : (adapter.up === null ? "" : lang_text(adapter.up ? 1432 : 1433)),
					adapter.addresses.map(
						function(item)
						{
							return (item.address);
						}
					).join(", "),
					adapter.gateways.join(", "),
					adapter.dns.join(", "),
					lang_text(adapter.dhcp ? 1434 : 1435)
				],
				selected_adapter === adapter.id,
				function()
				{
					selected_adapter = adapter.id;
					render_adapters();
				},
				function()
				{
					selected_adapter = adapter.id;
					ip_dialog();
				}
			);

			row.title = adapter.description + (adapter.mac ? " (" + adapter.mac + ")" : "");
		}
	);
	by_id("pc_ip_change").disabled = !find_adapter(selected_adapter);
}

/* AN IPV4 ADDRESS AS ONE NUMBER, OR -1 */
function
	ipv4_number(text)
{
	const	parts = String(text || "").trim().split(".");
	var		value = 0;
	var		index;

	if (parts.length !== 4)
		return (-1);

	for (index = 0; index < 4; index++)
	{
		if (!/^\d{1,3}$/.test(parts[index]) || Number(parts[index]) > 255)
			return (-1);

		value = value * 256 + Number(parts[index]);
	}
	return (value);
}

/* THE ADDRESS AND THE GATEWAY: THE SAME NETWORK, NOT THE SAME NUMBER */
function
	same_network(address, mask, gateway)
{
	const	a = ipv4_number(address);
	const	m = ipv4_number(mask);
	const	g = ipv4_number(gateway);

	if (a < 0 || m < 0 || g < 0 || a === g)
		return (false);

	return (((a & m) >>> 0) === ((g & m) >>> 0));
}

async function
	ip_dialog()
{
	const	adapter = find_adapter(selected_adapter);
	const	first = (adapter && adapter.addresses[0]) || { address: "", mask: "" };
	var		parts = {};

	if (!adapter)
		return ;

	await dialog(
		lang_text(1436, adapter.name),
		function(body)
		{
			const	grid = make("div", "form_grid");
			const	dns_grid = make("div", "form_grid");
			const	update = function()
			{
				const	fixed = parts.fixed.checked;

				parts.address.disabled = !fixed;
				parts.mask.disabled = !fixed;
				parts.gateway.disabled = !fixed;
				/* A FIXED ADDRESS HAS NO DHCP TO GIVE IT DNS SERVERS */
				if (fixed)
					parts.dns_fixed.checked = true;

				parts.dns_auto.disabled = fixed;
				parts.dns1.disabled = !parts.dns_fixed.checked;
				parts.dns2.disabled = !parts.dns_fixed.checked;
			};

			parts.auto = radio_input(body, "dlg_ip_mode", "dlg_ip_auto", lang_text(1437), adapter.dhcp);
			parts.fixed = radio_input(body, "dlg_ip_mode", "dlg_ip_fixed", lang_text(1438), !adapter.dhcp);
			body.appendChild(grid);
			parts.address = field(grid, lang_text(1445), text_input("dlg_ip_address", first.address));
			parts.mask = field(grid, lang_text(1439), text_input("dlg_ip_mask", first.mask || "255.255.255.0"));
			parts.gateway = field(grid, lang_text(1440), text_input("dlg_ip_gateway", adapter.gateways[0] || ""));
			parts.dns_auto = radio_input(body, "dlg_dns_mode", "dlg_dns_auto", lang_text(1441), adapter.dns_auto);
			parts.dns_fixed = radio_input(body, "dlg_dns_mode", "dlg_dns_fixed", lang_text(1442), !adapter.dns_auto);
			body.appendChild(dns_grid);
			parts.dns1 = field(dns_grid, lang_text(1443), text_input("dlg_ip_dns1", adapter.dns[0] || ""));
			parts.dns2 = field(dns_grid, lang_text(1444), text_input("dlg_ip_dns2", adapter.dns[1] || ""));
			body.appendChild(make("p", "hint", lang_text(1481)));
			[parts.auto, parts.fixed, parts.dns_auto, parts.dns_fixed].forEach(
				function(radio)
				{
					radio.addEventListener("change", update);
				}
			);
			update();
		},
		[
			{ text: lang_text(12), value: true, is_default: true },
			{ text: lang_text(13), value: null }
		],
		async function()
		{
			const	fixed = parts.fixed.checked;
			const	dns = [parts.dns1.value.trim(), parts.dns2.value.trim()];

			if (fixed && parts.gateway.value.trim() && !same_network(parts.address.value, parts.mask.value, parts.gateway.value))
			{
				await message_box(lang_text(1436, adapter.name), lang_text(1480), "warning");
				return (false);
			}
			return ((await run(
				"computer.ip",
				{
					id: adapter.id,
					name: adapter.name,
					dhcp: !fixed,
					address: parts.address.value.trim(),
					mask: parts.mask.value.trim(),
					gateway: parts.gateway.value.trim(),
					dns_auto: !parts.dns_fixed.checked,
					dns: dns
				},
				lang_text(1446, adapter.name)
			)).ok);
		}
	);
	await load_computer();
}

function
	render_time(fill)
{
	const	time = pc_info.time;
	const	select = by_id("pc_zone");
	const	domain = /^nt5ds$/i.test(time.sync || "");

	if (fill)
	{
		clear(select);
		time.zones.slice().sort(
			function(a, b)
			{
				return (b.bias - a.bias || a.name.localeCompare(b.name));
			}
		).forEach(
			function(zone)
			{
				const	option = make("option", "", zone.name);

				option.value = zone.id;
				select.appendChild(option);
			}
		);
		select.value = time.zone;
		by_id("pc_zone_auto").checked = !!time.auto;
		by_id("pc_time_server").value = time.server || "";
	}
	set_hidden(by_id("pc_zone_auto_row"), time.auto === null);
	select.disabled = time.auto !== null && by_id("pc_zone_auto").checked;
	by_id("pc_time_server").disabled = domain;
	set_hidden(by_id("pc_time_domain"), !domain);
}

/* WHAT CHANGED IN THE TIME BOX: THE AUTOMATIC ZONE, THE ZONE, THE SERVER */
async function
	save_time()
{
	const	time = pc_info.time;
	const	auto = by_id("pc_zone_auto").checked;
	const	server = by_id("pc_time_server").value.trim().replace(/\s+/g, " ");
	const	args = {};
	var		changed = false;

	if (time.auto !== null && auto !== !!time.auto)
	{
		args.auto = auto;
		changed = true;
	}
	if ((time.auto === null || !auto) && by_id("pc_zone").value && by_id("pc_zone").value !== time.zone)
	{
		args.zone = by_id("pc_zone").value;
		changed = true;
	}
	if (!by_id("pc_time_server").disabled && server !== time.server)
	{
		args.server = server;
		changed = true;
	}
	if (changed)
		await run("computer.time", args, lang_text(1475));

	await load_computer();
}

async function
	rename_dialog()
{
	var		input;

	await dialog(
		lang_text(1467),
		function(body)
		{
			const	grid = make("div", "form_grid");

			body.appendChild(grid);
			input = field(grid, lang_text(1468), text_input("dlg_pc_name", pc_info.name.next || pc_info.name.dns || pc_info.name.netbios));
			input.maxLength = 15;
			body.appendChild(make("p", "hint", lang_text(1469)));
		},
		[
			{ text: lang_text(12), value: true, is_default: true },
			{ text: lang_text(13), value: null }
		],
		async function()
		{
			const	name = input.value.trim();

			if (name === (pc_info.name.next || pc_info.name.dns))
				return (true);

			return ((await run("computer.name", { name: name }, lang_text(1470, name))).ok);
		}
	);
	await load_computer();
}

async function
	restart_computer()
{
	if (await confirm_box(lang_text(0), lang_text(1466), lang_text(1401)))
		await run("computer.restart", {});
}

/* SMB1: READ AND CHANGED IN THE HELPER'S OWN THREAD, SO IT IS ASKED AGAIN */
async function
	load_smb1()
{
	const	res = await call("computer.smb1");

	clearTimeout(pc_smb1_timer);
	pc_smb1_timer = 0;
	if (!res.ok)
		pc_smb1 = { known: false, running: false, error: res.error };
	else
		pc_smb1 = res.data;
	render_smb1();
	render_restart();
	if (pc_smb1.running)
		pc_smb1_timer = setTimeout(load_smb1, 1500);
}

function
	render_smb1()
{
	const	server = by_id("pc_smb1_server");
	const	client = by_id("pc_smb1_client");
	const	status = by_id("pc_smb1_status");
	const	data = pc_smb1;
	var		text = "";

	if (!data || (!data.known && !data.error))
	{
		server.disabled = true;
		client.disabled = true;
		status.textContent = lang_text(1457);
		status.classList.remove("error_text");
		return ;
	}
	if (data.known)
	{
		server.checked = data.server.on;
		client.checked = data.client.on;
	}
	server.disabled = !data.known || data.running || data.mode === "only";
	client.disabled = server.disabled;
	if (data.error)
		text = data.error;
	else if (data.running)
		text = lang_text(1458);
	else if (data.mode === "only")
		text = lang_text(1460);
	else if (data.restart || data.client.pending || data.server.pending)
		text = lang_text(1459);
	else if (data.mode === "single")
		text = lang_text(1461);
	status.textContent = text;
	status.classList.toggle("error_text", !!data.error);
}

/* ONE SIDE OF SMB1; TURNING IT ON ASKS FIRST */
async function
	change_smb1(side, box)
{
	const	args = {};

	if (box.checked && !(await confirm_box(lang_text(1453), lang_text(1462), lang_text(1463))))
	{
		box.checked = false;
		return ;
	}
	args[side] = box.checked;
	box.disabled = true;
	if ((await run("computer.smb1.set", args)).ok && pc_smb1)
		pc_smb1.running = true;

	render_smb1();
	await load_smb1();
}

function
	computer_start()
{
	by_id("pc_rename").addEventListener("click", rename_dialog);
	by_id("pc_restart").addEventListener("click", restart_computer);
	by_id("pc_refresh").addEventListener("click", load_computer);
	by_id("pc_ip_change").addEventListener("click", ip_dialog);
	by_id("pc_rdp").addEventListener("change", change_rdp);
	by_id("pc_rdp_nla").addEventListener("change", change_rdp);
	by_id("pc_time_save").addEventListener("click", save_time);
	by_id("pc_zone_auto").addEventListener(
		"change",
		function()
		{
			if (pc_info)
				render_time(false);
		}
	);
	by_id("pc_text_save").addEventListener(
		"click",
		async function()
		{
			await run("computer.text", { description: by_id("pc_description").value.trim(), owner: by_id("pc_owner").value.trim(), organization: by_id("pc_organization").value.trim() }, lang_text(1475));
			await load_computer();
		}
	);
	by_id("pc_support_save").addEventListener(
		"click",
		async function()
		{
			await run(
				"computer.support",
				{
					manufacturer: by_id("pc_manufacturer").value.trim(),
					model: by_id("pc_model").value.trim(),
					phone: by_id("pc_phone").value.trim(),
					hours: by_id("pc_hours").value.trim(),
					url: by_id("pc_url").value.trim()
				},
				lang_text(1475)
			);
			await load_computer();
		}
	);
	by_id("pc_notice_save").addEventListener(
		"click",
		async function()
		{
			await run("computer.notice", { caption: by_id("pc_notice_caption").value.trim(), text: by_id("pc_notice_text").value.trim().replace(/\r?\n/g, "\r\n") }, lang_text(1475));
			await load_computer();
		}
	);
	by_id("pc_smb1_server").addEventListener(
		"change",
		function()
		{
			change_smb1("smb1_server", by_id("pc_smb1_server"));
		}
	);
	by_id("pc_smb1_client").addEventListener(
		"change",
		function()
		{
			change_smb1("smb1_client", by_id("pc_smb1_client"));
		}
	);
}

/* SETTINGS AND ABOUT */

/* THE SETTINGS TAB SHOWS WHAT IS SAVED; THE ABOUT TAB THE VERSION */
function
	show_settings()
{
	const	settings = state.settings;
	const	line = by_id("set_check_text");

	by_id("about_version").textContent = lang_text(700, state.version || "-");
	if (!settings)
		return ;

	by_id("set_glass").checked = settings.glass && state.alpha;
	by_id("set_glass").disabled = !state.alpha;
	by_id("set_popups").checked = settings.popups && state.alpha;
	by_id("set_popups").disabled = !state.alpha;
	set_hidden(by_id("set_no_alpha"), state.alpha);
	/* THE INTERNET EXPLORER WINDOW SAYS WHY, NOT "THIS WEBVIEW2 RUNTIME" */
	by_id("set_no_alpha").setAttribute("data-lang", state.classic ? "623" : "605");
	by_id("set_no_alpha").textContent = lang_text(state.classic ? 623 : 605);
	by_id("set_updates").checked = settings.updates;
	by_id("set_language").value = settings.language || "";
	set_hidden(by_id("set_restart"), !update_answer || update_answer.result !== 1);
	if (!update_answer)
		line.textContent = "";
	else if (update_answer.result === 1)
		line.textContent = lang_text(614, update_answer.tag);
	else if (update_answer.result === 2)
		line.textContent = lang_text(616, update_answer.tag);
	else
		line.textContent = lang_text(617) + " " + lang_text(618, state.version);
}

/* SAVES ONE SETTING (MODULES/SETTINGS.H) AND SHOWS WHAT IT CHANGED */
async function
	change_setting(name, value)
{
	var		data = null;

	try
	{
		data = await usrmngr.setting(name, String(value));
	}
	catch (error)
	{
		data = null;
	}
	if (!data)
		return ;

	apply_state(data);
	say(lang_text(622));
}

/* ONLY ASKS GITHUB; THE UPDATE ITSELF HAPPENS AT THE NEXT START */
async function
	check_updates()
{
	const	button = by_id("set_check");

	button.disabled = true;
	set_hidden(by_id("set_restart"), true);
	by_id("set_check_text").textContent = lang_text(613);
	try
	{
		update_answer = await usrmngr.update_check();
	}
	catch (error)
	{
		update_answer = null;
	}
	if (!update_answer)
		update_answer = { result: 0, tag: "" };
	button.disabled = false;
	show_settings();
}

function
	settings_start()
{
	[["set_glass", "glass"], ["set_popups", "popups"], ["set_updates", "updates"]].forEach(
		function(pair)
		{
			by_id(pair[0]).addEventListener(
				"change",
				function()
				{
					change_setting(pair[1], by_id(pair[0]).checked ? "1" : "0");
				}
			);
		}
	);
	by_id("set_language").addEventListener(
		"change",
		function()
		{
			change_setting("language", by_id("set_language").value);
		}
	);
	by_id("set_check").addEventListener("click", check_updates);
	[["set_restart", "app:restart"], ["set_devtools", "app:devtools"], ["about_github", "app:github"], ["about_mail", "app:mail"]].forEach(
		function(pair)
		{
			by_id(pair[0]).addEventListener(
				"click",
				function()
				{
					window.webview.send(pair[1]);
				}
			);
		}
	);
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
			close.setAttribute("aria-label", "Close"); /* 7.css'S GLYPH */
			if (state.classic)
				close.textContent = "r"; /* MARLETT'S CLOSE (classic.css) */
			close.title = lang_text(11);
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

				if (closed)
					return ;

				/* CLOSE (X, ESC, ALT+F4) ALWAYS WORKS: WHAT RUNS GOES ON BEHIND */
				if (busy && value !== null)
					return ;

				if (!busy && before_close && value !== null)
				{
					busy = true;
					footer.querySelectorAll("button").forEach(
						function(button)
						{
							button.disabled = true;
						}
					);
					keep = await before_close(value);
					if (closed)
						return ;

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
						set_hidden(modal_layer, true);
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

				if (event.key === "Escape" || event.key === "Esc") /* "Esc": IE */
				{
					event.preventDefault();
					finish(null);
				}
				else if (
					event.key === "Enter" &&
					event.target.tagName !== "BUTTON" &&
					event.target.tagName !== "TEXTAREA" &&
					!event.target.hasAttribute("data-own-enter")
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

	if (
		state.popups &&
		(!state.settings || state.settings.popups) &&
		typeof(window.open) === "function"
	)
		view = await open_popup(win, title);
	if (!view)
	{
		document.addEventListener("keydown", on_key, true);
		modal_layer.appendChild(win);
		set_hidden(modal_layer, false);
		center_dialog(win);
		return (null);
	}
	view.document.addEventListener("keydown", on_key, true);
	popup_closers[view.name] = on_close;
	return (view);
}

/*
** IE 9 AND OLDER: NO FLEXBOX, AND IE 8 AND OLDER NO transform EITHER. THE
** DIALOG STANDS AT THE MIDDLE BY ITS LEFT EDGE (classic.css), SO HALF ITS
** WIDTH MOVES IT BACK. THE WIDTH IS TAKEN AT THE LEFT OF THE PAGE: AT THE
** MIDDLE IT WOULD ONLY HAVE HALF THE PAGE TO GROW IN
*/
function
	center_dialog(win)
{
	var		width;

	if (!no_flex)
		return ;

	win.style.left = "0px";
	width = win.offsetWidth;
	win.style.left = "";
	win.style.marginLeft = -Math.round(width / 2) + "px";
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
	set_hidden(modal_layer, false);
	modal_layer.appendChild(win);
	box = win.getBoundingClientRect();
	win.remove();
	modal_layer.classList.remove("measuring");
	set_hidden(modal_layer, !modal_layer.firstChild);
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
		[{ text: lang_text(12), value: true, is_default: true }]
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
			{ text: yes_text || lang_text(14), value: true, is_default: true },
			{ text: lang_text(13), value: false }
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
	state.classic = !!data.classic;
	state.popups = !!data.popups;
	state.updated = data.updated || null;
	state.version = data.version || "";
	state.settings = data.settings || state.settings || null;
	state.drop = data.worker !== "self";
	state.me = data.me || "";
	html.dataset.maximized = data.maximized ? "1" : "0";
	max_button.setAttribute("aria-label", data.maximized ? "Restore" : "Maximize"); /* 7.css'S GLYPH */
	max_button.title = data.maximized ? lang_text(10) : lang_text(8);
	html.dataset.glass = state.glass ? "1" : "0";
	html.dataset.alpha = state.alpha ? "1" : "0";
	html.classList.toggle("classic", state.classic);
	app_window.classList.toggle("glass", state.glass);
	send_glass();
	choose_lang();
	show_mode();
	show_settings();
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
	status_mode.textContent = can_change() ? lang_text(18) : lang_text(19);
	set_hidden(info_bar, can_change());
	if (state.worker === "declined")
		info_text.textContent = lang_text(22);
	else if (state.worker === "failed")
		info_text.textContent = lang_text(23, state.error ? " (" + message_text(state.error) + ")" : "");
	else
		info_text.textContent = lang_text(24);

	drop_hint.textContent = state.drop ?
		lang_text(311) :
		lang_text(312);
	/* THE INTERNET EXPLORER WINDOW: NOTHING CAN BE DROPPED ON IT */
	if (state.classic)
	{
		drop_hint.textContent = lang_text(358);
		document.querySelector(".drop_title").setAttribute("data-lang", "357");
		document.querySelector(".drop_title").textContent = lang_text(357);
	}
}

async function
	elevate()
{
	say(lang_text(25));
	apply_state(await usrmngr.elevate());
	if (can_change())
	{
		say(lang_text(26));
		await load_accounts();
	}
	else
		say(state.error ? message_text(state.error) : lang_text(27), true);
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
			set_class(tab, "tab_on", is_it); /* IE 6: NO [aria-selected] */
			set_hidden(by_id(tab.getAttribute("aria-controls")), !is_it);
		}
	);
	if (panel_id === "tab_shares")
		load_shares();
	else if (panel_id === "tab_printers")
		load_printers();
	else if (panel_id === "tab_sessions")
		load_sessions();
	else if (panel_id === "tab_servers")
		load_servers();
	else if (panel_id === "tab_mail")
		load_mail();
	else if (panel_id === "tab_logs")
		load_logs(false);
	else if (panel_id === "tab_computer")
		load_computer();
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
	title_text.textContent = lang_text(28, accounts.computer);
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
		return (lang_text(111));

	if (user.locked)
		return (lang_text(112));

	return (lang_text(113));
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
			name_cell.appendChild(document.createTextNode(user.me ? lang_text(116, user.name) : user.name));
			row.appendChild(name_cell);
			row.appendChild(make("td", "", user.full_name));
			row.appendChild(make("td", "", user.description));
			row.appendChild(make("td", "", user_status(user)));
			row.appendChild(make("td", "", user.admin ? lang_text(14) : lang_text(15)));
			row.appendChild(make("td", "", user.hidden ? lang_text(114) : lang_text(115)));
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
	by_id("user_toggle").textContent = (user && !user.enabled) ? lang_text(104) : lang_text(103);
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
		is_new ? lang_text(200) : lang_text(201, user.name),
		function(body)
		{
			const	grid = make("div", "form_grid");
			const	options = make("div", "dialog_body");
			const	groups = make("div", "groups_box has-scrollbar");

			inputs.name = field(grid, lang_text(202), text_input("dlg_name", is_new ? "" : user.name));
			inputs.full_name = field(grid, lang_text(203), text_input("dlg_full", is_new ? "" : user.full_name));
			inputs.description = field(grid, lang_text(204), text_input("dlg_description", is_new ? "" : user.description));
			if (is_new)
			{
				inputs.password = field(grid, lang_text(205), text_input("dlg_password", "", "password"));
				inputs.confirm = field(grid, lang_text(206), text_input("dlg_confirm", "", "password"));
			}
			body.appendChild(grid);
			inputs.must_change = check_input(options, "dlg_must", lang_text(207), !is_new && user.must_change);
			inputs.cant_change = check_input(options, "dlg_cant", lang_text(208), is_new ? true : user.cant_change);
			inputs.never_expires = check_input(options, "dlg_never", lang_text(209), is_new ? true : user.never_expires);
			inputs.disabled = check_input(options, "dlg_disabled", lang_text(210), !is_new && !user.enabled);
			inputs.hidden = check_input(options, "dlg_hidden", lang_text(211), !is_new && user.hidden);
			if (!is_new && user.locked)
				inputs.unlock = check_input(options, "dlg_unlock", lang_text(212), true);

			if (!is_new && user.me)
				inputs.disabled.disabled = true;

			body.appendChild(options);
			body.appendChild(make("p", "pane_title", lang_text(213)));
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
			{ text: lang_text(12), value: true, is_default: true },
			{ text: lang_text(13), value: false }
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
					await message_box(lang_text(200), lang_text(214), "warning");
					return (false);
				}
				args.name = inputs.name.value.trim();
				args.password = inputs.password.value;
				res = await run("users.create", args, lang_text(215, args.name));
			}
			else
			{
				args.name = user.name;
				args.new_name = inputs.name.value.trim();
				if (inputs.unlock)
					args.unlock = inputs.unlock.checked;

				res = await run("users.update", args, lang_text(216, args.new_name));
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
		lang_text(217, user.name),
		function(body)
		{
			const	grid = make("div", "form_grid");

			first = field(grid, lang_text(218), text_input("dlg_new_password", "", "password"));
			second = field(grid, lang_text(206), text_input("dlg_new_confirm", "", "password"));
			body.appendChild(grid);
			if (user.me)
				body.appendChild(make("p", "hint", lang_text(219)));
		},
		[
			{ text: lang_text(12), value: true, is_default: true },
			{ text: lang_text(13), value: false }
		],
		async function(value)
		{
			if (!value)
				return (true);

			if (first.value !== second.value)
			{
				await message_box(lang_text(220), lang_text(214), "warning");
				return (false);
			}
			return ((await run("users.password", { name: user.name, password: first.value }, lang_text(221, user.name))).ok);
		}
	);
}

async function
	toggle_user()
{
	const	user = find_user(selected_user);

	if (!user)
		return ;

	await run("users.update", { name: user.name, enabled: !user.enabled }, user.enabled ? lang_text(117, user.name) : lang_text(118, user.name));
	await load_accounts();
}

async function
	delete_user()
{
	const	user = find_user(selected_user);

	if (
		!user ||
		!await confirm_box(lang_text(222), lang_text(223, user.name), lang_text(33))
	)
		return ;

	if ((await run("users.delete", { name: user.name }, lang_text(224, user.name))).ok)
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
			item.title = lang_text(324);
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
							set_class(other, "picked", false);
						}
					);
					item.setAttribute("aria-selected", "true");
					set_class(item, "picked", true); /* IE 6: NO [aria-selected] */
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
	say(lang_text(325, path));
	res = await call("acl.get", { path: path });
	if (!res.ok)
	{
		say(res.error, true);
		await message_box(lang_text(2), res.error, "error");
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
		return (lang_text(326));

	if (entry.type === "deny")
		return (lang_text(327));

	return (lang_text(328));
}

function
	render_acl()
{
	set_hidden(drop_zone, !!acl);
	set_hidden(acl_view, !acl);
	if (!acl)
		return ;

	by_id("object_icon").className = "object_icon " + (acl.is_dir ? "icon_folder" : "icon_file");
	by_id("object_path").textContent = acl.path;
	by_id("object_path").title = acl.path;
	by_id("owner_name").textContent = acl.owner ? account_label(acl.owner) : lang_text(329);
	acl_inherit.checked = !acl.protected;
	by_id("acl_undo").disabled = !acl.can_undo;
	set_hidden(by_id("acl_reset"), !acl.is_dir);
	clear(acl_body);
	if (acl.null_dacl)
	{
		const	row = make("tr", "empty_row");
		const	cell = make("td", "", lang_text(330));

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
				name_cell.textContent = lang_text(331, entry.ace_type);

			row.appendChild(name_cell);
			row.appendChild(make("td", "", entry.rights ? lang_text(rights_names[entry.rights]) : ""));
			row.appendChild(make("td", "", entry.inherited ? (entry.inherited_from || lang_text(332)) : lang_text(333)));
			row.appendChild(make("td", "", acl.is_dir ? lang_text(applies_names[entry.applies]) : lang_text(334)));
			if (entry.inherited)
			{
				row.classList.add("dimmed");
				row.title = lang_text(335, entry.inherited_from || lang_text(336));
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
		{ value: "full", text: lang_text(rights_names.full) },
		{ value: "modify", text: lang_text(rights_names.modify) },
		{ value: "read_execute", text: lang_text(rights_names.read_execute) }
	];
	if (acl.is_dir)
		rights_options.push({ value: "list", text: lang_text(rights_names.list) });

	rights_options.push({ value: "read", text: lang_text(rights_names.read) });
	rights_options.push({ value: "write", text: lang_text(rights_names.write) });
	rights_options.push({ value: "read_write", text: lang_text(rights_names.read_write) });
	if (entry && entry.rights === "special")
		rights_options.push({ value: "special", text: lang_text(400) });

	await dialog(
		entry ? lang_text(401, acl.path) : lang_text(402, acl.path),
		function(body)
		{
			const	grid = make("div", "form_grid");
			var		options = account_options(null);
			var		sid = entry ? entry.account.sid : preset_sid;

			/* AN ACCOUNT NOT IN THE LIST (A DELETED ONE): KEEP IT SELECTABLE */
			if (sid && !find_account(sid))
				options.unshift({ value: sid, text: entry ? account_label(entry.account) : sid });

			account_select = field(grid, lang_text(403), select_input("dlg_account", options, sid || ""));
			type_select = field(grid, lang_text(404), select_input("dlg_type", [
				{ value: "allow", text: lang_text(326) },
				{ value: "deny", text: lang_text(327) }
			], entry ? entry.type : "allow"));
			rights_select = field(grid, lang_text(405), select_input("dlg_rights", rights_options, entry ? entry.rights : "modify"));
			if (acl.is_dir)
			{
				applies_select = field(grid, lang_text(406), select_input("dlg_applies", Object.keys(applies_names).map(
					function(key)
					{
						return ({ value: key, text: lang_text(applies_names[key]) });
					}
				), entry ? entry.applies : "all"));
			}
			body.appendChild(grid);
			if (entry)
				body.appendChild(make("p", "hint", lang_text(407)));
		},
		[
			{ text: lang_text(12), value: true, is_default: true },
			{ text: lang_text(13), value: false }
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

			return (await acl_change("acl.save", args, lang_text(408)));
		}
	);
}

async function
	remove_entry()
{
	const	entry = (acl && selected_entry !== null) ? acl.entries[selected_entry] : null;

	if (
		!entry ||
		!await confirm_box(lang_text(409), lang_text(410, entry_type_text(entry).toLocaleLowerCase(lang), account_label(entry.account)), lang_text(34))
	)
		return ;

	await acl_change("acl.delete", {
		index: entry.index,
		expect: { sid: entry.account.sid, mask: entry.mask, flags: entry.flags }
	}, lang_text(411));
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
		await acl_change("acl.inheritance", { enabled: true }, lang_text(412));
		return ;
	}
	answer = await dialog(
		lang_text(413),
		function(body)
		{
			const	row = make("div", "message_row");

			row.appendChild(make("span", "message_icon warning"));
			row.appendChild(make("p", "", lang_text(414)));
			body.appendChild(row);
		},
		[
			{ text: lang_text(35), value: "copy", is_default: true },
			{ text: lang_text(34), value: "remove" },
			{ text: lang_text(13), value: null }
		]
	);
	if (!answer)
	{
		acl_inherit.checked = true;
		return ;
	}
	await acl_change("acl.inheritance", { enabled: false, keep: answer === "copy" }, lang_text(415));
}

async function
	owner_dialog()
{
	var		select;

	if (!acl)
		return ;

	await dialog(
		lang_text(416),
		function(body)
		{
			const	grid = make("div", "form_grid");

			select = field(grid, lang_text(417), select_input("dlg_owner", account_options(["user", "group"]), acl.owner ? acl.owner.sid : ""));
			body.appendChild(grid);
			body.appendChild(make("p", "hint", lang_text(418)));
		},
		[
			{ text: lang_text(12), value: true, is_default: true },
			{ text: lang_text(13), value: false }
		],
		async function(value)
		{
			if (!value)
				return (true);

			return (await acl_change("acl.owner", { sid: select.value }, lang_text(419)));
		}
	);
}

async function
	reset_children()
{
	if (
		!acl ||
		!await confirm_box(lang_text(420), lang_text(421, acl.path), lang_text(422))
	)
		return ;

	say(lang_text(423, acl.path));
	await acl_change("acl.reset_children", {}, lang_text(424));
}

async function
	browse(kind)
{
	const	path = await usrmngr.browse(kind, kind === "folder" ? lang_text(337) : lang_text(338));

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
			acl_change("acl.undo", {}, lang_text(425));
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
					message_box(lang_text(37), lang_text(38), "warning");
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
				message_box(lang_text(37), lang_text(39), "warning");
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
			if (item.type === "deny")
		return (lang_text(514, item.account.name, lang_text(share_rights_names[item.rights])));

	return (item.account.name + ": " + lang_text(share_rights_names[item.rights]));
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
		const	cell = make("td", "", lang_text(515));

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
			row.appendChild(make("td", "", share.encrypted ? lang_text(14) : lang_text(15)));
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
	by_id("share_encrypt").textContent = (share && share.encrypted) ? lang_text(516) : lang_text(502);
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
	say(lang_text(30));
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
		lang_text(517),
		function(body)
		{
			body.appendChild(make("p", "", lang_text(518)));
			lines.forEach(
				function(line, index)
				{
					const	row = make("div", "form_row");
					const	code = make("div", "code_line", line);
					const	button = make("button", "", lang_text(35));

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
						body.appendChild(make("p", "", lang_text(519)));
				}
			);
			body.appendChild(make("p", "hint", lang_text(520)));
		},
		[{ text: lang_text(12), value: true, is_default: true }]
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
		lang_text(522),
		function(body)
		{
			const	grid = make("div", "form_grid");
			const	folder_row = make("div", "form_row");
			const	browse_button = make("button", "", lang_text(523));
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
			grid.appendChild(make("label", "", lang_text(524)));
			grid.appendChild(folder_row);
			name = field(grid, lang_text(525), text_input("dlg_share_name", ""));
			account = field(grid, lang_text(526), select_input("dlg_share_account", account_options(["user", "group"]), first_user ? first_user.sid : ""));
			rights = field(grid, lang_text(527), select_input("dlg_share_rights", [
				{ value: "full", text: lang_text(511) },
				{ value: "change", text: lang_text(512) },
				{ value: "read", text: lang_text(513) }
			], "full"));
			body.appendChild(grid);
			encrypt = check_input(body, "dlg_share_encrypt", lang_text(528), true);
			ntfs = check_input(body, "dlg_share_ntfs", lang_text(529), true);
			body.appendChild(make("p", "hint", lang_text(530)));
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
			{ text: lang_text(521), value: true, is_default: true },
			{ text: lang_text(13), value: false }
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
				encrypt: encrypt.checked,
				folder: ntfs.checked
			}, lang_text(531, name.value.trim()));
			if (!res.ok)
				return (false);

			await folder_result(res.data, account.value);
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

/*
** WHAT THE HELPER DID ON THE FOLDER ITSELF (folder IN shares.create AND
** shares.access): A GROUP LIKE EVERYONE IS LEFT OUT, A FAILURE IS TOLD
*/
async function
	folder_result(data, sid)
{
	const	account = find_account(sid);
	const	name = account ? account_label(account) : sid;

	if (!data || !data.folder)
		return ;

	if (data.folder === "broad")
		say(lang_text(542, name), true);
	else if (data.folder === "failed")
		await message_box(lang_text(3), lang_text(543, data.folder_error || ""), "warning");
}

/* WHO CAN CONNECT TO ONE SHARE */
async function
	access_dialog(share)
{
	var		table_body;
	var		add_account;
	var		add_rights;
	var		add_folder;

	var		busy = false;

	/* ONE CHANGE AT A TIME: A CLICK WHILE ONE RUNS IS LEFT OUT */
	async function
		change(sid, rights)
	{
		const	folder = !!rights && add_folder.checked;
		var		res;

		if (busy)
			return ;

		busy = true;
		try
		{
			res = await run("shares.access", { name: share.name, sid: sid, rights: rights, folder: folder }, lang_text(532), folder ? lang_text(544) : "");
			if (res.ok && folder)
				await folder_result(res.data, sid);

			if (res.ok)
			{
				await load_shares();
				share = find_share(share.name) || share;
			}
		}
		finally
		{
			busy = false;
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
					{ value: "full", text: lang_text(511) },
					{ value: "change", text: lang_text(512) },
					{ value: "read", text: lang_text(513) }
				], item.rights);
				const	remove = make("button", "", lang_text(34));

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
		lang_text(533, share.name),
		function(body)
		{
			const	table = make("table", "list_table access_table");
			const	head = make("thead");
			const	head_row = make("tr");
			const	add_row = make("div", "form_row");
			const	add_button = make("button", "", lang_text(534));

			[lang_text(36), lang_text(316), ""].forEach(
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
				{ value: "full", text: lang_text(511) },
				{ value: "change", text: lang_text(512) },
				{ value: "read", text: lang_text(513) }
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
			add_folder = check_input(body, "dlg_access_folder", lang_text(529), true);
			body.appendChild(make("p", "hint", lang_text(535)));
			fill();
		},
		[{ text: lang_text(11), value: true, is_default: true }]
	);
}

async function
	toggle_encrypt()
{
	const	share = find_share(selected_share);

	if (!share)
		return ;

	await run("shares.encrypt", { name: share.name, on: !share.encrypted }, share.encrypted ? lang_text(536) : lang_text(537));
	await load_shares();
}

async function
	delete_share()
{
	const	share = find_share(selected_share);

	if (
		!share ||
		!await confirm_box(lang_text(538), lang_text(539, share.name, share.connected ? lang_text(540, share.connected) : ""), lang_text(504))
	)
		return ;

	if ((await run("shares.delete", { name: share.name }, lang_text(541, share.name))).ok)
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

			if (event.key === "Delete" || event.key === "Del") /* "Del": IE */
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
	old_engine_start();
	window_start();
	tabs_start();
	users_start();
	permissions_start();
	shares_start();
	printers_start();
	sessions_start();
	servers_start();
	mail_start();
	logs_start();
	computer_start();
	drop_start();
	keys_start();
	selection_guard_start();
	context_menu_start();
	popups_start();
	settings_start();
	render_acl();
	apply_state(await usrmngr.state());
	await load_accounts();
	if (state.updated && !status_text.textContent)
		say(lang_text(29, state.updated));
	if (!status_text.textContent)
		say(lang_text(17));
}

/*
** THE IE WINDOW ON OLD WINDOWS: IE 9 AND OLDER HAVE NO FLEXBOX, SO THE PAGE
** GETS no_flex AND classic.css LAYS IT OUT WITH PLAIN BLOCKS. WHAT THE PAGE
** STARTS HIDDEN GETS is_hidden TOO (SEE set_hidden())
*/
function
	old_engine_start()
{
	const	all = document.getElementsByTagName("*");
	var		index;

	no_flex = typeof(html.style.flex) !== "string" && typeof(html.style.msFlex) !== "string";
	set_class(html, "no_flex", no_flex);
	for (index = 0; index < all.length; index++)
		if (typeof(all[index].getAttribute("hidden")) === "string")
			set_class(all[index], "is_hidden", true);
}

/*
** IE 9 AND OLDER HAVE NO user-select: A SELECTION THAT DOES NOT START IN A
** TEXT BOX, A TEXT AREA OR A COMMAND LINE TO COPY IS STOPPED HERE. ELSEWHERE
** THE CSS ALREADY DOES IT, AND THIS CHANGES NOTHING.
*/
function
	selection_guard_start()
{
	document.addEventListener(
		"selectstart",
		function(event)
		{
			var		node = event.target || event.srcElement;

			while (node && node.nodeType !== 1)
				node = node.parentNode;

			while (node && node !== document.body)
			{
				if (
					node.tagName === "INPUT" ||
					node.tagName === "TEXTAREA" ||
					(" " + node.className + " ").indexOf(" code_line ") >= 0
				)
					return ;

				node = node.parentNode;
			}
			event.preventDefault();
		}
	);
}

/*
** STARTS THE PAGE ONCE usrmngr.* IS THERE. WEBVIEW2 ADDS IT BEFORE THE PAGE
** RUNS. THE INTERNET EXPLORER CONTROL CAN NOT: THE PAGE ASKS FOR IT WITH
** "__wvready" (webview-c'S HANDSHAKE) AND WAITS A MOMENT FOR IT TO ARRIVE.
** usrmngr.browse IS THE LAST ONE main.c BINDS.
*/
function
	start_when_bound(tries)
{
	if (window.usrmngr && window.usrmngr.browse)
	{
		main();
		return ;
	}

	if (tries === 0)
	{
		try
		{
			window.external.invoke("__wvready");
		}
		catch (error) {}
	}

	if (tries < 400)
		setTimeout(
			function()
			{
				start_when_bound(tries + 1);
			},
			25
		);
}

start_when_bound(0);
