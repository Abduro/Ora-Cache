/*
	Created by Tech_dog (ebontrop@gmail.com) on 19-Aug-2024 at 22:03:17.6392858, UTC+4, Batumi, Monday;
	This is Ebo pack system COM service base wrapper library unit test implementation file; 
*/
#include "test_adap_$3$.com.h"

using namespace ::test::COM;
using namespace ::test::COM::identity;
using namespace ::test::COM::service;

#pragma region cls::CTstClsId{}

void CTstClsId::ctor (void) {
	TClsId cls_id;

	_out() << cls_id.Print(::e_print::e_all);
	_out()();
}

#pragma endregion
#pragma region cls::CTstProgId{}

void CTstProgId::ctor (void) {
	TProgId prog_id(__guid_null); // #no_set value is expected due to no program id is registered for null guid;

	_out() << prog_id.Print(::e_print::e_all);
	_out()();
}

#pragma endregion
#pragma region cls::CTstMode{}

void CTstMode::ctor (void) {
	_out() << TMode().Print(::e_print::e_all);
	_out()();
}

#pragma endregion
#pragma region cls::CTstMode_enum{}

void CTstMode_enum::ctor (void) {
	_out() << TModes::Ref().Print();
	_out()();
}

void CTstMode_enum::Get (void) {
	_out().Cached() += _T("Finding co-init modes:");
	_out().Cached() += TModes::Ref().Find(TModeAccept::e_default).Print(::e_print::e_all);
	_out().Cached() += TModes::Ref().Find(TModeAccept::e_the_fake).Print(::e_print::e_all);
	_out()();
}

#pragma endregion
#pragma region cls::CTstModel{}

void CTstModel::ctor (void) {
	_out().Cached() += _T("Available concurrent models:");
	_out().Cached() +=  TCoModel(TCoModelCfg::e_fast).Print();
	_out().Cached() +=  TCoModel(TCoModelCfg::e_gui ).Print();
	_out().Cached() +=  TCoModel(TCoModelCfg::e_none).Print();
	_out().Cached() +=  TCoModel(TCoModelCfg::e_task).Print();
	_out()();
}

#pragma endregion

namespace test { namespace COM { namespace _impl {

	class CGuard_debug : public TCoGuard { typedef TCoGuard TBase;
	public:
		 CGuard_debug (void) : TBase() {} // no aut-init is invoked;
		 CGuard_debug (const CGuard_debug&) = delete; CGuard_debug (CGuard_debug&&) = delete;
		~CGuard_debug (void) {}

		err_code Create (void) { return TBase::OnCreate(); }
		err_code Destroy(void) { return TBase::OnDestroy(); }

	private:
		CGuard_debug& operator = (const CGuard_debug&) = delete;
		CGuard_debug& operator = (CGuard_debug&&) = delete;
	};

	using CCo_dbg = CGuard_debug;


}}} using namespace ::test::COM::_impl;

#pragma region cls::CTstGuard{}

void CTstGuard::ctor (void) {
	CString cs_out;
	CCo_dbg co_dbg;
	cs_out  = _T("Before co-init():");
	cs_out += co_dbg.Print(::e_print::e_req); _out().Cached() += cs_out;
	co_dbg.Create();
	cs_out  = _T("After co-init():" );
	cs_out += co_dbg.Print(::e_print::e_all); _out().Cached() += cs_out;
	co_dbg.Destroy();
	cs_out  = _T("After co-un-init():");
	cs_out += co_dbg.Print(::e_print::e_req); _out().Cached() += cs_out;
}

#pragma endregion

#if (0)
{
		using TGuid = shared::sys_core::com::CGuid;

		__class(CGuid) {
			__ctor(_ctor) {
				_out().Opts() += TLog_Acc::e_new_line;
				_out() += TString().Format(_T("Default: %s"), (_pc_sz) TGuid().Print(TGuid::e_all));
				_out()();
			}

			__method(Create_new) {

				TGuid t_guid; t_guid.Create();

				_out().Opts() += TLog_Acc::e_new_line;
				_out() += TString().Format(_T("New guid: %s"), (_pc_sz) t_guid.Print(TGuid::e_all));
				_out()();

			}

			__method(Singleton) {

				_out().Opts() += TLog_Acc::e_new_line;
				_out() += TString().Format(_T("Singleton: %s"), (_pc_sz) TGuid::Ref().Print(TGuid::e_all));
				_out()();

			}
		};

		using TComProp = shared::sys_core::com::CProperty;

		__class(CProperty) {
			__ctor(_ctor) {
				_out().Opts() += TLog_Acc::e_new_line;
				_out()();
			}
		};

		using TUnk_default = shared::sys_core::com::CDefault_unknown;

		__class(CUnknown) {
			__ctor(_ctor) {

				TUnk_default unk_loc;
				TUnk_default* p_dynamic = new TUnk_default();

				_out().Opts() += TLog_Acc::e_new_line;
				_out() += TString().Format(_T("IUnknown impl: %s") , (_pc_sz) this->m_default.Print());
				_out() += TString().Format(_T("IUnknown new: %s")  , p_dynamic ? (_pc_sz) p_dynamic->Print() : _T("#undef"));
				_out() += TString().Format(_T("IUnknown local: %s"), (_pc_sz) unk_loc.Print());

				if (p_dynamic) {
					p_dynamic->Release();
				}
				_out()();

			}

			__dtor(_dtor) {

				const u_long u_refs = this->m_default.Release();

				_out().Opts() += TLog_Acc::e_new_line;
				_out() += TString().Format(_T("After release(): %s"), (_pc_sz) this->m_default.Print());
				_out()();
			}

			private:
				TUnk_default m_default;
		};
}
#endif