#ifndef _SERVICE_BASE_IMPL_H_INCLUDED
#define _SERVICE_BASE_IMPL_H_INCLUDED
/*
	Created by Tech_dog (ebontrop@gmail.com) on 29-Dec-2026 at 09:15:40.612, UTC+4, Batumi, Tuesday;
	This is Ebo Pack generic service base interface declaration file;
*/
#include "service.h"

namespace shared { namespace service { using namespace ::shared::service::defs;

	class CBaseImpl : public IService {
	public:
		CBaseImpl (void); CBaseImpl (const CBaseImpl&) = delete; CBaseImpl (CBaseImpl&&) = delete; ~CBaseImpl (void) = default;

		err_code ISvc_Update (void) override;

		const
		CConfig& Config (void) const;
		CConfig& Config (void);

		TError&  Error (void) const;
		const
		CHandle& Handle (void) const;
		CHandle& Handle (void);

		bool Is_valid (void) const;  // checks just service handle;

		const
		CStatus& Status (void) const;
		CStatus& Status (void);

		err_code Update (void); // updates configuration and current status info;

	protected:
		CBaseImpl& operator = (const CBaseImpl&) = delete; CBaseImpl& operator = (CBaseImpl&&) = delete;
		CError   m_error;
		CConfig  m_config;
		CStatus  m_status;
		CHandle  m_handle;
	};

}}

#endif/*_SERVICE_BASE_IMPL_H_INCLUDED*/