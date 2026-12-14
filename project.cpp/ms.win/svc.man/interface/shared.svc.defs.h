#ifndef _SHARED_SVC_DEFS_H_INCLUDED
#define _SHARED_SVC_DEFS_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 12-Dec-2026 at 15:07:01.378, UTC+4, Batumi, Saturday;
	This is Ebo Pack shared generic service definitions class declaration file;
*/
#include "shared.defs.h"
#include "shared.dbg.h"
#include "shared.props.h"
#include "shared.types.h"
#include "sys.error.h"
#include "sys.mem.heap.h"

namespace shared { namespace service { namespace defs {

	using namespace ::shared::types;

	using CError = ::shared::sys_core::CError;
	using TError = const CError;

	typedef SC_HANDLE svc_ptr_t;

}}}

#endif/*_SHARED_SVC_DEFS_H_INCLUDED*/