#ifndef _SHARED_TIMER_H_INCLUDED
#define _SHARED_TIMER_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 3-Jan-2019 at 11:49:24p, UTC+7, Novosibirsk, Thursday;
	This is Ebo Pack shared lite library waitable timer interface declaration file.
	-----------------------------------------------------------------------------
	Original file is created for SfxSOA common timer object on 8-Dec-2010 at 1:49:00am, GMT+3, Rostov-on-Don, Wednesday;
*/
#include <chrono>
#include "shared.defs.h"
#include "sys.error.h"

namespace shared { namespace common { namespace timers {

	using namespace ::shared::types;
	using CError  = ::shared::sys_core::CError;
	using TError  = const CError;

	interface ISpent {
		virtual void  Put (_pc_sz) {}
	};

	interface IWaitable_Events {
		virtual void  IWaitable_OnComplete(void) = 0;
	};

	class CBase {
	protected:
		 CBase (IWaitable_Events&);
		 CBase (void) = delete; CBase (const CBase&) = delete; CBase (CBase&&) = delete;
		~CBase (void);

	public:
		virtual
		bool    Is_valid (void) const = 0; // ToDo: the pure virtuality is not necessary; the kid classes may simply override it;
		TError& Error (void) const;

	protected:
		CBase&  operator = (const CBase&) = delete; CBase& operator = (CBase&&) = delete;

		IWaitable_Events& m_sink;
		CError  m_error;
	};
	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setcoalescabletimer ; just for info;
	// https://www.thewatchpages.com/what-is-the-difference-between-a-chronograph-and-a-chronometer/ ;
	using time_point = ::std::chrono::time_point<::std::chrono::steady_clock>;
	class CChrono {
	public:
		CChrono (void); CChrono (const CChrono&) = delete; CChrono (CChrono&&) = delete; ~CChrono (void) = default;

		uint32_t Elapsed (void) const;  // gets elapsed time in microseconds;
		TError&  Error   (void) const;
		bool  Is_started (void) const;

		CString  Format (void) const;   // gets formatted string of elapsed time;

		err_code Start (void);
		err_code Stop (void);

	private:
		CChrono& operator = (const CChrono&) = delete; CChrono& operator = (CChrono&&) = delete;
		volatile bool m_started;

		time_point m_pt_start;
		time_point m_pt_stop ;

		CError m_error;
		uint32_t m_elapsed; // elapsed period of time in microseconds;
	};

	class CChrono_auto : public CChrono { typedef CChrono TBase;
	public:
		CChrono_auto (ISpent&);
		CChrono_auto (void) = delete; CChrono_auto (const CChrono_auto&) = delete; CChrono_auto (CChrono_auto&&) = delete; ~CChrono_auto (void);
	private:
		CChrono_auto& operator = (const CChrono_auto&) = delete;
		ISpent& m_out;
	};
	// https://learn.microsoft.com/en-us/windows/win32/winmsg/using-timers ;
	// standard timer is a timer that uses static timer procedure instead of handling WM_TIMER message by a window;
	// the procedure keeps timer identifier and callback pairs for multiple use of this class object;
	//
	class CProcTimer : public CBase { typedef CBase TBase;
	public:
	    CProcTimer (IWaitable_Events&); CProcTimer (void) = delete; CProcTimer (const CProcTimer&) = delete; CProcTimer (CProcTimer&&) = delete;
	   ~CProcTimer (void);

		virtual bool Is_valid (void) const override;

		err_code   Create (const UINT _u_ms); // time-out in milliseconds;
		err_code   Destroy(void);

	protected:
		UINT_PTR   m_tm_id; // timer identifier;

	private:
		CProcTimer& operator = (const CProcTimer&) = delete; CProcTimer& operator = (CProcTimer&&) = delete;
	};
	// https://learn.microsoft.com/en-us/windows/win32/api/threadpoollegacyapiset/nf-threadpoollegacyapiset-createtimerqueuetimer ;
	class CQueTimer : public CBase { typedef CBase TBase;
	public:
	    CQueTimer (IWaitable_Events&); CQueTimer (void) = delete; CQueTimer (const CQueTimer&) = delete; CQueTimer (CQueTimer&&) = delete;
	   ~CQueTimer (void);

	   err_code Create (const uint32_t _u_timeout); // creates a timer and sets a period of timer timeout in milliseconds;
	   err_code Destroy (void);

	   bool Is_valid (void) const;

	private:
		CQueTimer& operator = (const CQueTimer&) = delete; CQueTimer& operator = (CQueTimer&&) = delete;
		// https://learn.microsoft.com/en-us/previous-versions/windows/desktop/legacy/ms687066(v=vs.85) ;
		static void __stdcall Que_callback (void* this_ptr, uint8_t);

		HANDLE m_queue;
		HANDLE m_timer;
	};
	// https://learn.microsoft.com/en-us/windows/win32/sync/using-waitable-timer-objects ;
	// waitable timer creates a delay in the same thread as a caller runs in;
	// windows messages are kept for processing, i.e. message loop is created;
	//
	class CWaitable : public CBase { typedef CBase TBase;
	public:
	    CWaitable (IWaitable_Events&);
		CWaitable (void) = delete; CWaitable (const CWaitable&) = delete; CWaitable (CWaitable&&) = delete;
	   ~CWaitable (void);

		virtual bool Is_valid (void) const override; // valid for cases when timer handle is not null;

		err_code Delay  (const UINT _u_ms);          // sets timer delay in miliseconds;
		err_code Destroy (void);                     // closes a timer handle;

	protected:
		HANDLE m_timer;
	private:
		CWaitable& operator = (const CWaitable&) = delete; CWaitable& operator = (CWaitable&&) = delete;
	};
	
	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setcoalescabletimer ; just for info;
}}}

#endif/*_SHARED_TIMER_H_INCLUDED*/