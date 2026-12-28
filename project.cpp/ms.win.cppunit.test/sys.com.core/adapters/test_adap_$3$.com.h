#ifndef _EBO_TEST_$3$_COM_H_INCLUDED
#define _EBO_TEST_$3$_COM_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 19-Aug-2024 at 21:58:37.6725041, UTC+4, Batumi, Monday;
	This is Ebo pack system COM service base wrapper library unit test declaration file; 
*/
#include "test_adap_$3$.defs.h"

namespace test { namespace COM {
	namespace identity {
		using TGuid   = ::shared::sys_core::com::CGuid;
		using TClsId  = ::shared::sys_core::com::CClsId;
		using TProgId = ::shared::sys_core::com::CProgId;

		__class (CTstClsId) {
		public:
			CTstClsId (void) = default; CTstClsId (const CTstClsId&) = delete; CTstClsId (CTstClsId&&) = delete; ~CTstClsId (void) = default;
			__ctor (ctor);
		private:
			CTstClsId& operator = (const CTstClsId&) = delete; CTstClsId& operator = (CTstClsId&&) = delete;
		};

		__class (CTstProgId) {
		public:
			CTstProgId (void) = default; CTstProgId (const CTstProgId&) = delete; CTstProgId (CTstProgId&&) = delete; ~CTstProgId (void) = default;
			__ctor (ctor);
		private:
			CTstProgId& operator = (const CTstProgId&) = delete; CTstProgId& operator = (CTstProgId&&) = delete;
		};
	}

	namespace service {
		using TMode  = ::shared::sys_core::com::CCoMode;
		using TModes = ::shared::sys_core::com::CCoMode_enum;

		__class (CTstMode) {
		public:
			CTstMode (void) = default; CTstMode (const CTstMode&) = delete; CTstMode (CTstMode&&) = delete; ~CTstMode (void) = default;
			__ctor (ctor);
		private:
			CTstMode& operator = (const CTstMode&) = delete; CTstMode& operator = (CTstMode&&) = delete;
		};

		__class (CTstMode_enum) {
		public:
			CTstMode_enum (void) = default; CTstMode_enum (const CTstMode_enum&) = delete; CTstMode_enum (CTstMode_enum&&) = delete; ~CTstMode_enum (void) = default;
			__ctor (ctor);
			__method (Get);
		private:
			CTstMode_enum& operator = (const CTstMode_enum&) = delete; CTstMode_enum& operator = (CTstMode_enum&&) = delete;
		};

		__class (CTstModel) {
		public:
			CTstModel (void) = default; CTstModel (const CTstModel&) = delete; CTstModel (CTstModel&&) = delete; ~CTstModel (void) = default;
			__ctor (ctor);
		private:
			CTstModel& operator = (const CTstModel&) = delete; CTstModel& operator = (CTstModel&&) = delete;
		};
		/*
			https://learn.microsoft.com/en-us/windows/win32/api/objbase/nf-objbase-coinitialize >> states the following (excerpt):
			...
			because there is no way to control the order in which in-process servers are loaded or unloaded,
			do not call CoInitialize...
			...
			thus, the test below throws an *expected* error of trying to call co-init function, due to the cpp unit test is dynamic link library (DLL);
			moreover, DLL module is loaded in process (testhost.exe), that is already created and co-init is very possibly called in main thread of the app;
			what can be done:
			to use console test application that creates main thread for GUI(i.e. main window) messages' pump;
		*/
		__class (CTstGuard) {
		public:
			CTstGuard (void) = default; CTstGuard (const CTstGuard&) = delete; CTstGuard (CTstGuard&&) = delete; ~CTstGuard (void) = default;
			__ctor (ctor);
		private:
			CTstGuard& operator = (const CTstGuard&) = delete; CTstGuard& operator = (CTstGuard&&) = delete;
		};
	}
}}
#endif/*_EBO_TEST_$3$_COM_H_INCLUDED*/