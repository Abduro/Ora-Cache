#ifndef _SHARED_PREPROC_H_INCLUDED
#define _SHARED_PREPROC_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 10-Apr-2024 09:20:02.3153499, UTC+7, Novosibirsk, Wednesday;
	This is Ebo Pack shared preprocessor parser interface declaration file;
*/
#include "shared.str.ext.h"

#if defined(_UNICODE)
#define __SPEC__  __FUNCTIONW__
#else
#define __SPEC__  __FUNCTION__
#endif

namespace shared { namespace common { using namespace ::shared::types;

	class CPreprocessor {
	public:
		  CPreprocessor (void) = default;
		 ~CPreprocessor (void) = default;

	public:
		static CString Class  (_pc_sz const _p_spec); // gets class name from input spec;
		static CString Method (_pc_sz const _p_spec); // gets method name;
		static CString NameSp (_pc_sz const _p_spec); // gets namespace;
	};
}}

typedef ::shared::common::CPreprocessor Preproc_T;

#define __CLASS__ Preproc_T::Class(__SPEC__)
#define __METHOD__ Preproc_T::Method(__SPEC__)
#define __SP_NAME__  Preproc_T::NameSp(__SPEC__)

#endif/*_SHARED_PREPROC_H_INCLUDED*/