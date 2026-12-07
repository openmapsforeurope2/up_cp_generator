// APP
#include <app/calcul/UpCpGenerationOp.h>
#include <app/params/ThemeParameters.h>

// BOOST
#include <boost/progress.hpp>

// EPG
#include <epg/Context.h>
#include <epg/params/EpgParameters.h>
#include <epg/sql/tools/numFeatures.h>
#include <epg/sql/DataBaseManager.h>
#include <epg/tools/StringTools.h>
#include <epg/tools/TimeTools.h>
#include <epg/tools/FilterTools.h>
#include <ome2/feature/sql/NotDestroyedTools.h>


namespace app
{
	namespace calcul
	{
		///
		///
		///
		UpCpGenerationOp::UpCpGenerationOp(
			std::string const& featureName,
			std::string const& countryCode,
			bool verbose
		) :
			_featureName(featureName),
            _countryCode(countryCode),
			_verbose(verbose)
		{
			_init();
		}

		///
		///
		///
		UpCpGenerationOp::~UpCpGenerationOp()
		{

			// _shapeLogger->closeShape("ps_cutting_ls");
		}

		///
		///
		///
		void UpCpGenerationOp::Compute(
			std::string const& featureName,
			std::string const& countryCode,
			bool verbose
		) {
			UpCpGenerationOp op(featureName, countryCode, verbose);
			op._compute();
		}

		///
		///
		///
		void UpCpGenerationOp::_init()
		{
			//--
			_logger = epg::log::EpgLoggerS::getInstance();
			_logger->log(epg::log::INFO, "[START] initialization: " + epg::tools::TimeTools::getTime());

			//--
			_shapeLogger = epg::log::ShapeLoggerS::getInstance();
			// _shapeLogger->addShape("ps_cutting_ls", epg::log::ShapeLogger::POLYGON);

			//--
			epg::Context *context = epg::ContextS::getInstance();

			// epg parameters
			epg::params::EpgParameters const& epgParams = context->getEpgParameters();
			std::string const idName = epgParams.getValue(ID).toString();
			std::string const geomName = epgParams.getValue(GEOM).toString();
			std::string const edgeTableName = epgParams.getValue(EDGE_TABLE).toString();
			std::string const linkedFeatName = epgParams.getValue(LINKED_FEATURE_ID).toString();
			
			// app parameters
			params::ThemeParameters *themeParameters = params::ThemeParametersS::getInstance();
			std::string const upCpTableName = edgeTableName + themeParameters->getValue(TABLE_UP_CP_SUFFIX).toString();

			//--
			if ( !context->getDataBaseManager().tableExists(upCpTableName) )
            {
				std::ostringstream ss;
				ss << "CREATE TABLE " << upCpTableName << "("
                    << geomName << " geometry(POINT, 3035),"
					<< idName << " uuid DEFAULT gen_random_uuid(),"
					<< linkedFeatName << " character varying(255)"
					<< ");"
                    << "CREATE INDEX " << upCpTableName +"_"+geomName+"_idx ON " << upCpTableName << " USING gist ("<< geomName <<");";

				context->getDataBaseManager().getConnection()->update(ss.str());

			} else {
                std::ostringstream ss;
                ss << "DELETE FROM " << upCpTableName << ";";
                context->getDataBaseManager().getConnection()->update(ss.str());
            }

			//--
			_fsEdge = context->getDataBaseManager().getFeatureStore(edgeTableName, idName, geomName);

			//--
			_fsUpCp = context->getDataBaseManager().getFeatureStore(upCpTableName, idName, geomName);

			//--
			_logger->log(epg::log::INFO, "[END] initialization: " + epg::tools::TimeTools::getTime());
		};

		///
		///
		///
		void UpCpGenerationOp::_compute() {
			//--
			epg::Context *context = epg::ContextS::getInstance();

			// epg parameters
			epg::params::EpgParameters const& epgParams = context->getEpgParameters();
			std::string const geomName = epgParams.getValue(GEOM).toString();
			std::string const countryCodeName = epgParams.getValue(COUNTRY_CODE).toString();
			std::string const edgeTableName = epgParams.getValue(EDGE_TABLE).toString();
			std::string const linkedFeatName = epgParams.getValue(LINKED_FEATURE_ID).toString();

			// app parameters
			params::ThemeParameters *themeParameters = params::ThemeParametersS::getInstance();
			std::string const upAreaTableName = _featureName + themeParameters->getValue(TABLE_UP_AREA_SUFFIX).toString();
			std::string const natIdName = themeParameters->getValue(NATIONAL_IDENTIFIER_NAME).toString();
			
			//--
			std::ostringstream ss;

			ss  << "EXISTS ("
				<< " SELECT 1"
				<< " FROM " << upAreaTableName << " u"
				<< " WHERE u." << countryCodeName << " = '" << _countryCode << "'"
				<< " AND ST_Intersects(u." << geomName
				<< ", \"" << edgeTableName << "\"." << geomName << ")"
				<< ")"
				<< " AND ("
				<< " NOT EXISTS ("
				<< "  SELECT 1"
				<< "  FROM " << upAreaTableName << " u"
				<< "  WHERE u." << countryCodeName << " = '" << _countryCode << "'"
				<< "  AND ST_Covers(u." << geomName
				<< ", ST_StartPoint(\"" << edgeTableName << "\"." << geomName << "))"
				<< ")"
				<< " OR "
				<< " NOT EXISTS ("
				<< "  SELECT 1"
				<< "  FROM " << upAreaTableName << " u"
				<< "  WHERE u." << countryCodeName << " = '" << _countryCode << "'"
				<< "  AND ST_Covers(u." << geomName
				<< ", ST_EndPoint(\"" << edgeTableName << "\"." << geomName << "))"
				<< ")"
				<< ")";

			ign::feature::FeatureFilter filter(ss.str());

			size_t numFeatures = ome2::feature::sql::NotDestroyedTools::NumFeatures(*_fsEdge, filter);
			boost::progress_display display(numFeatures, std::cout, "[ up CP generation ]\n");

			ign::feature::FeatureIteratorPtr itEdge = ome2::feature::sql::NotDestroyedTools::GetFeatures(*_fsEdge, filter);

			while (itEdge->hasNext()) 
			{
				++display;

				ign::feature::Feature fEdge = itEdge->next();
				ign::geometry::LineString const& lsEdge = fEdge.getGeometry().asLineString();
				std::string const& natIdEdge = fEdge.getAttribute(natIdName).toString();

				ign::feature::Feature upCpFeat = _fsUpCp->newFeature();
				upCpFeat.setAttribute(linkedFeatName, ign::data::String(natIdEdge));

				upCpFeat.setGeometry(ign::geometry::Point(lsEdge.startPoint().x(), lsEdge.startPoint().y()));
				_fsUpCp->createFeature(upCpFeat);

				upCpFeat.setGeometry(ign::geometry::Point(lsEdge.endPoint().x(), lsEdge.endPoint().y()));
				_fsUpCp->createFeature(upCpFeat);
			}

			//--
			{
				std::string const upCpTableName = _fsUpCp->getTableName();

				std::ostringstream ss;
                ss << "DELETE FROM " << upCpTableName << " WHERE"
					<< " EXISTS ("
					<< " SELECT 1"
					<< " FROM " << upAreaTableName << " u"
					<< " WHERE u." << countryCodeName << " = '" << _countryCode << "'"
					<< " AND ST_Covers(u." << geomName
					<< ", \"" << upCpTableName << "\"." << geomName << ")"
					<< ")";

                context->getDataBaseManager().getConnection()->update(ss.str());
			}
			
		}
	}
}