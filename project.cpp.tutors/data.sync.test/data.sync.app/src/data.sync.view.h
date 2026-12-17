#ifndef _DATA_SYNC_VIEW_H_INCLUDED
#define _DATA_SYNC_VIEW_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 17-Dec-2026 at 08:23:56.259, UTC+4, Batumi, Thursday;
	This is data synchronization project main view interface declaration file.
*/
#include "data.sync.defs.h"
#include "sfx.tabs.ctrl.h"

namespace data { namespace sync { namespace app { using namespace ::data::sync::defs;

	using CTabbed  = ex_ui::controls::sfx::tabbed::CControl;
	using CTabPage = ex_ui::controls::sfx::tabbed::CPage;

	class CPages {
	public:
		 CPages (void); CPages (const CPages&) = delete; CPages (CPages&&) = delete;
		~CPages (void);

		err_code  At_1st(void) ;       // this is just *before* creating tabbed control window: all tabs and their pages must be formatted and added;
		TError&   Error (void) const;
		const
		CTabbed&  Get (void) const;
		CTabbed&  Get (void) ;
		bool Is_valid (void) const;    // validates each page window handle;

		err_code  OnCreate (void) ;
		err_code  OnDestroy(void) ;

	private:
		CPages& operator = (const CPages&) = delete; CPages& operator = (CPages&&) = delete;
		mutable
		CError  m_error;
		CTabbed m_tabs;
	};

	class CView : public IMenuEvtSink {
	public:
		CView (void); CView (const CView&) = delete; CView (CView&&) = delete; ~CView (void);

		virtual err_code IEvtMenu_OnPopup (const HMENU _h_menu, const uint32_t _n_index, const bool _b_wnd_menu) override final; // is for using 'Recent' menu update;

		// the below method is never called due to a shortcut menu is declared as submenu of a menubar in resources of this executable;
		virtual err_code IEvtMenu_OnSelect (const uint32_t _cmd_id, const uint32_t _flags) override final; // is intended for calling JavaScript functions;
		virtual err_code IEvtMenu_OnSelect (const uint32_t _submenu_ndx, const uint32_t _flags, void* const _menu_handle) override final; // this works;

		TError&   Error (void) const;

		err_code  OnActivate (const bool _yes_or_no);
		err_code  OnCreate (void);     // it is supposed that the parent/main window handle is already set;
		err_code  OnDestroy(void);     // it should be called from main window destroy event handler;
		err_code  OnDraw (const HDC, const rect_t& _drw_area);
		const
		CPages&   Pages (void) const;
		CPages&   Pages (void) ;
		const
		CWindow&  Parent (void) const; // this is main window handle actually; (ro)
		CWindow&  Parent (void) ;      // this is main window handle actually; (rw)

		CView& operator <<(const HWND _h_app_wnd);

	private:
		CView& operator = (const CView&) = delete; CView& operator = (CView&&) = delete;
		mutable
		CError    m_error;
		CPages    m_pages;
		CWindow   m_parent;  // this is the main window handle wrapper of this app;
	};
}}}

typedef ::data::sync::app::CView TView;

namespace shared {
	TView&  Get_View (void); // all references to the target/this view are requested from main thread, that means sync access is acceptable;
}

#endif/*_DATA_SYNC_VIEW_H_INCLUDED*/