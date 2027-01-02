/*
	Created by Tech_dog (ebontrop@gmail.com) on 12-Dec-2026 at 15:08:51.988, UTC+4, Batumi, Saturday;
	This is Ebo Pack shared generic service definitions class implementation file;
*/
#include "shared.svc.defs.h"

using namespace ::shared::service;
using namespace ::shared::service::defs;

void _remove_warning_4221 (void) {}

#pragma region cls::CAccessRights{}

bool CAccessRights::Is_set (void) const { return 0 == TBase::Get(); }
bool CAccessRights::Is_set (CError& _error) const {
	_error <<__METHOD__<<__s_ok;
	if (false == this->Is_set()) _error <<__e_blank<<_T("Service access rights are not set;");
	return false == _error;
}

CAccessRights& CAccessRights::operator = (const CAccessRights& _src) { (TBase&)*this = (const TBase&)_src; return *this; }

#pragma endregion
#pragma region cls::CHandle{}

using CSvcHandle = ::shared::service::CHandle;

static _pc_sz pc_sz_svc_blank = _T("Service handle is not set;");

CSvcHandle:: CHandle (IService* _p_svc) : m_handle(0), m_p_svc(_p_svc) { this->m_error >>__CLASS__<<__METHOD__<<__e_blank = pc_sz_svc_blank; }
CSvcHandle:: CHandle (svc_ptr const _p_svc_hand) : CHandle() { *this << _p_svc_hand; }
CSvcHandle:: CHandle (CSvcHandle&& _other) : CHandle() { *this = _other; } 
CSvcHandle::~CHandle (void) { if (this->Is_valid()) this->Close(); }

err_code CSvcHandle::Attach (svc_ptr const _p_svc_hand) {
	_p_svc_hand;
	this->m_error <<__METHOD__ <<__s_ok;

	if (this->Is_valid())
		this->Close();

	if (this->Error())
		return this->Error();

	this->m_handle = _p_svc_hand; // nullptr/0 is acceptable;
	if (this->Is_valid())
		if (this->m_p_svc)
			this->m_p_svc->ISvc_Update(); // no error handling is required here;

	return this->Error();
}

err_code CSvcHandle::Close (void)  {
	this->m_error <<__METHOD__ <<__s_ok;

	if (this->Is_valid() == false)
		return this->m_error <<__e_blank;

	if (false == !!::CloseServiceHandle(m_handle)) // https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-closeservicehandle ;
		this->m_error.Last();

	return this->Error();
}

svc_ptr CSvcHandle::Detach (void) {
	this->m_error <<__METHOD__<< pc_sz_svc_blank;
	svc_ptr p_return = this->m_handle;
	m_handle = NULL;
	return p_return;
}

TErrorRef   CSvcHandle::Error (void) const { return   this->m_error; }
bool  CSvcHandle::Is_valid (void) const { return !!this->m_handle; }

IService* CSvcHandle::GetClbk (void) const { return this->m_p_svc; }
bool      CSvcHandle::SetClbk (IService* _p_svc) {
	const bool b_changed = this->GetClbk() != _p_svc; if (b_changed) this->m_p_svc = _p_svc; return b_changed;
} 

CSvcHandle::operator svc_ptr (void) const { return   this->m_handle; }

CSvcHandle& CSvcHandle::operator = (const CHandle& _src) { // setting callback pointer must go first;
	CSvcHandle& src_ = const_cast<CSvcHandle&>(_src); *this << _src.GetClbk() << src_.Detach(); return *this; }
CSvcHandle& CSvcHandle::operator = (CHandle&& _other) { *this << _other.GetClbk() << _other.Detach(); return *this; }

CSvcHandle& CSvcHandle::operator <<(IService* _p_svc) { this->SetClbk(_p_svc); return *this; }
CSvcHandle& CSvcHandle::operator <<(svc_ptr const _p_svc_hand) { this->Attach(_p_svc_hand); return *this; }
CSvcHandle& CSvcHandle::operator >>(svc_ptr& _p_svc_hand) {
	_p_svc_hand = this->Detach(); return *this;
}

#pragma endregion