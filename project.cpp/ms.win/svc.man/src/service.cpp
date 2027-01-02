/*
	Created by Tech_dog (ebontrop@gmail.com) on 13-Dec-2026 at 20:12:01.325, UTC+4, Batumi, Sunday;
	This is Ebo Pack generic service wrapper interface implemtation file;
*/
#include "service.h"

using namespace ::shared::service;

#pragma region cls::CState{}

using e_current = CState::e_current;
using e_pending = CState::e_pending;

CState::CState (void) : m_flags(0) {}

bool CState::Is_current (void) const {
	return (this->Get() & (dword_t)e_current::e_paused)  ||
	       (this->Get() & (dword_t)e_current::e_running) ||
	       (this->Get() & (dword_t)e_current::e_stopped);
}

bool CState::Is_pending (void) const {
	return (this->Get() & (dword_t)e_pending::e_continue) ||
	       (this->Get() & (dword_t)e_pending::e_pause)    ||
	       (this->Get() & (dword_t)e_pending::e_start)    ||
	       (this->Get() & (dword_t)e_pending::e_stop);
}

dword_t CState::Get (void) const { return this->m_flags; }
bool    CState::Set (const dword_t _flags) {
	const bool b_changed = this->Get() != _flags; if (b_changed) this->m_flags = _flags; return b_changed;
}

#pragma endregion
#pragma region cls::CStatus{}

CStatus::CStatus (void) : m_p_data(0) { this->m_error >>__CLASS__<<__METHOD__<<__e_blank = _T("Service status is uknown;"); }

const
svc_status_ptr CStatus::Handle (void) const { return this->m_p_data; }

TError&  CStatus::Error (void) const { return this->m_error; }

err_code CStatus::Query (const svc_ptr _p_service) {
	_p_service;
	this->m_error <<__METHOD__<<__s_ok;
	if (nullptr == _p_service)
		return this->m_error <<__e_pointer = _T("Input service pointer is invalid;");

	dword_t n_size_req = 0;
	SERVICE_STATUS_PROCESS svc_sta = {0};
	// https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-queryservicestatusex ;
	if (false == !!::QueryServiceStatusEx(_p_service, SC_STATUS_PROCESS_INFO, reinterpret_cast<LPBYTE>(&svc_sta), sizeof(svc_sta), &n_size_req))
		return this->m_error.Last();
	// https://learn.microsoft.com/en-us/windows/win32/api/winsvc/ns-winsvc-service_status_process ;
	this->SvcType().Set(svc_sta.dwServiceType);
	this->State().Set(svc_sta.dwCurrentState);

	return this->Error();
}

const
CState&  CStatus::State (void) const { return this->m_state; }
CState&  CStatus::State (void)       { return this->m_state; }
const
CSvcType& CStatus::SvcType (void) const { return this->m_type; }
CSvcType& CStatus::SvcType (void)       { return this->m_type; }

#pragma endregion