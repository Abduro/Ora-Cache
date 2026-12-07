/*
	Createed by Tech_dog (ebontrop@gmail.com) on 07-Oct-2026 at 20:25:22.297, UTC+4, Batumi, Wednesday;
	This is IE JavaScript execution engine wrapper interface implementation file.
*/
#include "web.ie.script.h"
#include "web.ie.accessor.h"
#include "web.ie.host.wnd.h"

using namespace ::ex_ui::web::IE;
using namespace ::ex_ui::web::IE::core;
using namespace ::ex_ui::web::IE::JavaScript;

static _pc_sz p_err_fun_name_not_set = _T("Function name is not set");
static _pc_sz p_err_brw_ptr_invalid = _T("Input pointer to web-browser object is invalid");
static _pc_sz p_err_script_not_set = _T("Script object is not set");

using CJsBase = ::ex_ui::web::IE::JavaScript::CBase;

namespace ex_ui { namespace web { namespace IE { namespace _impl {

	struct CExcepInfo : public EXCEPINFO
	{
		CExcepInfo (void) noexcept {
			::ZeroMemory(static_cast<EXCEPINFO*>(this), sizeof(EXCEPINFO));
		}

		~CExcepInfo (void) noexcept {
			Clear();
		}

		void Clear() noexcept {
			if (bstrSource)      { ::SysFreeString(bstrSource);      bstrSource = nullptr; }
			if (bstrDescription) { ::SysFreeString(bstrDescription); bstrDescription = nullptr; }
			if (bstrHelpFile)    { ::SysFreeString(bstrHelpFile);    bstrHelpFile = nullptr; }
			::ZeroMemory(static_cast<EXCEPINFO*>(this), sizeof(EXCEPINFO));
		}

		CExcepInfo(const CExcepInfo&) = delete;
		CExcepInfo& operator=(const CExcepInfo&) = delete;
	};

	class CScript_helper {
	public:
		 CScript_helper (void) { this->m_error >>__CLASS__<<__METHOD__<<__s_ok; }
		 CScript_helper (const TBrwWndPtr& _brw_wrap) : CScript_helper() { this->m_control = _brw_wrap; this->Get_doc_2(this->m_document); }
		 CScript_helper (const CScript_helper&) = delete; CScript_helper (CScript_helper&&) = delete;
		~CScript_helper (void) = default;

		TError&  Error (void) const { return this->m_error; }
		TDoc0Ptr Document0 (void) {
			this->m_error <<__METHOD__<<__s_ok;

			if (this->m_document == nullptr) {
				this->m_error <<__e_not_inited;
				return TDoc0Ptr();
			}
			TDoc0Ptr p_doc_0;
			this->m_error << this->m_document.QueryInterface(&p_doc_0);

			return p_doc_0;
		}
		TDoc2Ptr Document2 (void) const { return this->m_document; }

		bool Is_accepted (_pc_sz _p_code) {
			_p_code;
			this->m_error << __METHOD__ << __s_ok;
			this->m_code = _p_code;
			this->m_code.Trim();
			if (this->m_code.IsEmpty())
				this->m_error <<__e_inv_arg;

			return false == this->Error();
		}

		err_code Get_doc_2 (TDocument2Ptr& _doc_2) {
			this->m_error << __METHOD__ << __s_ok;

			if (nullptr == this->m_control)
				return this->m_error <<__e_not_inited;

			CAccessor acc(*this->m_control);
			this->m_error << acc.Document2(_doc_2);
			return this->Error();
		}

		bool operator <<(_pc_sz _p_code) { return this->Is_accepted(_p_code); }

		CScript_helper& operator <<(const TBrwWndPtr& _brw_wrap) {
			this->m_control = _brw_wrap; this->Get_doc_2(this->m_document); return *this;
		}
		operator const TDocument2Ptr& (void) const { return this->m_document; }
		operator const CString& (void) const { return this->m_code; }
		operator const _pc_sz (void) const { return (_pc_sz) this->m_code; }

	private:
		CScript_helper& operator = (const CScript_helper&) = delete; CScript_helper& operator = (CScript_helper&&) = delete;
		mutable
		CError  m_error;
		TBrwWndPtr m_control;
		TDoc2Ptr m_document;
		CString m_code;
	};

}}}} using namespace _impl;

#pragma region cls::CBase{}

CJsBase::CBase (_pc_sz _p_name) { this->m_error >>__CLASS__<<__METHOD__<<__s_ok; if (_p_name) *this << _p_name; }
CJsBase::CBase (const CJsBase& _src) : CBase() { *this = _src; }
CJsBase::CBase (CJsBase&& _victim) : CBase() { *this = _victim; }

TError&  CJsBase::Error (void) const { return this->m_error; }

bool CJsBase::Is_valid (void) const {
	return false == this->m_name.IsEmpty();
}

_pc_sz   CJsBase::Name (void) const { return (_pc_sz) this->m_name; }
err_code CJsBase::Name (_pc_sz _p_name) {
	this->m_error <<__METHOD__<<__s_ok;
	CString cs_name(_p_name);
	cs_name.Trim();
	if (cs_name.IsEmpty())
		return this->m_error <<__e_inv_arg = _T("Input name is empty");

	this->m_name = cs_name;

	return this->Error();
}

CJsBase& CJsBase::operator = (const CJsBase& _src) { *this <<_src.Name(); return *this; }
CJsBase& CJsBase::operator = (CJsBase&& _victim) { *this = (const CJsBase&)_victim; return *this; }

CJsBase& CJsBase::operator <<(_pc_sz _p_name) { this->Name(_p_name); return *this; }

#pragma endregion
#pragma region cls::CFunction{}

CFunction::CFunction (TScriptPtr _p_script, _pc_sz _p_name) : TBase(_p_name), m_script(_p_script), m_func_id(DISPID_UNKNOWN) { TBase::m_error >>__CLASS__; }
/* From Google AI:
+---------------+----------------------+--------------------------------------------------------------------------------------------------------------+
|    VARTYPE    |  Active Union Field  | Meaning & When It Appears                                                                                    |
+---------------+----------------------+--------------------------------------------------------------------------------------------------------------+
| VT_EMPTY (0)  | (none)               | Uninitialized / undefined: Default-constructed CComVariant, a void JS function return value, or JS undefined.|
| VT_NULL (1)   | (none)               | Explicit null value: JavaScript returns null.                                                                |
| VT_ERROR (10) | scode (SCODE/HRESULT)| Error code or omitted optional parameter:                                                                    |
|               |                      | 1. Omitted optional arg in IDispatch::Invoke: Caller passes vt = VT_ERROR and scode = DISP_E_PARAMNOTFOUND;  |
|               |                      | 2. Error value: Excel/COM formulas returning #N/A, #VALUE!, or a method returning an SCODE inside a VARIANT. |
|VT_DISPATCH (9)| pdispVal (IDispatch*)| Holds a JS object/array/function or COM Automation object (can be nullptr when valid type but null pointer). |
|VT_UNKNOWN (13)| punkVal (IUnknown*)  | Holds a generic non-Automation COM interface pointer (can also have punkVal == nullptr).                     |
+---------------+----------------------+--------------------------------------------------------------------------------------------------------------+
*/
err_code CFunction::Execute (void) {
	TBase::m_error <<__METHOD__<<__s_ok;
	this->m_result.Clear();

	if (this->Is_valid() == false) // checks script pointer;
		return TBase::Error();

	if (this->m_func_id < 0) // the function identifier is not retrieved yet;
		if (false == this->Is_defined())
			return TBase::Error();

	TVariant  v_result;
	CExcepInfo  e_info;
	UINT    u_err_index = 0;
	// https://learn.microsoft.com/en-us/windows/win32/api/oaidl/nf-oaidl-idispatch-invoke ;
	TBase::m_error << this->m_script->Invoke(
		this->m_func_id, IID_NULL, LOCALE_USER_DEFAULT, DISPATCH_METHOD, &this->Params().Raw(), &v_result, &e_info, &u_err_index
	);
	if (TBase::Error() || e_info.scode != __s_ok) {
		TBase::m_error = e_info;
	}

	return TBase::Error();
}

bool  CFunction::Is_defined (void) {
	TBase::m_error <<__METHOD__<<__s_ok;

	if (this->Is_valid() == false) // checks script pointer;
		return false == TBase::Error().Is();

	this->m_func_id = DISPID_UNKNOWN;
	t_char* p_buffer = this->m_name.GetBuffer();
	// https://learn.microsoft.com/en-us/windows/win32/api/oaidl/nf-oaidl-idispatch-getidsofnames ;
	TBase::m_error <<this->m_script->GetIDsOfNames(IID_NULL, &p_buffer, 1, LOCALE_USER_DEFAULT, &this->m_func_id);
	return false == TBase::Error();
}

bool  CFunction::Is_valid (void) const {
	TBase::m_error <<__METHOD__<<__s_ok;
	if (this->m_name.IsEmpty()) { TBase::m_error <<__e_inv_arg = p_err_fun_name_not_set; return false; }
	if (this->m_script == nullptr) { TBase::m_error <<__e_pointer = p_err_script_not_set; return false; }

	return true;
}
const
CParams& CFunction::Params (void) const { return this->m_params; }
CParams& CFunction::Params (void)       { return this->m_params; }
const
TVariant& CFunction::Result (void) const { return this->m_result; }

CFunction& CFunction::operator << (const TScriptPtr _script) { this->m_script = _script; return *this; }

#pragma endregion
#pragma region cls::CParam{}

CParam:: CParam (void) { TBase::m_error >>__CLASS__; }
CParam:: CParam (const CParam& _src) { *this = _src; }
CParam:: CParam (CParam&& _victim) { *this = _victim;}
/* The question: I have asked you about 'moving' CComVariant because I care about how this class will 'live' inside ::std::deque and ::std::vector containers.
   Google AI:
   CComVariant is 100% safe to store, copy, resize, and destroy inside std::deque and std::vector because
   it obeys the C++ Rule of Three properly (CComVariant(const CComVariant&), operator=(const CComVariant&), and ~CComVariant()).
*/
CParam&  CParam::operator = (const CParam& _src) { (TBase&)*this = (const TBase&)_src; (TVar&)*this = (const TVar&)_src;  return *this; }
CParam&  CParam::operator = (CParam&& _victim) { *this = (const CParam&)_victim; return *this; }

#pragma endregion
#pragma region cls::CParams {}

CParams:: CParams (_pc_sz _p_set_name) : TBase(_p_set_name), m_prm_disp{0} { TBase::m_error >>__CLASS__<<__e_not_inited = _T("Param's collection is not set"); }
CParams::~CParams (void) {}

err_code  CParams::Append (const CParam& _param) {
	_param;
	TBase::m_error <<__METHOD__<<__s_ok;

	if (false == CParam::Is_valid(_param, TBase::m_error))
		return TBase::Error();

	try {
		this->m_dat_cache.insert(this->m_dat_cache.begin(), _param);   // keeps __stdcall input parameters' order;
		this->m_prm_disp.cArgs  = static_cast<UINT>(this->m_dat_cache.size());
		this->m_prm_disp.rgvarg = this->m_dat_cache.data();
	}
	catch (const ::std::bad_alloc&) { TBase::m_error <<__e_no_memory; } // this actually must never occur;

	return TBase::Error();
}

const
var_cache_t& CParams::Get (void) const { return this->m_dat_cache; }
var_cache_t& CParams::Get (void)       { return this->m_dat_cache; }
const
DISPPARAMS& CParams::Raw (void) const { return this->m_prm_disp; }
DISPPARAMS& CParams::Raw (void)       { return this->m_prm_disp; }

CParams::operator const DISPPARAMS& (void) const { return this->Raw(); }
CParams::operator       DISPPARAMS& (void)       { return this->Raw(); }

#pragma endregion
#pragma region cls::CParam{}

bool CParam::Is_valid (const CParam& _param, CError& _error) {
	_param; _error;
	_error <<__s_ok;
	switch (_param.vt)
    {
	case VT_I1:  case VT_UI1:
	case VT_I2:  case VT_UI2:
	case VT_I4:  case VT_UI4:
	case VT_I8:  case VT_UI8:
	case VT_INT: case VT_UINT:
	case VT_R4:  case VT_R8:
	case VT_BOOL:
	case VT_BSTR:
		break;
	default:
		// rejects VT_EMPTY, VT_NULL, VT_ERROR, VT_DISPATCH, VT_UNKNOWN, arrays, etc.
		_error << __e_type;
    }
	return false == _error;
}

#pragma endregion
#pragma region cls::CScript{}

using CJsFunc = JavaScript::CFunction;

CScript::CScript (_pc_sz _p_script_name) : TBase(_p_script_name) { TBase::m_error >>__CLASS__<<__e_blank = p_err_script_not_set; }

err_code CScript::Create (const TWebBrwPtr& _p_browser) {
	TBase::m_error <<__METHOD__<<__s_ok;

	if (nullptr == _p_browser)
		return TBase::m_error <<__e_pointer = p_err_brw_ptr_invalid;
	if (this->Is_valid())
		return TBase::m_error <<(err_code)TErrCodes::eObject::eExists;

	TDispPtr p_doc_disp;
	TBase::m_error <<_p_browser->get_Document(&p_doc_disp);
	if (TBase::Error())
		return TBase::Error();

	CComQIPtr<IHTMLDocument2> p_html_doc(p_doc_disp);
	if (nullptr == p_html_doc)
		return TBase::m_error <<__e_no_iface;

	TBase::m_error << p_html_doc->get_Script(&this->m_script);
	if (TBase::Error()) {}
	else if (this->Is_valid() == false) TBase::m_error <<__e_no_iface;
	else this->Func() << this->m_script;
		
	return TBase::Error();
}

err_code CScript::Destroy (void) {
	TBase::m_error <<__METHOD__<<__s_ok;

	if (false == this->Is_valid())
		return TBase::Error();

	this->m_script = nullptr; TBase::m_error <<__e_blank = p_err_script_not_set; this->Func() << nullptr;

	return TBase::Error();
}

const
CJsFunc& CScript::Func (void) const { return this->m_func; }
CJsFunc& CScript::Func (void)       { return this->m_func; }

bool      CScript::Is_valid (void) const { return nullptr != this->m_script; }
const
TDispPtr& CScript::Ptr (void) const { return this->m_script; }

CScript&  CScript::operator <<(const TWebBrwPtr& _p_browser) { this->Create(_p_browser); return *this; }

CScript::operator const TDispPtr& (void) const { return this->m_script; }

#pragma endregion
#if (0)
#pragma region cls::CScript{}

CScript:: CScript (TBrwWndPtr& _p_wrapper) : m_control(_p_wrapper) { this->m_error >>__CLASS__<<__METHOD__<<__s_ok; }
CScript::~CScript (void) {}

TError&   CScript::Error (void) const { return this->m_error; }

err_code  CScript::Evaluate (_pc_sz _p_code, CComVariant& _result) const {
	_result;
	this->m_error << __METHOD__ << __s_ok;

	CScript_helper script_helper;
	if (false == script_helper.Is_accepted(_p_code))
		return this->m_error = script_helper.Error();

	TDocument2Ptr p_document = (script_helper << this->m_control);

	if (script_helper.Error())
		return this->m_error = script_helper.Error();

	CComPtr<IHTMLWindow2> pWindow;
    this->m_error << p_document->get_parentWindow(&pWindow);
	if (this->Error())
		return this->Error();

	CComQIPtr<IDispatch> pAdapter(pWindow);
	if (false == pAdapter)
		return this->m_error <<__e_no_iface;

	DISPID dispidEval = 0;
	static wchar_t* p_fun_name = const_cast<wchar_t*>(_T("eval"));
	this->m_error << pAdapter->GetIDsOfNames(IID_NULL, &p_fun_name, 1, LOCALE_USER_DEFAULT, &dispidEval);
	if (this->Error())
		return this->Error();

	CComVariant varScript(script_helper);
	DISPPARAMS dispParams = { 0 };
	dispParams.rgvarg = &varScript;
	dispParams.cArgs = 1;

	EXCEPINFO excepInfo = { 0 };
	UINT uArgErr = 0;

	this->m_error << pAdapter->Invoke(dispidEval, IID_NULL, LOCALE_USER_DEFAULT, DISPATCH_METHOD, &dispParams, &_result, &excepInfo, &uArgErr);

	return this->Error();
}

err_code  CScript::Execute (_pc_sz _p_code) {
	this->m_error << __METHOD__ << __s_ok;

	CScript_helper script_helper;
	if (false == script_helper.Is_accepted(_p_code))
		return this->m_error = script_helper.Error();

	TDocument2Ptr p_document = (script_helper << this->m_control);

	if (script_helper.Error())
		return this->m_error = script_helper.Error();

	CComPtr<IHTMLWindow2> window;
	this->m_error << p_document->get_parentWindow(&window);
	if (this->m_error)
		return this->Error();

	_variant_t var_;
	try { // https://learn.microsoft.com/en-us/previous-versions//hh869591(v=vs.85) ;
		m_error = window->execScript(_bstr_t((_pc_sz)script_helper), _bstr_t(_T("JavaScript")), &var_);
	}
	catch(_com_error& err_ref) { m_error = err_ref; }
	return this->Error();
}

err_code  CScript::Get_Object (void) {
	this->m_error <<__METHOD__<<__s_ok;

	if (this->m_script) // the script object is already retrieved;
		return this->Error();

	CScript_helper script_helper(this->m_control);
	if (script_helper.Error())
		return this->m_error = script_helper.Error();

	this->m_error << script_helper.Document0()->get_Script(&this->m_script);

	return this->Error();
}

err_code  CScript::Get_Names (void) {

	if (__failed(this->Get_Object()))
		return this->Error();

	this->m_error <<__METHOD__<<__s_ok;

	CComPtr<IDispatchEx> pScript_ex;
	this->m_error << this->m_script->QueryInterface(&pScript_ex);
	if (this->Error())
		return this->Error();

	func_names_t fn_names;

	DISPID dispId = 0;
	this->m_error << pScript_ex->GetNextDispID(fdexEnumAll, DISPID_STARTENUM, &dispId);

	while (false == this->Error()) {
		dword_t grfdexProps = 0;
		if (__succeeded(pScript_ex->GetMemberProperties(dispId, fdexPropCanCall, &grfdexProps))) {
			if (grfdexProps & fdexPropCanCall) {
				bstr_t bs_name;
				if (__succeeded(pScript_ex->GetMemberName(dispId, bs_name.GetAddress()))) {
					fn_names.push_back(CString((_pc_sz)bs_name));
				}
			}
		}
		this->m_error << pScript_ex->GetNextDispID(fdexEnumAll, dispId, &dispId);
	}

	return this->Error();
}

bool CScript::Is_func (_pc_sz _fn_name) const {
	_fn_name;
	static _pc_sz p_script_pat = _T("typeof window.%s");

	CComVariant v_result; // ::VariantInit() is called in the constructor of this class;

	if (__failed(this->Evaluate(TString().Format(p_script_pat, _fn_name), v_result)))
		return false;
	else
		return v_result.vt == VT_BSTR && ::wcscmp(v_result.bstrVal, _T("function")) == 0;
}

#pragma endregion
#pragma region cls::CScript_Coll{}

CScript_Coll:: CScript_Collection (TBrwWndPtr& _p_wrapper) : m_control(_p_wrapper) { this->m_error >>__CLASS__<<__METHOD__<<__s_ok; }
CScript_Coll::~CScript_Collection (void) {}

TError&  CScript_Coll::Error (void) const { return this->m_error; }

err_code CScript_Coll::Get (void) {
	this->m_error <<__METHOD__<<__s_ok;

	CScript_helper script_helper(this->m_control);
	if (script_helper.Error())
		return this->m_error = script_helper.Error();

	this->m_error << script_helper.Document2()->get_scripts(&this->m_scripts);

	return this->Error();
}

err_code CScript_Coll::Get_Items (void) {
	this->m_error <<__METHOD__<<__s_ok;

	if (false == this->m_scripts)
		return this->m_error <<__e_not_inited;

	long n_count = 0;
	this->m_error << this->m_scripts->get_length(&n_count);
	if (this->Error())
		return this->Error();

	for (long i_ = 0; i_ <n_count; i_++) {
		_variant_t v_index((long)i_);
		_variant_t v_empty;

		TDispPtr p_item = 0;
		this->m_error << this->m_scripts->item(v_empty, v_index, &p_item);
		if (this->m_error)
			break;

		TScriptElPtr p_element;
		this->m_error << p_item->QueryInterface(&p_element);
		if (this->m_error)
			break;
	}

	return this->Error();
}

#pragma endregion
#endif