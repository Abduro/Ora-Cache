#ifndef _TEST_GUI_MRU_H_INCLUDED
#define _TEST_GUI_MRU_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 24-Nov-2026 at 10:37:27.155, UTC+4, Batumi, Tuesday;
	This is virtual camera test application MRU class interface declaration file;
*/
#include "test.mru.stg.h"
#include "test.mru.time.h"

namespace test { namespace gui { namespace MRU {

	using namespace ::test::app::storage;

	/* this class works with URLs in the following format: file:///{the path to an HTML file, expected using slashes instead of back ones}.html;*/
	class CMruItem {
	public:
		CMruItem (void); CMruItem (const CMruItem&); CMruItem (CMruItem&&); ~CMruItem (void) = default;
		CMruItem (const MRU_data&);

		TError&   Error (void) const;
		bool   Is_valid (void) const;      // checks the timestamp and existace of HTML file path specified;

		_pc_sz    Path (void) const;       // returns the currently set a path to HTML file; the path spec is in 'file:///...' because it is web browser requirement;
		err_code  Path (_pc_sz _file_url); // checks input path for existance; the input argument value is expected to be in the following format: 'file:///...';
		static
		bool Is_path_exist (_pc_sz _file_url, CError&);   // checks existence of the HTML file path;
		bool Is_path_exist (void) const;                  // checks existence of the HTML file path;
		bool Is_path_equal (_pc_sz _file_url) const;

		const
		CTimestamp& Timestamp (void) const;
		CTimestamp& Timestamp (void) ;

		CMruItem& operator = (const CMruItem&); CMruItem& operator = (CMruItem&&);
		CMruItem& operator <<(_pc_sz _file_url);
		CMruItem& operator <<(const CTimestamp&);

		bool operator == (_pc_sz _p_path) const; // case-insensitive comparison of the input path with the path of this object; doesn't be called :(

		operator MRU_data (void) const;
		err_code operator <<(const MRU_data&);   // sets the path and timestamp values;

	private:
		mutable
		CError     m_error;
		CString    m_path;
		CTimestamp m_stamp;
	};

	typedef ::std::map<qword_t, CMruItem, ::std::greater<qword_t>> TMruItems; // the key is a timestamp value, the map value is CMruItem (contains HTML path from the registry);

	// this class does not manage the 'Recent' submenu handle, it is just a wrapper of how to deal with menu items;
	class CMnuRecent {
	public:
		CMnuRecent (void); CMnuRecent (const CMnuRecent&) = delete; CMnuRecent (CMnuRecent&&) = delete; ~CMnuRecent (void) = default;

		err_code Append(const uint32_t _cmd_id, _pc_sz _p_text); // appends new menu item to recent submenu;
		err_code Clear (void);              // deletes all items from the submenu and inserts default disabled menu item 'No items';
		uint32_t Count (void) const;        // returns how many items are contaimed in recent submenu;
		TError&  Error (void) const;
		bool  Is_valid (void) const;        // checks cached submenu handle; error object is set in case of failure;

		// if recent menu handle is already cached, this method replaces it by new one or the same, a caller should check a validity of this object before applying a new menu handle;
		err_code Set (const HMENU _h_menu); // finds the submenu 'Recent' and caches its handle;

	private:
		CMnuRecent& operator = (const CMnuRecent&) = delete; CMnuRecent& operator = (CMnuRecent&&) = delete;
		mutable
		CError m_error;
		HMENU  m_recent; // cached 'Recent' submenu handle;
	};

	class CMruList {
	public:
		using CMruStg = CMruStorage;
		CMruList (void); CMruList (const CMruList&) = delete; CMruList (CMruList&&) = delete; ~CMruList (void);

		err_code AddUrl (_pc_sz _p_html_path); // adds new recent item by input html file path; this action occurs on 'Load HTML...' menu item command;
		err_code ApplyTo (HMENU const);        // updates MRU 'Recent' submenu by using its descriptor/handle;  

		TError&  Error (void) const;

		CMruItem*
		const    Get_item (const dword_t _cmd_id) const; // finds an item by given command identifier, if not found nullptr is returned and error is set;
		_pc_sz   Get_path (const dword_t _cmd_id) const; // gets HTML file path by menu item identifier; it is supposed to make it to be the most recent;
		const
		TMruItems& Items (void) const;
		TMruItems& Items (void) ;

		err_code Load (void);
		err_code Save (void);
		const
		CMnuRecent& Menu (void) const;
		CMnuRecent& Menu (void) ;

		CMruItem*
		const OnSelect (const uint32_t _submenu_ndx, const uint32_t _flags, void* const _menu_handle); // returns a pointer menu item on select event;

		err_code Remove (_pc_sz _p_html_path);
		err_code Update (const qword_t _prev_time); // finds an item by given timestamp and updates it to the last timestamp;
		const
		CMruStorage& Storage (void) const; const CMruStg& Stg (void) const;
		CMruStorage& Storage (void) ;            CMruStg& Stg (void)      ;

	private:
		CMruList& operator = (const CMruList&) = delete; CMruList& operator = (CMruList&&) = delete;
		mutable
		CError     m_error;
		TMruItems  m_items;
		CMruStg    m_storage;
		CMnuRecent m_recent;   // cached 'Recent' submenu handle wrapper;
	};

}}}
#endif/*_TEST_GUI_MRU_H_INCLUDED*/