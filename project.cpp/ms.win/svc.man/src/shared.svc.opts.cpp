/*
	Created by Tech_dog (ebontrop@gmail.com) on 6-Jun-2016 at 12:00:15p, UTC+7, Phuket, Rawai, Wednesday;
	This is Shared system service create data interface implementation file.
	( project: https://thefileguardian.com )
	-----------------------------------------------------------------------------
	Adopted to Ebo Pack on 12-Dec-2026 at 15:08:51.988, UTC+4, Batumi, Saturday;
*/
#include "shared.svc.opts.h"

using namespace ::shared::service;

#pragma region cls::CCtrlOptions{}

CCtrlOptions::CCtrlOptions (void) : TBase(e_options::e_apply_all, (_pc_sz)__CLASS__) {}

#pragma endregion