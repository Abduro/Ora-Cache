#ifndef _WEB_IE_SCRIPT_H_INCLUDED
#define _WEB_IE_SCRIPT_H_INCLUDED
/*
	Createed by Tech_dog (ebontrop@gmail.com) on 07-Oct-2026 at 20:14:07.784, UTC+4, Batumi, Wednesday;
	This is IE JavaScript execution engine wrapper interface declaration file.
*/
#include "web.ie.defs.h"

namespace ex_ui { namespace web { namespace IE { using namespace ::ex_ui::web::IE::defs;

	// https://learn.microsoft.com/en-us/previous-versions/windows/internet-explorer/ie-developer/platform-apis/aa768904(v=vs.85) ;
	// https://learn.microsoft.com/en-us/previous-versions/windows/internet-explorer/ie-developer/platform-apis/aa768898(v=vs.85) << adds charset property;
	using   IScriptElement = IHTMLScriptElement;
	typedef CComPtr<IScriptElement> TScriptElPtr;
	typedef TDispPtr TScriptPtr;

	typedef CComVariant TVariant;
	typedef ::std::vector<CString> func_names_t;
	typedef ::std::vector<TVariant> var_cache_t;

namespace JavaScript {

	class CBase {
	protected:
		CBase (_pc_sz _p_name = nullptr); CBase (const CBase&); CBase (CBase&&); ~CBase (void) = default;
		
	public:
		TError&  Error (void) const;
		_pc_sz   Name (void) const;    // gets currently set function / parameter name;
		err_code Name (_pc_sz);        // sets the function / parameter name, it should be set before calling 'Execute' method;
		bool  Is_valid (void) const;   // checks the object name only;

		CBase& operator = (const CBase&);
		CBase& operator = (CBase&&);   // error C2248: 'CBase::operator =': cannot access protected member declared in class 'CBase';
		CBase& operator <<(_pc_sz _p_name);

	protected:
		mutable
		CError   m_error;
		CString  m_name;
	};

	class CParam : public CComVariant, public CBase { typedef CComVariant TVar; typedef CBase TBase;
	public:
		CParam (void); CParam (const CParam&); CParam (CParam&&); ~CParam (void);

		static bool Is_valid (const CParam&, CError&);
		CParam& operator = (const CParam&); CParam& operator = (CParam&&);
	};

	/* Me:
	   Thanks for pointing to the order, that means the parameters are specified in accordance with __stdcall 'C' language specification.
	   Google AI:
	   Exactly! That is the exact historical reason why COM Automation (IDispatch::Invoke) orders rgvarg right-to-left—so DispCallFunc
	   and ITypeInfo::Invoke can push arguments directly onto the x86 stack in standard __stdcall (Pascal/C) order without reversing them first.
	   Me:
	   Like Arabian people write and read a text. Wonderful! :-D
	   Google AI:
	   Haha, yes - you read the parameter list right-to-left just like Arabic script, all to keep the x86 stack pointer happy! :-D
	*/
	class CParams : public CBase { typedef CBase TBase;
	public:
		 CParams (_pc_sz _p_set_name = nullptr); CParams (const CParams&) = delete; CParams (CParams&&) = delete;
		~CParams (void);

		err_code  Append (const CParam&);

		const
		var_cache_t& Get (void) const;   // gets the reference to parameters' vector; (ro)
		var_cache_t& Get (void);         // gets the reference to parameters' vector; (rw)
		const
		DISPPARAMS& Raw (void) const;
		DISPPARAMS& Raw (void);          // IDispatch->Invoke() requires not constant pointer, const_cast is not used;

		operator const DISPPARAMS& (void) const;
		operator       DISPPARAMS& (void) ;

	private:
		CParams& operator = (const CParams&) = delete; CParams& operator = (CParams&&) = delete;

		var_cache_t m_dat_cache;  // this is a storage of the parameters for dynamic change a set of required parameters;
		DISPPARAMS  m_prm_disp;   // this is an actual dispatch parameters which are used in Invoke method of JavaScript function;
	};
	/*  VARTYPE  | Active Union Field    | Meaning & When It Appears |
	+------------+-----------------------+---------------------------+
	VT_EMPTY (0) | (none)                | Uninitialized / undefined: Default-constructed CComVariant, a void JS function return value, or JS undefined.
	VT_NULL  (1) | (none)                | Explicit null value: JavaScript returns null. (A null COM interface pointer instead uses vt = VT_DISPATCH with pdispVal = nullptr.);
	VT_ERROR (10)| scode (SCODE/HRESULT) | Error code or omitted optional parameter;
	*/
	class CFunction : public CBase { typedef CBase TBase;
	public:
		CFunction (TScriptPtr = nullptr, _pc_sz _p_name = nullptr);
		CFunction (const CFunction&) = delete; CFunction (CFunction&&) = delete; ~CFunction (void) = default;

		err_code Execute (void);

		bool  Is_defined (void);       // checks the function with such name exists or is defined in javascript code;
		bool  Is_valid (void) const;   // checks the script pointer and function name are set;

		const
		CParams& Params (void) const;  // gets the reference to function parameters object which is used for executing this function; (ro)
		CParams& Params (void);        // gets the reference to function parameters object which is used for executing this function; (rw)
		const
		TVariant& Result (void) const; // returns a reference to result of last call of this function;

		CFunction& operator << (const TScriptPtr);

	private:
		CFunction& operator = (const CFunction&) = delete; CFunction& operator = (CFunction&&) = delete;

		DISPID     m_func_id; // function dispatch identifier;
		CString    m_name;    // function mame;
		CParams    m_params;  // parameter set for executing this function (optional);
		TScriptPtr m_script;  // HTML document script object pointer;
		TVariant   m_result;  // a result of the last call of the function; 
	};
}

class CScript : public JavaScript::CBase { typedef JavaScript::CBase TBase;
public:
	using CJsFunc = JavaScript::CFunction;
	CScript (_pc_sz _p_script_name = nullptr);
	CScript (const CScript&) = delete; CScript (CScript&&) = delete; ~CScript (void) = default;

	err_code Create (const TWebBrwPtr&);      // creates a script pointer for currently active HTML document interface;
	err_code Destroy (void);                  // destroys/releases a script pointer if the pointer is valid;
	const
	CJsFunc& Func (void) const;
	CJsFunc& Func (void);

	bool  Is_valid (void) const; // checks a script pointer to be not equal to null;
	const
	TDispPtr& Ptr (void) const;

	CScript& operator << (const TWebBrwPtr&); // creates a script pointer for currently active HTML document interface;

	operator const TDispPtr& (void) const;

private:
	CScript& operator = (const CScript&) = delete; CScript& operator = (CScript&&) = delete;
	CError   m_error;
	TDispPtr m_script; // IDispatch pointer of script object;
	CJsFunc  m_func;
};

#if (0)
	class CScript {
	public:
		CScript (void) = delete;
		CScript (TBrwWndPtr&); CScript (const CScript&) = delete; CScript (CScript&&) = delete; ~CScript (void);

		TError&  Error (void) const;
		err_code Evaluate (_pc_sz _p_code, CComVariant& _result) const; // uses eval() function that replaces the ScriptExec() one;
		err_code Execute (_pc_sz _p_code); // this function uses ScriptExec(), no returned result from the script executing, and it is deprecated;

		err_code Get_Object (void); // https://learn.microsoft.com/en-us/previous-versions/aa752642(v=vs.85) ; IHTMLDocument interface has this property;
		err_code Get_Names (void);  // gets function / method names;
		bool     Is_func (_pc_sz _fn_name) const; // checks given name for it is a name of java script function or not;

	private:
		CScript& operator = (const CScript&) = delete; CScript& operator = (CScript&&) = delete;
		mutable
		CError       m_error;
		TBrwWndPtr&  m_control;
		TDispatchPtr m_script;   // this is the script object dispatch pointer;
	};

	using IElementColl = IHTMLElementCollection;
	typedef CComPtr<IElementColl> TElCollPtr;

	// https://learn.microsoft.com/en-us/previous-versions/aa752604(v=vs.85) ;
	// https://learn.microsoft.com/en-us/previous-versions/windows/internet-explorer/ie-developer/platform-apis/aa703928(v=vs.85) ;
	class CScript_Collection {
	public:
		 CScript_Collection (void) = delete;
		 CScript_Collection (TBrwWndPtr&); CScript_Collection (const CScript_Collection&) = delete; CScript_Collection (CScript_Collection&&) = delete;
		~CScript_Collection (void);

		TError&  Error (void) const;

		err_code Get (void);       // gets a collection of the script items which belongs to HTML document;
		err_code Get_Items (void); // enumerates script nodes (items) by using HTML elements' collection;

	private:
		CScript_Collection& operator = (const CScript_Collection&) = delete; CScript_Collection& operator = (CScript_Collection&&) = delete;
		mutable
		CError       m_error;
		TBrwWndPtr& m_control;
		TElCollPtr   m_scripts;
	};

	using CScript_Coll = CScript_Collection;
#endif
}}}
#endif/*_WEB_IE_SCRIPT_H_INCLUDED*/