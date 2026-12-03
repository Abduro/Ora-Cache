/*
	Created by Tech_dog (ebontrop@gmail.com) on 24-Nov-2026 at 10:38:59.675, UTC+4, Batumi, Tuesday;
	This is virtual camera test application MRU class interface implementation file;
*/
#include "test.gui.mru.h"
#include "test.gui.res.h"

using namespace ::test::app::storage;

namespace test { namespace app { namespace storage { namespace _impl {

	class CPath_Splitter {
	public:
		enum class buff_sizes : dword_t { e_drv = _MAX_DRIVE, e_dir = _MAX_DIR, e_file = _MAX_FNAME, e_ext = _MAX_EXT };
		enum e_comp : dword_t { e_drv, e_dir, e_file, e_ext };

		CPath_Splitter (void) { this->m_error >>__CLASS__<<__METHOD__<<__s_ok; this->Prealloc(); }
		CPath_Splitter (const CString& _cs_path) : CPath_Splitter() { *this << _cs_path; }
		CPath_Splitter (const CPath_Splitter&) = delete; CPath_Splitter (CPath_Splitter&&) = delete; ~CPath_Splitter (void) = default;

		const CString& Dir (void) const { return this->Get_comp(e_comp::e_dir); }
		const CString& Drv (void) const { return this->Get_comp(e_comp::e_drv); }

		err_code Do_it (const CString& _cs_path) {
			_cs_path;
			this->m_error <<__METHOD__<<__s_ok;
			if (_cs_path.IsEmpty())
				return this->m_error <<__e_inv_arg = _T("Input path is empty");
			if (false == this->Is_alloc())
				return this->Error();

			// https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/splitpath-s-wsplitpath-s ;
			const
			errno_t e_result = ::_tsplitpath_s((_pc_sz)_cs_path,
				this->m_comp[e_comp::e_drv ].GetBuffer(), (int)buff_sizes::e_drv,
				this->m_comp[e_comp::e_dir ].GetBuffer(), (int)buff_sizes::e_dir,
				this->m_comp[e_comp::e_file].GetBuffer(), (int)buff_sizes::e_file,
				this->m_comp[e_comp::e_ext ].GetBuffer(), (int)buff_sizes::e_ext
			);
			if (e_result)
				return this->m_error <<__e_inv_arg = _T("One of the input args is invalid");
			else {
				this->m_comp[e_comp::e_drv ].ReleaseBuffer();
				this->m_comp[e_comp::e_dir ].ReleaseBuffer();
				this->m_comp[e_comp::e_file].ReleaseBuffer();
				this->m_comp[e_comp::e_ext ].ReleaseBuffer();
			}

			return this->Error();
		}

		const CString& File (void) const { return this->Get_comp(e_comp::e_file); }
		const CString& Ext (void) const { return this->Get_comp(e_comp::e_ext); }

		TError& Error (void) const { return this->m_error; }
		const
		CString& Get_comp (const e_comp _ndx) const {
			switch (_ndx) {
				case e_comp::e_drv: case e_comp::e_dir: case e_comp::e_file: case e_comp::e_ext: return this->m_comp[_ndx]; break;
			};
			static CString cs_inv;
			return cs_inv;
		}

		bool Is_alloc (void) {
			return (this->m_comp[e_comp::e_drv ].GetBuffer() != nullptr? true : !(this->m_error <<__e_no_memory = _T("'Dir' comp is not alloc"))) &&
			       (this->m_comp[e_comp::e_dir ].GetBuffer() != nullptr? true : !(this->m_error <<__e_no_memory = _T("'Drv' comp is not alloc"))) &&
			       (this->m_comp[e_comp::e_file].GetBuffer() != nullptr? true : !(this->m_error <<__e_no_memory = _T("'File' comp is not alloc"))) &&
			       (this->m_comp[e_comp::e_ext ].GetBuffer() != nullptr? true : !(this->m_error <<__e_no_memory = _T("'Ext' comp is not alloc")));
		}

		CPath_Splitter& operator <<(const CString& _cs_path) { this->Do_it(_cs_path); return *this; }
	private:
		err_code Prealloc (void) { // this function is called only in the default constructor;
			this->m_error <<__METHOD__<<__s_ok;
			try {
				this->m_comp[e_comp::e_dir].GetBuffer((int)buff_sizes::e_dir);   this->m_comp[e_comp::e_dir].ReleaseBuffer();
				this->m_comp[e_comp::e_drv].GetBuffer((int)buff_sizes::e_drv);   this->m_comp[e_comp::e_drv].ReleaseBuffer();
				this->m_comp[e_comp::e_ext].GetBuffer((int)buff_sizes::e_ext);   this->m_comp[e_comp::e_ext].ReleaseBuffer();
				this->m_comp[e_comp::e_file].GetBuffer((int)buff_sizes::e_file); this->m_comp[e_comp::e_file].ReleaseBuffer();
			} catch (const ATL::CAtlException&) {
				this->m_error <<__e_no_memory = _T("No memory is for path components");
			}
			return this->Error();
		}
		CPath_Splitter& operator = (const CPath_Splitter&) = delete; CPath_Splitter& operator = (CPath_Splitter&&) = delete;
		mutable
		CError m_error;
		CString m_comp[e_comp::e_ext + 1]; // https://github.com/abbrcode/abbreviations-in-code#c ;
	};

	class CMruList_Helper {
	static constexpr _pc_sz p_err_url_empty = _T("Input URL is empty");
	static constexpr dword_t u_max_chars = 60;   // this is the desired length of the menu item label;
	static constexpr dword_t u_char_limit = 255; // this is the maximum length of the menu item label;
	public:
		 CMruList_Helper (void) { this->m_error >>__CLASS__<<__METHOD__<<__s_ok; }
		 CMruList_Helper (const CMruList_Helper&) = delete; CMruList_Helper (CMruList_Helper&&) = delete;
		~CMruList_Helper (void) = default;

		CString Custom_label (const CString& _url) {
			_url;
			this->m_error <<__METHOD__<<__s_ok;
			if (_url.IsEmpty()) { this->m_error <<__e_inv_arg = p_err_url_empty; return CString(_T("")); }
			if (_url.GetLength() <= u_max_chars)
				return _url;
			CString cs_url = _url;
			cs_url.Replace(_T("&"), _T("&&"));
			cs_url.Delete(0, CString(_T("file:///")).GetLength()); // PathCchStripToRoot() does not recognize this URL prefix;

			// (1) gets a root of the path from input URL; 
			CString cs_root = cs_url;
			// https://learn.microsoft.com/en-us/windows/win32/api/pathcch/nf-pathcch-pathcchstriptoroot ;
			this->m_error << ::PathCchStripToRoot(cs_root.GetBuffer(u_max_chars), u_max_chars);
			if (this->Error())
				return CString(_T(""));

			cs_root.ReleaseBuffer();
			cs_root += _T('/');
			cs_url   = cs_url.Mid(cs_root.GetLength()); // cust of the root from the URL path;

			// gets a file name;
			CString cs_file;
			const int n_file_slash = cs_url.ReverseFind(_T('/'));
			if (-1 == n_file_slash || (cs_url.GetLength() - n_file_slash) <= cs_root.GetLength()) {// it is impossible to have slash position inside root marker (logical drive);
				return cs_root + cs_url; // the file is directly in the root, no folders;
			}
			cs_file = cs_url.Right(cs_url.GetLength() - n_file_slash - 1);
			cs_url  = cs_url.Left (n_file_slash); // the slash between parent directory name and file name must be removed, otherwise reverse find will give incorrect position;
			// gets the directory name which the file resides in;
			CString cs_dir = cs_url.Left(n_file_slash); // this excludes the file name from the URL path, and only the directory tree should remain;
			const int n_dir_slash = cs_dir.ReverseFind(_T('/'));
			if (-1 != n_dir_slash){ cs_dir = cs_dir.Mid(n_dir_slash); cs_dir += _T('/'); } // the parent directory of the file is important only;

			// https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/splitpath-s-wsplitpath-s ;
			return cs_root + CString(_T("...")) + cs_dir + cs_file;
		}

		TError& Error (void) const { return this->m_error; }
		static
		CString Index_to_str (const uint32_t _u_ndx) { // 1-based index value is expected;
			_u_ndx;
			CString strPrefix;
			if (_u_ndx >= 1 && _u_ndx <= 9) strPrefix.Format(_T("&%d "), _u_ndx);
			else if (_u_ndx == 10) strPrefix = _T("&0 ");
			else strPrefix.Format(_T("%d "), _u_ndx);
			return strPrefix;
		}

		static
		bool Is_file_url (const CString& _cs_path) {
			_cs_path;
			static _pc_sz p_url_pfx = _T("file:///");
			if (_cs_path.IsEmpty() || _cs_path.GetLength() < ::_tcslen(p_url_pfx) * 2)
				return false;
			return p_url_pfx == _cs_path.Left(static_cast<int>(::_tcslen(p_url_pfx)));
		}
		// this function consumes URLs to local HTML files, e.g. file:///{path to local HTML file}/{file_name}.html;
		CString Local_to_label (const CString& _url, const uint32_t _u_ndx) {
			_url; _u_ndx;
			this->m_error <<__METHOD__<<__s_ok;
			if (_url.IsEmpty()) { this->m_error <<__e_inv_arg = p_err_url_empty; return CString(""); }

			CString cs_pfx = CMruList_Helper::Index_to_str(_u_ndx);
			// reversing a budget for the prefix;
			int32_t u_budget = u_max_chars - cs_pfx.GetLength();
			if (0 >= u_budget)
				return cs_pfx.Left(u_max_chars);
			// escaping '&' ampersands in path before measuring so '&&' never overflows u_char_limit or gets sliced in half during truncation;
			auto fn_escape_ampersands = [](CString str) -> CString { str.Replace(_T("&"), _T("&&")); return str; };

			// helper to safely trim a string from the left without splitting a '&&' pair;
			auto fn_trim_left = [](const CString& str, int nCount) -> CString {

				if (nCount <= 0) return _T("");
				if (nCount >= str.GetLength()) return str;

				CString cs_left = str.Left(nCount);
				if (cs_left[cs_left.GetLength() - 1] == _T('&'))
					cs_left.Delete(cs_left.GetLength() - 1);
				return cs_left;
			};

			// helper to safely trim a string from the right without splitting a '&&' pair;
			auto fn_trim_right = [](const CString& str, int nCount) -> CString {

				if (nCount <= 0) return _T("");
				if (nCount >= str.GetLength()) return str;

				CString cs_right = str.Right(nCount);
				if (cs_right[0] == _T('&'))
					cs_right.Delete(0);
				return cs_right;
			};

			// normalizes any forward slashes to standard Windows backslashes; removes 'file:///' URL protocol;
			CString cs_url = _url;
			cs_url.Trim();
			cs_url.Delete(0, CString(_T("file:///")).GetLength());
			cs_url.Replace(_T("/"), _T("\\"));

			// if the entire escaped path already fits, returns immediately;
			cs_url = fn_escape_ampersands(cs_url);
			if (cs_url.GetLength() < u_budget)
				return cs_pfx + cs_url;

			CPath_Splitter splitter(cs_url);

			if (splitter.Error()) {
				this->m_error = splitter.Error(); return CString();
			}
			CString cs_drv  = splitter.Drv(); // TString().Format(_T("%s\\"), (_pc_sz) splitter.Drv());
			CString cs_file = TString().Format(_T("%s%s"), (_pc_sz) splitter.File(), (_pc_sz) splitter.Ext()); fn_escape_ampersands(cs_file);
			CString cs_dir  = splitter.Dir();
			
			const int n_dir_len = cs_dir.GetLength(); n_dir_len;
			cs_dir.Trim(_T('\\'));

			CString cs_trail_dirs;
			static _pc_sz p_label_fmt_pat_2 = _T("%s\\...\\%s");
			static _pc_sz p_label_fmt_pat_3 = _T("%s\\...\\%s\\%s");
			static _pc_sz p_label_fmt_pat_4 = _T("%s%s\\...\\%s\\%s");

			// saves the immediate parent folder name in case we need to middle-truncate it later;
			const int n_immediate_pos = cs_dir.ReverseFind(_T('\\'));
			const bool b_has_parents = (n_immediate_pos != -1);
			CString cs_prn_folder = b_has_parents ? fn_escape_ampersands(cs_dir.Mid(n_immediate_pos + 1)) : fn_escape_ampersands(cs_dir);

			// greedily pack as many trailing parent folders as fit within u_budget;
			while (false == cs_dir.IsEmpty()) {
				int n_slash_pos = cs_dir.ReverseFind(_T('\\'));

				CString cs_raw  = (-1 != n_slash_pos ? cs_dir.Mid(n_slash_pos + 1) : cs_dir);
				CString cs_folders = cs_trail_dirs.IsEmpty() ? cs_raw : cs_raw + _T("\\") + cs_trail_dirs;
				CString cs_chain = TString().Format(p_label_fmt_pat_3, (_pc_sz) cs_drv, (_pc_sz) cs_folders, (_pc_sz) cs_file);

				if (cs_chain.GetLength() <= u_budget) {
					cs_trail_dirs = cs_folders;
					if (-1 == n_slash_pos)
						break; // processed the last remaining top-level folder;
					cs_dir.Truncate(n_slash_pos); // shrinks in-place; zero memory reallocation;
				}
				else break;
			}

			CString cs_label;

			if (false){}
			else if (false == cs_trail_dirs.IsEmpty()) cs_label = TString().Format(p_label_fmt_pat_4, (_pc_sz) cs_pfx, (_pc_sz) cs_drv, (_pc_sz) cs_trail_dirs, (_pc_sz) cs_file);
			else if (false == cs_prn_folder.IsEmpty()) { // ultra-long immediate parent folder: middle-truncate the parent folder name;
				CString cs_shell_pfx = b_has_parents ? (cs_drv + _T("\\...\\")) : (cs_drv + _T("\\"));
				CString cs_shell_sfx = _T("\\") + cs_file;
				const
				int n_folder_budget = u_budget - cs_shell_pfx.GetLength() - cs_shell_sfx.GetLength();
				if (n_folder_budget > 7) { // requires at least 7 chars for folder ("abc...z") so it's actually readable;
					const int n_avail_chars = n_folder_budget - 3;    // reserves 3 chars for "...";
					const int n_left_len   = (n_avail_chars + 1) / 2; // slightly favor the start (left-to-right reading);
					const int n_right_Len  =  n_avail_chars / 2;

					CString strShortFolder = fn_trim_left(cs_prn_folder, n_left_len)
					+ _T("...")
					+ fn_trim_right(cs_prn_folder, n_right_Len);

					cs_label = cs_pfx + cs_shell_pfx + strShortFolder + cs_shell_sfx; return cs_label;
				}
			}

			if (true == cs_label.IsEmpty()) { // extreme fallback (u_budget is tiny);
				cs_label = TString().Format(p_label_fmt_pat_2, (_pc_sz) cs_drv, (_pc_sz) cs_file); 
				if (cs_label.GetLength() <= u_budget)
				    cs_label = cs_pfx + cs_label;
			}
			else if (u_budget <= 3) cs_label = cs_pfx  + CString(_T('.'), u_budget);  // the last resort: truncating a filename;

			if (false) {
				cs_label = TString().Format(p_label_fmt_pat_2, (_pc_sz) cs_drv, (_pc_sz) cs_file);
				cs_label = fn_trim_left(cs_label, u_budget - 3) + _T("...");
			}
			return  cs_label;
		}

		CString Url_to_label (const CString& _url) {
			_url;
			this->m_error <<__METHOD__<<__s_ok;
			if (_url.IsEmpty()) { this->m_error <<__e_inv_arg = p_err_url_empty; return CString(""); }

			CString cs_label;
			// https://learn.microsoft.com/en-us/windows/win32/api/shlwapi/nf-shlwapi-pathcompactpathexW ;
			if (false == !!::PathCompactPathEx(cs_label.GetBuffer(u_max_chars), (_pc_sz)_url, u_max_chars, 0)) {
				this->m_error <<__e_no_memory = _T("Internal error");
			}
			cs_label.ReleaseBuffer(); cs_label.Replace(_T("&"), _T("&&"));
			return cs_label;
		}

	private:
		CMruList_Helper& operator = (const CMruList_Helper&) = delete; CMruList_Helper& operator = (CMruList_Helper&&) = delete;
		CError m_error;
	};
}}}} using namespace ::test::app::storage::_impl;

#pragma region cls::CMruItem{}

CMruItem::CMruItem (void) { this->m_error >>__CLASS__<<__METHOD__<<__s_ok; }
CMruItem::CMruItem (const CMruItem& _src) { *this = _src; }
CMruItem::CMruItem (CMruItem&& _victim) { *this = _victim; }

TError&   CMruItem::Error (void) const { return this->m_error; }

static _pc_sz p_err_path_empty = _T("__e_inv_arg: Input path to HTML file is not set");
static _pc_sz p_err_path_invalid = _T("__e_inv_arg: Input path to HTML file does not exist");
static _pc_sz p_err_file_spec = _T("__e_inv_arg: Input path to HTML file is not file URL");

bool      CMruItem::Is_valid (void) const {
	this->m_error <<__METHOD__<<__s_ok;

	if (this->m_path.IsEmpty())
		return (this->m_error << __e_inv_arg = p_err_path_empty).Is() == false;
	if (false == this->Timestamp().Is_valid()) {
		this->m_error <<__e_inv_arg =_T("__e_inv_arg: Timestamp is invalid");
	}

	return this->Error() == false;
}

_pc_sz    CMruItem::Path (void) const { return (_pc_sz) this->m_path; }
err_code  CMruItem::Path (_pc_sz _file_url) {
	this->m_error <<__METHOD__<<__s_ok;

	CString cs_url(_file_url); cs_url.Trim();
	if (cs_url.IsEmpty())
		return this->m_error <<__e_inv_arg = p_err_path_empty;

	if (false == CMruList_Helper::Is_file_url(cs_url))
		return this->m_error <<__e_inv_arg = p_err_file_spec;

	static
	dword_t req_size = _MAX_PATH * 2; // this is initial size of allocated string buffer;
	dword_t act_size = req_size;      // this is a callback variable which will receive actual size of the buffer that is required for conversion: error - E_POINTER;

	CString cs_path; t_char* p_path = cs_path.GetBuffer(req_size); // this variable is just for checking file existence by path specified, not for storing in registry;

	// https://learn.microsoft.com/en-us/windows/win32/api/shlwapi/nf-shlwapi-pathcreatefromurlw ;
	this->m_error << ::PathCreateFromUrl((_pc_sz) cs_url, p_path, &act_size, 0);
	if (this->Error())
		return this->Error();

	cs_path.ReleaseBuffer();

	// https://learn.microsoft.com/en-us/windows/win32/api/shlwapi/nf-shlwapi-pathfileexistsw ;
	if (false == !!::PathFileExists((_pc_sz) cs_path))
		this->m_error.Last();
	else
		this->m_path = cs_url;
	return this->Error();
}

bool CMruItem::Is_path_equal (_pc_sz _file_url) const {
	if (nullptr == _file_url) return false;
	if (nullptr == this->Path()) return false;
	return  0 == this->m_path.CompareNoCase(_file_url);
}

const
CTimestamp& CMruItem::Timestamp (void) const { return this->m_stamp; }
CTimestamp& CMruItem::Timestamp (void)       { return this->m_stamp; }

CMruItem& CMruItem::operator = (const CMruItem& _src) { *this << _src.Path() << _src.Timestamp(); return *this; }
CMruItem& CMruItem::operator = (CMruItem&& _victim) { *this = (const CMruItem&)_victim; return *this; } // clearing of input argument is ignored;
CMruItem& CMruItem::operator <<(_pc_sz _p_path) { this->Path(_p_path); return *this; }
CMruItem& CMruItem::operator <<(const CTimestamp& _stamp) { this->Timestamp() = _stamp; return *this; }

// https://learn.microsoft.com/en-us/cpp/atl-mfc-shared/reference/cstringt-class?view=msvc-150#comparenocase ;
bool CMruItem::operator == (_pc_sz _p_path) const {
	if (nullptr == _p_path) return false;
	if (nullptr != this->Path()) return false;
	return  0 == this->m_path.CompareNoCase(_p_path);
}

#pragma endregion
#pragma region cls::CMruList{}

CMruList:: CMruList (void) { this->m_error >>__CLASS__<<__METHOD__<<__e_not_inited = _T("__e_not_inited: MRU list is empty"); }
CMruList::~CMruList (void) {}

err_code CMruList::AddUrl (_pc_sz _p_html_path) {
	_p_html_path;
	this->m_error <<__METHOD__<<__s_ok;
	this->Remove(_p_html_path);

	CMruItem mru_item;
	mru_item.Timestamp().Current();
	if (__failed(mru_item.Path(_p_html_path)))
		return this->m_error = mru_item.Error();

	CString cs_key = TString().Format(_T("%s\\%s"), Get_reg_router().Mru().Root(), (_pc_sz) mru_item.Timestamp().To_str());

	TRegKeyEx reg_key;
	if (__failed(reg_key.Open((_pc_sz) cs_key)))
		return this->m_error = reg_key.Error();
	if (__failed(reg_key.Value().Set((_pc_sz) cs_key, Get_reg_router().Mru().Name(), (_pc_sz)mru_item.Path())))
		this->m_error = reg_key.Error();

	try {
		this->m_items.insert(::std::make_pair(mru_item.Timestamp().Get(), mru_item));
	}
	catch (const ::std::bad_alloc&) { this->m_error <<__e_no_memory; }

	return this->Error();
}

err_code CMruList::ApplyTo (HMENU const _h_menu) {
	_h_menu;
	this->m_error <<__METHOD__<<__s_ok;
	if (false == !!::IsMenu(_h_menu))
		return this->m_error <<__e_inv_arg = _T("Input menu handle is invalid");

	MENUITEMINFO mnu_info = { sizeof(mnu_info) };
	mnu_info.fMask = MIIM_SUBMENU;
	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getmenuiteminfoW ;
	if (false == !!::GetMenuItemInfo(_h_menu, IDC_VIEW_RECENT_POPUP, false, &mnu_info) || nullptr == mnu_info.hSubMenu)
		return this->m_error.Last();

	HMENU h_recent = mnu_info.hSubMenu;

	// (1) clears the submenu items first;
	while (::GetMenuItemCount(h_recent) > 0) {
		// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-deletemenu ;
		if (false == !!::DeleteMenu(h_recent, 0, MF_BYPOSITION)) this->m_error.Last();
	}

	MENUITEMINFO item_info = { sizeof(item_info) };
	item_info.fMask = MIIM_STRING | MIIM_STATE | MIIM_ID | MIIM_FTYPE;
	item_info.fType = MFT_STRING;

	// (2) checks what MRU items are available to be included to MRU submenu;
	if (this->m_items.size() == 0) {
		item_info.fState = MFS_DISABLED;
		item_info.dwTypeData = _T("(None)");
		// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-insertmenuitemW ;
		if (false == !!::InsertMenuItem(h_recent, 0, true, &item_info)) this->m_error.Last();
	}
	else {
		uint32_t u_counter = 0;
		CMruList_Helper helper;

		item_info.fState = MFS_ENABLED;

		for (TMruItems::const_iterator it_ = this->Items().begin(); it_ != this->Items().end(); ++it_) {

//			CString cs_label = helper.Custom_label(CString(it_->second.Path())));
//			CString cs_label = helper.Url_to_label(CString(it_->second.Path())));
			CString cs_label = helper.Local_to_label(CString(it_->second.Path()), u_counter + 1);
			if (cs_label.IsEmpty())
				continue; // no error check this time;
			item_info.dwTypeData = const_cast<LPTSTR>((_pc_sz) cs_label);
			item_info.wID = IDC_VIEW_RECENT_FILE0 + u_counter;

			if (false == !!::InsertMenuItem(h_recent, static_cast<UINT>(u_counter), true, &item_info)) {
				this->m_error.Last(); break;
			}
			u_counter += 1;
		}
	}

	return this->Error();
}

TError&  CMruList::Error (void) const { return this->m_error; }
const
TMruItems& CMruList::Items (void) const { return this->m_items; }
TMruItems& CMruList::Items (void)       { return this->m_items; }

err_code CMruList::Load (void) {
	this->m_error <<__METHOD__<<__s_ok;

	if (this->Items().empty() == false)
		this->Items().clear();

	using TSubKeys = ::shared::sys_core::storage::TSubKeys;
	TSubKeys sub_keys;
	if (__failed(TRegKeyEx::CSubKeys::Enum(Get_reg_router().Mru().Root(), sub_keys, this->m_error, false))) // full path of registry key is turned off;
		return this->Error();

	TRegKeyEx the_key;
	CString sub_key_path;
	CString html_path;

	for (uint32_t i_ = 0; i_ < sub_keys.size(); i_++) {

		CTimestamp stamp((_pc_sz) sub_keys.at(i_)); // the name of sub-key is actually a timestamp as a string value;
		if (false == stamp.Is_valid())
			continue;

		sub_key_path = TString().Format(_T("%s\\%s"), Get_reg_router().Mru().Root(), (_pc_sz) sub_keys.at(i_));

		html_path = the_key.Value().GetString((_pc_sz) sub_key_path, Get_reg_router().Mru().Name());
		if (the_key.Error()) // the error is intentionally ignored;
			continue;

		CMruItem mru_item; mru_item << stamp << html_path;
		if (false == mru_item.Is_valid())
			continue;

		try {
			this->m_items.insert(::std::make_pair(mru_item.Timestamp().Get(), mru_item));
		}
		catch (const ::std::bad_alloc&) { this->m_error <<__e_no_memory; break; }

		the_key.Close();
	}

	return this->Error();
}

err_code CMruList::Remove (_pc_sz _p_html_path) {
	this->m_error <<__METHOD__<<__s_false = _T("The path is not found");

	if (this->m_items.empty())
		return this->m_error <<__s_false = _T("There is no items");

	CString cs_path(_p_html_path); cs_path.Trim();

the_repeat_point:

	for (TMruItems::iterator it_ = this->m_items.begin(); it_ != this->m_items.end(); ++it_) {
		if (it_->second.Is_path_equal((_pc_sz) cs_path)) {
			/* the key must be opened amd it can't delete itself, but it can delete a subkey by its name;*/
			TRegKeyEx reg_key;
			if (__failed(reg_key.Open(Get_reg_router().Mru().Root())))
				continue;
			if (__failed(reg_key.SubKeys().Delete((_pc_sz) it_->second.Timestamp().To_str())))
				continue;
			this->m_items.erase(it_); this->m_error << __s_ok = _T("The path is removed");
		//	break; no break is here, because it is helpful to remove all duplicates;
			goto the_repeat_point;
		}
	}
	return this->Error();
}

err_code CMruList::Save (void) {
	this->m_error <<__METHOD__<<__s_ok;

	return this->Error();
}

#pragma endregion
#pragma region cls::CTimestamp{}

CTimestamp::CTimestamp (const qword_t _q_value) : m_value(_q_value) {}
CTimestamp::CTimestamp (const CTimestamp& _src) : CTimestamp() { *this = _src; }
CTimestamp::CTimestamp (CTimestamp&& _victim) : CTimestamp() { *this = _victim; }
CTimestamp::CTimestamp (_pc_sz _p_value) : CTimestamp() { *this << _p_value; }

qword_t CTimestamp::Current (void) {

	FILETIME ft = {0};
#if (0)
	::GetSystemTimeAsFileTime(&ft);        // https://learn.microsoft.com/en-us/windows/win32/api/sysinfoapi/nf-sysinfoapi-getsystemtimeasfiletime ;
#else
	::GetSystemTimePreciseAsFileTime(&ft); // https://learn.microsoft.com/en-us/windows/win32/api/sysinfoapi/nf-sysinfoapi-getsystemtimepreciseasfiletime ;
#endif
	ULARGE_INTEGER uli = {0};
	uli.LowPart   = ft.dwLowDateTime;
	uli.HighPart  = ft.dwHighDateTime;
	this->m_value = uli.QuadPart;
	return this->Get();
}

qword_t CTimestamp::Get (void) const { return this->m_value; }
bool    CTimestamp::Set (const qword_t _q_value) {
	const bool b_changed = _q_value != this->Get(); if (b_changed) this->m_value = _q_value; return b_changed;
}

bool    CTimestamp::Is_hex (_pc_sz _p_value) {
	CString cs_value(_p_value);
	cs_value.Trim();
	cs_value.MakeLower();
	return _T("0x") == cs_value.Left(2);
}

bool    CTimestamp::Is_valid (_pc_sz _p_value) {
	CString cs_value(_p_value);
	cs_value.Trim();
	cs_value.MakeLower();
	const uint32_t u_req_len = CTimestamp::Is_hex((_pc_sz) cs_value) ? 18 : 16;
	return u_req_len == static_cast<uint32_t>(cs_value.GetLength());
}
bool    CTimestamp::Is_valid (void) const { return CTimestamp::Is_valid(this->Get()); }
bool    CTimestamp::Is_valid (const qword_t _q_value) {
	return _q_value != 0ULL /*&& 0x7FFFFFFFFFFFFFFFULL < _q_value*/;
}

CString CTimestamp::To_str (const bool _b_hex) const { return CTimestamp::To_str(this->Get(), _b_hex); }
CString CTimestamp::To_str (const qword_t _q_value, const bool _b_hex) {
	_q_value; _b_hex;
	CString cs_out = TString().Format(_b_hex ? _T("%016llX") : _T("%ULL"), _q_value);
	cs_out.MakeLower();

	if (cs_out.IsEmpty() == false && _T("0x") == cs_out.Left(2))
		cs_out.Delete(2);

	return cs_out;
}

bool    CTimestamp::To_qword (_pc_sz _in_value) {
	return CTimestamp::To_qword(_in_value, this->m_value);
}

bool    CTimestamp::To_qword (const _pc_sz _in_value, qword_t& _out_value) {
	_in_value; _out_value;

	CString cs_in(_in_value);
	if (cs_in.IsEmpty())
		return false;
	/* _wcstoui64() takes care about this;
	cs_in.MakeLower();
	if (_T("0x") == cs_in.Left(2))
		cs_in.Delete(2);
	*/
	errno = 0;
    wchar_t* endPtr = nullptr;
    _out_value = ::_wcstoui64((_pc_sz) cs_in, &endPtr, 16);
	// https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/strtoui64-wcstoui64-strtoui64-l-wcstoui64-l ;
	return (errno != ERANGE && *endPtr == _T('\0'));
}

CTimestamp& CTimestamp::operator = (const CTimestamp& _src) { *this << _src.Get(); return *this; }
CTimestamp& CTimestamp::operator = (CTimestamp&& _victim) { *this = (const CTimestamp&)_victim; _victim.m_value = 0ULL; return *this; }
CTimestamp& CTimestamp::operator <<(const qword_t _q_value) { this->Set(_q_value); return *this; }
CTimestamp& CTimestamp::operator <<(_pc_sz _p_value) { this->To_qword(_p_value); return *this; }

CTimestamp::operator const qword_t (void) const { return this->Get(); }

#pragma endregion