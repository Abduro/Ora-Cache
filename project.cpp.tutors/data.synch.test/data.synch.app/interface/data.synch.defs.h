#ifndef _DATA_SYNCH_DEFS_H_INCLUDED
#define _DATA_SYNCH_DEFS_H_INCLUDED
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

namespace data { namespace synch { namespace defs {

	using namespace ::shared::types;
	using namespace ::shared::sys_core;
	using CError  = ::shared::sys_core::CError;
	using TError  = const CError;

}}}

#endif/*_DATA_SYNCH_DEFS_H_INCLUDED*/