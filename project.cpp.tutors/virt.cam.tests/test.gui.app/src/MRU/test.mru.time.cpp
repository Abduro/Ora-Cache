/*
	Created by Tech_dog (ebontrop@gmail.com) on 07-Dec-2026 at 11:08:15.505, UTC+4, Batumi, Monday;
	This is MRU list item timestamp wrapper interface implementation file;
*/
#include "test.mru.time.h"

using namespace ::test::gui::MRU;

#pragma region cls::CTimestamp{}

CTimestamp::CTimestamp (const qword_t _q_value) : m_value(_q_value) {}
CTimestamp::CTimestamp (const CTimestamp& _src) : CTimestamp() { *this = _src; }
CTimestamp::CTimestamp (CTimestamp&& _victim) : CTimestamp() { *this = _victim; }
CTimestamp::CTimestamp (_pc_sz _p_value) : CTimestamp() { *this << _p_value; }

qword_t CTimestamp::Current (void) {

	FILETIME ft = {0};
#if (0)
	::GetSystemTimeAsFileTime(&ft);        // https://learn.microsoft.com/en-us/windows/win32/api/sysinfoapi/nf-sysinfoapi-getsystemtimeasfiletime ;
#else
	::GetSystemTimePreciseAsFileTime(&ft); // https://learn.microsoft.com/en-us/windows/win32/api/sysinfoapi/nf-sysinfoapi-getsystemtimepreciseasfiletime ;
#endif
	ULARGE_INTEGER uli = {0};
	uli.LowPart   = ft.dwLowDateTime;
	uli.HighPart  = ft.dwHighDateTime;
	this->m_value = uli.QuadPart;
	return this->Get();
}

qword_t CTimestamp::Get (void) const { return this->m_value; }
bool    CTimestamp::Set (const qword_t _q_value) {
	const bool b_changed = _q_value != this->Get(); if (b_changed) this->m_value = _q_value; return b_changed;
}

bool    CTimestamp::Is_hex (_pc_sz _p_value) {
	CString cs_value(_p_value);
	cs_value.Trim();
	cs_value.MakeLower();
	return _T("0x") == cs_value.Left(2);
}

bool    CTimestamp::Is_valid (_pc_sz _p_value) {
	CString cs_value(_p_value);
	cs_value.Trim();
	cs_value.MakeLower();
	const uint32_t u_req_len = CTimestamp::Is_hex((_pc_sz) cs_value) ? 18 : 16;
	return u_req_len == static_cast<uint32_t>(cs_value.GetLength());
}
bool    CTimestamp::Is_valid (void) const { return CTimestamp::Is_valid(this->Get()); }
bool    CTimestamp::Is_valid (const qword_t _q_value) {
	return _q_value != 0ULL /*&& 0x7FFFFFFFFFFFFFFFULL < _q_value*/;
}

bool    CTimestamp::To_qword (_pc_sz _in_value) {
	return CTimestamp::To_qword(_in_value, this->m_value);
}

bool    CTimestamp::To_qword (const _pc_sz _in_value, qword_t& _out_value) {
	_in_value; _out_value;

	CString cs_in(_in_value);
	if (cs_in.IsEmpty())
		return false;
	/* _wcstoui64() takes care about this;
	cs_in.MakeLower();
	if (_T("0x") == cs_in.Left(2))
		cs_in.Delete(2);
	*/
	errno = 0;
    wchar_t* endPtr = nullptr;
    _out_value = ::_tcstoui64((_pc_sz) cs_in, &endPtr, 16);
	// https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/strtoui64-wcstoui64-strtoui64-l-wcstoui64-l ;
	return (errno != ERANGE && *endPtr == _T('\0'));
}

CString CTimestamp::To_str (const bool _b_hex) const { return CTimestamp::To_str(this->Get(), _b_hex); }
CString CTimestamp::To_str (const qword_t _q_value, const bool _b_hex) {
	_q_value; _b_hex;
	CString cs_out = TString().Format(_b_hex ? _T("%016llX") : _T("%ULL"), _q_value);
	cs_out.MakeLower();

	if (cs_out.IsEmpty() == false && _T("0x") == cs_out.Left(2))
		cs_out.Delete(2);

	return cs_out;
}

CString CTimestamp::To_str (const SYSTEMTIME& _stamp) {
	_stamp;
	static _pc_sz p_fmt_pattern = _T("%04d-%02d-%02d %02d:%02d:%02d");

	CString cs_out;
	cs_out.Format(p_fmt_pattern, _stamp.wYear, _stamp.wMonth, _stamp.wDay, _stamp.wHour, _stamp.wMinute, _stamp.wSecond);
	return cs_out;
}

err_code CTimestamp::To_sys_time (_pc_sz _p_stamp, CError& _error, SYSTEMTIME& _result) {
	qword_t tm_stamp = 0ll; CTimestamp::To_qword(_p_stamp, tm_stamp); return CTimestamp::To_sys_time(tm_stamp,  _error, _result);
}
err_code CTimestamp::To_sys_time (const qword_t _stamp, CError&  _error, SYSTEMTIME& _result) {
	_stamp;  _error << __s_ok; _result;
	::memset(&_result, 0, sizeof(_result));

	ULARGE_INTEGER uli = {0}; uli.QuadPart = _stamp;
	FILETIME ft = {0};
	ft.dwLowDateTime  = uli.LowPart;
	ft.dwHighDateTime = uli.HighPart;

	// https://learn.microsoft.com/en-us/windows/win32/api/timezoneapi/nf-timezoneapi-filetimetosystemtime ;
	if (false == !!::FileTimeToSystemTime(&ft, &_result))
		_error.Last();
	// converts UTC to local time while respecting historical DST rules for that specific date;
	// https://learn.microsoft.com/en-us/windows/win32/api/timezoneapi/nf-timezoneapi-systemtimetotzspecificlocaltime ;
	return _error;
}

CTimestamp& CTimestamp::operator = (const CTimestamp& _src) { *this << _src.Get(); return *this; }
CTimestamp& CTimestamp::operator = (CTimestamp&& _victim) { *this = (const CTimestamp&)_victim; _victim.m_value = 0ULL; return *this; }
CTimestamp& CTimestamp::operator <<(const qword_t _q_value) { this->Set(_q_value); return *this; }
CTimestamp& CTimestamp::operator <<(_pc_sz _p_value) { this->To_qword(_p_value); return *this; }

CTimestamp::operator const qword_t (void) const { return this->Get(); }

#pragma endregion