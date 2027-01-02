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
	using CProperty = ::shared::common::CProperty;

	typedef SC_HANDLE svc_ptr; 
	typedef SERVICE_STATUS_HANDLE svc_status_ptr;

	interface IService {
		virtual err_code ISvc_Update (void) { return __e_not_impl; } // updates current state and configuration of a service;
	};

	template <uintptr_t InvalidValue = 0>
	class CBasicUniqueHandle {
	public:
		explicit
		 CBasicUniqueHandle (HANDLE handle) noexcept : m_handle(handle) {}
		 CBasicUniqueHandle (void) noexcept { this->m_error >>__CLASS__<<__METHOD__<<__e_blank = _T("Handle is not set;"); };
		~CBasicUniqueHandle (void) noexcept { this->reset(); }
		 // neither assignment constructor nor assignment operator;
		 CBasicUniqueHandle (const CBasicUniqueHandle&) = delete;
		 CBasicUniqueHandle& operator = (const CBasicUniqueHandle&) = delete;

		 CBasicUniqueHandle (CBasicUniqueHandle&& other) noexcept : m_handle(::std::exchange(other.m_handle, CBasicUniqueHandle<InvalidValue>::Invalid())) {}
		 CBasicUniqueHandle& operator = (CBasicUniqueHandle&& other) noexcept {
			if (this != &other) {
				this->reset(::std::exchange(other.m_handle, CBasicUniqueHandle<InvalidValue>::Invalid()));
			}
			return *this;
		 }

		 TError& Error (void) const { return this->m_error; }

		[[nodiscard]] HANDLE Get (void) const noexcept { return this->m_handle; }
		[[nodiscard]] explicit operator bool (void) const noexcept { return this->Get() != nullptr && this->Get() != CBasicUniqueHandle<InvalidValue>::Invalid(); }
		[[nodiscard]] HANDLE Release (void) noexcept { return ::std::exchange(this->m_handle, CBasicUniqueHandle<InvalidValue>::Invalid()); }
		[[nodiscard]] HANDLE* Put (void) noexcept { this->Reset(); return &this->m_handle; } // Helper for Win32 APIs that take an out-parameter (PHANDLE);

		err_code Reset (HANDLE newHandle = CBasicUniqueHandle<InvalidValue>::Invalid()) noexcept {
			this->m_error <<__METHOD__<<__s_ok;
			if (*this) {
				if (false == !!::CloseHandle(this->Get())) // https://learn.microsoft.com/en-us/windows/win32/api/handleapi/nf-handleapi-closehandle ;
					this->m_error.Last();
			}
			this->m_handle = newHandle;
			return this->Error();
		}
       
	private:
		static constexpr HANDLE Invalid (void) noexcept {
			return reinterpret_cast<HANDLE>(InvalidValue);
		}
		HANDLE m_handle = CBasicUniqueHandle<InvalidValue>::Invalid();
		CError m_error;
	};

	struct FileHandleTraits {
		using HandleType = HANDLE;
		static HandleType Invalid (void) noexcept { return INVALID_HANDLE_VALUE; }
		static err_code Close (HandleType _handle, CError& _error) noexcept {
			if (false == !!::CloseHandle (_handle))
				_error.Last();
			else _error <<__s_ok;
			return _error;
		}
	};

	struct KernelHandleTraits {
		using HandleType = HANDLE;
		static constexpr HandleType Invalid (void) noexcept { return nullptr; }
		static err_code Close (HandleType _handle, CError& _error) noexcept {
			if (false == !!::CloseHandle (_handle))
				_error.Last();
			else _error <<__s_ok;
			return _error;
		}
	};

	struct ServiceHandleTraits {
		using HandleType = SC_HANDLE;
		static constexpr HandleType Invalid (void) noexcept { return nullptr; }
		static err_code Close (HandleType _handle, CError& _error) noexcept {
			if (false == !!::CloseServiceHandle(_handle)) // https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-closeservicehandle ;
				_error.Last();
			else _error <<__s_ok;
			return _error;
		}
	};

	class CAccessRights : public CProperty { typedef CProperty TBase;
	public:
		// https://learn.microsoft.com/en-us/windows/win32/services/service-security-and-access-rights#access-rights-for-a-service ;
		enum class e_svc_config : dword_t {
			e_change = SERVICE_CHANGE_CONFIG,   // Required to call the ChangeServiceConfig() or ChangeServiceConfig2();
			e_query  = SERVICE_QUERY_CONFIG ,   // Required to call the QueryServiceConfig() and QueryServiceConfig2() to query the service configuration.
		};
		enum class e_svc_oper : dword_t {
			e_resume = SERVICE_PAUSE_CONTINUE,  // Required to call the ControlService() to pause or continue the service.
			e_pause  = e_resume,
			e_start  = SERVICE_START,           // Required to call the StartService function to start the service.
			e_stop   = SERVICE_STOP ,           // Required to call the ControlService function to stop the service.
		};
		enum class e_svc_misc : dword_t {
			e_enum_deps = SERVICE_ENUMERATE_DEPENDENTS,// Required to call the EnumDependentServices();
			e_user_ctrl = SERVICE_USER_DEFINED_CONTROL,// Required to call the ControlService function to specify a user-defined control code.
		};
		enum class e_svc_status : dword_t {
			e_refresh   = SERVICE_INTERROGATE , // Required to call the ControlService() to ask the service to report its status immediately;
			e_query     = SERVICE_QUERY_STATUS, // Required to call the QueryServiceStatus() or QueryServiceStatusEx(), or  NotifyServiceStatusChange();
		};

		 CAccessRights (void) = default; CAccessRights (const CAccessRights&) = delete; CAccessRights (CAccessRights&&) = delete;
		~CAccessRights (void) = default;

		bool Is_set (void) const;    // by default no access right is set;
		bool Is_set (CError&) const; // by default no access right is set;

		CAccessRights& operator = (const CAccessRights&);
		CAccessRights& operator = (CAccessRights&&) = delete;
	};
}
	using namespace ::shared::service::defs;
	// this class is for closing handle automatically when going out of scope;
	// https://docs.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-closeservicehandle
	class CHandle {
	public:
		 CHandle (IService* = nullptr);
		explicit CHandle (const CHandle&) = delete;
		explicit CHandle (svc_ptr const) ; CHandle (CHandle&&);
		~CHandle (void);

		err_code Attach (svc_ptr const);
		err_code Close  (void);
		svc_ptr  Detach (void);

		TError&  Error (void) const;
		bool  Is_valid (void) const;

		IService* GetClbk (void) const;      // returns currently set callback pointer;
		bool      SetClbk (IService*);       // returns 'true' if callback pointer value is changed; nullptr and 0 values are acceptable;

		CHandle& operator = (const CHandle&);
		CHandle& operator = (CHandle&&);
		CHandle& operator <<(IService*);
		CHandle& operator <<(svc_ptr const); // attaches to input service handle;
		CHandle& operator >>(svc_ptr&);      // detaches from a service handle;

		operator svc_ptr (void) const;

	protected:
		IService* m_p_svc;
		svc_ptr   m_handle;
		CError    m_error;
	};
}}

typedef ::shared::service::defs::CBasicUniqueHandle<0> CUniqueHandle;
typedef ::shared::service::defs::CBasicUniqueHandle<static_cast<uintptr_t>(-1)> CUniqueFileHandle;

#endif/*_SHARED_SVC_DEFS_H_INCLUDED*/