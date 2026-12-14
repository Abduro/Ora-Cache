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

bool CState::Is_panding (void) const {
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

CStatus::CStatus (void) { this->m_error >>__CLASS__<<__METHOD__<<__e_blank = _T("Service staus is not defined;"); }

TError&  CStatus::Error (void) const { return this->m_error; }

#pragma endregion