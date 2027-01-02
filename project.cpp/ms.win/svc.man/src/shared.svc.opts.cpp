/*
	Created by Tech_dog (ebontrop@gmail.com) on 6-Jun-2016 at 12:00:15p, UTC+7, Phuket, Rawai, Wednesday;
	This is Shared system service create data interface implementation file.
	( project: https://thefileguardian.com )
	-----------------------------------------------------------------------------
	Adopted to Ebo Pack on 12-Dec-2026 at 15:08:51.988, UTC+4, Batumi, Saturday;
*/
#include "shared.svc.opts.h"

using namespace ::shared::service;

#pragma region cls::CCtrlOptions{}

using e_options = CCtrlOptions::e_options;

CCtrlOptions::CCtrlOptions (void) : TBase(e_options::e_apply_all, (_pc_sz)__CLASS__) {}

bool CCtrlOptions::Can_stop   (void) const { return TBase::Has(e_options::eStoppable  ); }
bool CCtrlOptions::Can_resume (void) const { return TBase::Has(e_options::eCanContinue); }
bool CCtrlOptions::Can_shutup (void) const { return TBase::Has(e_options::eCanShutdown); }

bool CCtrlOptions::Is_accepted (const dword_t _value) {
	return (e_options::eStoppable == _value || e_options::eCanContinue == _value || e_options::eCanShutdown == _value);
}

bool CCtrlOptions::Is_set (void) const { return !!TBase::Get(); }

CString CCtrlOptions::To_str (const dword_t _options) {
	_options;
	CString cs_out;
	if (e_options::eStoppable   & _options) { if (cs_out.IsEmpty() == false) cs_out += _T("|"); cs_out += _T("SERVICE_ACCEPT_STOP"); }
	if (e_options::eCanContinue & _options) { if (cs_out.IsEmpty() == false) cs_out += _T("|"); cs_out += _T("SERVICE_ACCEPT_PAUSE_CONTINUE"); }
	if (e_options::eCanShutdown & _options) { if (cs_out.IsEmpty() == false) cs_out += _T("|"); cs_out += _T("SERVICE_ACCEPT_SHUTDOWN"); }

	if (cs_out.IsEmpty())
		cs_out = _T("Not set");

	return  cs_out;
}

#pragma endregion
#pragma region cls::CStartMode{}

using e_modes = CStartMode::e_modes;

CStartMode::CStartMode (void) : TBase(e_modes::eOnDemand, (_pc_sz)__CLASS__) {}

e_modes CStartMode::Get (void) const {

	e_modes mode_ = e_modes::eOnDemand;

	switch (TBase::Get()) {
	case e_modes::eAutoStart: mode_ = e_modes::eAutoStart; break;
	case e_modes::eDisabled : mode_ = e_modes::eDisabled; break;
	}
	return mode_;
}

bool CStartMode::Is_accepted (const dword_t _value) {
	return (e_modes::eAutoStart == _value || e_modes::eDisabled == _value || e_modes::eOnDemand == _value);
}
bool CStartMode::Is_set (void) const { return !!TBase::Get(); }

bool CStartMode::Set (const dword_t _mode) {
	const bool b_changed = this->Get() != _mode;
	if (b_changed && CStartMode::Is_accepted(_mode)) {
		TBase::Set(_mode);
	}
	return b_changed;
}

CString CStartMode::To_str (const dword_t _mode) {
	_mode;
	CString cs_out;
	if (false){}
	else if (e_modes::eAutoStart == _mode) cs_out = _T("SERVICE_AUTO_START");
	else if (e_modes::eDisabled  == _mode) cs_out = _T("SERVICE_DISABLED");
	else if (e_modes::eOnDemand  == _mode) cs_out = _T("SERVICE_DEMAND_START");
	else
		cs_out = TString().Format(_T("#Unknown (%d)"), _mode);
	return cs_out;
}

#pragma endregion
#pragma region cls::CServiceType{}

using e_types = CServiceType::e_types;

CServiceType::CServiceType (void) : TBase(e_types::eService, (_pc_sz)__CLASS__) {}

e_types CServiceType::Get (void) const {

	e_types type_ = e_types::eService;

	switch (TBase::Get()) {
	case e_types::eKernelDrv: type_ = e_types::eKernelDrv; break;
	}

	return type_;
}

bool CServiceType::Is_accepted (const dword_t _value) {
	return (e_types::eKernelDrv == _value || e_types::eService == _value);
}

bool CServiceType::Is_driver  (void) const { return this->Get() == e_types::eKernelDrv; }
bool CServiceType::Is_service (void) const { return this->Get() == e_types::eService; }

bool CServiceType::Is_set (void) const { return !!TBase::Get(); }

bool CServiceType::Set (const dword_t _type) {
	const bool b_changed = this->Get() != _type;
	if (b_changed && CServiceType::Is_accepted(_type)) {
		TBase::Set(_type);
	}
	return b_changed;
}

CString CServiceType::To_str (const e_types _type) {
	CString cs_out;
	if (false){}
	else if (e_types::eKernelDrv == _type) cs_out = _T("SERVICE_KERNEL_DRIVER");
	else if (e_types::eService   == _type) cs_out = _T("SERVICE_WIN32_OWN_PROCESS");
	else
		cs_out = TString().Format(_T("#Unknown (%d)"), _type);
	return  cs_out;
}

#pragma endregion