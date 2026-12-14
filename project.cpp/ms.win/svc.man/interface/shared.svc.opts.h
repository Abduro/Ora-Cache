#ifndef _SHARED_SVC_CRT_H_INCLUDED
#define _SHARED_SVC_CRT_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 6-Jun-2016 at 11:25:42a, UTC+7, Phuket, Rawai, Monday;
	This is Shared system service create data interface declaration file.
	( project: https://thefileguardian.com )
	-----------------------------------------------------------------------------
	Adopted to Ebo Pack on 12-Dec-2026 at 16:19:41.444, UTC+4, Batumi, Saturday;
*/
#include "shared.svc.defs.h"

namespace shared { namespace service { using namespace ::shared::service::defs;

	using CProperty = ::shared::common::CProperty;
	/* Google AI recommendation:
	   If these types are lightweight wrappers just holding DWORD values and defaults, combine them into one CServiceOptions class (using enum class inside it for type safety).
	   If they genuinely need to be separate classes, use CControlOptions, CStartMode, and CServiceType to accurately reflect which ones are bitmasks versus single-choice selections.
	*/
	class CCtrlOptions : public CProperty { typedef CProperty TBase;
	public:
		enum e_options : dword_t {
			eStoppable   = SERVICE_ACCEPT_STOP          ,   // accepts a stop of a service;
			eCanContinue = SERVICE_ACCEPT_PAUSE_CONTINUE,   // pause and continue control are available through properties of SC console;
			eCanShutdown = SERVICE_ACCEPT_SHUTDOWN      ,   // unloading is acceptable;
			e_apply_all  = eStoppable | eCanContinue | eCanShutdown
		};
		CCtrlOptions (void); const CCtrlOptions (const CCtrlOptions&) = delete; CCtrlOptions (CCtrlOptions&&) = delete; ~CCtrlOptions (void) = default;

	private:
		CCtrlOptions& operator = (const CCtrlOptions&) = delete; CCtrlOptions& operator = (CCtrlOptions&&) = delete;
	};
}}

#endif/*_SHARED_SVC_CRT_H_INCLUDED*/