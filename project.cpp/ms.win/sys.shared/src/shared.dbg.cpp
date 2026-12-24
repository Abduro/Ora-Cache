/*
	Created by Tech_dog (ebontrop@gmail.com) on 16-Aug-2025 at 10:50:23.166, UTC+4, Batumi, Saturday;
	This is Ebo Pack shared project debug config implementation file;
	-----------------------------------------------------------------------------
	Adopted to tutorials solution on 19-Aug-2025 at 11:33:11.427, UTC+4, Batumi, Tuesday;
*/
#include "shared.dbg.h"

namespace shared { namespace dbg {

_pc_sz  CModule::Get_path (CError& _err) {
	_err;
	HMODULE This = nullptr;
	// https://learn.microsoft.com/en-us/windows/win32/api/libloaderapi/nf-libloaderapi-getmodulehandleexw ;
	if (0 == ::GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (_pc_sz)&CModule::Get_path, &This)) {
		_err.Last(); return CString();
	}
	// https://learn.microsoft.com/en-us/windows/win32/api/libloaderapi/nf-libloaderapi-getmodulefilenamew ;
	const uint32_t u_req_len = 512;
	static
	CString cs_out;
	if (0 == ::GetModuleFileName(This, cs_out.GetBuffer(u_req_len), u_req_len * sizeof(t_char))) {
		_err.Last();
	}
	return (_pc_sz) cs_out;
}

namespace _impl {
	using namespace ::shared::types;
	CString CatToStr (const CTrace::e_category _e_cat) {
		_e_cat;
		switch (_e_cat) {
		case CTrace::e_category::e_warn: return CString(_T("[warn]"));
		case CTrace::e_category::e_err : return CString(_T("[error]"));
		case CTrace::e_category::e_impt: return CString(_T("[impt]"));
		default:
			return CString(_T("[info]"));
		}
	}

	ITestOutput* m_test_out = 0;
}
using namespace _impl;

void CTrace::Empty_ln (void) {
	::OutputDebugString(_T("\n"));
}

void CTrace::OnTime (_pc_sz _p_text) {
	_p_text;
	// https://learn.microsoft.com/en-us/windows/win32/api/sysinfoapi/nf-sysinfoapi-getlocaltime ;
	SYSTEMTIME sys_time = {0};
	::GetLocalTime(&sys_time); // returns no error;

	static _pc_sz pc_sz_pat = _T("%04u-%02u-%02u %02u:%02u:%02u.%03u");

	CString cs_format;
	if (0 == _p_text) {
		cs_format = TString().Format(_T("Logged at: %s\n"), pc_sz_pat);
	}
	else { // the 'else' is not expected but nevertheless; it will look like: [timestamp] the input text;
		cs_format = TString().Format(_T("[%s] %s"), pc_sz_pat, _p_text);
	}
	__trace_warn((_pc_sz) cs_format,
		sys_time.wYear, sys_time.wMonth, sys_time.wDay, sys_time.wHour, sys_time.wMinute, sys_time.wSecond, sys_time.wMilliseconds);
}

void CTrace::Out_$ (const e_category _e_cat, _pc_sz _p_sz_format, ...) {
	_e_cat; _p_sz_format;
	va_list  args_;
	va_start(args_, _p_sz_format);

	CString cs_out; cs_out.FormatV(_p_sz_format, args_); // no category prefix is included here;
	::OutputDebugString((_pc_sz) cs_out);

	TSafe_Lock();
	if (_impl::m_test_out)
		_impl::m_test_out->ITst_Write((_pc_sz) cs_out);

	va_end  (args_);
}

void CTrace::Out_0 (_pc_sz _lp_sz_fmt, ...) {

	va_list  args_;
	va_start(args_, _lp_sz_fmt);

	CString cs_out = TStringEx().Format(_T("%s\n"), _lp_sz_fmt);

	// https://learn.microsoft.com/en-us/windows/win32/api/debugapi/nf-debugapi-outputdebugstringw ;
	::OutputDebugString(TStringEx().Format((_pc_sz) cs_out, args_));

	TSafe_Lock();
	if (_impl::m_test_out)
		_impl::m_test_out->ITst_Write((_pc_sz) cs_out);

	va_end  (args_);
}

void CTrace::Out_0 (const e_category _e_cat, _pc_sz _lp_sz_fmt, ...) { // perhaps __VA_ARGS__ would be useful, but for this time is not used;
	_e_cat; _lp_sz_fmt;
	va_list  args_;
	va_start(args_, _lp_sz_fmt);

	CString cs_in ; cs_in.FormatV(_lp_sz_fmt, args_);
	CString cs_out; cs_out.Format(_T("%s %s"), (_pc_sz) CatToStr(_e_cat), (_pc_sz) cs_in);

	::OutputDebugString((_pc_sz)cs_out);

	TSafe_Lock();
	if (_impl::m_test_out)
		_impl::m_test_out->ITst_Write((_pc_sz) cs_out);

	va_end  (args_);
}

void CTrace::Out_2 (const e_category _e_cat, _pc_sz _p_cls, _pc_sz _p_method, _pc_sz _p_sz_format, ...) {
	_e_cat; _p_cls; _p_method; _p_sz_format;
	va_list  args_;
	va_start(args_, _p_sz_format);

	CString cs_in ; cs_in.FormatV(_p_sz_format, args_);
	CString cs_out; cs_out.Format(_T("%s cls::[%s].%s()>>%s"), (_pc_sz) CatToStr(_e_cat), _p_cls, _p_method, (_pc_sz) cs_in);

	::OutputDebugString((_pc_sz) cs_out);

	TSafe_Lock();
	if (_impl::m_test_out)
		_impl::m_test_out->ITst_Write((_pc_sz) cs_out);

	va_end  (args_);
}

void CTrace::Out_3 (const e_category _e_cat, _pc_sz _p_nm_space, _pc_sz _p_cls, _pc_sz _p_method, _pc_sz _p_sz_format, ...) {
	_e_cat; _p_nm_space; _p_cls; _p_method; _p_sz_format;
	va_list  args_;
	va_start(args_, _p_sz_format);

	CString cs_in ; cs_in.FormatV(_p_sz_format, args_);
	CString cs_out; cs_out.Format(_T("%s cls::[%s::%s].%s()>>%s"), (_pc_sz) CatToStr(_e_cat), _p_nm_space, _p_cls, _p_method, (_pc_sz) cs_in);

	::OutputDebugString((_pc_sz) cs_out);

	TSafe_Lock();
	if (_impl::m_test_out)
		_impl::m_test_out->ITst_Write((_pc_sz) cs_out);

	va_end  (args_);
}

void CTrace::SetTestOut (ITestOutput* _p_out) {

	TSafe_Lock();
	_impl::m_test_out = _p_out;
}

}}

using namespace ::shared::dbg;
using TError  = ::shared::dbg::TError;

void ::__trace_err_ex_0 (TError& _err) { __trace_err(_T("%s;\n"), (_pc_sz) _err.Print(TError::e_print::e_req)); }
void ::__trace_err_ex_2 (TError& _err) { __trace_err(_T("%s;\n"), (_pc_sz) _err.Print(TError::e_print::e_req)); }
void ::__trace_err_ex_3 (TError& _err) { __trace_err(_T("%s;\n"), (_pc_sz) _err.Print(TError::e_print::e_req)); }