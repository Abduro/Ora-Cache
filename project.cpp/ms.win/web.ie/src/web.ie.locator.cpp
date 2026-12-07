/*
	Createed by Tech_dog (ebontrop@gmail.com) on 02-Oct-2026 at 09:47:30.670, UTC+4, Batumi, Friday;
	This is IE web url locator interface implementation file.
*/
#include "web.ie.locator.h"
#include "shell.fs.dlg.h"

using namespace ::ex_ui::web::IE;
using namespace ::ex_ui::web::IE::urls;

using e_url_type = CSchema::e_url_type;
using e_res_type = CExe_Url::e_res_type;

namespace ex_ui { namespace web { namespace IE { namespace _impl {

	class CLocator_helper {
	public:
		 CLocator_helper (const CLocator_helper&) = delete; CLocator_helper (CLocator_helper&&) = delete;
		~CLocator_helper (void) = default;

		CLocator_helper (void) { this->m_error >> __CLASS__<<__METHOD__<<__s_ok; }

		const
		CString& Cached (void) const { return this->m_cache; }

		CString& CurrentModulePath (void) {

			static const uint32_t u_buf_len = 512;

			CString cs_path;
			try {
				// https://learn.microsoft.com/en-us/cpp/atl-mfc-shared/reference/csimplestringt-class?view=msvc-150#getbuffer ;
				cs_path.GetBuffer(u_buf_len);

			} catch (::ATL::CAtlException&) {
				this->m_error.Last(); return cs_path;
			}

			cs_path.ReleaseBuffer(); // it is required before futher calling any function of CString class;
			CLocator_helper::Normalize(cs_path);

			return (this->m_cache = cs_path);
		}

		TError&  Error (void) const { return this->m_error; }

		bool Is_valid (_pc_sz _exe_or_dll_path) {
			_exe_or_dll_path;
			this->m_error <<__METHOD__<<__s_ok;
			this->m_cache = _exe_or_dll_path;

			static _pc_sz p_ext[] = {_T(".exe"), _T(".dll")}; // it is assumed the two file type extensions are acceptable;
			static uint32_t u_ext_len = static_cast<uint32_t>(::_tcslen(p_ext[0]));
			static uint32_t u_min_req = u_ext_len + 1; // minimal file path length: ?.exe or ?.dll ;

			// https://learn.microsoft.com/en-us/cpp/atl-mfc-shared/reference/cstringt-class?view=msvc-150#makelower ;
			this->m_cache = _exe_or_dll_path; this->m_cache.Trim(); this->m_cache.MakeLower();

			const uint32_t path_len = static_cast<uint32_t>(this->m_cache.GetLength());

			// https://learn.microsoft.com/en-us/cpp/atl-mfc-shared/reference/cstringt-class?view=msvc-150#reversefind << can find only one char;
			// https://learn.microsoft.com/en-us/cpp/atl-mfc-shared/reference/cstringt-class?view=msvc-150#find << can find either a char or a substring;
			if (false) {}
			else if (path_len < u_min_req) {
				this->m_error <<__e_inv_arg = TString().Format(_T("__e_inv_arg: input path has invalid length (%d chars)"), m_cache.GetLength());
			}
			else if (-1 == this->m_cache.Find(p_ext[0], path_len - u_ext_len) &&
			         -1 == this->m_cache.Find(p_ext[1], path_len - u_ext_len)
			     ) { this->m_error << __e_inv_arg = _T("__e_inv_arg: input path file extension is invalid;");
			} else {}

			return false == this->Error();
		}

		static void Normalize (CString& _path) { _path.Replace(_T('/'), _T('\\')); }

	private:
		CLocator_helper& operator = (const CLocator_helper&) = delete; CLocator_helper& operator = (CLocator_helper&&) = delete;
		CError  m_error;
		CString m_cache;
	};

}}}} using namespace ::ex_ui::web::IE::_impl;

#pragma region cls::CExe_Url{}

CExe_Url::CExe_Url (void) { this->m_error >>__CLASS__<<__METHOD__<<__s_ok; }

TError&   CExe_Url::Error (void) const { return this->m_error; }
_pc_sz    CExe_Url::Get (void) const { return (_pc_sz)this->m_cache; }

err_code  CExe_Url::Set (_pc_sz _file_path, const e_res_type _res_type, const uint32_t _res_id) {
	_file_path; _res_type; _res_id;
	this->m_error <<__METHOD__<<__s_ok;

	CLocator_helper helper;
	if (false == helper.Is_valid(_file_path))
		return this->m_error = helper.Error();

	static _pc_sz p_format[] = {
		_T("res://%s/%u"),
		_T("res://%s/%u/%u")
	};

	if (e_res_type::e__undef == _res_type)
		this->m_cache = TString().Format(p_format[0], _res_id);
	else
		this->m_cache = TString().Format(p_format[1], _res_type, _res_id);
	return this->Error();
}

#pragma endregion
#pragma region cls::CLocator{}

CLocator:: CLocator (void) : m_data((long_t)0) { this->m_error >> __CLASS__ << __METHOD__<<__e_not_inited = _T("URL is undefined"); }
CLocator:: CLocator (_pc_sz _lp_sz_pat) : CLocator() { this->URL(_lp_sz_pat); }
CLocator::~CLocator (void) {}

bool CLocator::Accept (_pc_sz _lp_sz_pat) const {
	_lp_sz_pat;
	this->m_error << __METHOD__ << __s_ok;
	bool b_accept = false;

	CSchema type_(_lp_sz_pat); // this object is just for pattern type test, otherwise, this method cannot be const;
	if (type_ == false)
		return (m_error = type_);

	switch (type_.Get()) {
	case e_url_type::e_exe_res: {
			CString cs_pat(_lp_sz_pat);
			const INT n_pos = cs_pat.Find(_T("%s"));
			b_accept = (n_pos != -1);
		} break;
	case e_url_type::e_inter  :
	case e_url_type::e_outer  : {
			b_accept = true;
		} break;
	}

	return b_accept;
}

const
_variant_t&   CLocator::Data (void) const { return this->m_data; }
dword_t       CLocator::DataAsCommand (void) const { if (VT_I4 != m_data.vt) return 0; else return this->m_data.lVal; }

TErrorRef     CLocator::Error (void) const { return this->m_error; }

err_code CLocator::Get_file (HWND const _h_owner) {
	this->m_error <<__METHOD__<<__s_ok;
	this->Type().Set(e_url_type::e_file);

	using CFileOpen = ::shared::shell::ntfs::dialogs::CFileOpen;
	using CFileOpts = ::shared::shell::ntfs::dialogs::CFileOpts;

	using e_common  = CFileOpts::e_common;

	CFileOpen dlg;
	CFileOpts& opts = dlg.Opts();

	if (__failed(opts.Get()))
		return this->m_error = opts.Error();

	const dword_t flags = opts.Flags() | e_common::e_no_change_dir;
	if (__failed(opts.Set(flags)))
		return this->m_error = opts.Error();

	dlg.Filter().Append(_T("HTML file (*.html)"), _T("*.html"));
	this->m_error << dlg.Do(_T("Open HTML File"), _h_owner);
	if (this->Error())
		return this->m_error = dlg.Error();

	this->m_url = CUrl().Set_by_html((_pc_sz) dlg.Selected());

	return this->Error();
}
const
CSchema& CLocator::Type (void) const { return this->m_type ; }
CSchema& CLocator::Type (void)       { return this->m_type ; }

_pc_sz CLocator::URL (void) const { return this->m_url.GetString(); }
_pc_sz CLocator::URL (_pc_sz lpszPattern) { this->URL(lpszPattern, this->m_url);  return this->URL(); }

err_code CLocator::URL (_pc_sz lpszPattern, CString& _result) {
	lpszPattern; _result;
	this->m_error << __METHOD__ << __s_ok;

	this->m_type << lpszPattern;
	if (m_type == false)
		return (this->m_error = this->m_type);

	switch (this->Type().Get()) {
	case e_url_type::e_exe_res: {

		t_char buffer[512] = {0};

		// https://learn.microsoft.com/en-us/windows/win32/api/libloaderapi/nf-libloaderapi-getmodulefilenameW ;
		const bool b_result = !!::GetModuleFileName(0, buffer, _countof(buffer));
		if (false == b_result)
			return this->m_error.Last();

		CString cs_exe_file(buffer);
		const int n_found = cs_exe_file.ReverseFind(_T('\\'));
		if (n_found > 0)
			cs_exe_file = cs_exe_file.Right(cs_exe_file.GetLength() - 1 - n_found);

		_result.Format(lpszPattern, (_pc_sz)cs_exe_file);

#if (0)
		// Unfortunately GetFileAttributesEx() fails on paths, which contain dot(s) inside, like c:\\folder_1\\..\\ ;
		// https://learn.microsoft.com/en-us/windows/win32/api/fileapi/nf-fileapi-getfileattributesW ;
		const dword_t n_result = ::GetFileAttributes(cs_path.GetString());
		if ((dword_t)-1 == n_result)
			return this->m_error.Last();
		else if (0 != (FILE_ATTRIBUTE_DIRECTORY & n_result)) // it's not applicable;
			return this->m_error << __e_inv_arg = _T("Invalid executable file path");


			CStringW cs_file  = the_app.GetFileName(false);
			cs_path.Format(
				_T("%s%s"), (LPCWSTR)path_, cs_file.GetString()
			);

			_result.Format(
					lpszPattern, cs_path.GetString()
				);
#endif
		} break;
	case e_url_type::e_file:  { _result = lpszPattern; } break;
	case e_url_type::e_web_url: { _result = lpszPattern; } break;
	case e_url_type::e_outer: {

			CString cs_pat(lpszPattern);
			CString cs_pfx = CSchema::Prefix(m_type);

			if (0 == cs_pat.Find(cs_pfx)) {
				_result = cs_pat.Right(cs_pat.GetLength() - cs_pfx.GetLength());
			}
			else
				this->m_error <<(err_code)TErrCodes::eData::eInvalid = _T("Input URL pattern cannot be parsed.");

		} break;
	case e_url_type::e_inter: {

		CString cs_pat(lpszPattern);
		CString cs_pfx = CSchema::Prefix(m_type);

			if (0 == cs_pat.Find(cs_pfx)) {
				_result = cs_pat.Right(cs_pat.GetLength() - cs_pfx.GetLength());
				m_data = ::_tstol(_result.GetString());
			}
			else
				this->m_error <<(err_code)TErrCodes::eData::eInvalid = _T("Input URL pattern does not provide internal command ID.");

		} break;

	default:
		m_error << __e_type = _T("Input URL type is undefined");
	}
	return this->Error();
}

#pragma endregion
#pragma region cls::CSchema{}

CSchema:: CSchema (_pc_sz _lp_sz_pat) : m_type (e_url_type::e_undef) { this->m_error >> __CLASS__ << __METHOD__;
	if (_lp_sz_pat) this->Set(_lp_sz_pat);
}
CSchema:: CSchema (const e_url_type _type) : CSchema() { this->m_type = _type; }
CSchema::~CSchema (void) {}

TError& CSchema::Error (void) const { return m_error; }
bool    CSchema::Is_cmd (void) const { return (e_url_type::e_inter == this->Get()); }
bool    CSchema::Is_ext (void) const { return (e_url_type::e_web_url == this->Get()); }
bool    CSchema::Is_out (void) const { return (e_url_type::e_outer == this->Get()); }
bool    CSchema::Is_file (void) const { return (e_url_type::e_file == this->Get()); }

CSchema::e_url_type CSchema::Get (void) const { return this->m_type ; }

void CSchema::Set (const e_url_type _value) { this->m_type = _value; }

err_code CSchema::Set (_pc_sz _lp_sz_pat) {
	_lp_sz_pat;
	this->m_error << __METHOD__ << __s_ok;

	CString cs_pat(_lp_sz_pat); cs_pat.Trim();

	if (cs_pat.IsEmpty()) return (this->m_error << __e_inv_arg);
	if (cs_pat.GetLength() < CSchema::MinLen()) return this->m_error << (err_code)TErrCodes::eData::eInvalid;

	m_type = CSchema::ToType(_lp_sz_pat);

	return this->Error();
}

CSchema& CSchema::operator << (_pc_sz _lp_sz_pat)  { this->Set(_lp_sz_pat); return *this; }
CSchema& CSchema::operator << (const e_url_type _type) { this->Set(_type); return *this; }

CSchema::operator TError& (void) const { return this->Error(); }
CSchema::operator e_url_type (void) const { return this->Get(); }
CSchema::operator bool (void) const { return this->Error() == false; }

int32_t CSchema::MinLen (void) {
	static const int32_t n_min_len = 7; // equals to length of possible prefix plus one character for URL itself;
	return n_min_len;
}

CString CSchema::Prefix (const e_url_type _type) {
	CString cs_pfx;
	switch (_type) {
	case CSchema::e_web_url: {} break;
	case CSchema::e_exe_res: { cs_pfx = _T("res://" ); } break;
	case CSchema::e_outer  : { cs_pfx = _T("outer::"); } break;
	case CSchema::e_inter  : { cs_pfx = _T("inter::"); } break;
	case CSchema::e_file   : { cs_pfx = _T("file:///"); } break; // file://[empty host]/C:/YourFolder/page.html << empty host creates additional slash;thanks Google AI;
	}
	return cs_pfx;
}

e_url_type  CSchema::ToType (_pc_sz _lp_sz_pat) {
	_lp_sz_pat;
	e_url_type value = CSchema::e_undef;
	CString cs_pat(_lp_sz_pat);

	if (cs_pat.IsEmpty()) return value;
	if (cs_pat.GetLength() < CSchema::MinLen()) return value;

	if (0 == cs_pat.Find(CSchema::Prefix(CSchema::e_exe_res))) value = e_url_type::e_exe_res;
	if (0 == cs_pat.Find(CSchema::Prefix(CSchema::e_outer)))   value = e_url_type::e_outer;
	if (0 == cs_pat.Find(CSchema::Prefix(CSchema::e_inter)))   value = e_url_type::e_inter;
	if (0 == cs_pat.Find(CSchema::Prefix(CSchema::e_file)))    value = e_url_type::e_file;

	return value;
}

#pragma endregion
#pragma region cls::CUrl{}

CUrl::CUrl (void) { this->m_error >>__CLASS__<<__METHOD__<<__e_blank = _T("Not is inited yet"); }
CUrl::CUrl (_pc_sz _p_html_file_path) : CUrl() { *this <<_p_html_file_path; }

TError& CUrl::Error (void) const { return this->m_error; }

_pc_sz CUrl::Set_by_html (_pc_sz _p_path) {
	this->m_error <<__METHOD__<<__s_ok;

	CString cs_path(_p_path); // no trim leading or trailing white spaces here, because WinAPI accepts them and they can exist in the path;
	if (cs_path.IsEmpty()) {
		this->m_error <<__e_inv_arg = _T("Input file path is empty"); return (_pc_sz) this->m_url;
	}
	cs_path.Replace(_T('\\'), _T('/'));
	if (e_url_type::e_file == CSchema::ToType((_pc_sz) cs_path)) {
		this->m_url = cs_path;
	}
	else
		this->m_url = TString().Format(_T("%s%s"), (_pc_sz) CSchema::Prefix(e_url_type::e_file), (_pc_sz) cs_path);

	return (_pc_sz) this->m_url;
}

_pc_sz CUrl::operator <<(_pc_sz _p_html_file_path) { this->Set_by_html(_p_html_file_path); return (_pc_sz) this->m_url; }

#pragma endregion