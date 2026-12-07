
//APP
#include <app/params/ThemeParameters.h>

//SOCLE
#include <ign/Exception.h>


namespace app{
namespace params{


	///
	///
	///
	ThemeParameters::ThemeParameters()
	{
		_initParameter(DB_CONF_FILE, "DB_CONF_FILE");
		_initParameter(SCHEMA_WK, "SCHEMA_WK");
		_initParameter(TABLE_WK_SUFFIX, "TABLE_WK_SUFFIX");
		_initParameter(NATIONAL_IDENTIFIER_NAME, "NATIONAL_IDENTIFIER_NAME");
		_initParameter(TABLE_UP_AREA_SUFFIX, "TABLE_UP_AREA_SUFFIX");
		_initParameter(TABLE_UP_CP_SUFFIX, "TABLE_UP_CP_SUFFIX");
	}		

	///
	///
	///
	ThemeParameters::~ThemeParameters()
	{
	}

	///
	///
	///
	std::string ThemeParameters::getClassName()const
	{
		return "app::params::ThemeParameters";
	}


}
}