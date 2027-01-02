#ifndef _SERVICE_MAN_H_INCLUDED
#define _SERVICE_MAN_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 6-Jun-2016 at 2:02:10p, UTC+7, Phuket, Rawai, Monday;
	This is Shared system service manager wrapper class declaration file.
	( project: thefileguardian.com )
	-----------------------------------------------------------------------------
	Adopted to Ebo Pack on 30-Dec-2026 at 22:35:57.751, UTC+4, Batumi, Wednesday;
*/
#include "service_base_impl.h"

namespace shared { namespace service {

	using CAccRights = CAccessRights;

	class CManager {
	public:
		// https://learn.microsoft.com/en-us/windows/win32/services/service-security-and-access-rights#access-rights-for-the-service-control-manager ;
		enum e_acc_rights : dword_t {
			e_all_access  = SC_MANAGER_ALL_ACCESS        , // Includes STANDARD_RIGHTS_REQUIRED, in addition to all access rights in this enumeration;
			e_create      = SC_MANAGER_CREATE_SERVICE    , // Required to call the CreateService() to create a service object and add it to the database.
			e_connect     = SC_MANAGER_CONNECT           , // Required to connect to the service control manager.
			e_enumerate   = SC_MANAGER_ENUMERATE_SERVICE , // Required to call the EnumServicesStatus() or EnumServicesStatusEx(), or NotifyServiceStatusChange();
			e_lock        = SC_MANAGER_LOCK              , // Required to call the LockServiceDatabase() to acquire a lock on the database.
			e_modify_boot = SC_MANAGER_MODIFY_BOOT_CONFIG, // Required to call the NotifyBootConfigStatus().
			e_qry_lock    = SC_MANAGER_QUERY_LOCK_STATUS , // Required to call the QueryServiceLockStatus() to retrieve the lock status information for the database.
		};
		CManager (void); CManager (const CManager&) = delete; CManager (CManager&&) = delete; ~CManager (void);

		err_code Create (CBaseImpl&);

		TError& Error (void) const;
		err_code Init (const dword_t = e_acc_rights::e_all_access); // connects to the service control manager and opens the specified service control manager database;
		bool  Is_valid (void) const;   // checks service control manager (SCM) pointer for null-value;
		const
		CHandle& Handle (void) const;
		CHandle& Handle (void);
		err_code Open (const CAccRights&, CBaseImpl&); // opens a service with specific access rights; the input access rights overrides the rights which specified in service configuration;

	private:
		CManager& operator = (const CManager&) = delete; CManager& operator = (CManager&&) = delete;
		CError  m_error;
		CHandle m_handle;
	};
}}
#endif/*_SERVICE_MAN_H_INCLUDED*/