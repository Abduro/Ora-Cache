#ifndef _SERVICE_CFG_H_INCLUDED
#define _SERVICE_CFG_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 13-Dec-2026 at 08:15:46.893, UTC+4, Batumi, Sunday;
	This is Ebo Pack system service configuration information interface declaration file.
*/
#include "shared.svc.opts.h"

namespace shared { namespace service {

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

	using CSvcType = CServiceType;
	using CAccRights = CAccessRights;
	// https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-createserviceW ;
	class CParams {
	public:
		enum e_attr_ndx : uint32_t {
			e_bin_path = 0, e_disp_name, e_svc_name,
		};
		// The [Req}uired or [Opt]ional attributes applied to method descriptions differ from the official documentation and are used in the context of the tasks for this project.
		using CMode = CStartMode;
		CParams (void); CParams (const CParams&) = delete; CParams (CParams&&) = delete; ~CParams (void) = default;
		const
		CAccRights& AccRights (void) const;// [Req];
		CAccRights& AccRights (void);      // [Req];
		const
		CString& BinPath (void) const;     // [Req] The path to the service’s executable file is not verified for validity here. It is assumed that the path is verified by the caller.
		CString& BinPath (void);           // [Req] The path to the service’s executable file is not verified for validity here. It is assumed that the path is verified by the caller.
		const
		CString& DisplayName (void) const; // [Opt];
		CString& DisplayName (void);       // [Opt];
		const
		CErrCtrl& ErrLevel (void) const;   // [Opt];
		CErrCtrl& ErrLevel (void);         // [Opt];
		const
		CString& ServiceName (void) const; // [Req]; The name of the service to install.
		CString& ServiceName (void);       // [Req]; The name of the service to install. [256 chars is max][No back forward slashes]
		const
		CSvcType& SvcType (void) const;    // [Req];
		CSvcType& SvcType (void);          // [Req];
		const
		CMode& StartMode (void) const;     // [Req]; The service start mode that is set to one of the options.
		CMode& StartMode (void);           // [Req];

		bool Is_req_set (CError&) const;

	private:
		CParams& operator = (const CParams&) = delete; CParams& operator = (CParams&&) = delete;
		CString    m_attrs[e_svc_name + 1]; // by index: 0 - service binary path, 1 - display name, 2 - service name;
		CErrCtrl   m_err_lvl;
		CMode      m_mode;
		CAccRights m_rights;
		CSvcType   m_type;
	};

	// it very looks like INVALID_HANDLE_VALUE is not acceptable for SC_HANDLE in some cases and NULL must be used;
	// *note*: a service must be opened with the access rights which include: SERVICE_QUERY_CONFIG;
	class CConfig {
	public:
		 CConfig (void);
		 CConfig (const CConfig&) = delete; CConfig (CConfig&&) = delete;
		~CConfig (void) = default;

		TErrorRef  Error (void) const;        // gets the last error object;
		bool    Is_set (void) const;          // checks configuration values, that allow to create a service from this configuration;
		bool    Is_valid (void) const;        // checks service/owner handle;

		svc_ptr   Owner (void) const;         // gets service handle; the service is an owner of configuration information;
		err_code  Owner (const svc_ptr);      // sets service handle;
		const
		CParams&  Params (void) const;
		CParams&  Params (void);
		// https://docs.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-queryserviceconfigW    << to query base config info;
		// https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-queryserviceconfig2W  << to query additional config info; 
		static
		err_code QueryParams (const svc_ptr, CError&, CParams&);
		err_code QueryParams (void);

		operator const svc_ptr& (void) const; // used in calling win api functions;

		CConfig& operator  = (const CConfig&);
		CConfig& operator << (const svc_ptr );   // sets owner/service handle; INVALID_HANDLE_VALUE|NULL are acceptable for making it invalid;

	protected:
		CConfig& operator = (CConfig&&) = delete;
		mutable
		CError     m_error;
		svc_ptr    m_owner;   // it is generic handle of a service; it is not managed internally by this class;
		CParams    m_params;
	};

}}

#endif/*_SERVICE_CFG_H_INCLUDED*/