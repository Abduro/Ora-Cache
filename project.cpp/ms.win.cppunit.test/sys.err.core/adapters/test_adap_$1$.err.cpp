/*
	Created by Tech_dog (ebontrop@gmail.com) on 16-Aug-2024 at 01:35:22.101, UTC+4, Batumi, Friday;
	This is Ebo Pack system error (WinApi) wrapper library unit test implementation file; 
*/
#include "test_adap_$1$.err.h"

using namespace ::test::error;

#pragma region cls::CTstCode{}

void CTstCode::ctor (void) {
	TCode empty_;
	_out() += empty_.Print(::e_print::e_all);
	_out()();
}

#pragma endregion
#pragma region cls::CTstCode_Fake{}

void CTstCode_Fake::ctor (void) {
	_out() << TFake_code::Ref().Print();
	_out()();
}

void CTstCode_Fake::Get (void) {
	TFake_code& fake = TFake_code::Ref();
	_out() += _T("Using exception code for finding the object:");

	const TCode found_0 = fake.Find((errno_l)TCode::e_acc_violate);  _out() += found_0.Print(::e_print::e_all);
	const TCode found_1 = fake.Find((uint32_t)CONTROL_C_EXIT);       _out() += found_1.Print(::e_print::e_all);
	_out()();
}

#pragma endregion 
#pragma region cls::CTstError{}

void CTstError::ctor (void) {

	::shared::sys_core::CError sys_err;
	sys_err >> (_pc_sz)__CLASS__ << (err_code) TErrCodes::eExecute::eInternal << (_pc_sz)__METHOD__;

	_out() += TString().Format(_T("ns=%s::"),(_pc_sz)__SP_NAME__) + sys_err.Print(TError::e_req);
	_out()();
}

#pragma endregion
#pragma region cls::CTstFlag{}

void CTstFlag::ctor (void) {
	TFlag none_;
	_out() += none_.Print(::e_print::e_all);
	_out()();
}

#pragma endregion
#pragma region cls::CTstFlag_Fake{}

void CTstFlag_Fake::ctor (void) {
	_out() << TFake_flag::Ref().Print();
	_out()();
}

#pragma endregion
#pragma region cls::CTstNumber{}

void CTstNumber::ctor (void) {
	TNumber empty_;
	_out().Cached() += empty_.Print(::e_print::e_all);
	_out()();
}

#pragma endregion
#pragma region cls::CTstNumber_Fake{}

void CTstNumber_Fake::ctor (void) {
	_out() << TFake_num::Ref().Print();
	_out()();
}

void CTstNumber_Fake::Get (void) {
	_out() += TFake_num::Ref().Find(EINVAL).Print(::e_print::e_all);
	_out() += TFake_num::Ref().Find(EILSEQ).Print(::e_print::e_all);
	_out()();
}

#pragma endregion