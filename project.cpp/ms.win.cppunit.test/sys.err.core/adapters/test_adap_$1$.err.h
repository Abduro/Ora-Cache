#ifndef _EBO_TEST_$1$_ERR_H_INCLUDED
#define _EBO_TEST_$1$_ERR_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 16-Aug-2024 at 01:35:22.101, UTC+4, Batumi, Friday;
	This is Ebo Pack system error (WinApi) wrapper library unit test declaration file; 
*/
#include "test_adap_$1$.defs.h"

namespace test { namespace error {

	using TCode      = ::shared::sys_core::seh::CCode;
	using TFake_code = ::shared::sys_core::seh::CCode_Fake;
	using TFlag      = ::shared::sys_core::seh::CFlag;
	using TFake_flag = ::shared::sys_core::seh::CFlag_Fake;
	using TFormat    = ::shared::sys_core::CErr_Format;
	using errno_l    = ::shared::sys_core::seh::errno_l;
	using TNumber    = ::shared::sys_core::seh::CNumber;
	using TFake_num  = ::shared::sys_core::seh::CNumber_Fake;

	__class (CTstCode) {
	public:
		CTstCode (void) = default; CTstCode (const CTstCode&) = delete; CTstCode (CTstCode&&) = delete; ~CTstCode (void) = default;
		__ctor(ctor);
	private:
		CTstCode& operator = (const CTstCode&) = delete; CTstCode& operator = (CTstCode&&) = delete;
	};

	__class (CTstCode_Fake) {
	public:
		CTstCode_Fake (void) = default; CTstCode_Fake (const CTstCode_Fake&) = delete; CTstCode_Fake (CTstCode_Fake&&) = delete; ~CTstCode_Fake (void) = default;
		__ctor (ctor);
		__method (Get);
	private:
		CTstCode_Fake& operator = (const CTstCode_Fake&) = delete; CTstCode_Fake& operator = (CTstCode_Fake&&) = delete;
	};

	__class (CTstError) {
	public:
		CTstError (void) = default; CTstError (const CTstError&) = delete; CTstError (CTstError&&) = delete; ~CTstError (void) = default;
		__ctor (ctor);
	private:
		CTstError& operator = (const CTstError&) = delete; CTstError& operator = (CTstError&&) = delete;
	};

	__class (CTstFlag) {
	public:
		CTstFlag (void) = default; CTstFlag (const CTstFlag&) = delete; CTstFlag (CTstFlag&&) = delete; ~CTstFlag (void) = default;
		__ctor (ctor);
	private:
		CTstFlag& operator = (const CTstFlag&) = delete; CTstFlag& operator = (CTstFlag&&) = delete;
	};

	__class (CTstFlag_Fake) {
	public:
		CTstFlag_Fake (void) = default; CTstFlag_Fake (const CTstFlag_Fake&) = delete; CTstFlag_Fake (CTstFlag_Fake&&) = delete; ~CTstFlag_Fake (void) = default;
		__ctor (ctor);
	private:
		CTstFlag_Fake& operator = (const CTstFlag_Fake&) = delete; CTstFlag_Fake& operator = (CTstFlag_Fake&&) = delete;
	};

	__class (CTstNumber) {
	public:
		CTstNumber (void) = default; CTstNumber (const CTstNumber&) = delete; CTstNumber (CTstNumber&&) = delete; ~CTstNumber (void) = default;
		__ctor (ctor);
	private:
		CTstNumber& operator = (const CTstNumber&) = delete; CTstNumber& operator = (CTstNumber&&) = delete;
	};

	__class (CTstNumber_Fake) {
	public:
		CTstNumber_Fake (void) = default; CTstNumber_Fake (const CTstNumber_Fake&) = delete; CTstNumber_Fake (CTstNumber_Fake&&) = delete; ~CTstNumber_Fake (void) = default;
		__ctor (ctor);
		__method (Get);
	private:
		CTstNumber_Fake& operator = (const CTstNumber_Fake&) = delete; CTstNumber_Fake& operator = (CTstNumber_Fake&&) = delete;
	};

	/*
		***important***
		Handling system exception may be made on executable app only (for example, console app);
		For this puspose the test project 'ebo_test_con_v15' is created;
	*/
}}

#endif/*_EBO_TEST_$1$_ERR_H_INCLUDED*/