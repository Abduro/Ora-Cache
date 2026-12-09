/*
	Created by Tech_dog (ebontrop@gmail.com) on 24-Nov-2026 at 10:38:59.675, UTC+4, Batumi, Tuesday;
	This is virtual camera test application MRU class interface implementation file;
*/
#include "test.gui.mru.h"
#include "test.gui.res.h"

using namespace ::test::gui::MRU;
using CMruCfg = ::test::app::storage::CMruStorage::CCfg;
using namespace ::test::app::storage;

namespace test { namespace gui { namespace MRU { namespace _impl {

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
}}}} using namespace ::test::gui::MRU::_impl;

#pragma region cls::CMruItem{}

CMruItem::CMruItem (void) { this->m_error >>__CLASS__<<__METHOD__<<__s_ok; }
CMruItem::CMruItem (const MRU_data& _data) : CMruItem() { *this << _data; }
CMruItem::CMruItem (const CMruItem& _src) : CMruItem() { *this = _src; }
CMruItem::CMruItem (CMruItem&& _victim) : CMruItem() { *this = _victim; }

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
	else {
		CMruItem::Is_path_exist(this->Path(), this->m_error);
	}
	return this->Error() == false;
}

_pc_sz    CMruItem::Path (void) const { return (_pc_sz) this->m_path; }
err_code  CMruItem::Path (_pc_sz _file_url) {
	this->m_error <<__METHOD__<<__s_ok;

	if ( false == CMruItem::Is_path_exist(_file_url, this->m_error))
		return this->Error();

	this->m_path = _file_url;
	return this->Error();
}

bool CMruItem::Is_path_equal (_pc_sz _file_url) const {
	if (nullptr == _file_url) return false;
	if (nullptr == this->Path()) return false;
	return  0 == this->m_path.CompareNoCase(_file_url);
}

bool CMruItem::Is_path_exist (void) const {
	this->m_error <<__METHOD__<<__s_ok;
	return CMruItem::Is_path_exist(this->Path(), this->m_error);
}

bool CMruItem::Is_path_exist (_pc_sz _file_url, CError& _error) {
	_file_url; _error;
	CString cs_url(_file_url); cs_url.Trim();
	if (cs_url.IsEmpty())
		return _error <<__e_inv_arg = p_err_path_empty;

	if (false == CMruList_Helper::Is_file_url(cs_url))
		return _error <<__e_inv_arg = p_err_file_spec;

	static
	dword_t req_size = _MAX_PATH * 2; // this is initial size of allocated string buffer;
	dword_t act_size = req_size;      // this is a callback variable which will receive actual size of the buffer that is required for conversion: error - E_POINTER;

	CString cs_path; t_char* p_path = cs_path.GetBuffer(req_size); // this variable is just for checking file existence by path specified, not for storing in registry;

	// https://learn.microsoft.com/en-us/windows/win32/api/shlwapi/nf-shlwapi-pathcreatefromurlw ;
	_error << ::PathCreateFromUrl((_pc_sz) cs_url, p_path, &act_size, 0);
	if (_error)
		return false == _error;

	cs_path.ReleaseBuffer();

	// https://learn.microsoft.com/en-us/windows/win32/api/shlwapi/nf-shlwapi-pathfileexistsw ;
	if (false == !!::PathFileExists((_pc_sz) cs_path))
		_error.Last();
	return false == _error;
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

CMruItem::operator MRU_data (void) const { return {this->Timestamp().Get(), this->m_path};}
err_code CMruItem::operator <<(const MRU_data& mru_data) {
	mru_data;
	*this << mru_data.tm_stamp << mru_data.cs_path; this->Is_valid(); // sets the error object if necessary;
	return this->Error();
}

#pragma endregion
#pragma region cls::CMruList{}

CMruList:: CMruList (void) { this->m_error >>__CLASS__<<__METHOD__<<__e_not_inited = _T("__e_blank: MRU list is empty"); }
CMruList::~CMruList (void) {}

err_code CMruList::AddUrl (_pc_sz _p_html_path) {
	_p_html_path;
	this->m_error <<__METHOD__<<__s_ok;
	this->Remove(_p_html_path); // checks if input html path already exists in the menu item collection and removes it;

	CMruItem mru_item;
	mru_item.Timestamp().Current();
	if (__failed(mru_item.Path(_p_html_path)))
		return this->m_error = mru_item.Error();

	// tries to save the timestamp and the path in the system registry; the storage checks registry entries' count itself;
	if (__failed(this->Storage().Save({mru_item.Timestamp().Get(), mru_item.Path()})))
		return this->m_error = this->Storage().Error();

	try {
		this->m_items.insert(::std::make_pair(mru_item.Timestamp().Get(), mru_item));
	}
	catch (const ::std::bad_alloc&) { this->m_error <<__e_no_memory; }

	return this->Error();
}

err_code CMruList::ApplyTo (HMENU const _h_menu) {
	_h_menu;
	this->m_error <<__METHOD__<<__s_ok;

	if (this->Menu().Is_valid() == false)
		if (__failed(this->Menu().Set(_h_menu)))
			return this->m_error = this->Menu().Error();

	if (__failed(this->Menu().Clear())) // default menu item is inserted: 'No Recent Files' and disabled state;
		return this->m_error = this->Menu().Error();

	if (this->m_items.empty())
		return this->Error();

	uint32_t u_counter = 0;
	CMruList_Helper helper;

	for (TMruItems::const_iterator it_ = this->Items().begin(); it_ != this->Items().end() && u_counter < this->Storage().Cfg().Max_in_menu(); ++it_) {

		CString cs_label = helper.Local_to_label(CString(it_->second.Path()), u_counter + 1);
		if (cs_label.IsEmpty())
			continue; // no error check this time;
		item_info.dwTypeData = const_cast<LPTSTR>((_pc_sz) cs_label);
		item_info.wID = IDC_VIEW_RECENT_FILE0 + u_counter;

		if (false == !!::InsertMenuItem(this->m_recent, static_cast<UINT>(u_counter), true, &item_info)) {
			this->m_error.Last(); break;
		}
		u_counter += 1;
	}
	__trace_info_3(_T("The 'Recent' menu (%s) is updated;"), TString().__address_of(this->m_recent));
	return this->Error();
}

TError&  CMruList::Error (void) const { return this->m_error; }
CMruItem*
const    CMruList::Get_item (const dword_t _cmd_id) const {
	_cmd_id;
	this->m_error <<__METHOD__<<__s_ok;
	if (_cmd_id < IDC_VIEW_RECENT_FILE0 || _cmd_id  >= IDC_VIEW_RECENT_FILE0 + this->Stg().Cfg().Max_in_menu()) {
		this->m_error <<__e_inv_arg = TString().Format(_T("The command ID = %u is out of acceptable range"), _cmd_id); return nullptr;
	}
	if (this->Items().empty())
		return nullptr;

	const dword_t u_delta = _cmd_id - IDC_VIEW_RECENT_FILE0;
	const dword_t u_size  = static_cast<dword_t>(this->Items().size());
	if ( u_delta > u_size - 1) {
		this->m_error <<__e_inv_arg = TString().Format(_T("The index of element (%u) is out of items count (%u)"), u_delta, u_size); return nullptr;
	}

	TMruItems::const_iterator it_ = ::std::next(this->Items().begin(), u_delta);
	if (it_ == this->Items().end()) { // this never occurs due to the above check for map size, but nevertheless;
		this->m_error <<__e_not_expect = _T("Menu item cannot be found"); return nullptr;
	}
	else {
		return (CMruItem* const)&(it_->second);
	}
}
_pc_sz   CMruList::Get_path (const dword_t _cmd_id) const {
	_cmd_id;
	CMruItem* const p_item = this->Get_item(_cmd_id);
	if (nullptr == p_item)
		return nullptr;
	else
		return p_item->Path();
}

const
TMruItems& CMruList::Items (void) const { return this->m_items; }
TMruItems& CMruList::Items (void)       { return this->m_items; }

err_code CMruList::Load (void) {
	this->m_error <<__METHOD__<<__s_ok;

	if (this->Items().empty() == false)
		this->Items().clear();

	if (__failed(this->Stg().Load()))
		return this->m_error = this->Stg().Error();

	for (TMruData::const_iterator it_ = this->Stg().Data().begin(); it_ != this->Stg().Data().end(); ++it_) {
		CMruItem mru_item(it_->second);
		if (mru_item.Error()) {
			this->m_error = mru_item.Error(); break; // it is useful for debug purposes;
		}
		try {
			this->Items().insert(::std::make_pair(mru_item.Timestamp().Get(), mru_item));
		}
		catch (const ::std::bad_alloc&) { this->m_error <<__e_no_memory; break; }
	}
	return this->Error();
}
const
CMnuRecent& CMruList::Menu (void) const { return this->m_recent; }
CMnuRecent& CMruList::Menu (void)       { return this->m_recent; }

CMruItem* // https://learn.microsoft.com/en-us/windows/win32/menurc/wm-menuselect ;
const CMruList::OnSelect (const uint32_t _submenu_ndx, const uint32_t _flags, void* const _menu_handle) {
	_submenu_ndx; _flags; _menu_handle;
	this->m_error <<__METHOD__<<__s_ok;
	if (_menu_handle == nullptr || IMenuEvtSink::n_no_selected == _flags) {
		return nullptr;
	}
	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getsubmenu ;
	HMENU h_resent = ::GetSubMenu(reinterpret_cast<HMENU>(_menu_handle), _submenu_ndx);
	if ( h_resent == nullptr){}

	this->m_recent;

	return nullptr;
}

err_code CMruList::Remove (_pc_sz _p_html_path) {
	this->m_error <<__METHOD__<<__s_false = _T("The path is not found");

	if (this->m_items.empty())
		return this->m_error <<__s_false = _T("There is no items");

	CString cs_path(_p_html_path); cs_path.Trim();

the_repeat_point:

	for (TMruItems::iterator it_ = this->m_items.begin(); it_ != this->m_items.end(); ++it_) {
		if (it_->second.Is_path_equal((_pc_sz) cs_path)) {

			const MRU_data mru_data = {it_->first, it_->second.Path()};
			this->m_items.erase(it_); // no error throw is expected here;

			if (__succeeded(this->Stg().Delete(mru_data.tm_stamp)))
				this->m_error << __s_ok = TString().Format(_T("The path is removed: %s"), (_pc_sz) mru_data.cs_path);
			goto the_repeat_point; //	no break is here, because it is helpful to remove all duplicates;
		}
	}
	return this->Error();
}

err_code CMruList::Save (void) {
	this->m_error <<__METHOD__<<__s_ok;
	return this->Error();
}

err_code CMruList::Update (const qword_t _prev_time) {
	_prev_time;
	this->m_error <<__METHOD__<<__s_ok;

	TMruItems::iterator it_ = this->Items().find(_prev_time);
	if (it_ == this->Items().end()) {
		SYSTEMTIME sys_tm = {0};
		if (__failed(CTimestamp::To_sys_time(_prev_time, this->m_error, sys_tm)))
			return this->Error();
		else
			return this->m_error <<__e_inv_arg = TString().Format(_T("The timestamp '%s' is not found"), (_pc_sz) CTimestamp::To_str(sys_tm));
	}
	// step #0: caches the file path;
	CString cs_path = it_->second.Path();

	// step #1: recent item is found; removes the info from the registry and items' collection;
	if (__failed(this->Remove((_pc_sz) cs_path)))
		return this->Error();
	
	// step #2: appends the file path to the collection;
	this->AddUrl((_pc_sz) cs_path);

	return this->Error();
}
using CMruStg = CMruStorage;
const
CMruStorage& CMruList::Storage (void) const { return this->m_storage; } const CMruStg& CMruList::Stg (void) const { return this->m_storage; }
CMruStorage& CMruList::Storage (void)       { return this->m_storage; }       CMruStg& CMruList::Stg (void)       { return this->m_storage; }

#pragma endregion

namespace test { namespace gui { namespace MRU { namespace _impl {

	class CItemInfo : public MENUITEMINFO { typedef MENUITEMINFO TBase;
	public:
		CItemInfo (const bool _b_disabled = true) : TBase{0}{ TBase::cbSize = sizeof(TBase); this->Init_props(_b_disabled); }
		CItemInfo (const CItemInfo&) = delete; CItemInfo (CItemInfo&&) = delete; ~CItemInfo (void) = default;

		void Init_props (const bool _b_disabled) {
			TBase::fMask  = MIIM_STRING | MIIM_STATE | MIIM_ID | MIIM_FTYPE;
			TBase::fType  = MFT_STRING;
			TBase::fState = _b_disabled ? MFS_DISABLED : MFS_ENABLED;
		}

		void Enable (const bool _yes_or_no) {
			TBase::fState = _yes_or_no ? MFS_ENABLED : MFS_DISABLED;
		}

		void Text (_pc_sz _p_text) { TBase::dwTypeData = const_cast<t_char*>(_p_text); }

		CItemInfo& operator <<(const bool _b_enabled) { this->Enable(_b_enabled); return *this; }
		CItemInfo& operator <<(_pc_sz _p_text) { this->Text(_p_text); return *this; }

		operator TBase* (void) const { return (TBase*)this; }
	private:
		CItemInfo& operator = (const CItemInfo&) = delete; CItemInfo& operator = (CItemInfo&&) = delete;
	};

}}}}

#pragma region cls::CMnuRecent{}

CMnuRecent::CMnuRecent (void) { this->m_error >>__CLASS__<<__METHOD__<<__s_ok; }

err_code CMnuRecent::Append (const uint32_t _cmd_id, _pc_sz _p_text) {
	_cmd_id; _p_text;
	this->m_error <<__METHOD__<<__s_ok;
	if (this->Is_valid() == false) // if there is no cached submenu handle or it is invalid, the error object is already set;
		return this->Error();

	uint32_t u_counter = 0;
	CMruList_Helper helper;

	CItemInfo itm_info; itm_info << _cmd_id << _p_text;

	if (false == !!::InsertMenuItem(this->m_recent, 0, true, &itm_info))
		this->m_error.Last();

	return this->Error();
}

err_code CMnuRecent::Clear (void) {
	this->m_error <<__METHOD__<<__s_ok;

	while (true == !!this->Count()) {
		// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-deletemenu ;
		if (false == !!::DeleteMenu(this->m_recent, 0, MF_BYPOSITION)) this->m_error.Last();
	}
	// inserts the default menu item;
	CItemInfo itm_info(); itm_info() << false << _T("No Recent Files");
	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-insertmenuitemW ;
	if (false == !!::InsertMenuItem(this->m_recent, 0, true, &itm_info))
		this->m_error.Last();

	return this->Error();
}

uint32_t CMnuRecent::Count (void) const {
	if (this->Is_valid() == false)
		return 0;
	else
		return static_cast<uint32_t>(::GetMenuItemCount(this->m_recent));
}

TError&  CMnuRecent::Error (void) const { return this->m_error; }

bool  CMnuRecent::Is_valid (void) const {
	this->m_error <<__METHOD__<<__s_ok;
	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-ismenu ;
	if (false){}
	else if (this->m_recent == nullptr) this->m_error <<__e_inv_arg = _T("'Recent' submenu handle is not set;");
	else if (false == !!::IsMenu(this->m_recent)) this->m_error <<__e_inv_arg = _T("'Recent' submenu handle is invalid");
	return false == this->Error();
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

#pragma endregion