#ifndef _TEST_ADAP_$0$_COMMON_H_INCLUDED
#define _TEST_ADAP_$0$_COMMON_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 12-Apr-2024 at 20:03:09.863, UTC+4, Batumi, Friday;
	This is Ebo pack shared common namespace classes' unit test declaration file; 
*/
#include "test_adap_$0$.defs.h"

namespace test { namespace shared { namespace common {

	using TParts  = ::shared::common::TParts;
	using TString = ::shared::common::CString_Ex;

	__class (CPreProc) {
	public:
		CPreProc (void) = default; CPreProc (const CPreProc&) = delete; CPreProc (CPreProc&&) = delete; ~CPreProc (void) = default;
		__method (Parse);
	private:
		CPreProc& operator = (const CPreProc&) = delete; CPreProc& operator = (CPreProc&&) = delete;
	};

	__class (CString) {
	public:
		CString (void) = default; CString (const CString&) = delete; CString (CString&&) = delete; ~CString (void) = default;
		__ctor (ctor);
		__method (Split);
	private:
		CString& operator = (const CString&) = delete; CString& operator = (CString&&) = delete;
	};

}}}

#endif/*_TEST_ADAP_$0$_COMMON_H_INCLUDED*/