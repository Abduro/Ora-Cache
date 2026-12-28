#ifndef _TEST_ADAP_$3$_DEFS_H_INCLUDED
#define _TEST_ADAP_$3$_DEFS_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 28-Dec-2026 at 00:32:47.408, UTC+4, Batumi, Monday;
	This is Ebo Pack COM service management wrapper uint test cases' common declaration file;
*/
#include "_log.h"

#include "com.def.base.h"
#include "com.sec.base.h"
#include "com.svc.base.h"
#include "com.guid.h"

namespace test { namespace COM {
	using namespace ::ebo::boo::test;

	/**important*: the main rules of error trace:
	(1) if a test case object throws the error, it should trace it itself;
	(2) if an error occurs outside the object, it must be tracked by that object, otherwise the error trace may be duplicated;
	*/
}}

#pragma comment(lib, "ebo_test_$$$.lib")     // shared unit test library for common definition(s);
#pragma comment(lib, "sys.com.core_v15.lib") // the COM system service management wrapper library which is being tested;

#endif/*_TEST_ADAP_$3$_DEFS_H_INCLUDED*/