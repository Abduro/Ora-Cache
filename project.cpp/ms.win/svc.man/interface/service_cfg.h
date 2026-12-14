#ifndef _SERVICE_CFG_H_INCLUDED
#define _SERVICE_CFG_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 13-Dec-2026 at 08:15:46.893, UTC+4, Batumi, Sunday;
	This is Ebo Pack system service configuration information interface declaration file.
*/
#include "shared.svc.defs.h"

namespace shared { namespace service { using namespace ::shared::service::defs;

	class CErrCtrl {
	public:
		// https://learn.microsoft.com/en-us/windows/win32/api/winsvc/ns-winsvc-query_service_configW ;
		enum e_severity : uint32_t {
			e_critical   = SERVICE_ERROR_CRITICAL, // The startup program logs the error in the event log, if possible.
			e_ignore     = SERVICE_ERROR_IGNORE  , // The startup program ignores the error and continues the startup operation.
			e_normal     = SERVICE_ERROR_NORMAL  , // The startup program logs the error in the event log and continues the startup operation.
			e_severe     = SERVICE_ERROR_SEVERE  , // The startup program logs the error in the event log. The startup operation continues.
			e_no_error   = 0
		};

		CErrCtrl (void); CErrCtrl (const CErrCtrl&) = delete; CErrCtrl (CErrCtrl&&) = delete; ~CErrCtrl (void) = default;

		e_severity Get (void) const;
		const bool Set (const dword_t);
		static
		CString To_str (const dword_t _severity);

	private:
		CErrCtrl& operator = (const CErrCtrl&) = delete; CErrCtrl& operator = (CErrCtrl&&) = delete;
		e_severity m_level;
	};

	class CStartMode {
	public:
		// https://learn.microsoft.com/en-us/windows/win32/api/winsvc/ns-winsvc-query_service_configW ;
		/*Important: values for driver services are not included! */
		enum e_modes : dword_t {
			eAutoStart   = SERVICE_AUTO_START  ,   // starts on operating system loading;
			eDisabled    = SERVICE_DISABLED    ,   // a service that cannot be started, otherwise error 'ERROR_SERVICE_DISABLED' occurs;
			eOnDemand    = SERVICE_DEMAND_START,   // manual start is acceptable; sets as default value;
			eUndefined   = 0
		};
		CStartMode (void); CStartMode (const CStartMode&) = delete; CStartMode (CStartMode&&) = delete; ~CStartMode (void) = default;

		e_modes Get (void) const;     // gets a currently set a startup mode;
		bool    Set (const dword_t);  // sets a startup mode, returns 'true' in case of change;
		static
		CString To_str (const dword_t _mode);

	private:
		CStartMode& operator = (const CStartMode&) = delete; CStartMode& operator = (CStartMode&&) = delete;
		e_modes m_mode; // this is a currently set a startup mode, by default it is set to 'eOnDemand' value;
	};

	class CType {
	public:
		// https://learn.microsoft.com/en-us/windows/win32/services/interactive-services ;
		// https://learn.microsoft.com/en-us/windows/win32/api/winsvc/ns-winsvc-query_service_configW ;
		enum e_types : dword_t { /*Important: not all service types is inclided to this enumeration! */
			eFileSysDrv  = SERVICE_FILE_SYSTEM_DRIVER   ,   // runs as system driver service;
			eInteractive = SERVICE_INTERACTIVE_PROCESS  ,   // a service can interact with the desktop;
			eKernelDrv   = SERVICE_KERNEL_DRIVER        ,   // runs as kernel mode driver;
			eServece     = SERVICE_WIN32_OWN_PROCESS    ,   // runs as a service in its own process; this is the default value;
			eSharedSvc   = SERVICE_WIN32_SHARE_PROCESS  ,   // runs as service that shares a process with other services;
			eUndefined   = 0
		};
		CType (void); CType (const CType&) = delete; CType (CType&&) = delete; ~CType (void) = default;

		e_types Get (void) const;     // gets a currently set a service type;
		bool    Set (const dword_t);  // sets a service type, returns 'true' in case of change;
		static
		CString To_str (const dword_t _type);
	private:
		CType& operator = (const CType&) = delete; CType& operator = (CType&&) = delete;
		e_types m_type; // this is a currently set a process type, by default it is set to 'eService' value;
	};

	class CParams {
	public:
		enum e_attr_ndx : uint32_t {
			e_bin_path = 0, e_disp_name, e_svc_name,
		};

		using CMode = CStartMode;
		CParams (void); CParams (const CParams&) = delete; CParams (CParams&&) = delete; ~CParams (void) = default;
		const
		CString& BinPath (void) const;
		CString& BinPath (void);
		const
		CString& DisplayName (void) const;
		CString& DisplayName (void);
		const
		CErrCtrl& ErrLevel (void) const;
		CErrCtrl& ErrLevel (void);
		const
		CString& ServiceName (void) const;
		CString& ServiceName (void);
		const
		CType& ServiceType (void) const;
		CType& ServiceType (void);
		const
		CMode& StartMode (void) const;
		CMode& StartMode (void);

	private:
		CParams& operator = (const CParams&) = delete; CParams& operator = (CParams&&) = delete;
		CType    m_type;
		CMode    m_mode;
		CErrCtrl m_err_lvl;
		CString  m_attrs[e_svc_name + 1]; // by index: 0 - service binary path, 1 - display name, 2 - service name;
	};

	// it very looks like INVALID_HANDLE_VALUE is not acceptable for SC_HANDLE in some cases and NULL must be used;
	class CCfg {
	public:
		 CCfg (void);
		 CCfg (const CCfg&) = delete; CCfg (CCfg&&) = delete;
		~CCfg (void) = default;

		TErrorRef  Error (void) const;          // gets the last error object;
		bool    Is_valid (void) const;          // checks service/owner handle;

		svc_ptr_t  Owner (void) const;          // gets service handle; the service is an owner of configuration information;
		err_code   Owner (const svc_ptr_t);     // sets service handle;
		const
		CParams&  Params (void) const;
		CParams&  Params (void);
		// https://docs.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-queryserviceconfigW    << to query base config info;
		// https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-queryserviceconfig2W  << to query additional config info; 
		static
		err_code QueryParams (const svc_ptr_t, CError&, CParams&);
		err_code QueryParams (void);

		operator const svc_ptr_t& (void) const; // used in calling win api functions;

		CCfg& operator  = (const CCfg&);
		CCfg& operator << (const svc_ptr_t );   // sets owner/service handle; INVALID_HANDLE_VALUE|NULL are acceptable for making it invalid;

	protected:
		CCfg& operator = (CCfg&&) = delete;
		// *note*: a service must be opened with the access right: SERVICE_QUERY_CONFIG;
		svc_ptr_t  m_owner;   // it is generic handle of a service; it is not managed internally by this class;
		CError     m_error;
		CParams    m_params;
	};

}}

#endif/*_SERVICE_CFG_H_INCLUDED*/