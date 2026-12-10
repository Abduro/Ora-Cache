/*
	Created by Tech_dog (ebontrop@gmail.com) on 29-Aug-2026 at 23:23:51.103, UTC+4, Batumi, Saturday;
	This is virtual camera test desktop app main window view interface implementation file;
*/
#include "test.gui.view.h"
#include "test.gui.res.h"
#include "test.gui.reg.h"

using namespace ::test::app;
using CMruList = test::gui::MRU::CMruList;

#pragma region cls::CPages{}

CPages:: CPages (void) { this->m_error >>__CLASS__<<__METHOD__<<__e_not_inited; }
CPages::~CPages (void) {}

err_code CPages::At_1st(void) {
	this->m_error <<__METHOD__<<__s_ok;

	CTabbed& tabbed = this->Get(); tabbed;
#if defined(_test_case_lvl) && (_test_case_lvl >= 0)

	using TSide = ex_ui::controls::layout::CMargins_of_rect::CSides::_part;

//	tabbed.Layout().Ribbon().LocatedOn(TSide::e_left);
//	tabbed.Layout().Ribbon().Tabs().Align().Horz().Value() = THorzAlign::eLeft;

	for (uint16_t i_ = 0; i_ < cfg::u_page_count; i_++) {
		this->m_error << tabbed.Tabs().Append(TString().Format(_T("Test #%u"), (i_ + 1))); if (this->Error()) { break; }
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
		return false == (this->m_error << __e_not_inited = _T("The tabbed control has no pages")).Is();

	for (int16_t i_ = 0; i_ < n_pages; i_++) {
		if (tabbed.Tabs().Tab(i_).Page().Is_valid() == false) {
			this->m_error << __e_hwnd = TString().Format(_T("The tab#%d has invalid page window"), i_); break;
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

CView:: CView (void) { this->m_error >>__CLASS__<<__METHOD__<<__s_ok; ::Set_view_evt_handler(this); }
CView::~CView (void) { ::Set_view_evt_handler(nullptr); }

err_code CView::IEvtMenu_OnPopup (const HMENU _h_menu, const uint32_t _n_index, const bool _b_wnd_menu) {
	_h_menu; _n_index; _b_wnd_menu;
	this->MruList().ApplyTo(this->Shortcut());
	return __s_ok;
}

err_code CView::IEvtMenu_OnSelect (const uint32_t _cmd_id, const uint32_t _flags) {
	_cmd_id; _flags;
	__trace_info_3(_T("_cmd_id = %u; _flags = %s;"), _cmd_id, (_pc_sz) IMenuEvtSink::Flags_to_str(_flags));
	return __s_ok;
}

err_code CView::IEvtMenu_OnSelect (const uint32_t _submenu_ndx, const uint32_t _flags, void* const _menu_handle) {
	_submenu_ndx; _flags; _menu_handle;
	using CMruItem = ::test::gui::MRU::CMruItem;

	CMruItem* p_mru_item = this->MruList().OnSelect(_submenu_ndx, _flags, _menu_handle);
	if (p_mru_item == nullptr) {
		if (this->MruList().Error()) this->m_error = this->MruList().Error();
	}

	return __s_ok;
}

err_code CView::IViewEvt_OnMessage (const MSG& _msg) {
	_msg;
	this->m_error <<__METHOD__<<__s_ok;
	if (false == this->Shortcut().Is_valid())
		return this->Error(); // no returning error code this time;
	if (_msg.message == WM_INITMENU) {
		bool b_break = false;
		b_break = !b_break;
	}
	if (_msg.message == WM_RBUTTONUP) {

		using CCmd = ::test::app::storage::CCommand;
		using CMruItem = ::test::gui::MRU::CMruItem;
		using MRU_data = ::test::app::storage::MRU_data;

		const uint32_t u_cmd = this->Shortcut().Track(this->Parent(), _msg.pt);
		switch (u_cmd) {
			case IDC_VIEW_LOAD_HTML: {
				using
				CLocator = ex_ui::web::IE::urls::CLocator;
				CLocator locator;

				this->m_error << locator.Get_file(this->Parent());
				if (this->Error())
					this->m_error = locator.Error();
				else if (locator.Error() == __s_false) // a file is not chosen;
					return this->m_error;

				const uint32_t u_act_tab = this->Pages().Get().Tabs().Active();
				if (0 == u_act_tab) {
					this->m_error << this->m_view_1.Open(locator.URL());

					if (this->m_error) this->m_error = this->m_view_1.Error();
					else {
						CCmd cmd;
						if (__failed(cmd << u_cmd << locator.URL()))
							this->m_error = cmd.Error(); // HTML file open is successful and perhaps a overwriting the error is not necessary;
						else {
							this->m_error << this->MruList().AddUrl(locator.URL());
							if (false == this->Error())
								this->m_error << this->MruList().ApplyTo(this->Shortcut());
						}
					}
				}
			} break;
			case IDC_VIEW_REFRESH: {
				if (this->Pages().Get().Tabs().Active() == 0) {
					this->m_error << this->m_view_1.Refresh();
					if (this->m_error)
						this->m_error = this->m_view_1.Error();
				}
			} break;
			case IDC_VIEW_RECENT_FILE0: case IDC_VIEW_RECENT_FILE1: case IDC_VIEW_RECENT_FILE2: case IDC_VIEW_RECENT_FILE3: case IDC_VIEW_RECENT_FILE4:
			case IDC_VIEW_RECENT_FILE5: case IDC_VIEW_RECENT_FILE6: case IDC_VIEW_RECENT_FILE7: case IDC_VIEW_RECENT_FILE8: case IDC_VIEW_RECENT_FILE9: {
				
				const CMruItem* p_item = this->MruList().Get_item(u_cmd);
				if (p_item == nullptr)
					return this->m_error = this->MruList().Error();
				
				const uint32_t u_act_tab = this->Pages().Get().Tabs().Active();
				if (0 == u_act_tab) {
					using CUrl = ex_ui::web::IE::urls::CUrl; const MRU_data mru_data = *p_item; p_item = nullptr;
					if (false){}
					else if (__failed(this->m_view_1.Open(CUrl().Set_by_html(mru_data.cs_path)))) return this->m_error = this->m_view_1.Error();
					else if (__failed(this->MruList().Update(mru_data.tm_stamp))) return this->m_error = this->MruList().Error();
				}
			} break;
			case IDC_VIEW_RECENT_CLEAR: {
				if (__failed(this->MruList().Clear()))
					this->m_error = this->MruList().Error();
			} break;
			default:;
		}
	}
	return this->Error();
}

TError&  CView::Error (void) const { return this->m_error; }
const
CMruList& CView::MruList (void) const { return this->m_mru_list; }
CMruList& CView::MruList (void)       { return this->m_mru_list; }

err_code CView::OnActivate (const bool _yes_or_no) {
	_yes_or_no;
	this->m_error <<__METHOD__<<__s_ok;

	switch (this->Pages().Get().Tabs().Active()) {
	case 0: {
		this->m_error << this->m_view_1.Activate(_yes_or_no);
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
	CTabPage& page_1 = this->Pages().Get().Tabs().Tab(0).Page();

	this->m_error << this->m_view_1.Create(page_1.Handle(), page_1.Layout().Rect());
	if (this->Error() == false) {

		this->MruList().Load(); // no error code is considered this time; 

		using CCmd = ::test::app::storage::CCommand;
		CCmd cmd(IDC_VIEW_LOAD_HTML);
		CString cs_path = cmd.Get();
		if (cs_path.IsEmpty() == false) {
			this->m_error << this->m_view_1.Open((_pc_sz) cs_path);
		}
		else {
			this->m_error << this->m_view_1.Open(_T("res://%s/test.1.fov.html"));
		}
		if (this->m_error)
			this->m_error = this->m_view_1.Error();
#if (0) // this code block was intended to force IWebBrowser2 control host window to subscribe to browser events, but it didn't fix the error;
		else {
			rect_t rect = {0};
			this->Parent().GetWindowRect(&rect);
			this->Parent().SetWindowPos(0, &rect, SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE | SWP_FRAMECHANGED);
			this->Parent().Invalidate(true);
			this->Parent().UpdateWindow();
		}
#endif
		this->Shortcut() << IDR_VIEW_CTX_MENU;
		if (this->Shortcut().Is_valid())
			this->m_error << this->MruList().ApplyTo(this->Shortcut());
	}

	return this->Error();
}

err_code CView::OnDestroy (void) {

	err_code n_result = __s_ok;
	n_result = this->m_view_1.Destroy();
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
const
CShortcut& CView::Shortcut (void) const { return this->m_shortcut; }
CShortcut& CView::Shortcut (void)       { return this->m_shortcut; }

CView& CView::operator <<(const HWND _h_app_wnd) { this->m_parent = _h_app_wnd;  return *this; }

#pragma endregion

namespace shared {
	TView&  Get_View (void) {
		static TView main_view;
		return main_view;
	}
}