#ifndef _TEST_ADAP_$2$_DEFS_H_INCLUDED
#define _TEST_ADAP_$2$_DEFS_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 27-Dec-2026 at 18:14:27.456, UTC+4, Batumi, Sunday;
	This is Ebo Pack memory management wrapper uint test cases' common declaration file;
*/
#include "_log.h"
#include "sys.mem.global.h"
#include "sys.mem.handle.h"
#include "sys.mem.heap.h"

namespace test { namespace memory {
	using namespace ::ebo::boo::test;

	/**important*: the main rules of error trace:
	(1) if a test case object throws the error, it should trace it itself;
	(2) if an error occurs outside the object, it must be tracked by that object, otherwise the error trace may be duplicated;
	*/
}}

#pragma comment(lib, "ebo_test_$$$.lib")     // shared unit test library for common definition(s);
#pragma comment(lib, "sys.mem.core_v15.lib") // the memory management wrapper library which is being tested;

#endif/*_TEST_ADAP_$2$_DEFS_H_INCLUDED*/