#ifndef _SERVICE_H_INCLUDED
#define _SERVICE_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 13-Dec-2026 at 20:08:19.596, UTC+4, Batumi, Sunday;
	This is Ebo Pack generic service wrapper interface declaration file;
*/
#include "service_cfg.h"

namespace shared { namespace service { using namespace shared::service::defs;

	// https://learn.microsoft.com/en-us/windows/win32/api/winsvc/ns-winsvc-service_status_process ;
	class CState {
	public:
		enum class e_current : dword_t {
			e_paused   = SERVICE_PAUSED ,          // The service is paused.
			e_running  = SERVICE_RUNNING,          // The service is running.
			e_stopped  = SERVICE_STOPPED,          // The service has stopped.
			e_undefined = 0
		};
		enum class e_pending : dword_t {
			e_continue = SERVICE_CONTINUE_PENDING, // The service is about to continue.
			e_pause    = SERVICE_PAUSE_PENDING,    // The service is pausing.
			e_start    = SERVICE_START_PENDING,    // The service is starting.
			e_stop     = SERVICE_STOP_PENDING ,    // The service is stopping.
			e_undefined = 0
		};
		CState (void); CState (const CState&); CState (CState&&) = delete; ~CState (void) = default;

		bool Is_current (void) const; // returns 'true' in case the current status of a service is already known;
		bool Is_pending (void) const; // returns 'true' in case that means current state is not defined yet, and this is 'wait' state;

		dword_t Get (void) const;     // gets the currently set flags of service state;
		bool    Set (const dword_t);  // sets the state flags value of a service; returns 'true' in case of value's change;

	private:
		CState& operator = (const CState&) = delete; CState& operator = (CState&&) = delete;
		dword_t m_flags;
	};
	// https://learn.microsoft.com/en-us/windows/win32/api/winsvc/ns-winsvc-service_status ;
	// https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-queryservicestatusex ;
	class CStatus {
	public:
		CStatus (void); CStatus (const CStatus&) = delete; CStatus (CStatus&&) = delete; ~CStatus (void) = default;

		const
		svc_status_ptr Handle (void) const;

		TError&  Error (void) const;
		err_code Query (const svc_ptr);  // queries current status of a service by its pointer;
		const 
		CState&  State (void) const;
		CState&  State (void) ;
		const
		CSvcType& SvcType (void) const;
		CSvcType& SvcType (void);

	private:
		CStatus& operator = (const CStatus&) = delete; CStatus& operator = (CStatus&&) = delete;
		svc_status_ptr m_p_data;
		CError   m_error;
		CSvcType m_type;
		CState   m_state;
	};
}}

#endif/*_SERVICE_H_INCLUDED*/