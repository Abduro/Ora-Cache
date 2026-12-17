/*
	Created by Tech_dog (ebontrop@gmail.com) on 16-Dec-2026 at 15:03:04.442, UTC+4, Batumi, Wednesday;
	This is data synchronization test project desktop GUI main window interface implementation file;
*/
#include "data.sync.window.h"
#include "data.sync.res.h"
#include "data.sync.layout.h"
#include "data.sync.view.h"

using namespace ::data::sync::app;

#pragma region cls::CAppWnd{}

CAppWnd:: CAppWnd(_pc_sz _p_cls_name) : TBase(_p_cls_name) {
	TBase::Handlers().Draw().Subscribe(this); TBase::Handlers().Live().Subscribe(this); TBase::Handlers().System().Subscribe(this);
	TBase::Handlers().Frame().Subscribe(this);
}
CAppWnd::~CAppWnd(void) {
	TBase::Handlers().Draw().Unsubscribe(this); TBase::Handlers().Live().Unsubscribe(this); TBase::Handlers().System().Unsubscribe(this);
	TBase::Handlers().Frame().Unsubscribe(this);
}

err_code CAppWnd::Create (void) {
	err_code n_result = __s_ok;

	using namespace ex_ui::popup::layout;

	CWndLayout layout; layout.Load(); // return error code is ignored;

	rect_t rc_ = layout();

	if (::IsRectEmpty(&rc_)) rc_ = layout.Autosize();
	if (::IsRectEmpty(&rc_)) return (m_error << __e_rect);

	CString cs_title; cs_title.LoadString(IDS_APP_CAP);

	// https://learn.microsoft.com/en-us/windows/win32/winmsg/extended-window-styles ;
	// https://learn.microsoft.com/en-us/windows/win32/winmsg/window-styles ;
	/*important*: do not use WS_EX_COMPOSITED style option! it leads to cyclic background erase events of the main window;
	*/
	static const dword_t dw_ext_style = WS_EX_OVERLAPPEDWINDOW | WS_EX_NOPARENTNOTIFY;
	static const dword_t dw_std_style = WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS;

	const // https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-createwindowexw ;
	HWND h_wnd = TWindow::Create(HWND_DESKTOP, &rc_, (_pc_sz) cs_title, dw_std_style, 0);
	if ( h_wnd == 0 )
		return (n_result = __LastErrToHresult());
	
	this->ShowWindow(SW_SHOW);
	return n_result;
}

err_code CAppWnd::Destroy (void) {
	err_code n_result = __s_ok;
	if (this->Is_valid()) {
		if (0 == TWindow::DestroyWindow()) // https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-destroywindow ;
			return (n_result = __LastErrToHresult());
	}
	return n_result;
}

bool CAppWnd::Is_valid (void) const { return !!TWindow::IsWindow(); }
const
CFrame&  CAppWnd::Frame (void) const { return this->m_frame; }
CFrame&  CAppWnd::Frame (void)       { return this->m_frame; }

#pragma region IEvtDraw_Impl{}

err_code CAppWnd::IEvtDraw_OnErase (const HDC _dev_ctx) {
	_dev_ctx;
	static bool  b_fst_time = false;
	if (false == b_fst_time) {
		// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setclasslongptra ;
		HBRUSH brush = ::CreateSolidBrush(ex_ui::theme::Get_current().Form().Bkgnd().States().Normal().Color());
		::SetClassLongPtr(*this, GCLP_HBRBACKGROUND, (LONG_PTR)brush);
		b_fst_time = true;
	}
	err_code n_result = __s_ok;  // does not hold this message, otherwise child windows will not be able to draw anything on this one;
	return   n_result;
}

// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-beginpaint ;
// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-endpaint ;

err_code CAppWnd::IEvtDraw_OnPaint (const w_param, const l_param) { // both input args are useless;
	using WTL::CPaintDC;
	using ex_ui::color::rgb::CFloat;

	CPaintDC dc_(*this);
	::shared::Get_View().OnDraw(dc_.m_hDC, dc_.m_ps.rcPaint); // *important*: the rectangle being sent is entire window client area!
	err_code n_result = __s_ok;  // this message is handled;
	return   n_result;
}

#pragma endregion
#pragma region IEvtLife_Impl{}

err_code CAppWnd::IEvtLife_OnClose (const w_param, const l_param) {

	using namespace ex_ui::popup::layout;

	CWndLayout layout; layout.Save(TBase::TWindow::m_hWnd); // error code is not important, because this function must return __s_false for closing this window;

	err_code n_result = __s_false;
	return   n_result;
}

err_code CAppWnd::IEvtLife_OnCreate (const w_param, const l_param) {
	err_code n_result = __s_false;
	::shared::Get_View().Parent() = *this;
	::shared::Get_View().OnCreate();
	TBase::Handlers().Menu().Subscribe(
	&::shared::Get_View());

	rect_t rc_client = {0};
	this->GetClientRect(&rc_client);

	::shared::Get_Layout().Window() = *this;     // ATL::CWindow operator is applied here;
	::shared::Get_Layout().Update(rc_client);

	TBase::m_error << __METHOD__ << __s_ok;
	return n_result;
}

err_code CAppWnd::IEvtLife_OnDestroy (const w_param, const l_param) {

	err_code n_result = __s_false;
	TBase::Handlers().Menu().Unsubscribe(
	&::shared::Get_View());
	 ::shared::Get_View().OnDestroy();

	return n_result;
}

#pragma endregion

err_code CAppWnd::IEvtSys_OnSysCmd (const w_param _w_param, const l_param) {
	
	err_code n_result = __s_false;
	switch (_w_param)
	{
	case IMsgSysEventSink::eSysCmd::eClose: {
			::PostQuitMessage(0);
		} break;
	}
	return  n_result;
}

#pragma region IEvtFrame_Impl{}

using eState = IFormEvtSink::eState;
using eEdges = IFormEvtSink::eEdges;

// https://learn.microsoft.com/en-us/windows/win32/inputdev/wm-activate ;
err_code CAppWnd::IEvtFrame_OnActivate(const w_param _flag, const l_param _h_target) {
	_flag; _h_target;
	TBase::m_error <<__METHOD__<<__s_ok;
	const bool b_activate = _flag != WA_INACTIVE;
	const HWND h_target = reinterpret_cast<HWND>(_h_target); h_target;
		TBase::m_error << ::shared::Get_View().OnActivate(b_activate);

	return TBase::Error();
}

err_code CAppWnd::IEvtFrame_OnSize (const eState _e_state, const SIZE) {

	err_code n_result = __s_false;

	switch (_e_state) {
		case eState::eRestored :
		case eState::eMaximized: {
			bool b_break = false;
			if (!b_break)
					b_break = true ;

			rect_t rect = {0};
			this->GetClientRect(&rect);
			// ToDo: does not work properly yet, needs to be checked;
			::shared::Get_Layout().Update(rect);
			::shared::Get_View().OnDraw(nullptr, rect); // calling the draw function for specific client area rectangle must be reviewed;

		} break;
	}
	return   n_result;
}

err_code CAppWnd::IEvtFrame_OnSizeInfo(MINMAXINFO& _info) {
	_info;
	// no saved preferemces in the registry store regarding minimum size of the window that is acceptable for correct layout of each page displaying;
	static const point_t pt_min_size = { 500, 400 };
	// https://learn.microsoft.com/en-us/windows/win32/api/winuser/ns-winuser-minmaxinfo ;
	_info.ptMinTrackSize = pt_min_size;
	return __s_ok;
}

err_code CAppWnd::IEvtFrame_OnSizing (const eEdges _edges, LPRECT _p_rect) {
	_edges; _p_rect;     // this rectangle is in screen coordinates of entire window, including non-client area;

	rect_t rc_client = {0};
	if (_p_rect && false) { // it doesn't work as expected because the input rectangle contains non-client area dimensions;
		rc_client = {0, 0, _p_rect->right - _p_rect->left, _p_rect->bottom - _p_rect->top};
		// https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-mapwindowpoints ;
		 if (0 == ::MapWindowPoints(HWND_DESKTOP, *this, (point_t*)&rc_client, sizeof(rect_t)/sizeof(point_t)))
			TBase::m_error.Last();
	}
	else
		if (0 == this->GetClientRect(&rc_client)) // https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getclientrect ;
			(TBase::m_error << __METHOD__).Last();

	if (TBase::m_error == false)
		TBase::m_error << ::shared::Get_Layout().Update(rc_client);
	if (TBase::m_error == false)
		::shared::Get_View().OnDraw(nullptr, rc_client);

	err_code n_result = __s_false;
	return   n_result;
}

#pragma endregion

#pragma endregion
#pragma region cls::CFrame{}

const
CFrame::CIcons& CFrame::Icons (void) const { return this->m_icons; }
CFrame::CIcons& CFrame::Icons (void)       { return this->m_icons; }

#pragma endregion
#pragma region cls::CFrame::CIcons{}

CFrame::CIcons::CIcons (void) : m_res_id(0), m_wnd(0) {}

err_code CFrame::CIcons::Set (const uint16_t _u_res_id) {
	return CFrame::CIcons::Set(_u_res_id, this->m_wnd);
}

#include "wnd.res.h"

err_code  CFrame::CIcons::Set (const uint16_t _u_res_id, const HWND _h_wnd) {
	_u_res_id; _h_wnd;
	if (0 == _h_wnd || false == !!::IsWindow(_h_wnd))
		return __e_hwnd;

	if (false == !!_u_res_id)
		return __e_inv_arg;

	using CIconRes = ::ex_ui::resource::CIcon; // otherwise, warning C4459: declaration of 'CIcon' hides global declaration, see declaration of 'WTL::CIcon';
	// actually WTL is not used by this project, it is necessary to check Ebo Pack dependencies and, if it is possible, to remove WTL from dependencies;

	/* https://learn.microsoft.com/en-us/windows/win32/winmsg/wm-seticon ;
	   there is no error handling: sending this message does not set the last error in case of failure;
	   the following reqs must be met:
	   the icon being referenced must have predefined icon size: 16x16 px for small icon and 32x32 px for the large one;
	*/
	::SendMessage(_h_wnd, WM_SETICON, 0, (l_param) CIconRes().Load(_u_res_id, 0));
	::SendMessage(_h_wnd, WM_SETICON, 1, (l_param) CIconRes().Load(_u_res_id, 1));

	return __s_ok;
}

CFrame::CIcons& CFrame::CIcons::operator <<(const HWND _h_wnd) { this->m_wnd = _h_wnd; return *this; }
CFrame::CIcons& CFrame::CIcons::operator <<(const uint16_t _res_id) { this->m_res_id = _res_id; this->Set(_res_id); return *this; }

#pragma endregion