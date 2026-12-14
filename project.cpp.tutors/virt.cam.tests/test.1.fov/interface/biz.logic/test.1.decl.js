/*
	Created by Tech_dog (ebontrop@gmail.com) on 11-Dec-2026 at 08:57:15.320, UTC+4, Batumi, Friday;
	This is virtual camera FOV test common JavaScript declaration file.
	-----------------------------------------------------------------------------
	***important***:
	The following files must be incloded to HTML page before this one:
	1) root.0.utils.js;   << for rounding a rectangle;
	2) root.0.status.js;  << for output of a text to status bar control;
	3) root.0.body.js;    << for getting an HTML page caption rectangle;
	4) root.0.rulers.js;  << for getting rulers HTML canvas that shows rulers and active object movement cross;
*/
const monitor_id = "img_monitor";
const viewer_id  = "img_viewer";
const wedge_id   = "wedge-leyer";

var the_monitor  = document.getElementById(monitor_id);
var the_viewer   = document.getElementById(viewer_id);
var wedge_leyer  = document.getElementById(wedge_id);
