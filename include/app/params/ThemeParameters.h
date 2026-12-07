#ifndef _APP_PARAMS_THEMEPARAMETERS_H_
#define _APP_PARAMS_THEMEPARAMETERS_H_

//STL
#include <string>

//EPG
#include <epg/params/ParametersT.h>
#include <epg/SingletonT.h>



	enum THEME_PARAMETERS{
		DB_CONF_FILE,
		SCHEMA_WK,
		TABLE_WK_SUFFIX,
		NATIONAL_IDENTIFIER_NAME,
		TABLE_UP_AREA_SUFFIX,
		TABLE_UP_CP_SUFFIX
	};

namespace app{
namespace params{

	class ThemeParameters : public epg::params::ParametersT< THEME_PARAMETERS >
	{
		typedef  epg::params::ParametersT< THEME_PARAMETERS > Base;

		public:

			/// \brief
			ThemeParameters();

			/// \brief
			~ThemeParameters();

			/// \brief
			virtual std::string getClassName()const;

	};

	typedef epg::Singleton< ThemeParameters >   ThemeParametersS;

}
}

#endif