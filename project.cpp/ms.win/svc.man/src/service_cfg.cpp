/*
	Created by Tech_dog (ebontrop@gmail.com) on 13-Dec-2026 at 08:17:49.716, UTC+4, Batumi, Sunday;
	This is Ebo Pack system service configuration information interface implementation file.
*/
#include "service_cfg.h"

using namespace ::shared::service;

#pragma region cls::CConfig{}

static _pc_sz p_err_svc_handle = _T("Input service pointer is invalid;");

CConfig::CConfig (void) : m_owner(0) { this->m_error >>__CLASS__<<__METHOD__<<__e_blank = _T("Service config is not initialized;"); }

TErrorRef CConfig::Error (void) const { return this->m_error; }
bool  CConfig::Is_set (void) const {
	this->m_error <<__METHOD__<<__s_ok;
	if (false == this->Is_valid()) return this->m_error <<__e_blank = _T("The service handle is not set;");
	if (false == this->Params().Is_req_set(this->m_error))
		return this->Error();

	return this->Error() == false;
}
bool  CConfig::Is_valid (void) const { return !!this->Owner(); }

svc_ptr   CConfig::Owner (void) const { return m_owner; }
err_code  CConfig::Owner (const svc_ptr _svc_ptr) {
	_svc_ptr;
	this->m_error <<__METHOD__<<__s_ok;

	if (nullptr == _svc_ptr || _svc_ptr == __e_handle)
		return this->m_error <<__e_pointer = p_err_svc_handle;

	this->m_owner = _svc_ptr;

	return this->Error();
}

const
CParams& CConfig::Params (void) const { return this->m_params; }
CParams& CConfig::Params (void)       { return this->m_params; }

err_code  CConfig::QueryParams (void) {
	this->m_error <<__METHOD__<<__s_ok;
	return CConfig::QueryParams(this->Owner(), this->m_error, this->Params());
}
err_code  CConfig::QueryParams (const svc_ptr _svc_ptr, CError& _error, CParams& _params) {
	_svc_ptr; _error; _params;
	if (nullptr == _svc_ptr || _svc_ptr == __e_handle)
		return _error <<__e_pointer = p_err_svc_handle;

	dword_t u_size_req = 0;
	::QueryServiceConfig(_svc_ptr, 0, 0, &u_size_req);
	_error.Last();
	if (_error != (err_code)TErrCodes::eData::eBuffer)
		return _error;

	TRawData raw_params(u_size_req);
	if (raw_params.Error())
		return _error = raw_params.Error();

	LPQUERY_SERVICE_CONFIG p_data = reinterpret_cast<LPQUERY_SERVICE_CONFIG>(raw_params.GetData());
	if (false == !!::QueryServiceConfig(_svc_ptr, p_data, raw_params.GetSize(), &u_size_req))
		return _error.Last();

	_params.BinPath() = p_data->lpBinaryPathName;
	_params.DisplayName() = p_data->lpDisplayName;
	_params.ServiceName() = p_data->lpServiceStartName;

	if (_params.ServiceName().IsEmpty())
		_params.ServiceName() = _T("#n/a"); // must be installed by SC manager or enumerator directly;

	_params.ErrLevel().Set(p_data->dwErrorControl);
	_params.SvcType().Set(p_data->dwServiceType);
	_params.StartMode().Set(p_data->dwStartType);

	return _error;
}

CConfig::operator const svc_ptr& (void) const { return this->m_owner; }

#pragma endregion
#pragma region cls::CErrCtrl{}

using e_severity = CErrCtrl::e_severity;

CErrCtrl::CErrCtrl (void) : m_level(e_severity::e_no_error) {}

e_severity CErrCtrl::Get (void) const { return this->m_level; }
const bool CErrCtrl::Set (const dword_t _level) {
	const
	bool b_changed = _level != this->Get();
	if (!b_changed) return false;

	if (false) {}
	else if ( _level == e_severity::e_critical) this->m_level = e_severity::e_critical;
	else if ( _level == e_severity::e_ignore  ) this->m_level = e_severity::e_ignore  ;
	else if ( _level == e_severity::e_normal  ) this->m_level = e_severity::e_normal  ;
	else if ( _level == e_severity::e_severe  ) this->m_level = e_severity::e_severe  ; else this->m_level = e_severity::e_no_error;

	return true;
}

CString CErrCtrl::To_str (const dword_t _severity) {
	_severity;
	CString cs_out;
	if (false) {}
	else if (_severity == e_severity::e_critical) cs_out = _T("SERVICE_ERROR_CRITICAL");
	else if (_severity == e_severity::e_ignore  ) cs_out = _T("SERVICE_ERROR_IGNORE");
	else if (_severity == e_severity::e_normal  ) cs_out = _T("SERVICE_ERROR_NORMAL");
	else if (_severity == e_severity::e_severe  ) cs_out = _T("SERVICE_ERROR_SEVERE");
	else cs_out = TString().Format(_T("#UNDEF(%u)"), _severity);

	return  cs_out;
}

#pragma endregion
#pragma region cls::CParams{}

using CMode = CStartMode;
using CSvcType = CServiceType;
using e_attr_ndx = CParams::e_attr_ndx;

CParams::CParams (void) {}
const
CAccRights& CParams::AccRights (void) const { return this->m_rights; }
CAccRights& CParams::AccRights (void)       { return this->m_rights; }      
const
CString& CParams::BinPath (void) const { return this->m_attrs[e_bin_path]; }
CString& CParams::BinPath (void)       { return this->m_attrs[e_bin_path]; }
const
CString& CParams::DisplayName (void) const { return this->m_attrs[e_disp_name]; }
CString& CParams::DisplayName (void)       { return this->m_attrs[e_disp_name]; }
const
CErrCtrl& CParams::ErrLevel (void) const { return this->m_err_lvl; }
CErrCtrl& CParams::ErrLevel (void)       { return this->m_err_lvl; }
const
CString& CParams::ServiceName (void) const { return this->m_attrs[e_svc_name]; }
CString& CParams::ServiceName (void)       { return this->m_attrs[e_svc_name]; }
const
CSvcType& CParams::SvcType (void) const { return this->m_type; }
CSvcType& CParams::SvcType (void)       { return this->m_type; }
const
CMode& CParams::StartMode (void) const { return this->m_mode; }
CMode& CParams::StartMode (void)       { return this->m_mode; }

bool CParams::Is_req_set (CError& _error) const {
	_error <<__METHOD__<<__s_ok;
	if (this->AccRights().Is_set() == false) return _error <<__e_inv_arg = _T("Access rights are not set;");
	if (this->BinPath().IsEmpty()) return _error <<__e_inv_arg = _T("The path to service executable is not set;");
	if (this->ServiceName().IsEmpty()) return _error <<__e_inv_arg = _T("The service name is not set;");
	if (this->StartMode().Is_set() == false) return _error <<__e_inv_arg = _T("Service start mode is not set;");
	if (this->SvcType().Is_set() == false) return _error <<__e_inv_arg = _T("Service type is not defined;");
	return false == _error;
}

#pragma endregion