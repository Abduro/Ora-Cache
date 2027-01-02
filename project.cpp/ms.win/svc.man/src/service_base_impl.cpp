/*
	Created by Tech_dog (ebontrop@gmail.com) on 29-Dec-2026 at 09:20:23.570, UTC+4, Batumi, Tuesday;
	This is Ebo Pack generic service base interface implementation file;
*/
#include "service_base_impl.h"

using namespace ::shared::service;
using CSvcHandle = ::shared::service::CHandle;

#pragma region cls::CBaseImpl{}

CBaseImpl::CBaseImpl (void) { this->m_error >>__CLASS__<<__METHOD__<<__e_blank = _T("Service is not created;"); }

err_code CBaseImpl::ISvc_Update (void) { return this->Update(); }

const
CConfig&   CBaseImpl::Config (void) const { return this->m_config; }
CConfig&   CBaseImpl::Config (void)       { return this->m_config; }

TError& CBaseImpl::Error (void) const { return this->m_error; }
const
CSvcHandle& CBaseImpl::Handle (void) const { return this->m_handle; }
CSvcHandle& CBaseImpl::Handle (void)       { return this->m_handle; }

bool CBaseImpl::Is_valid (void) const { return this->Handle().Is_valid(); }

const
CStatus& CBaseImpl::Status (void) const { return this->m_status; }
CStatus& CBaseImpl::Status (void)       { return this->m_status; }

err_code CBaseImpl::Update (void) {
	this->m_error <<__METHOD__<<__s_ok;

	if (__failed(this->Config().QueryParams())) return this->m_error = this->Config().Error();
	if (__failed(this->Status().Query(this->Handle()))) return this->m_error = this->Status().Error();

	return this->Error();
}

#pragma endregion