#ifndef _EBO_TEST_$2$_MEM_H_INCLUDED
#define _EBO_TEST_$2$_MEM_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 28-Aug-2024 at 10:58:32.7913639, UTC+4, Batumi, Wednesday;
	This is Ebo Pack shared lib memory management base interface declaration file; 
*/
#include "test_adap_$2$.defs.h"

namespace test { namespace memory {

	using namespace ebo::boo::test;

	__class (CBuffer) {
	public:
		 CBuffer (const bool _b_verb = false);
		~CBuffer (void) = default;

	public:
		__ctor (_ctor);
		__method (Set);

	private:
		bool     m_b_verb;
		TRawData m_buffer;
	};

	__class (CHandle) {
	public:
		 CHandle (const bool _b_verb = false);
		~CHandle (void) = default;

	public:
		__ctor (_ctor);
		__method (Clone); // clones the input handle of temporary file that is created outside of this class;

	private:
		bool     m_b_verb;
		THandle  m_handle;
	};

	using THeap = shared::memory::CHeap;     // the heap class has static methods only, thus no its object can be created;

	__class (CHeap) {
	public:
		 CHeap (const bool _b_verb = false);
		~CHeap (void) = default;

	public:
		__method (GetWhere);   // checks the input object pointer for allocation in the heap memory or on the stack;

	private:
		bool   m_b_verb;
	};

	__class (CMemAlloc) {
	public:
		 CMemAlloc (const bool _b_verb = false);
		~CMemAlloc (void) = default;

	public:
		__method (Life_Cycle);
		__method (Locker);
		__method (Realloc);
		__method (Truncate);

	private:
		bool    m_b_verb;
		TPsuedo m_alloca;
	};

	__class (CNamed) { // it seems to be useless for the time being; :( but it is going to be changed very soon;
	public:
		__ctor(_ctor);
	};

	__class (CPage) {
	public:
		__method (Life_Cycle); // actually this unit test must belong to CNamed class that is above; will be reviewed soon;
	};

}}

#endif/*_EBO_TEST_$2$_MEM_H_INCLUDED*/