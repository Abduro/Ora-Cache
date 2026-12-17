/*
	Created by Tech_dog (ebontrop@gmail.com) on 17-Dec-2026 at 08:25:17.044, UTC+4, Batumi, Thursday;
	This is data synchronization project main view interface implementation file.
*/
#include "data.sync.view.h"

using namespace ::data::sync::app;

#pragma region cls::CPages{}

static _pc_sz p_titles[] = {_T("Tasks"), _T("Settings")};

CPages:: CPages (void) { this->m_error >>__CLASS__<<__METHOD__<<__e_not_inited; }
CPages::~CPages (void) {}

err_code CPages::At_1st(void) {
	this->m_error <<__METHOD__<<__s_ok;

	CTabbed& tabbed = this->Get(); tabbed;
#if defined(_test_case_lvl) && (_test_case_lvl >= 0)

	using TSide = ex_ui::controls::layout::CMargins_of_rect::CSides::_part;

	for (uint16_t i_ = 0; i_ < cfg::u_page_count && i_ < _countof(p_titles); i_++) {
		this->m_error << tabbed.Tabs().Append(p_titles[i_]); if (this->Error()) { break; }
		tabbed.Tabs().Tab(i_).Page().Borders().Weight(cfg::u_border_thick);
	}
	tabbed.Layout().Ribbon().Tabs().Active().Borders().Weight(cfg::u_border_thick);
#endif
	return this->Error();
}

TError&  CPages::Error (void) const { return this->m_error; }
const
CTabbed& CPages::Get (void) const { return this->m_tabs; }
CTabbed& CPages::Get (void)       { return this->m_tabs; }

bool CPages::Is_valid(void) const {
	this->m_error <<__METHOD__<<__s_ok;

	const CTabbed& tabbed = this->Get();
	const int16_t n_pages = static_cast<int16_t>(tabbed.Tabs().Count());

	if (0 == n_pages)
		return false == (this->m_error << __e_not_inited = _T("The tabbed control has no pages;")).Is();

	for (int16_t i_ = 0; i_ < n_pages && i_ < _countof(p_titles); i_++) {
		if (tabbed.Tabs().Tab(i_).Page().Is_valid() == false) {
			this->m_error << __e_hwnd = TString().Format(_T("The tab '%s' has invalid page window;"), p_titles[i_]); break;
		}
	}
	return false == this->Error();
}

err_code CPages::OnCreate (void) {
	this->m_error <<__METHOD__<<__s_ok;

	if (this->Get().Is_valid())
		return this->m_error = (err_code) TErrCodes::eObject::eExists;

	if (!shared::Get_View().Parent())
		return this->m_error = __e_hwnd;

	CTabbed& tabbed = this->Get();
	if (__failed(tabbed.Create(shared::Get_View().Parent(), 0xB)))
		return this->m_error = tabbed.Error();

	return this->Error();
}

err_code CPages::OnDestroy(void) {
	this->m_error <<__METHOD__<<__s_ok;
	CTabbed& tabbed = this->Get();

	if (__failed(tabbed.Destroy()))
		this->m_error = tabbed.Error();

	return this->Error();
}

#pragma endregion
#pragma region cls::CView{}

CView:: CView (void) { this->m_error >>__CLASS__<<__METHOD__<<__s_ok; }
CView::~CView (void) { }

err_code CView::IEvtMenu_OnPopup (const HMENU _h_menu, const uint32_t _n_index, const bool _b_wnd_menu) {
	_h_menu; _n_index; _b_wnd_menu;
	return __s_ok;
}

err_code CView::IEvtMenu_OnSelect (const uint32_t _cmd_id, const uint32_t _flags) {
	_cmd_id; _flags;
	__trace_info_3(_T("_cmd_id = %u; _flags = %s;"), _cmd_id, (_pc_sz) IMenuEvtSink::Flags_to_str(_flags));
	return __s_ok;
}

err_code CView::IEvtMenu_OnSelect (const uint32_t _submenu_ndx, const uint32_t _flags, void* const _menu_handle) {
	_submenu_ndx; _flags; _menu_handle;
	return __s_ok;
}

TError&  CView::Error (void) const { return this->m_error; }

err_code CView::OnActivate (const bool _yes_or_no) {
	_yes_or_no;
	this->m_error <<__METHOD__<<__s_ok;

	switch (this->Pages().Get().Tabs().Active()) {
	case 0: {
	} break;
	default:;
	}

	return this->Error();
}

err_code CView::OnCreate (void) {
	this->m_error <<__METHOD__<<__s_ok;

	this->Pages().Get().Layout().Padding().Set(1, 1, -1, -1); // sets padding values for positioning of page window;
	
	this->m_error << this->Pages().At_1st();   if (this->Error()) return this->Error();
	this->m_error << this->Pages().OnCreate(); if (this->Error()) return this->Error();

	const
	CTabPage& page_1 = this->Pages().Get().Tabs().Tab(0).Page(); page_1;

	return this->Error();
}

err_code CView::OnDestroy (void) {
	err_code n_result = __s_ok;
	n_result = this->Pages().OnDestroy();
	return n_result;
}

err_code CView::OnDraw (const HDC _h_dc, const rect_t& _drw_area) {
	_h_dc; _drw_area;
	err_code n_result = __s_ok;
	n_result = this->Pages().Get().Refresh();
	return n_result;
}
const
CWindow&  CView::Parent (void) const { return this->m_parent; }
CWindow&  CView::Parent (void)       { return this->m_parent; }
const
CPages&   CView::Pages  (void) const { return this->m_pages; }
CPages&   CView::Pages  (void)       { return this->m_pages; }

CView& CView::operator <<(const HWND _h_app_wnd) { this->m_parent = _h_app_wnd;  return *this; }

#pragma endregion

namespace shared {
	TView&  Get_View (void) {
		static TView main_view;
		return main_view;
	}
}