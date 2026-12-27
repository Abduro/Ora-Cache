/*
	Created by Tech_dog (ebontrop@gmail.com) on 26-Dec-2026 at 15:08:21.601, UTC+4, Batumi, Saturday;
	This is Ebo pack shared sys_core namespace classes' unit test declaration file; 
*/
#include "test_adap_$0$.sys_core.h"

using namespace ::test::shared::sys_core;

#pragma region cls::CTime{}

void CTime::ctor (void) {

	CDateTime dt_;

	_out() += TString().Format(_T("current timestamp is=%s"), dt_.Print().GetString());
	_out()();
}

#pragma endregion