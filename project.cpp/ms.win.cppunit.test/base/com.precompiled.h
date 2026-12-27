// https://www.allacronyms.com/common/abbreviated;
#ifndef _COM_PRECOMPILED_H_INCLUDED
#define _COM_PRECOMPILED_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 26-Dec-2026 at 12:48:41.704, UTC+4, Batumi, Friday;
	This is unit test base project common precompiled header include file;
	-----------------------------------------------------------------------------
	This file is not included explicitly to cpp files because the following project option is set:
	C/C++ >> Advanced >> Forced Include Files = _com.precompiled.h;%(ForcedIncludeFiles);
*/
#ifndef _WIN32_WINNT            // specifies that the minimum required platform is MS Windows 10;
#define _WIN32_WINNT   0x0A00
#endif

#ifndef WINVER
#define WINVER   _WIN32_WINNT
#endif

#ifndef STRICT
#define STRICT
#endif

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#pragma warning(disable: 4481)  // nonstandard extension used: override specifier 'override';
#pragma warning(disable: 4996)  // security warning: function or variable may be unsafe;

#define _ATL_APARTMENT_THREADED
#define _ATL_NO_AUTOMATIC_NAMESPACE

#include "_defs.h"// this file can be open in this ('ebo_test_$$$.vcxproj') project only, all other projects which refers to it as predefined precompiled header is not able to open it;

#ifdef _DEBUG
	#define _CRTDBG_MAP_ALLOC
	#include <stdlib.h>
	#include <crtdbg.h>
#endif

#define _WINSOCK_DEPRECATED_NO_WARNINGS

#include <Sddl.h> // https://learn.microsoft.com/en-us/windows/win32/api/sddl/ ; security and identity in MS Windows operating system;

#endif/*_COM_PRECOMPILED_H_INCLUDED*/