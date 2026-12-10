/*
	Created by Tech_dog (ebontrop@gmail.com) on 06-Dec-2026 at 20:45:54.567, UTC+4, Batumi, Sunday;
	This is MRU list data provider interface declaration file;
*/
#include "test.mru.stg.h"
#include "test.mru.time.h"
#include <iterator>

using namespace ::test::app::storage;
using namespace ::test::gui::MRU;
using CMruCfg = ::test::app::storage::CMruStorage::CCfg;

#pragma region cls::CMruCfg{}

CMruCfg::CCfg (void) : n_max_in_menu(0), m_max_in_list(0) { this->m_error >>__CLASS__<<__METHOD__<<__s_ok; }

TError&  CMruCfg::Error (void) const { return this->m_error; }

dword_t  CMruCfg::Max_in_menu (void) const { return this->n_max_in_menu; }
dword_t  CMruCfg::Max_in_list (void) const { return this->m_max_in_list; }

err_code CMruCfg::Load (void) {
	this->m_error <<__METHOD__<<__s_ok;

	TRegKeyEx the_key;
	// loads a number of items that can be shown in 'Recent' menu; 
	this->n_max_in_menu = the_key.Value().GetDword(Get_reg_router().Mru().Root(), Get_reg_router().Mru().Items().Max_in_menu());
	if (the_key.Error())
		this->n_max_in_menu = CMruCfg::n_def_max_in_menu;
	else if ( 0 == this->n_max_in_menu || this->n_max_in_menu > n_def_max_in_menu)
		this->n_max_in_menu = n_def_max_in_menu;
	// loads a number of items that can be saved to the registry; 
	this->m_max_in_list = the_key.Value().GetDword(Get_reg_router().Mru().Root(), Get_reg_router().Mru().Items().Max_in_list());
	if (the_key.Error())
		this->m_max_in_list = CMruCfg::n_def_max_in_menu;
	else if ( 0 == this->m_max_in_list || this->m_max_in_list > n_def_max_in_list)
		this->m_max_in_list = n_def_max_in_list;

	return this->Error();
}

err_code CMruCfg::Save (void) {
	this->m_error <<__METHOD__<<__s_ok;
	return this->Error();
}

#pragma endregion
#pragma region cls::CMruStorage{}

CMruStorage::CMruStorage (void) { this->m_error >>__CLASS__<<__METHOD__<<__s_ok; }
const
CMruCfg& CMruStorage::Cfg (void) const { return this->m_cfg; }
CMruCfg& CMruStorage::Cfg (void)       { return this->m_cfg; }

const
TMruData& CMruStorage::Data (void) const { return this->m_data; }

err_code CMruStorage::Delete (const qword_t _stamp) {
	_stamp;
	this->m_error >>__METHOD__<<__s_ok;

	CTimestamp tm_stamp(_stamp);
	if (tm_stamp.Is_valid() == false)
		return this->m_error <<__e_inv_arg = _T("Input timestamp is invalid;");

	/* the key must be opened and it can't delete itself, but it can delete a subkey by its name;*/
	TRegKeyEx reg_key;
	if (__failed(reg_key.Open(Get_reg_router().Mru().Root()))) return this->m_error = reg_key.Error();
	if (__failed(reg_key.SubKeys().Delete((_pc_sz) tm_stamp.To_str()))) return this->m_error = reg_key.SubKeys().Error();

	return this->Error();
}

err_code CMruStorage::Delete_the_last (void) {
	this->m_error >>__METHOD__<<__s_ok;
	if (this->Data().empty())
		return this->Error(); // no error handling;
	/* Okay, that's cool:  auto itLast = ::std::prev(m_items.end()); can it throw an exception?
	   Google AI: No—::std::prev(m_items.end()) will never throw an exception.
	   • No Memory Allocation: It only decrements an internal red-black tree node pointer (--it), allocating zero memory.
	   • No Exceptions in std::map Iterators: m_items.end() and std::map::iterator::operator--() are guaranteed noexcept by the C++ standard.
	*/
	TMruData::iterator the_last = ::std::prev(this->m_data.end());
	this->Delete(the_last->first); // no error handling, possibly the registry does not have specified key;
	this->m_data.erase(the_last);

	return this->Error();
}

TError&  CMruStorage::Error (void) const { return this->m_error; }

err_code CMruStorage::Load (void) {
	this->m_error >>__METHOD__<<__s_ok;
	if (this->m_data.empty() == false)
		this->m_data.clear();

	this->Cfg().Load(); // no check of returned result, because Load() method applies default values in case of values cannot be read from the registry;

	using TSubKeys = ::shared::sys_core::storage::TSubKeys;
	TSubKeys sub_keys;
	if (__failed(TRegKeyEx::CSubKeys::Enum(Get_reg_router().Mru().Root(), sub_keys, this->m_error, false))) // full path of registry key is turned off;
		return this->Error();

	TRegKeyEx the_key;

	CString sub_key_path;
	CString html_path;

	for (uint32_t i_ = 0; i_ < sub_keys.size() && i_ < this->Cfg().Max_in_list(); i_++) {

		CTimestamp stamp((_pc_sz) sub_keys.at(i_)); // the name of sub-key is actually a timestamp as a string value;
		if (false == stamp.Is_valid())
			continue;

		sub_key_path = TString().Format(_T("%s\\%s"), Get_reg_router().Mru().Root(), (_pc_sz) sub_keys.at(i_));

		html_path = the_key.Value().GetString((_pc_sz) sub_key_path, Get_reg_router().Mru().Name());
		if (the_key.Error()) // the error is intentionally ignored;
			continue;

		MRU_data mru_data;
		mru_data.tm_stamp = stamp.Get();
		mru_data.cs_path  = html_path;
		if (false == mru_data.Is_valid())
			continue;

		try {
			this->m_data.insert(::std::make_pair(mru_data.tm_stamp, mru_data));
		}
		catch (const ::std::bad_alloc&) { this->m_error <<__e_no_memory; break; }

		the_key.Close(); // the sub-key path changes each iteration, registry key must be closed;
	}
	return this->Error();
}
err_code CMruStorage::Save (const MRU_data& mru_data) {
	mru_data;
	this->m_error >>__METHOD__<<__s_ok;

	if (mru_data.Is_valid() == false)
		return this->m_error <<__e_inv_arg = _T("Input MRU data is invalid;");

	CString cs_key = TString().Format(_T("%s\\%s"), Get_reg_router().Mru().Root(), (_pc_sz) CTimestamp::To_str(mru_data.tm_stamp));

	TRegKeyEx reg_key;
	if (__failed(reg_key.Open((_pc_sz) cs_key))) return this->m_error = reg_key.Error();
	if (__failed(reg_key.Value().Set((_pc_sz) cs_key, Get_reg_router().Mru().Name(), (_pc_sz)mru_data.cs_path)))
		this->m_error = reg_key.Error();

	if (this->Data().size() == this->Cfg().Max_in_list())
		this->Delete_the_last();
	
	return this->Error();
}

#pragma endregion