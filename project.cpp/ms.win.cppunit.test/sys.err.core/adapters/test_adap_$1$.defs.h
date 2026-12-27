#ifndef _TEST_ADAP_$1$_DEFS_H_INCLUDED
#define _TEST_ADAP_$1$_DEFS_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 26-Dec-2026 at 20:13:30.267, UTC+4, Batumi, Saturday;
	This is Ebo Pack system error wrapper uint test cases' common declaration file;
*/
#include "_log.h"            // '_defs.h' header file already includes 'sys.error.h';
#include "sys.error.h"
#include "sys.seh.code.h"    // system exception record codes' enumeration;
#include "sys.seh.flag.h"    // system standard error exception flags' wrapper;
#include "sys.seh.number.h"  // system error numbers;

namespace test { namespace error {
	using namespace ::ebo::boo::test;
	using namespace ::shared::sys_core::seh;

	/**important*: the main rules of error trace:
	(1) if a test case object throws the error, it should trace it itself;
	(2) if an error occurs outside the object, it must be tracked by that object, otherwise the error trace may be duplicated;
	*/
}}

#pragma comment(lib, "ebo_test_$$$.lib")    // shared unit test library for common definition(s);

#endif/*_TEST_ADAP_$1$_DEFS_H_INCLUDED*/