#ifndef _TEST_ADAP_$0$_DEFS_H_INCLUDED
#define _TEST_ADAP_$0$_DEFS_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 26-Dec-2026 at 14:13:27.929, UTC+4, Batumi, Saturday;
	This is Ebo Pack shared library uint test cases' common declaration file;
*/
#include "_log.h"
#include "shared.preproc.h"

namespace test { namespace shared {
	using namespace ::shared::common;
	using namespace ::ebo::boo::test;

	/**important*: the main rules of error trace:
	(1) if a test case object throws the error, it should trace it itself;
	(2) if an error occurs outside the object, it must be tracked by that object, otherwise the error trace may be duplicated;
	*/
}}

#pragma comment(lib, "ebo_test_$$$.lib")    // shared unit test library for common definition(s);

#endif/*_TEST_ADAP_$0$_DEFS_H_INCLUDED*/