#ifndef _TEST_ADAP_$S$_DEFS_H_INCLUDED
#define _TEST_ADAP_$S$_DEFS_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 25-Dec-2026 at 09:34:50.993, UTC+4, Batumi, Friday;
	This is Ebo Pack generic service manager wrapper uint test case common declaration file;
*/
#include "_log.h"

namespace test { namespace service {

	using namespace ebo::boo::test;

	/**important*: the main rules of error trace:
	(1) if a test case object throws the error, it should trace it itself;
	(2) if an error occurs outside the object, it must be tracked by that object, otherwise the error trace may be duplicated;
	*/
	/* 'static' is not allowed, otherwise:
	    error C2129: static function 'shared::types::_pc_sz test::open_gl::To_str(const shared::types::t_rect &)' declared but not defined
	*/
}}

#pragma comment(lib, "ebo_test_$$$.lib")    // shared unit test library for common definition(s);
#pragma comment(lib, "svc.man_v15.lib" )    // service manager wrapper lib;

#endif/*_TEST_ADAP_$S$_DEFS_H_INCLUDED*/