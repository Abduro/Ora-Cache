/*
	Created by Tech_dog (ebontrop@gmail.com) on 27-Dec-2026 at 20:26:41.420, UTC+4, Batumi, Sunday;
	This is Ebo Pack memory allocator wrapper interface implementation file for using in test cases' adapters;
*/
#include "test_case_$2$.alloca.h"

using namespace ::test::memory;

#pragma region cls::CTstAlloca{}

static _pc_sz pc_sz_pat_crt = _T("Creating the memory block: %s;");
static _pc_sz pc_sz_pat_end = _T("Destroying the memory block: %s;");

CTstAlloca::CTstAlloca (TPsuedo& _psuedo) : m_alloc(_psuedo) { this->m_error >>__CLASS__<<__METHOD__<<__e_not_inited; }

err_code CTstAlloca::Create (void) {
	_out() += TString().Format(_T("cls::[%s::%s].%s()"), (_pc_sz)__SP_NAME__, (_pc_sz)__CLASS__, (_pc_sz)__METHOD__);

	this->m_error <<__METHOD__<<__s_ok;

	err_code n_result = this->m_alloc.Builder().Create();
	if (__failed(n_result)) {
		_out() += TString().Format(pc_sz_pat_crt, (_pc_sz) this->m_alloc.Builder().Error().Print(TError::e_req));
	}
	else {
		_out() += TString().Format(pc_sz_pat_crt, TString().Format(_T("success >> the size is %u (bytes)"), this->m_alloc.Size()));
		_out() += TString().Format(_T("%s"), (_pc_sz) this->m_alloc.Print());
	}
	return this->Error();
}

err_code CTstAlloca::Destroy (void) {
	_out() += TString().Format(_T("cls::[%s::%s].%s()"), (_pc_sz)__SP_NAME__, (_pc_sz)__CLASS__, (_pc_sz)__METHOD__);

	this->m_error <<__METHOD__<<__s_ok;

	err_code n_result = this->m_alloc.Builder().Destroy();
	if (__failed(n_result)) {
		_out() += TString().Format(pc_sz_pat_end, (_pc_sz) this->m_alloc.Builder().Error().Print(TError::e_req));
	}
	else
		_out() += TString().Format(pc_sz_pat_end, _T("success"));

	return this->Error();
}

TError&  CTstAlloca::Error (void) const { return this->m_error; }

err_code CTstAlloca::Init (_pc_sz _p_text) {

	_out() += TString().Format(_T("cls::[%s::%s].%s()"), (_pc_sz)__SP_NAME__, (_pc_sz)__CLASS__, (_pc_sz)__METHOD__);

	this->m_error <<__METHOD__<<__s_ok;

	if (nullptr == _p_text || 0 == ::_tcslen(_p_text)) {

		this->m_error << __e_inv_arg = _T("Input text data is invalid");
		_out() += this->Error().Print(TError::e_req);
	}
	else {
		_out() += _T("Init params:");

		::shared::memory::shared_flags flags; _out().Cached() += flags.Print();
		::shared::memory::shared_data  data ;

		data.p_data = (void*) _p_text; 
		data.n_size = TString(_p_text).Bytes(); // terminate zero must be included;

		_out() += data.Print();
		this->m_alloc << data << flags;
	}
	return this->Error();
}

#pragma endregion