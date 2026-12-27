/*
	Created by Tech_dog (ebontrop@gmail.com) on 3-Apr-2024 at 09:28:46.183, UTC+4, Batumi, Wednesday;
	This is Ebo Pack shared base interface(s) library unit test implementation file; 
*/
#include "test_adap_$0$.common.h"

using namespace ::test::shared::common;

#pragma region cls::CPreproc{}

void CPreProc::Parse (void) {

	TStringEx cs_out;
	cs_out.Format(_T("%s::%s::%s()"), (_pc_sz)__SP_NAME__, (_pc_sz)__CLASS__, (_pc_sz)__METHOD__); _out() << cs_out;
}

#pragma endregion
#pragma region cls::CString{}

void CString::ctor (void) {

	TString cs_out;

	cs_out.Format(_T("CString_Ex((bool) :false != true) >> '%s'"), TString(false != true)); _out().Cached() += cs_out;
	cs_out.Format(_T("CString_Ex((dword_t):13) >> '%s'"), TString((dword_t)13)); _out().Cached() += cs_out;
	cs_out.Format(_T("CString_Ex((float):0.013f) >> '%s'"), TString(0.013f)); _out().Cached() += cs_out;
	cs_out.Format(_T("CString_Ex((long) :static_cast<long>(0.013)) >> '%s'"), TString(static_cast<long>(0.013))); _out().Cached() += cs_out;
	cs_out.Format(_T("CString_Ex((text) :0.013f) >> '%s'"), TString(_T("0.013f"))); _out().Cached() += cs_out;
	_out()();
}

void CString::Split (void) {

	_pc_sz sz_sep = _T("|");
	_pc_sz sz_array = _T("0|1|2|3|");
	TParts parts = TStringEx(sz_array).Split(sz_sep);

	_out().Cached() += TString().Format(_T("splitting: what='%s';sep='%s';result:"), sz_array, sz_sep);
	_out().Cached() += parts;
	_out()();
}

#pragma endregion