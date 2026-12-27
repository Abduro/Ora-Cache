#ifndef _TEST_ADAP_$0$_SYS_CORE_H_INCLUDED
#define _TEST_ADAP_$0$_SYS_CORE_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 26-Dec-2026 at 14:58:19.571, UTC+4, Batumi, Saturday;
	This is Ebo pack shared sys_core namespace classes' unit test declaration file; 
*/
#include "test_adap_$0$.defs.h"
#include "sys.gen.time.h"

namespace test { namespace shared { namespace sys_core {

	using CDateTime = ::shared::sys_core::CDateTime;

	__class (CTime) {
	public:
		CTime (void) = default; CTime (const CTime&) = delete; CTime (CTime&&) = delete; ~CTime (void) = default;
		__ctor (ctor);
	private:
		CTime& operator = (const CTime&) = delete; CTime& operator = (CTime&&) = delete;
	};

}}}

#endif/*_TEST_ADAP_$0$_SYS_CORE_H_INCLUDED*/