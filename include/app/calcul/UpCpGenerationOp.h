#ifndef _APP_CALCUL_UPCPGENERATIONOP_H_
#define _APP_CALCUL_UPCPGENERATIONOP_H_


//SOCLE
#include <ign/feature/sql/FeatureStorePostgis.h>

//EPG
#include <epg/log/EpgLogger.h>
#include <epg/log/ShapeLogger.h>


namespace app{
namespace calcul{

	class UpCpGenerationOp {

	public:

	
        /// @brief 
        /// @param featureName 
        /// @param countryCode 
        /// @param verbose 
		UpCpGenerationOp(
            std::string const& featureName,
			std::string const& countryCode,
            bool verbose
        );

        /// @brief 
        ~UpCpGenerationOp();


		/// \brief
		/// @param featureName 
        /// @param countryCode 
        /// @param verbose 
		static void Compute(
			std::string const& featureName,
			std::string const& countryCode,
			bool verbose
		);


	private:
		//--
		ign::feature::sql::FeatureStorePostgis*                  _fsEdge;
		//--
		ign::feature::sql::FeatureStorePostgis*                  _fsUpCp;
		//--
		epg::log::EpgLogger*                                     _logger;
		//--
		epg::log::ShapeLogger*                                   _shapeLogger;
		//--
		std::string                                              _countryCode;
		//--
		std::string                                              _featureName;
		//--
		bool                                                     _verbose;


	private:

		//--
		void _init();

		//--
		void _compute() ;
    };

}
}

#endif