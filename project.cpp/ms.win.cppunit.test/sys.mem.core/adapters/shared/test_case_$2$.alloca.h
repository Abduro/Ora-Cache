#ifndef _TEST_CASE_$M$_ALLOCA_H_INCLUDED
#define _TEST_CASE_$M$_ALLOCA_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 27-Dec-2026 at 20:22:14.768, UTC+4, Batumi, Sunday;
	This is Ebo Pack memory allocator wrapper interface declaration file for using in test cases' adapters;
*/
#include "test_adap_$2$.defs.h"

namespace test { namespace memory {

	class CTstAlloca {
	public:
		CTstAlloca (TPsuedo&);
		CTstAlloca (void) = delete; CTstAlloca (const CTstAlloca&) = delete; CTstAlloca (CTstAlloca&&) = delete; ~CTstAlloca (void) = default;

		err_code Create (void);
		err_code Destroy (void);

		TError&  Error (void) const;
		err_code Init (_pc_sz _p_text);

	private:
		CTstAlloca& operator = (const CTstAlloca&) = delete; CTstAlloca& operator = (CTstAlloca&&) = delete;
		CError   m_error;
		TPsuedo& m_alloc;
	};
}}
#endif/*_TEST_CASE_$M$_ALLOCA_H_INCLUDED*/