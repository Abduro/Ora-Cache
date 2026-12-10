/*
	Created by Tech_dog (ebontrop@gmail.com) on 10-Dec-2026 at 08:24:06.393, UTC+4, Batumi, Thursday;
	This is virtual camera test app MRU menu 'Recent' interface implementation file;
*/
#include "test.mru.menu.h"
#include "test.gui.res.h"

using namespace ::test::gui::MRU;

namespace test { namespace gui { namespace MRU { namespace _impl {
	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/ns-winuser-menuiteminfoW ;
	class CItemInfo : public MENUITEMINFO { typedef MENUITEMINFO TBase;
	public:
		CItemInfo (const bool _b_disabled = true) : TBase{0}{ TBase::cbSize = sizeof(TBase); this->Init_props(_b_disabled); }
		CItemInfo (const CItemInfo&) = delete; CItemInfo (CItemInfo&&) = delete; ~CItemInfo (void) = default;

		const
		uint32_t& Cmd_Id (void) const { return TBase::wID; }
		uint32_t& Cmd_Id (void)       { return TBase::wID; }

		void Init_props (const bool _b_disabled) {
			TBase::fMask  = MIIM_STRING | MIIM_STATE | MIIM_ID | MIIM_FTYPE;
			TBase::fType  = MFT_STRING;
			this->Enable(false == _b_disabled);
		}

		void Enable (const bool _yes_or_no) {
			TBase::fState = _yes_or_no ? MFS_ENABLED : MFS_DISABLED;
		}

		void Text (_pc_sz _p_text) { TBase::dwTypeData = const_cast<t_char*>(_p_text); }

		CItemInfo& operator <<(const bool _b_enabled) { this->Enable(_b_enabled); return *this; }
		CItemInfo& operator <<(const uint32_t _cmd_id) { this->Cmd_Id() = _cmd_id; return *this; }
		CItemInfo& operator <<(_pc_sz _p_text) { this->Text(_p_text); return *this; }

		operator TBase* (void) const { return (TBase*)this; }
	private:
		CItemInfo& operator = (const CItemInfo&) = delete; CItemInfo& operator = (CItemInfo&&) = delete;
	};

	uint32_t Is_Cmd_Id (const uint32_t _ndx) {
		return (IDC_VIEW_RECENT_NONE <= _ndx && _ndx <= IDC_VIEW_RECENT_FILE9) ? _ndx : 0;
	}

}}}} using namespace ::test::gui::MRU::_impl;

#pragma region cls::CMnuRecent{}

CMnuRecent::CMnuRecent (void) { this->m_error >>__CLASS__<<__METHOD__<<__s_ok; }

err_code CMnuRecent::Append (const uint32_t _cmd_id, _pc_sz _p_text) {
	_cmd_id; _p_text;
	this->m_error <<__METHOD__<<__s_ok;
	if (this->Is_valid() == false) // if there is no cached submenu handle or it is invalid, the error object is already set;
		return this->Error();

	if (0 == _cmd_id) { // an appending a separator is requested;
		// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-appendmenuW ;
		if (false == !!::AppendMenu(this->m_recent, MF_SEPARATOR, 0, 0))
			this->m_error.Last();
	}
	else {
		CItemInfo itm_info(/*_b_disabled = */false); itm_info << _cmd_id << _p_text;
		// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-insertmenuitemW ;
		if (false == !!::InsertMenuItem(this->m_recent, this->Count(), true, &itm_info)) // inserts new item at last position, it is assumed MRU list 'knows' items' order itself;
			this->m_error.Last();
	}
	return this->Error();
}

err_code CMnuRecent::Clear (const bool _b_add_non) {
	this->m_error <<__METHOD__<<__s_ok;

	while (true == !!this->Count()) {
		// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-deletemenu ;
		if (false == !!::DeleteMenu(this->m_recent, 0, MF_BYPOSITION)) this->m_error.Last();
	}
	if (_b_add_non) {
		// inserts the default menu item;
		CItemInfo itm_info; itm_info << false << _T("No Recent Files");
		// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-insertmenuitemW ;
		if (false == !!::InsertMenuItem(this->m_recent, 0, true, &itm_info))
			this->m_error.Last();
	}
	return this->Error();
}

uint32_t CMnuRecent::Count (void) const {
	if (this->Is_valid() == false)
		return 0;
	else
		return static_cast<uint32_t>(::GetMenuItemCount(this->m_recent));
}

TError&  CMnuRecent::Error (void) const { return this->m_error; }

HMENU   CMnuRecent::Handle (void) const { return this->m_recent; }

bool  CMnuRecent::Is_valid (void) const {
	this->m_error <<__METHOD__<<__s_ok;
	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-ismenu ;
	if (false){}
	else if (this->m_recent == nullptr) this->m_error <<__e_inv_arg = _T("'Recent' submenu handle is not set;");
	else if (false == !!::IsMenu(this->m_recent)) this->m_error <<__e_inv_arg = _T("'Recent' submenu handle is invalid");
	return false == this->Error();
}

uint32_t CMnuRecent::OnSelect (const uint32_t _ndx_or_Id, const uint32_t _flags, void* const _menu_handle) const {
	this->m_error <<__METHOD__<<__s_ok;
	if (_menu_handle == nullptr || IMenuEvtSink::n_no_selected == _flags) {
		this->m_error <<__e_inv_arg = _T("Input menu handle is invalid or the menu is closed;");
		return 0;
	}
#if (0)
	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getsubmenu ;
	HMENU h_resent = ::GetSubMenu(reinterpret_cast<HMENU>(_menu_handle), _ndx_or_Id); // this function returns NULL and does not set last error code;
#elif (true == false)
	CItemInfo mnu_info(/*_b_disabled = */false);
	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getmenuiteminfoW ;
	if (false) {}
	else if (::GetMenuItemInfo((HMENU)_menu_handle, _ndx_or_Id, true, &mnu_info)) return mnu_info.Cmd_Id(); // step #1: checks the input menu handle first;
	else if (::GetMenuItemInfo(this->Handle(), _ndx_or_Id, true, &mnu_info)) return mnu_info.Cmd_Id();      // step #2: checks the recent menu handle;
	else this->m_error.Last();
#else
	return Is_Cmd_Id(_ndx_or_Id);
#endif
}

err_code CMnuRecent::Set (const HMENU _h_menu) {
	this->m_error <<__METHOD__<<__s_ok;

	MENUITEMINFO mnu_info = { sizeof(mnu_info) };
	mnu_info.fMask = MIIM_SUBMENU;
	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getmenuiteminfoW ;
	if (false == !!::GetMenuItemInfo(_h_menu, IDC_VIEW_RECENT_POPUP, false, &mnu_info) || nullptr == mnu_info.hSubMenu)
		return this->m_error.Last();

	this->m_recent = mnu_info.hSubMenu;

	return this->Error();
}

CMnuRecent::operator HMENU (void) const { return this->Handle(); }

#pragma endregion