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

		bool Can_stop (void) const;
		bool Can_resume (void) const;
		bool Can_shutup (void) const;

		bool Is_set (void) const; // by default, in constructor of this class, the value is set to 'e_apply_all';

		static bool Is_accepted (const dword_t _value);
		static CString To_str (const dword_t _options);
	private:
		CCtrlOptions& operator = (const CCtrlOptions&) = delete; CCtrlOptions& operator = (CCtrlOptions&&) = delete;
	};

	class CStartMode : public CProperty { typedef CProperty TBase;
	public:
		// https://learn.microsoft.com/en-us/windows/win32/api/winsvc/ns-winsvc-query_service_configW ;
		/*Important: values for driver services are not included! */
		enum e_modes : dword_t {
			eAutoStart   = SERVICE_AUTO_START  ,   // starts on operating system loading;
			eDisabled    = SERVICE_DISABLED    ,   // a service that cannot be started, otherwise error 'ERROR_SERVICE_DISABLED' occurs;
			eOnDemand    = SERVICE_DEMAND_START,   // manual start is acceptable; sets as *default* value;
		};
		CStartMode (void); const CStartMode (const CStartMode&) = delete; CStartMode (CStartMode&&) = delete; ~CStartMode (void) = default;

		e_modes Get (void) const;     // gets a currently set a startup mode;
		bool Is_set (void) const;     // by default, in constructor of this class, the value is set to 'eOnDemand';
		bool    Set (const dword_t);  // sets a startup mode, returns 'true' in case of change;

		static bool Is_accepted (const dword_t _value);
		static CString To_str (const dword_t _mode);

	private:
		CStartMode& operator = (const CStartMode&) = delete; CStartMode& operator = (CStartMode&&) = delete;
	};

	class CServiceType : public CProperty { typedef CProperty TBase;
	public:
		// https://learn.microsoft.com/en-us/windows/win32/services/interactive-services ;
		// https://learn.microsoft.com/en-us/windows/win32/api/winsvc/ns-winsvc-query_service_configW ;
		enum e_types : dword_t { // this is the only required service types, not all of them, actually, 'SERVICE_WIN32_OWN_PROCESS' is in use;
			eKernelDrv   = SERVICE_KERNEL_DRIVER        ,   // runs as kernel mode driver;
			eService     = SERVICE_WIN32_OWN_PROCESS    ,   // runs as user mode service;
		};
		CServiceType (void); const CServiceType (const CServiceType&) = delete; CServiceType (CServiceType&&) = delete; ~CServiceType (void) = default;

		e_types Get (void) const;     // gets a currently set a service type; it ignores other service types which are not presented in the enumeration;
		bool Is_set (void) const;     // by default, in constructor of this class, the value is set to 'eService';
		bool    Set (const dword_t);  // sets a service type, returns 'true' in case of change;

		bool Is_driver (void) const;
		bool Is_service (void) const;

		static bool Is_accepted (const dword_t _value);
		static CString To_str (const e_types);

	private:
		CServiceType& operator = (const CServiceType&) = delete; CServiceType& operator = (CServiceType&&) = delete;
	};
}}

#endif/*_SHARED_SVC_CRT_H_INCLUDED*/