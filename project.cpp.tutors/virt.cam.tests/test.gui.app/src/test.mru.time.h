#ifndef _TEST_MRU_TIME_H_INCLUDED
#define _TEST_MRU_TIME_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 07-Dec-2026 at 11:06:53.913, UTC+4, Batumi, Monday;
	This is MRU list item timestamp wrapper interface declaration file;
*/
#include "test.mru.stg.h"
namespace test { namespace gui { namespace MRU {
	using namespace ::test::app;
	using qword_t = ::shared::sys_core::storage::qword_t;

	class CTimestamp {
	public:
		CTimestamp (const qword_t = 0ULL); CTimestamp (const CTimestamp&); CTimestamp (CTimestamp&&); ~CTimestamp (void) = default;
		CTimestamp (_pc_sz _p_value);

		qword_t Current (void);         // sets this timestamp to current system time;
		qword_t Get (void) const;

		static bool Is_hex (_pc_sz _p_value);   // checks a hex-prefix '0x';
		static bool Is_valid (_pc_sz _p_value); // required length of a string (eaquals to 16 symbols' count), hexidecimal format is taken into account;
		static
		bool    Is_valid (const qword_t);
		bool    Is_valid (void) const;

		bool    Set (const qword_t);    // returns 'true' in case of value change;
		static
		bool    To_qword (_pc_sz _in_value, qword_t& _out_value); // converts string value to qword_t, returns 'true' on success; hexadecimal format of input value is auto-recognized;
		bool    To_qword (_pc_sz _in_value);

		static  err_code To_sys_time (_pc_sz _p_stamp, CError&, SYSTEMTIME& _result);
		static  err_code To_sys_time (const qword_t _stamp, CError&, SYSTEMTIME& _result);
		static
		CString To_str (const qword_t, const bool _b_hex = true);
		CString To_str (const bool _b_hex = true) const;
		static
		CString To_str (const SYSTEMTIME&);

		CTimestamp& operator = (const CTimestamp&);
		CTimestamp& operator = (CTimestamp&&);
		CTimestamp& operator <<(const qword_t _value);
		CTimestamp& operator <<(_pc_sz _p_value);

		operator const qword_t (void) const;

	private:
		qword_t  m_value;
	};

}}}

#endif/*_TEST_MRU_TIME_H_INCLUDED*/