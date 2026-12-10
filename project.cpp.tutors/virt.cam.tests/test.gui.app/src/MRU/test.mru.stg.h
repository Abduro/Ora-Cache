#ifndef _TEST_MRU_STG_H_INCLUDED
#define _TEST_MRU_STG_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 06-Dec-2026 at 20:44:52.270, UTC+4, Batumi, Sunday;
	This is MRU list data provider interface declaration file;
*/
#include "test.gui.reg.h"

namespace test { namespace app { namespace storage {

	using qword_t = ::shared::sys_core::storage::qword_t;

	struct MRU_data {
		qword_t tm_stamp = {0};
		CString cs_path;

		bool Is_valid (void) const { return !!this->tm_stamp && cs_path.IsEmpty() == false; }
		MRU_data& operator = (const MRU_data& _src) {
			this->tm_stamp = _src.tm_stamp;
			this->cs_path  = _src.cs_path;  return *this;
		}
	};

	typedef ::std::map<qword_t, MRU_data, ::std::greater<qword_t>> TMruData;

	class CMruStorage {
	public:
		class CCfg {
		static const dword_t n_def_max_in_menu =  5;
		static const dword_t n_def_max_in_list = 10;
		public:
			CCfg (void); CCfg (const CCfg&) = delete; CCfg (CCfg&&) = delete; ~CCfg (void) = default;

			TError& Error (void) const;
			err_code Load (void); // loads data from the registry;
			err_code Save (void); // saves data to the registry;

			dword_t  Max_in_menu (void) const;
			dword_t  Max_in_list (void) const;

		private:
			CCfg& operator = (const CCfg&) = delete; CCfg operator = (CCfg&&) = delete;
			CError m_error;
			dword_t n_max_in_menu;
			dword_t m_max_in_list;
		};

		CMruStorage (void); CMruStorage (const CMruStorage&) = delete; CMruStorage (CMruStorage&&) = delete; ~CMruStorage (void) = default;
		const
		CCfg&   Cfg (void) const;
		CCfg&   Cfg (void) ;
		const
		TMruData& Data (void) const;

		err_code Delete (const qword_t); // deletes an entry by timestamp provided;
		err_code Delete_the_last (void); // deletes the oldest item from the data cache; 'the last' means 'a data located before ::std::map::end()';

		TError& Error (void) const;

		err_code Load (void);
		err_code Save (const MRU_data&);

	private:
		CMruStorage& operator = (const CMruStorage&) = delete; CMruStorage& operator = (CMruStorage&&) = delete;
		CError    m_error; CCfg m_cfg;
		TMruData  m_data;
	};

}}}
#endif/*_TEST_MRU_STG_H_INCLUDED*/