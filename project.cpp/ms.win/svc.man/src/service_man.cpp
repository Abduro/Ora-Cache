/*
	Created by Tech_dog (ebontrop@gmail.com) on 6-Jun-2016 at 2:19:01p, UTC+7, Phuket, Rawai, Wednesday;
	This is System Service Manager Wrapper class implementation file.
	( project: thefileguardian.com )
	-----------------------------------------------------------------------------
	Adopted to Ebo Pack on 30-Dec-2026 at 22:28:34.578, UTC+4, Batumi, Wednesday;
*/
#include "service_man.h"

using namespace ::shared::service;
using CSvcHandle = ::shared::service::CHandle;

#pragma region cls::CManager{}

static _pc_sz p_err_scm_no_connect = _T("Service manager is not connected;");

CManager::CManager (void) { this->m_error >>__CLASS__<<__METHOD__<<__e_blank = p_err_scm_no_connect;}

err_code CManager::Create (CBaseImpl& _service) {
	_service;
	this->m_error <<__METHOD__<<__s_ok;
	if (_service.Is_valid())
		return this->m_error <<(err_code)TErrCodes::eObject::eExists = _T("The service is already created;");

	if (this->Is_valid() == false)
		return this->m_error <<__e_blank = p_err_scm_no_connect;

	if (_service.Config().Is_set() == false)
		return this->m_error = _service.Config().Error();

	const CConfig& config = _service.Config();
	const CParams& params = config.Params();
	// https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-createserviceW ;
	_service.Handle() << ::CreateService(this->Handle(),
		(_pc_sz)params.ServiceName(),
		(_pc_sz)params.DisplayName(), params.AccRights().Get(), params.SvcType().Get(), params.StartMode().Get(), params.ErrLevel().Get(),
		(_pc_sz)params.BinPath(), nullptr, nullptr, nullptr, nullptr, nullptr
	);
	if (_service.Handle().Is_valid() == false)
		this->m_error.Last();
	else
		_service.Update();

	return this->Error();
}

err_code CManager::Init (const dword_t _acc_rights) {
	_acc_rights;
	this->m_error <<__METHOD__<<__s_ok;

	if (this->Handle().Is_valid())
		return this->m_error <<(err_code)TErrCodes::eObject::eInited = _T("Service manager is already inited;");

	if (this->Handle() << ::OpenSCManager(0, 0, _acc_rights)) // https://learn.microsoft.com/en-us/windows/win32/api/winsvc/nf-winsvc-openscmanagerW ;
		if (this->Handle().Is_valid() == false)
			this->m_error.Last();

	return this->Error();
}

const
CSvcHandle& CManager::Handle (void) const { return this->m_handle; }
CSvcHandle& CManager::Handle (void)       { return this->m_handle; }

err_code CManager::Open (const CAccRights& _rights, CBaseImpl& _service) {
	this->m_error <<__METHOD__<<__s_ok;

	if (false == _rights.Is_set(this->m_error)) return this->Error();
	if (true == _service.Handle().Is_valid()) return this->m_error <<(err_code)TErrCodes::eObject::eExists = _T("The service already exists;");

	_service.Handle() << ::OpenService(this->Handle(), _service.Config().Params().ServiceName(), _rights.Get());
	if (false == _service.Handle().Is_valid())
		return this->m_error.Last();
	if (__failed(_service.Update()))
		return this->m_error = _service.Error();

	_service.Config().Params().AccRights() = _rights;

	return this->Error();
}

#pragma endregion