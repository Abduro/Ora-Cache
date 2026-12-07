#ifndef _HANDLER_MENU_H_INCLUDED
#define _HANDLER_MENU_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 27-Oct-2024 at 23:56:48.387, UTC+4, Batumi, Sunday;
	This is Ebo Pack shared menu message handler interface declaration file;
*/
#include "handler.base.h"

namespace ex_ui { namespace message { namespace handlers { namespace menu { // window manu bar and menu itself is controlled by the system, thus frame is used;

	// returns __s_ok if message is handled, if not handled __s_false is returned, otherwise the error code;
	interface IMenuEventSink {

		virtual err_code  IEvtMenu_OnAccel (const uint32_t _u_id) {
			_u_id;
			return __s_false;
		}

		virtual err_code  IEvtMenu_OnCommand (const uint32_t _cmd_id) {
			_cmd_id;
			return __s_false;
		}

		// If menu style has MNS_NOTIFYBYPOS flag WM_MENUCOMMAND message is sent instead of WM_COMMAND.
		// https://learn.microsoft.com/en-us/windows/win32/menurc/wm-menucommand ;
		// https://learn.microsoft.com/en-us/windows/win32/menurc/wm-command ;
		virtual err_code  IEvtMenu_OnCommand (const w_param _u_code, const l_param _h_handle) {
			_u_code; _h_handle;
			err_code n_result = __s_false;
			const uint32_t u_code = HIWORD(_u_code);
			const uint32_t u_id   = HIWORD(_u_code);

			void* p_handle = reinterpret_cast<void*>(_h_handle);

			switch (u_code) {
			case 0 : n_result = IEvtMenu_OnCommand(u_id); break;
			case 1 : n_result = IEvtMenu_OnAccel(u_id); break;
			default: n_result = IEvtMenu_OnNotify(u_code, u_id, p_handle); // Control-defined notification code;
			}
			return n_result;
		}

		// https://learn.microsoft.com/en-us/windows/win32/menurc/wm-initmenu ;
		virtual err_code  IEvtMenu_OnInit (const w_param _w_menu, const l_param) { // w_param is a menu handle being initialized; l_param is not used;
			err_code n_result = __s_false;
			if (_w_menu) {
				return IEvtMenu_OnInit(reinterpret_cast<HMENU>(_w_menu));
			}
			return n_result;
		}
		/*the excerpt from the documentation:
		  A WM_INITMENU message is sent only when a menu is first accessed; only one WM_INITMENU message is generated for each access.
		*/
		virtual err_code  IEvtMenu_OnInit (const HMENU _h_menu) {
			_h_menu;
			err_code n_result = __s_false;
			return n_result;
		}

		// https://learn.microsoft.com/en-us/windows/win32/menurc/wm-initmenupopup ;
		virtual err_code  IEvtMenu_OnPopup (const w_param _w_menu, const l_param _n_data) { // wparam is menu handle, lparam is menu position and is window menu or not;
			err_code n_result = __s_false;
			if (_w_menu) {
				HMENU h_menu = reinterpret_cast<HMENU>(_w_menu);
				return IEvtMenu_OnPopup(h_menu, LOWORD(_n_data), !!HIWORD(_n_data));
			}
			else
				return n_result;
		}

		virtual err_code  IEvtMenu_OnPopup (const HMENU _h_menu, const uint32_t _n_index, const bool _b_wnd_menu) {
			_h_menu; _n_index; _b_wnd_menu;
			err_code n_result = __s_false; return n_result;
		}

		// when a control sends a notification message to its parent window, or when an accelerator keystroke is translated.
		virtual err_code  IEvtMenu_OnNotify (const uint32_t _u_code, uint32_t _u_ctrl_id, void* const _ctrl_handle) {
			_u_code; _u_ctrl_id; _ctrl_handle;
			return __s_false;
		}

		static const dword_t n_no_selected = 0xffff;
		enum e_flags : dword_t {
			e_bitmap    = MF_BITMAP     , // Item displays a bitmap.
			e_checked   = MF_CHECKED    , // Item is checked.
			e_disabled  = MF_DISABLED   , // Item is disabled.
			e_grayed    = MF_GRAYED     , // Item is grayed.
			e_hilight   = MF_HILITE     , // Item is highlighted.
			e_selected  = MF_MOUSESELECT, // Item is selected with the mouse.
			e_ownerdraw = MF_OWNERDRAW  , // Item is an owner-drawn item.
			e_popup     = MF_POPUP      , // Item opens a drop-down menu or submenu.
			e_window    = MF_SYSMENU      // Item is contained in the window menu. The lParam parameter contains a handle to the menu associated with the message.
		};
		static CString Flags_to_str (const dword_t);

		// https://learn.microsoft.com/en-us/windows/win32/menurc/wm-menuselect ;
		virtual err_code  IEvtMenu_OnSelect (const w_param _w_param, const l_param _l_param) {
			_w_param; _l_param;
			const uint32_t u_cmd_id = (0 == _l_param ? LOWORD(_w_param) : 0);
			const uint32_t u_menu_ndx = (0 != _l_param ? LOWORD(_w_param) : 0);
			const uint32_t u_flags = HIWORD(_w_param);
			/* Google AI:
			   Note: If the user closes the menu or moves the cursor off all items so nothing is highlighted,
			   the system still sends WM_MENUSELECT with the high-order word of wParam set to 0xFFFF and lParam set to NULL.
			*/
			if (_l_param)
				return IEvtMenu_OnSelect(u_menu_ndx, u_flags, (void* const)_l_param);
			else
				return IEvtMenu_OnSelect(u_cmd_id, u_flags);
		}

		virtual err_code  IEvtMenu_OnSelect (const uint32_t _cmd_id, const uint32_t _flags) {
			_cmd_id; _flags; return __s_false;
		}

		virtual err_code  IEvtMenu_OnSelect (const uint32_t _submenu_ndx, const uint32_t _flags, void* const _menu_handle) {
			_submenu_ndx; _flags; _menu_handle; return __s_false;
		}
	};

	typedef ::std::set<IMenuEventSink*> TMenuEvtListeners;

#define WM_MENUPOPUP WM_INITMENUPOPUP

	class CHandler : public CBase { typedef CBase TBase;
	protected:
		TMenuEvtListeners  m_sinks;

	public:
		 CHandler (void);
		 CHandler (const CHandler&);
		 CHandler (CHandler&&);
		~CHandler (void);

	public:
		BEGIN_MSG_MAP(CHandler)
			MESSAGE_HANDLER (WM_COMMAND   , OnCommand) // https://learn.microsoft.com/en-us/windows/win32/menurc/wm-command ;
			MESSAGE_HANDLER (WM_INITMENU  , OnInit   ) // https://learn.microsoft.com/en-us/windows/win32/menurc/wm-initmenu ;
			MESSAGE_HANDLER (WM_MENUPOPUP , OnPopup  ) // https://learn.microsoft.com/en-us/windows/win32/menurc/wm-initmenupopup ;
			MESSAGE_HANDLER (WM_MENUSELECT, OnSelect ) // https://learn.microsoft.com/en-us/windows/win32/menurc/wm-menuselect ;
		END_MSG_MAP()

	protected:
		virtual l_result OnCommand(uint32_t, w_param, l_param, int32_t&); // If an application processes this message, it should return zero.
		virtual l_result OnInit   (uint32_t, w_param, l_param, int32_t&); // If an application processes this message, it should return zero.
		virtual l_result OnPopup  (uint32_t, w_param, l_param, int32_t&); // If an application processes this message, it should return zero.
		virtual l_result OnSelect (uint32_t, w_param, l_param, int32_t&); // If an application processes this message, it should return zero.

	public:
		err_code   Arrogate (CHandler& _victim);
		err_code   Subscribe (IMenuEventSink*);
		err_code   Unsubscribe (IMenuEventSink*);

	public:
		 CHandler& operator = (const CHandler&);
		 CHandler& operator = (CHandler&&);
		 CHandler& operator <<(IMenuEventSink*);
		 CHandler& operator >>(IMenuEventSink*);
	};

}}}}

#endif/*_HANDLER_MENU_H_INCLUDED*/