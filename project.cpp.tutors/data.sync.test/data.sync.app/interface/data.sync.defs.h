#ifndef _DATA_SYNC_DEFS_H_INCLUDED
#define _DATA_SYNC_DEFS_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 15-Dec-2026 at 14:47:28.562, UTC+4, Batumi, Tuesday;
	This is data synchronization desktop application common definitions' file;
*/
#include <atlbase.h>      // https://learn.microsoft.com/en-us/cpp/atl/reference/atl-classes ;
#include <atlwin.h>       // https://learn.microsoft.com/en-us/cpp/atl/reference/cwindow-class ;
#include <atlstr.h>       // https://learn.microsoft.com/en-us/cpp/atl-mfc-shared/reference/cstringt-class ;
#include <cstdint>
#include <tchar.h>

#include "shared.dbg.h"
#include "shared.types.h"
#include "sys.error.h"
#include "sys.registry.h"
#include "sfx.tabs.ctrl.h"
#include "shared.str.ext.h"
#include "shared.types.h"

#include "wnd.base.h"
#include "wnd.res.h"

#include "com.svc.base.h"

namespace data { namespace sync { namespace defs {

	using namespace ::shared::types;
	using namespace ::shared::sys_core;
	using CError  = ::shared::sys_core::CError;
	using TError  = const CError;

	using CPadding = ::ex_ui::controls::layout::CPadding_of_rect;
	using CTabbed  = ::ex_ui::controls::sfx::tabbed::CControl;
	using CWndBase = ::ex_ui::popup::CWndBase;

	using IDrawEvtSink = ex_ui::message::handlers::draw::IDrawEventSink;
	using IFormEvtSink = ex_ui::message::handlers::frame::IFrameEventSink;
	using ILifeEvtSink = ex_ui::message::handlers::life::ILifeEvtSink;
	using IMenuEvtSink = ex_ui::message::handlers::menu::IMenuEventSink;
	using ISysEvtSink  = ex_ui::message::handlers::IMsgSysEventSink;

namespace cfg {
	const uint16_t u_page_count = 2;   // this is the number of tab control pages;
	const uint16_t u_border_thick = 1; // tab control border thickness;
}
	// https://learn.microsoft.com/en-us/cpp/preprocessor/hash-if-hash-elif-hash-else-and-hash-endif-directives-c-cpp ;
	// https://en.cppreference.com/w/cpp/preprocessor/conditional ; << good example(s);

	#define _test_case_lvl 0  // tabbed control is created with required number of tab pages (stubs only);
}}}

#endif/*_DATA_SYNC_DEFS_H_INCLUDED*/