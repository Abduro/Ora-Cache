/*
	Created by Tech_dog (ebontrop@gmail.com) on 28-Oct-2024 at 00:19:38.437, UTC+4, Batumi, Monday;
	This is Ebo Pack shared menu message handler interface implementation file;
*/
#include "handler.menu.h"
#include "shared.dbg.h"

using namespace ex_ui::message::handlers;
using namespace ex_ui::message::handlers::menu;

#pragma region i_face::IMenuEventSink{}

err_code  IMenuEventSink::IEvtMenu_OnSelect (const uint32_t _cmd_id, const uint32_t _flags) {
	static uint32_t u_count = 0;
	__trace_warn_3(_T("default call: %02u; cmd_id = %04u; flags = 0x%04x;"), ++u_count, _cmd_id, _flags);
	_cmd_id; _flags; return __s_false;
}

err_code  IMenuEventSink::IEvtMenu_OnSelect (const uint32_t _submenu_ndx, const uint32_t _flags, void* const _menu_handle) {
	static uint32_t u_count = 0;
	__trace_warn_3(_T("default call: %02u; ndx = %02u; flags = 0x%04x; menu = %s;"), ++u_count, _submenu_ndx, _flags, TString().__address_of(_menu_handle));
	_submenu_ndx; _flags; _menu_handle; return __s_false;
}

CString IMenuEventSink::Flags_to_str (const dword_t _u_flags) {
	_u_flags;
	CString cs_out;
	if (_u_flags == n_no_selected) {
		cs_out = _T("Menu is closed, no flags"); return cs_out;
	}
	if (_u_flags & e_flags::e_bitmap   ) { if (cs_out.IsEmpty() == false) cs_out += _T("|"); cs_out += _T("MF_BITMAP"); }
	if (_u_flags & e_flags::e_checked  ) { if (cs_out.IsEmpty() == false) cs_out += _T("|"); cs_out += _T("MF_CHECKED"); }
	if (_u_flags & e_flags::e_disabled ) { if (cs_out.IsEmpty() == false) cs_out += _T("|"); cs_out += _T("MF_DISABLED"); }
	if (_u_flags & e_flags::e_grayed   ) { if (cs_out.IsEmpty() == false) cs_out += _T("|"); cs_out += _T("MF_GRAYED"); }
	if (_u_flags & e_flags::e_hilight  ) { if (cs_out.IsEmpty() == false) cs_out += _T("|"); cs_out += _T("MF_HILITE"); }
	if (_u_flags & e_flags::e_selected ) { if (cs_out.IsEmpty() == false) cs_out += _T("|"); cs_out += _T("MF_MOUSESELECT"); }
	if (_u_flags & e_flags::e_ownerdraw) { if (cs_out.IsEmpty() == false) cs_out += _T("|"); cs_out += _T("MF_OWNERDRAW"); }
	if (_u_flags & e_flags::e_popup    ) { if (cs_out.IsEmpty() == false) cs_out += _T("|"); cs_out += _T("MF_POPUP"); }
	if (_u_flags & e_flags::e_window   ) { if (cs_out.IsEmpty() == false) cs_out += _T("|"); cs_out += _T("MF_SYSMENU"); }

	if (cs_out.IsEmpty())
		cs_out = _T("#NONE");
	cs_out = TString().Format(_T("[%s]"), (_pc_sz) cs_out);

	return cs_out;
} 

#pragma endregion

CHandler:: CHandler (void) : TBase(){ TBase::m_error >> __CLASS__ << __METHOD__; }
CHandler:: CHandler (const CHandler& _ref) : CHandler() { *this = _ref; }
CHandler:: CHandler (CHandler&& _src) : CHandler() { *this = _src; }
CHandler::~CHandler (void) {}

/////////////////////////////////////////////////////////////////////////////

l_result CHandler::OnCommand (uint32_t, w_param _w_param, l_param _l_param, int32_t& _b_handled) {

	_b_handled = __s_false;    // this message is not handled;
	l_result l_result = true;  // the result is set to 'not handled' value;

	Safe_Lock(TBase::m_guard);

	for (TMenuEvtListeners::iterator it_ = m_sinks.begin (); it_ != m_sinks.end (); ++it_) {
		IMenuEventSink* const pSink = *it_;
		if (0 == pSink)
			continue;

		err_code n_result = pSink->IEvtMenu_OnCommand(_w_param, _l_param);
		if (__s_ok == n_result) {
			l_result = 0;      // the result is set to 'handled' value;
			_b_handled = true; // this message is handled;
			break;
		}
		if (__failed (n_result)) {
			m_error << __METHOD__ << n_result;
			break;
		}
	}

	return l_result;
}

l_result CHandler::OnInit (uint32_t, w_param _w_param, l_param _l_param, int32_t& _b_handled) {

	_b_handled = __s_false;    // this message is not handled;
	l_result l_result = true;  // the result is set to 'not handled' value;

	Safe_Lock(TBase::m_guard);

	for (TMenuEvtListeners::iterator it_ = m_sinks.begin (); it_ != m_sinks.end (); ++it_) {
		IMenuEventSink* const pSink = *it_;
		if (0 == pSink)
			continue;

		err_code n_result = pSink->IEvtMenu_OnInit(_w_param, _l_param);
		if (__s_ok == n_result) {
			l_result = 0;      // the result is set to 'handled' value;
			_b_handled = true; // this message is handled;
			break;
		}
		if (__failed (n_result)) {
			m_error << __METHOD__ << n_result;
			break;
		}
	}

	return  l_result;
}

l_result CHandler::OnPopup (uint32_t, w_param _w_param, l_param _l_param, int32_t& _b_handled) {

	_b_handled = __s_false;    // this message is not handled;
	l_result l_result = true;  // the result is set to 'not handled' value;

	Safe_Lock(TBase::m_guard);

	for (TMenuEvtListeners::iterator it_ = m_sinks.begin (); it_ != m_sinks.end (); ++it_) {
		IMenuEventSink* const pSink = *it_;
		if (0 == pSink)
			continue;

		err_code n_result = pSink->IEvtMenu_OnPopup(_w_param, _l_param);
		if (__s_ok == n_result) {
			l_result = 0;      // the result is set to 'handled' value;
			_b_handled = true; // this message is handled;
			break;
		}
		if (__failed (n_result)) {
			m_error << __METHOD__ << n_result;
			break;
		}
	}

	return  l_result;
}

l_result CHandler::OnSelect (uint32_t, w_param _w_param, l_param _l_param, int32_t& _b_handled) {
	
	_b_handled = __s_false;    // this message is not handled;
	l_result l_result = true;  // the result is set to 'not handled' value;

	Safe_Lock(TBase::m_guard);
#if (0)
	static uint32_t u_count = 0;
	__trace_info_3(_T("on select receive counter: %02u;"), ++u_count);
#endif
	for (TMenuEvtListeners::iterator it_ = m_sinks.begin (); it_ != m_sinks.end (); ++it_) {
		IMenuEventSink* const pSink = *it_;
		if (0 == pSink)
			continue;

		err_code n_result = pSink->IEvtMenu_OnSelect(_w_param, _l_param);
		if (__s_ok == n_result) {
			l_result = 0;      // the result is set to 'handled' value;
			_b_handled = true; // this message is handled;
			break;
		}
		if (__failed (n_result)) {
			m_error << __METHOD__ << n_result;
			break;
		}
	}

	return  l_result;
}

/////////////////////////////////////////////////////////////////////////////

err_code   CHandler::Arrogate (CHandler& _victim) {
	TBase::m_error << __METHOD__ << __s_ok;

	if (__succeeded (_victim.Lock ()) && __succeeded(TBase::Lock()))
	{
		if (this->m_sinks.empty() == false)
			this->m_sinks.clear();

		try {
			if (_victim.m_sinks.empty() == false) {
				::std::copy(_victim.m_sinks.begin(), _victim.m_sinks.end(), ::std::inserter(this->m_sinks, this->m_sinks.begin()));
			}
			_victim.m_sinks.clear();
		}
		catch (const ::std::bad_alloc&)
		{
			TBase::m_error << __e_no_memory;
		}
		_victim.Unlock();
		TBase::Unlock();
	}

	return TBase::m_error;
}

err_code   CHandler::Subscribe (IMenuEventSink* _p_sink) {
	TBase::m_error << __METHOD__ << __s_ok;

	if (0 == _p_sink)
		return (TBase::m_error << __e_pointer);

	Safe_Lock(TBase::m_guard);

	TMenuEvtListeners::iterator found_ = this->m_sinks.find(_p_sink);
	if (found_ != this->m_sinks.end())
		return (TBase::m_error << (err_code)TErrCodes::eObject::eExists);

	this->m_sinks.insert(_p_sink);

	return TBase::m_error;
}

err_code   CHandler::Unsubscribe (IMenuEventSink* _p_sink) {
	TBase::m_error << __METHOD__ << __s_ok;

	if (0 == _p_sink)
		return (TBase::m_error << __e_pointer);

	Safe_Lock(TBase::m_guard);
	
	TMenuEvtListeners::iterator found_ = this->m_sinks.find(_p_sink);
	if (found_ == this->m_sinks.end())
		return (TBase::m_error << (err_code)TErrCodes::eObject::eNotFound);

	this->m_sinks.erase(found_);

	return TBase::m_error;
}

/////////////////////////////////////////////////////////////////////////////

CHandler&  CHandler::operator = (const CHandler& _ref) {

	CHandler& src_ = const_cast<CHandler&>(_ref);

	this->Arrogate(src_);
	_ref; return *this;
}

CHandler&  CHandler::operator = (CHandler&& _src) {

	this->Arrogate(_src);

	_src; return *this;
}

CHandler&  CHandler::operator << (IMenuEventSink* _p_sink) {
	this->Subscribe(_p_sink);
	return *this;
}

CHandler&  CHandler::operator >> (IMenuEventSink* _p_sink) {
	this->Unsubscribe(_p_sink);
	return *this;
}