/*
	Created by Tech_dog (ebontrop@gmail.com) on 13-Dec-2026 at 08:17:49.716, UTC+4, Batumi, Sunday;
	This is Ebo Pack system service configuration information interface implementation file.
*/
#include "service_cfg.h"

using namespace ::shared::service;

#pragma region cls::CCfg{}

static _pc_sz p_err_svc_handle = _T("Input service pointer is invalid;");

CCfg::CCfg (void) : m_owner(0) { this->m_error >>__CLASS__<<__METHOD__<<__e_blank = _T("Service config is not initialized;"); }

TErrorRef CCfg::Error (void) const { return this->m_error; }
bool      CCfg::Is_valid (void) const { return !!this->Owner(); }

svc_ptr_t CCfg::Owner (void) const { return m_owner; }
err_code  CCfg::Owner (const svc_ptr_t _svc_ptr) {
	_svc_ptr;
	this->m_error <<__METHOD__<<__s_ok;

	if (nullptr == _svc_ptr || _svc_ptr == __e_handle)
		return this->m_error <<__e_pointer = p_err_svc_handle;

	this->m_owner = _svc_ptr;

	return this->Error();
}

const
CParams& CCfg::Params (void) const { return this->m_params; }
CParams& CCfg::Params (void)       { return this->m_params; }

err_code  CCfg::QueryParams (void) {
	this->m_error <<__METHOD__<<__s_ok;
	return CCfg::QueryParams(this->Owner(), this->m_error, this->Params());
}
err_code  CCfg::QueryParams (const svc_ptr_t _svc_ptr, CError& _error, CParams& _params) {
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
	if (false == !!::QueryServiceConfigW(_svc_ptr, p_data, raw_params.GetSize(), &u_size_req))
		return _error.Last();

	_params.BinPath() = p_data->lpBinaryPathName;
	_params.DisplayName() = p_data->lpDisplayName;
	_params.ServiceName() = p_data->lpServiceStartName;

	if (_params.ServiceName().IsEmpty())
		_params.ServiceName() = _T("#n/a"); // must be installed by SC manager or enumerator directly;

	_params.ErrLevel().Set(p_data->dwErrorControl);
	_params.ServiceType().Set(p_data->dwServiceType);
	_params.StartMode().Set(p_data->dwStartType);

	return _error;
}

CCfg::operator const svc_ptr_t& (void) const { return this->m_owner; }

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
using e_attr_ndx = CParams::e_attr_ndx;

CParams::CParams (void) {}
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
CType& CParams::ServiceType (void) const { return this->m_type; }
CType& CParams::ServiceType (void)       { return this->m_type; }
const
CMode& CParams::StartMode (void) const { return this->m_mode; }
CMode& CParams::StartMode (void)       { return this->m_mode; }

#pragma endregion
#pragma region cls::CStartMode{}

using e_modes = CStartMode::e_modes;

CStartMode::CStartMode (void) : m_mode(e_modes::eOnDemand) {}

e_modes CStartMode::Get (void) const { return this->m_mode; }
bool    CStartMode::Set (const dword_t _mode) {
	const
	bool b_changed = _mode != this->Get();
	if (!b_changed) return false;

	if (false){}
	else if (_mode == e_modes::eAutoStart) this->m_mode = e_modes::eAutoStart;
	else if (_mode == e_modes::eDisabled ) this->m_mode = e_modes::eDisabled ;
	else if (_mode == e_modes::eOnDemand ) this->m_mode = e_modes::eOnDemand ;
	else this->m_mode = e_modes::eUndefined;

	return true;
}

CString CStartMode::To_str (const dword_t _mode) {
	CString cs_out;
	switch (_mode) {
	case SERVICE_AUTO_START  : cs_out = _T("SERVICE_AUTO_START");   break;
	case SERVICE_BOOT_START  : cs_out = _T("SERVICE_BOOT_START");   break;
	case SERVICE_DEMAND_START: cs_out = _T("SERVICE_DEMAND_START"); break;
	case SERVICE_DISABLED    : cs_out = _T("SERVICE_DISABLED");     break;
	case SERVICE_SYSTEM_START: cs_out = _T("SERVICE_SYSTEM_START"); break;
	default:
		cs_out = TString().Format(_T("#UNDEF (%u)"), _mode);
	}
	return  cs_out;
}

#pragma endregion
#pragma region cls::CType{}

using e_types = CType::e_types;

CType::CType (void) : m_type(e_types::eServece) {}

e_types CType::Get (void) const { return this->m_type; }
bool    CType::Set (const dword_t _type) {
	const
	bool b_changed = _type != this->Get();
	if (!b_changed) return b_changed;

	if (false) {}
	else if (_type == e_types::eFileSysDrv ) this->m_type = e_types::eFileSysDrv;
	else if (_type == e_types::eInteractive) this->m_type = e_types::eInteractive;
	else if (_type == e_types::eKernelDrv  ) this->m_type = e_types::eKernelDrv;
	else if (_type == e_types::eServece    ) this->m_type = e_types::eServece;
	else if (_type == e_types::eSharedSvc  ) this->m_type = e_types::eSharedSvc;
	else this->m_type = e_types::eUndefined;

	return b_changed;
}

CString CType::To_str (const dword_t _type) {
	CString cs_out;
	switch (_type) {
	case SERVICE_FILE_SYSTEM_DRIVER : cs_out = _T("SERVICE_FILE_SYSTEM_DRIVER");  break;
	case SERVICE_KERNEL_DRIVER      : cs_out = _T("SERVICE_KERNEL_DRIVER");       break;
	case SERVICE_WIN32_OWN_PROCESS  : cs_out = _T("SERVICE_WIN32_OWN_PROCESS");   break;
	case SERVICE_WIN32_SHARE_PROCESS: cs_out = _T("SERVICE_WIN32_SHARE_PROCESS"); break;
	case SERVICE_USER_OWN_PROCESS   : cs_out = _T("SERVICE_USER_OWN_PROCESS");    break;
	case SERVICE_USER_SHARE_PROCESS : cs_out = _T("SERVICE_USER_SHARE_PROCESS");  break;
	case SERVICE_INTERACTIVE_PROCESS: cs_out = _T("SERVICE_INTERACTIVE_PROCESS"); break;
	default:
		cs_out = TString().Format(_T("#UNDEF (%u)"), _type);
	}
	return  cs_out;
}

#pragma endregion