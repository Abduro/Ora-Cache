/*
	Created by Tech_dog (ebontrop@gmail.com) on 29-Nov-2014 at 3:42:04a, GMT+3, Taganrog, Saturday;
	This is UIX library web browser control host window class implementation file.
	-----------------------------------------------------------------------------
	Adopted to v15 on 28-May-2018 at 9:17:50p, UTC+7, Phuket, Rawai, Monday;
*/
#include "web.ie.host.wnd.h"
#include "shared.dbg.h"

using namespace ::ex_ui::web::IE;
using namespace ::ex_ui::web::IE::core;

namespace ex_ui { namespace web { namespace IE { namespace core
{
namespace _impl {
	class CBrowser_Helper {
	public:
		 CBrowser_Helper (const HWND _h_host_wnd) : m_host_wnd(_h_host_wnd) {}
		 CBrowser_Helper (const CBrowser_Helper&) = delete; CBrowser_Helper (CBrowser_Helper&&) = delete;
		~CBrowser_Helper (void) {}

		bool FindHost (HWND hTarget) {
			if (nullptr == hTarget || !::IsWindow(hTarget))
				return false;
			// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getancestor ;
			for (HWND hWalk = hTarget; hWalk != nullptr; hWalk = ::GetAncestor(hWalk, GA_PARENT)) {
				if (this->m_host_wnd == hWalk)
					return true;
			}
			return false;
		}

		bool FindServer (HWND& _h_srv_wnd) {
			// https://docs.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-enumchildwindows ;
			return !!::EnumChildWindows(m_host_wnd, CBrowser_Helper::EnumChildren, (LPARAM)&_h_srv_wnd);
		}
		// https://docs.microsoft.com/en-us/previous-versions/windows/desktop/legacy/ms633493(v=vs.85) ;
		static bool_t __stdcall EnumChildren (HWND hwndChild, LPARAM lParam) {
			hwndChild; lParam;
			static _pc_sz lp_sz_cls[] = { _T("Shell Embedding"), _T("Shell DocObject View"), _T("Internet Explorer_Server")};

			if (lParam) {
				HWND* p_wnd = reinterpret_cast<HWND*>(lParam);
				if ( p_wnd )
				    *p_wnd = hwndChild;
			}

			bool_t  b_result = false;
			wchar_t w_buffer[32] = {0};
			// https://docs.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getclassnamew ;
			const INT n_result = ::GetClassNameW(hwndChild, w_buffer, _countof(w_buffer));
			if (0 != n_result) {
				b_result = true;
			}
			return b_result;
		}
	private:
		CBrowser_Helper& operator = (const CBrowser_Helper&) = delete; CBrowser_Helper& operator = (CBrowser_Helper&&) = delete;
		CWindow m_host_wnd;
	};

	class CMouse_Helper {
	public:
		CMouse_Helper (void){} CMouse_Helper (const CMouse_Helper&) = delete; CMouse_Helper (CMouse_Helper&&) = delete; ~CMouse_Helper (void) = default;
		CString Msg_to_str (const dword_t _msg) {
			CString cs_out;
			if (_msg == WM_MOUSEMOVE    ) cs_out = _T("WM_MOUSEMOVE");     if (_msg == WM_RBUTTONUP    ) cs_out = _T("WM_RBUTTONUP");     if (_msg == WM_MOUSEWHEEL   ) cs_out = _T("WM_MOUSEWHEEL");
			if (_msg == WM_LBUTTONDOWN  ) cs_out = _T("WM_LBUTTONDOWN");   if (_msg == WM_RBUTTONDBLCLK) cs_out = _T("WM_RBUTTONDBLCLK"); if (_msg == WM_XBUTTONDOWN  ) cs_out = _T("WM_XBUTTONDOWN");
			if (_msg == WM_LBUTTONUP    ) cs_out = _T("WM_LBUTTONUP");     if (_msg == WM_MBUTTONDOWN  ) cs_out = _T("WM_MBUTTONDOWN");   if (_msg == WM_XBUTTONUP    ) cs_out = _T("WM_XBUTTONUP");
			if (_msg == WM_LBUTTONDBLCLK) cs_out = _T("WM_LBUTTONDBLCLK"); if (_msg == WM_MBUTTONUP    ) cs_out = _T("WM_MBUTTONUP");     if (_msg == WM_XBUTTONDBLCLK) cs_out = _T("WM_XBUTTONDBLCLK");
			if (_msg == WM_RBUTTONDOWN  ) cs_out = _T("WM_RBUTTONDOWN");   if (_msg == WM_MBUTTONDBLCLK) cs_out = _T("WM_MBUTTONDBLCLK"); if (_msg == WM_MOUSEHWHEEL  ) cs_out = _T("WM_MOUSEHWHEEL");
			cs_out = TString().Format(_T("%s (%u)"), (_pc_sz) cs_out, _msg);
			return cs_out;
		}
	private:
		CMouse_Helper& operator = (const CMouse_Helper&) = delete; CMouse_Helper& operator = (CMouse_Helper&&) = delete;
	};

	class CWnd_Ext {
	public:
		CWnd_Ext (void) {} CWnd_Ext (const CWnd_Ext&) = delete; CWnd_Ext (CWnd_Ext&&) = delete; ~CWnd_Ext (void) = default;
		CWnd_Ext (const HWND _target);

		void SetBrowserChildrenVisible(HWND hAxHost, BOOL bShow)
		{
			int nCmdShow = bShow ? SW_SHOW : SW_HIDE;
			::ShowWindow(hAxHost, nCmdShow);
			::EnumChildWindows(
				hAxHost,
				[](HWND hChild, LPARAM lParam) -> BOOL
				{
					::ShowWindow(hChild, static_cast<int>(lParam));
					return TRUE; // continue enumerating all descendants
				},
				static_cast<LPARAM>(nCmdShow)
			);
		}
	private:
		CWnd_Ext& operator = (const CWnd_Ext&) = delete; CWnd_Ext& operator = (CWnd_Ext&&) = delete;
		CWindow  m_target;
	};

	HHOOK&  GetKeyboardHook_Ref (void)
	{
		static HHOOK m_msg_filter = 0;
		return m_msg_filter;
	}

	HHOOK&  GetMouseHook_Ref (void)
	{
		static HHOOK m_msg_filter = 0;
		return m_msg_filter;
	}

	static LRESULT __stdcall KeyboardHandler_Func (INT nCode, WPARAM wParam, LPARAM lParam); // https://learn.microsoft.com/en-us/windows/win32/winmsg/lowlevelkeyboardproc ;
	static LRESULT __stdcall MouseEvtHandler_Func (INT nCode, WPARAM wParam, LPARAM lParam); // https://learn.microsoft.com/en-us/windows/win32/winmsg/mouseproc ;

	class CKbrdHandler_Cache { typedef ::std::map<HWND, CComPtr<IOleInPlaceActiveObject> >  TCache;
	public:
		 CKbrdHandler_Cache (void) { this->m_error >>__CLASS__<<__METHOD__<<__e_not_inited; }
		 CKbrdHandler_Cache (const CKbrdHandler_Cache&) = delete;
		 CKbrdHandler_Cache (CKbrdHandler_Cache&&) = delete;
		~CKbrdHandler_Cache (void) {
			if (!m_cache.empty()) m_cache.clear();
		}

		TError&  Error (void) const { return this->m_error; }

		err_code Handle (PMSG pMsg) {
			pMsg;
			this->m_error <<__METHOD__<<__s_false; // not handled;

			if (nullptr == pMsg || m_cache.empty())
				return this->Error();

			for (TCache::iterator it_ = m_cache.begin(); it_ != m_cache.end(); ++it_)
			{
				const HWND hWnd = it_->first;
				if (!::IsChild(hWnd, pMsg->hwnd) && hWnd != pMsg->hwnd)
					continue;
				::ATL::CComPtr<IOleInPlaceActiveObject>& obj_ref = it_->second;
				if (!obj_ref)
					continue;
				this->m_error << obj_ref->TranslateAccelerator(pMsg);
				if (this->m_error !=__s_ok)
					continue;
				::memset((void*)pMsg, 0, sizeof(MSG));
				this->m_error <<__s_ok; // marks the input message is handled;
				break;
			}
			return this->Error();
		}
		err_code Register (const HWND hWnd, const ::ATL::CComPtr<IOleInPlaceActiveObject> act_obj_ref) {
			this->m_error <<__METHOD__<<__s_ok;
			try {
				m_cache[hWnd] = act_obj_ref;
			}
			catch (::std::bad_alloc&) { return this->m_error <<__e_no_memory; }

			if (0 < m_cache.size() && nullptr == GetKeyboardHook_Ref())
			{	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setwindowshookexW ;
				HHOOK& hook_ref = GetKeyboardHook_Ref();
				hook_ref = ::SetWindowsHookEx(
					WH_KEYBOARD_LL, KeyboardHandler_Func, ::ATL::_AtlBaseModule.GetModuleInstance(), ::GetCurrentThreadId()
				);
				if (nullptr == hook_ref)
					this->m_error.Last();
			}
			return this->Error();
		}
		err_code Unregister (const HWND hWnd) {
			this->m_error <<__METHOD__<<__s_ok;

			TCache::iterator it_ = m_cache.find(hWnd);
			if (m_cache.end() == it_)
				return this->Error();
			it_->second = nullptr; // it is required, otherwise, the access violation error may occur;
			m_cache.erase(it_);
			if (m_cache.empty() && nullptr != GetKeyboardHook_Ref())
			{	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-unhookwindowshookex ;
				if (false == !!::UnhookWindowsHookEx(GetKeyboardHook_Ref()))
					this->m_error.Last();
				GetKeyboardHook_Ref() = 0;
			}
			return this->Error();
		}
	private:
		CKbrdHandler_Cache& operator = (CKbrdHandler_Cache&&) = delete;
		CKbrdHandler_Cache& operator = (const CKbrdHandler_Cache&) = delete;

		TCache m_cache;
		CError m_error;
	};

	using ex_ui::web::IE::IWbEvtHandler;
	class CMouseHandler_Cache { typedef ::std::map<HWND, IWbEvtHandler*> TCache;
	public:
		 CMouseHandler_Cache (void){ this->m_error >>__CLASS__<<__METHOD__<<__e_not_inited; }
		 CMouseHandler_Cache (const CMouseHandler_Cache&) = delete;
		 CMouseHandler_Cache (CMouseHandler_Cache&&) = delete;
		~CMouseHandler_Cache (void){
			if (!m_cache.empty()) m_cache.clear();
		}

		TError&  Error (void) const { return this->m_error; }

		err_code Handle (PMOUSEHOOKSTRUCT pMouseData, const dword_t dwMessage) {
			pMouseData; dwMessage;
			this->m_error <<__METHOD__<<__s_false; // the input mouse data is not handled;

			if (!pMouseData || m_cache.empty())
				return this->Error();
			/* the key is the always the host window, because it subscribes to mouse hook itself on create event;
			   targeted window handle:
			   (1) if JavaScript function is executed on mouse event, the window handle is 'Internet Explorer_Server' the most child window;
			   (2) otherwise, it is the handle of the window which owns the shortcut menu, i.e. it is the app window, the handle is set to TrackPopupMenuEx()
			       or a window (system) menu is in use; in such case WM_MENUSELECT message is sent to the app window;
			*/
			for (TCache::iterator it_ = m_cache.begin(); it_ != m_cache.end(); ++it_) {

				if (false == !!::IsWindowVisible(pMouseData->hwnd))
					continue;

				HWND const wnd_host = it_->first; // the window handle that subscribes to mouse hook; that is the CAxWindow (the host) window handle; it is the key in subscribers' map;
				if (false == !!::IsWindowVisible(wnd_host))
					continue;

			//	__trace_info_3(_T("the host = %s, menu owner = %s"), TString().__address_of(wnd_host), TString().__address_of(pMouseData->hwnd));
			//	// finds the browser control window;
				const bool b_filter[] = {
					CBrowser_Helper(wnd_host).FindServer(pMouseData->hwnd),
					CBrowser_Helper(wnd_host).FindHost(pMouseData->hwnd)
				};
				if (b_filter[0] == false && // web control of the host does not handle mouse events;
					b_filter[1] == false)   // current host window is not a parent of the target winow;
					continue;
				__trace_info_3(_T("the host = %s, message: %s"), TString().__address_of(wnd_host), (_pc_sz) CMouse_Helper().Msg_to_str(dwMessage));

				IWbEvtHandler* const handler_ = it_->second;
				if (!handler_)
					break;
				MSG msg  = {pMouseData->hwnd, dwMessage, 0, 0, 0, pMouseData->pt};
				this->m_error << handler_->WbEvt_OnMouseMessage(msg);
				if (this->m_error == __s_ok)
					break; // marks the input message is handled;
			}
			return this->Error();
		}
		err_code Register (const HWND hWnd, IWbEvtHandler* const pHandler) {
			hWnd; pHandler;
			this->m_error <<__METHOD__<<__s_ok;

			try {
				m_cache[hWnd] = pHandler;
			}
			catch(::std::bad_alloc&){ return this->m_error <<__e_no_memory; }

			HHOOK&  hook_ref = GetMouseHook_Ref();
			if (0 < m_cache.size() && nullptr == hook_ref)
			{	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setwindowshookexa ;
				hook_ref = ::SetWindowsHookEx(
								WH_MOUSE, MouseEvtHandler_Func, ::ATL::_AtlBaseModule.GetModuleInstance(), ::GetCurrentThreadId()
							);
				if (nullptr == hook_ref)
					this->m_error.Last();
			}
			return  this->Error();
		}
		err_code Unregister (const HWND hWnd) {
			hWnd;
			this->m_error <<__METHOD__<<__s_ok;

			TCache::iterator it_ = m_cache.find(hWnd);
			if (m_cache.end() == it_)
				return this->Error();

			m_cache.erase(it_);
			HHOOK&  hook_ref = GetMouseHook_Ref();
			if (m_cache.empty() && nullptr != hook_ref)
			{
				if (false == !!::UnhookWindowsHookEx(hook_ref))
					this->m_error.Last();
				hook_ref = nullptr; // ignores possible unsubscription error;
			}
			return this->Error();
		}

	private:
		CMouseHandler_Cache& operator = (const CMouseHandler_Cache&) = delete;
		CMouseHandler_Cache& operator = (CMouseHandler_Cache&&) = delete;
		TCache m_cache;
		CError m_error;
	};

	CKbrdHandler_Cache& KbrdHandler_GetCacheObject (void)
	{
		static CKbrdHandler_Cache cache;
		return cache;
	}

	CMouseHandler_Cache& MouseHandler_GetCacheObject (void)
	{
		static CMouseHandler_Cache cache;
		return cache;
	}

	// https://learn.microsoft.com/en-us/windows/win32/winmsg/keyboardproc << this procedure does not allow to handle keyboard event, just only virtual code of the key;
	// https://learn.microsoft.com/en-us/windows/win32/winmsg/lowlevelkeyboardproc ;
	static LRESULT __stdcall KeyboardHandler_Func (INT nCode, WPARAM wParam, LPARAM lParam) {
		nCode; wParam; lParam;
		const HHOOK hHook = GetKeyboardHook_Ref();
		if (HC_ACTION != nCode)
			return ::CallNextHookEx(hHook, nCode, wParam, lParam);
		// https://learn.microsoft.com/en-us/windows/win32/api/winuser/ns-winuser-kbdllhookstruct ;
		KBDLLHOOKSTRUCT* p_struct = {0};
		p_struct = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
		if (p_struct) {
			// https://learn.microsoft.com/en-us/windows/win32/inputdev/virtual-key-codes << WPARAM holds one of these codes;
			// https://learn.microsoft.com/en-us/windows/win32/api/winuser/ns-winuser-msg ;
			MSG msg = {0};
			msg.message = static_cast<UINT>(wParam);
			msg.wParam  = wParam;
			msg.lParam  = p_struct->flags;

			KbrdHandler_GetCacheObject().Handle(&msg);
		}
		return ::CallNextHookEx(hHook, nCode, wParam, lParam);
	}
	static LRESULT __stdcall MouseEvtHandler_Func (INT nCode, WPARAM wParam, LPARAM lParam)
	{
		const HHOOK hHook = GetMouseHook_Ref();
		if (HC_ACTION != nCode)
			return ::CallNextHookEx(hHook, nCode, wParam, lParam);

		// https://learn.microsoft.com/en-us/windows/win32/api/winuser/ns-winuser-mousehookstruct ;
		// https://learn.microsoft.com/en-us/windows/win32/inputdev/wm-nchittest ;
		PMOUSEHOOKSTRUCT pMsg =  reinterpret_cast<PMOUSEHOOKSTRUCT>(lParam);
		if (pMsg) {
		/* https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-windowfrompoint ;
		   The WindowFromPoint function does not retrieve a handle to a hidden or disabled window, even if the point is within the window.
		   An application should use the ChildWindowFromPoint function for a nonrestrictive search.
		*/
			HWND hTarget = ::WindowFromPoint(pMsg->pt);
			if ((WM_MOUSEFIRST < wParam && wParam <= WM_MOUSELAST) && // there is no interest of mouse movement over HTML document content;
				hTarget != nullptr)
			{
				pMsg->hwnd = hTarget;
				MouseHandler_GetCacheObject().Handle(pMsg, (DWORD)wParam);
			}
		}
		return ::CallNextHookEx(hHook, nCode, wParam, lParam);
	}

	class CGuid_Wrap {
	public:
		 CGuid_Wrap (void) : m_p_guid(0) { this->m_error >>__CLASS__<<__METHOD__<<__e_not_inited; this->Set(); }
		 CGuid_Wrap (const CGuid_Wrap&) = delete; CGuid_Wrap (CGuid_Wrap&&) = delete;
		~CGuid_Wrap (void) {
			this->Clear();
		}

		err_code Clear (void) {
			this->m_error <<__METHOD__<<__s_ok;
			if (this->m_p_guid) {
				// https://learn.microsoft.com/en-us/windows/win32/api/combaseapi/nf-combaseapi-cotaskmemfree ;
				::CoTaskMemFree(this->m_p_guid); // returns no error;
				this->m_p_guid = 0;
			}
			return this->Error();
		}
		TError&  Error (void) const { return this->m_error; }
		bool  Is_valid (void) const { return this->Get() != 0; }

		wchar_t* Get (void) const { return this->m_p_guid; }
		err_code Set (void) {
			this->m_error <<__METHOD__<< ::StringFromCLSID(CLSID_WebBrowser, &this->m_p_guid);
			return this->Error();
		}

		CGuid_Wrap& operator = (const CGuid_Wrap&) = delete; CGuid_Wrap& operator = (CGuid_Wrap&&) = delete;

		wchar_t* const operator ()(void) const { return this->Get(); }
		operator wchar_t* const (void) const { return this->Get(); }

	private:
		wchar_t* m_p_guid;
		CError   m_error ;
	};
#if defined(__use_untrusted_clients)
#include <Objsafe.h>
	err_code RegisterSafeCtrl (CComPtr<IUnknown>& pCtrl) {
		if (!pCtrl)
			return __e_inv_arg;
		
		CComQIPtr<IObjectSafety> pSafe = pCtrl;
		if (!pSafe)
			return __e_not_impl;

		dword_t dwSupportedOptions = 0;
		dword_t dwEnabledOptions   = 0;
		err_code h_result = pSafe->GetInterfaceSafetyOptions(__uuidof(IDispatch), &dwSupportedOptions, &dwEnabledOptions);
		if (__failed(h_result))
			return  h_result;

		bool bSetSafeOptions = false;
		if ((INTERFACESAFE_FOR_UNTRUSTED_CALLER & dwSupportedOptions) && !(INTERFACESAFE_FOR_UNTRUSTED_CALLER & dwEnabledOptions))
		{
			dwEnabledOptions |= INTERFACESAFE_FOR_UNTRUSTED_CALLER;
			bSetSafeOptions   = true;
		}
		if ((INTERFACESAFE_FOR_UNTRUSTED_DATA & dwSupportedOptions) && !(INTERFACESAFE_FOR_UNTRUSTED_DATA & dwEnabledOptions))
		{
			dwEnabledOptions |= INTERFACESAFE_FOR_UNTRUSTED_DATA;
			bSetSafeOptions   = true;
		}
		if(bSetSafeOptions)
		{
			h_result = pSafe->SetInterfaceSafetyOptions(__uuidof(IDispatch), dwEnabledOptions, dwEnabledOptions);
		}
		return  h_result;
	}
#endif

	err_code GetBrowserObject (CAxWindow& _host, CComPtr<IWebBrowser2>& _browser_obj)
	{
		CComPtr<IUnknown> pControl;

		err_code h_result = _host.QueryControl(&pControl);
		if (__succeeded(h_result)) {
			h_result = pControl->QueryInterface(IID_IWebBrowser2, (void**)&_browser_obj);
		}
		return h_result;
	}
}
}}}} using namespace _impl;

#pragma region cls::CBrowserHost{}

CBrowserHost::CBrowserHost (IWbEvtHandler& evt_ref) :  m_evt_handler(evt_ref), m_bDoNotNotify(false), m_bStreamObject(false) {
	this->m_error >>__CLASS__<<__METHOD__<<__s_ok;
	this->Sinks() << &evt_ref;
}

err_code CBrowserHost::CreateObject(const HWND hParent, const rect_t& rcArea, TSvcProvider& pProvider, const bool bVisible) {
	hParent; rcArea; pProvider; bVisible;
	this->m_error <<__METHOD__<<__s_ok;

	if (!::IsWindow(hParent))
		return this->m_error <<__e_hwnd;

	if (TBrowserHost::IsWindow())
		return this->m_error << (err_code)TErrCodes::eObject::eExists = TString().Format(_T("The object of class '%s' does exist"), (_pc_sz)__CLASS__);

	rect_t rc_ = rcArea;
	CGuid_Wrap brw_guid;
	if (brw_guid.Is_valid() == false)
		return this->m_error = brw_guid.Error();

	const dword_t dStyle = (bVisible ? WS_VISIBLE : 0) | WS_CHILD;
	const HWND hBrowser = TBrowserHost::Create(hParent, rc_, brw_guid, dStyle);
	if (nullptr == hBrowser) {
		this->m_error.Last(); return this->Error();
	}
	// (1) it is very important to attach all event sinks to this host window handle;
	// taking into account this host window is created successfully, there's no need for checking possible errors that may occur during 'Attach' operation;
	this->Sinks() << *this;

	this->m_error << TBrowserHost::CreateControl(brw_guid);
	if (this->m_error)
		return this->m_error;

	CComPtr<IUnknown> pControl;
	this->m_error << TBrowserHost::QueryControl(&pControl);
	if (this->m_error)
		return this->m_error;

	// (2) Important step: an advising to web browser control *must* be made *once*, exactly at this point after creating host window;
	this->m_error << this->Sinks().GetBrwSink().Advise();

#if defined(__use_untrusted_clients)
	this->m_error << RegisterSafeCtrl(pControl);
#endif
	if (pProvider)
	{
		CComPtr<IUnknown> pHost;
		this->m_error << TBrowserHost::QueryHost(&pHost);
		if (pHost)
		{
			CComQIPtr<IObjectWithSite> pObject;
			this->m_error << pHost.QueryInterface(&pObject);
			if (pObject)
				pObject->SetSite(pProvider);
		}
	}
	
	CComQIPtr<IWebBrowser2> pWebBrowser;
	this->m_error << pControl.QueryInterface(&pWebBrowser);
	if (pWebBrowser)
		pWebBrowser->QueryInterface(IID_IOleInPlaceActiveObject, (void**)&this->m_act_object);

	if (m_act_object)
	KbrdHandler_GetCacheObject().Register(TBrowserHost::m_hWnd, m_act_object);
	MouseHandler_GetCacheObject().Register(TBrowserHost::m_hWnd, &m_evt_handler);

	if (this->Error())
		return this->Error();
	// https://learn.microsoft.com/en-us/windows/win32/api/oleidl/nn-oleidl-iolewindow ;
	// https://learn.microsoft.com/en-us/windows/win32/api/oleidl/nn-oleidl-ioleinplaceobject ;
	// https://learn.microsoft.com/en-us/windows/win32/api/oleidl/nf-oleidl-ioleinplaceobject-setobjectrects ;
	CComPtr<IOleInPlaceObject> spInPlace;
	this->m_error << TBrowserHost::QueryControl(IID_PPV_ARGS(&spInPlace));
	if (this->Error() == false) {
		this->m_error << spInPlace->SetObjectRects(&rc_, &rc_);
	}
	// https://learn.microsoft.com/en-us/cpp/atl/reference/iaxwinambientdispatch-interface ;
	CComQIPtr<IAxWinAmbientDispatch> spAmb;
	this->m_error << TBrowserHost::QueryHost(&spAmb);

	if (this->m_error == __s_ok)
	{
		spAmb->put_AllowContextMenu(var_false);
		spAmb->put_DocHostFlags( DOCHOSTUIFLAG_DIALOG
		                       | DOCHOSTUIFLAG_NO3DBORDER 
		                       | DOCHOSTUIFLAG_THEME
		                       | DOCHOSTUIFLAG_DISABLE_HELP_MENU
		                       | DOCHOSTUIFLAG_SCROLL_NO
		                       | DOCHOSTUIFLAG_DPI_AWARE);
	}
	return this->Error();
}

TError&  CBrowserHost::Error (void) const { return this->m_error; }

err_code CBrowserHost::Refresh (void) {
	this->m_error <<__METHOD__<<__s_ok;

	if (false == !!TBrowserHost::IsWindow())
		return this->m_error <<__e_not_inited;

	rect_t rect = {0};
	TBrowserHost::GetClientRect(&rect);
	rect.right += 1; TBrowserHost::MoveWindow(&rect);
	rect.right -= 1; TBrowserHost::MoveWindow(&rect);

	return this->Error();
}
const
TWebEvtSinks& CBrowserHost::Sinks (void) const { return this->m_evt_sinks; }
TWebEvtSinks& CBrowserHost::Sinks (void)       { return this->m_evt_sinks; }

#pragma endregion
#pragma region event handlers

LRESULT CBrowserHost::OnClose (UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled) {
	uMsg; wParam; lParam; bHandled;
	// It is very important to unadvise all web browser event sinks right here;
	this->Sinks().Unadvise();

	KbrdHandler_GetCacheObject().Unregister(TBrowserHost::m_hWnd);
	MouseHandler_GetCacheObject().Unregister(TBrowserHost::m_hWnd); this->m_act_object = nullptr;
	return 0;
}

LRESULT CBrowserHost::OnCreate (UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled) {
	uMsg; wParam; lParam; bHandled;
#if (0)
	static _pc_sz lp_sz_cls[] = { _T("Shell Embedding"), _T("Shell DocObject View"), _T("Internet Explorer_Server")};
	const HWND h_emb = ::FindWindowExW(*this, 0, lp_sz_cls[0], 0);
	if (nullptr != h_emb) {
		const HWND h_shell = ::FindWindowExW(h_emb, 0, lp_sz_cls[1], 0);
		if (nullptr != h_shell) {
		}
	}
#endif
	return 0;
}

LRESULT CBrowserHost::OnErase (UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled) {
	uMsg; wParam; lParam; bHandled;
	return 1;
}

LRESULT CBrowserHost::OnRedirect (UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled) {
	uMsg; wParam; lParam; bHandled;
	if (VT_BSTR != m_async_data.vt || nullptr == m_async_data.bstrVal)
		return 0;

	CComPtr<IUnknown> spUnk;
	err_code n_result = TBrowserHost::QueryControl(&spUnk);
	if (__succeeded(n_result))
	{
		CComQIPtr<IWebBrowser2> spWeb;
		n_result = spUnk.QueryInterface(&spWeb);

		if (__succeeded(n_result) && spWeb)
		{
		//	this->Events().Advise();
			m_bDoNotNotify = true;
			n_result = spWeb->Navigate2(&m_async_data, 0, 0, 0, 0);
			m_bDoNotNotify = false;
		}
	}
	return 0;
}

LRESULT CBrowserHost::OnSize (UINT uMsg, WPARAM wParam, LPARAM lParam, bool_t& bHandled) {
	uMsg; wParam; lParam; bHandled;
	// https://learn.microsoft.com/en-us/windows/win32/winmsg/wm-size ;
	const SIZE size = { LOWORD(lParam), HIWORD(lParam) };
	
	CComPtr<IOleInPlaceObject> spInPlace;

	err_code n_result = TBrowserHost::QueryControl(IID_PPV_ARGS(&spInPlace));
	if (__succeeded(n_result) && nullptr != spInPlace) {

		rect_t rect = {0, 0, size.cx, size.cy};
		n_result = spInPlace->SetObjectRects(&rect, &rect);
	}

	return 0;
}

#pragma endregion
#pragma region properties

err_code CBrowserHost::SetBackColor (const COLORREF _clr) {
	_clr;
	this->m_error <<__METHOD__<<__s_ok;

	CBrowser_Helper helper(*this);
	HWND hwnd_server = nullptr;

	if (false == helper.FindServer(hwnd_server))
		return this->Error();

	if (nullptr != hwnd_server && ::IsWindow(hwnd_server)) {
		// https://docs.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setclasslongptrw ;
		HBRUSH brush = ::CreateSolidBrush(_clr);
		if (0 == ::SetClassLongPtr(hwnd_server, GCLP_HBRBACKGROUND, (LONG_PTR)brush)) // brush being set must be *destroyed* on window closing;
			this->m_error.Last();
		else {
			::InvalidateRect(hwnd_server, 0, true);
			::UpdateWindow(hwnd_server);
		}
	}
	return this->Error();
}
#if	0/*(_WIN32_IE >= _WIN32_IE_IE60SP2)*/

// https://learn.microsoft.com/en-us/previous-versions/windows/internet-explorer/ie-developer/platform-apis/ms537168(v=vs.85) ;
// https://learn.microsoft.com/en-us/previous-versions/windows/internet-explorer/ie-developer/platform-apis/ms537169(v=vs.85) ;
err_code CBrowserHost::EnableFeature (const dword_t dwFeature, const bool bEnabled, const dword_t dwScope) {
	this->m_error <<__METHOD__<<__s_ok;

	CComPtr<IWebBrowser2> browser;
	this->m_error << GetBrowserObject(*this, browser);
	if (this->m_error == false) {
		this->m_error << ::CoInternetSetFeatureEnabled((INTERNETFEATURELIST) dwFeature, dwScope, bEnabled);
	}
	return this->Error();
}

// https://learn.microsoft.com/en-us/previous-versions/windows/internet-explorer/ie-developer/platform-apis/ms537164(v=vs.85) ;
err_code CBrowserHost::IsFeatureEnabled (const dword_t dwFeature, const dword_t dwScope) {
	this->m_error <<__METHOD__<<__s_ok;

	CComPtr<IWebBrowser2> browser;
	this->m_error << GetBrowserObject(*this, browser);
	if (this->m_error == false) {
		this->m_error << ::CoInternetIsFeatureEnabled((INTERNETFEATURELIST) dwFeature, dwScope); //__s_ok: enabled, __s_false: disabled, otherwise, the error code;
	}
	return this->Error();
}

#endif
#pragma endregion