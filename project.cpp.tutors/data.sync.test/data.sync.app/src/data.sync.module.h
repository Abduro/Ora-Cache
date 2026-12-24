#ifndef _DATA_SYNC_MODULE_H_INCLUDED
#define _DATA_SYNC_MODULE_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 16-Dec-2026 at 14:35:44.023, UTC+4, Batumi, Wednesday;
	This is data synchronization project desktop GUI app module interface declaration file;
*/
#include "data.sync.defs.h"

namespace data { namespace sync { namespace app { using namespace ::data::sync::defs;

	// https://learn.microsoft.com/en-us/cpp/atl/reference/catlexemodulet-class ;
	class CModule : public ATL::CAtlExeModuleT<CModule> { typedef ATL::CAtlExeModuleT<CModule> TModule;
	public:
		err_code PreMessageLoop(int nShowCmd); // it is just for debug purpose only yet;
	};

}}}

/*D  A  T  A  S  Y  N  C  A  P  P
  44 41 54 41 53 59 4E 43 41 50 50 >> {********-**44-4154-4153-594E43415050} (this project GUID part);
*/

#pragma comment(lib, "color_v15.lib")          // complementary colors;
#pragma comment(lib, "ctl.base_v15.lib")       // user control base;
#pragma comment(lib, "gdi.zbuf_v15.lib")       // in-memory device context for GUI elements;
#pragma comment(lib, "geometry.2D_v15.lib")    // generic shapes;
#pragma comment(lib, "sys.com.core_v15.lib")   // system comp-obj-module wrapper;
#pragma comment(lib, "sys.err.core_v15.lib")   // system error handling;
#pragma comment(lib, "sys.shell_v15.lib")      // system shell DWM wrapper;
#pragma comment(lib, "sys.shared_v15.lib")     // shared macros for debug info output;
#pragma comment(lib, "sfx.tabbed_v15.lib")     // tabbed pages common control;
#pragma comment(lib, "theme_v15.lib")          // color theme support;
#pragma comment(lib, "win.popup_v15.lib")      // window message handlers;
#pragma comment(lib, "web.ie_v15.lib")         // IE browser control wrapper;

#endif/*_DATA_SYNC_MODULE_H_INCLUDED*/