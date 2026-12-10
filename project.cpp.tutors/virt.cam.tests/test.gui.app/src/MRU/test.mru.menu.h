#ifndef _TEST_MRU_MENU_H_INCLUDED
#define _TEST_MRU_MENU_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 10-Dec-2026 at 08:22:40.046, UTC+4, Batumi, Thursday;
	This is virtual camera test app MRU menu 'Recent' interface declaration file;
*/
#include "test.gui.defs.h"
namespace test { namespace gui { namespace MRU { using namespace ::test::app;
	// this class does not manage the 'Recent' submenu handle, it is just a wrapper of how to deal with menu items;
	class CMnuRecent {
	public:
		static constexpr dword_t err_menu_item_not_found = ERROR_MENU_ITEM_NOT_FOUND;
		CMnuRecent (void); CMnuRecent (const CMnuRecent&) = delete; CMnuRecent (CMnuRecent&&) = delete; ~CMnuRecent (void) = default;

		err_code Append (const uint32_t _cmd_id, _pc_sz _p_text); // appends new menu item to recent submenu at the last position;
		err_code Clear (const bool _b_add_none = true);           // deletes all items from the submenu and inserts default disabled menu item 'No items';
		uint32_t Count (void) const;        // returns how many items are contaimed in recent submenu;

		TError&  Error (void) const;

		HMENU    Handle(void) const;        // returns the handle of 'Recent' submenu;
		bool  Is_valid (void) const;        // checks cached submenu handle; error object is set in case of failure;

		uint32_t OnSelect (const uint32_t _ndx_or_Id, const uint32_t _flags, void* const _menu_handle) const; // returns a menu item command identifier on select menu item event;

		// if recent menu handle is already cached, this method replaces it by new one or the same, a caller should check a validity of this object before applying a new menu handle;
		err_code Set (const HMENU _h_menu); // finds the submenu 'Recent' and caches its handle;

		operator HMENU (void) const;        // returns the handle of 'Recent' submenu;

	private:
		CMnuRecent& operator = (const CMnuRecent&) = delete; CMnuRecent& operator = (CMnuRecent&&) = delete;
		mutable
		CError m_error;
		HMENU  m_recent; // cached 'Recent' submenu handle;
	};
}}}

#endif/*_TEST_MRU_MENU_H_INCLUDED*/