// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullSurveyorRater::ApacHullSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull surveyor");
    }
}

double ApacHullSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullSurveyorRater::baseRate(const ApacHullSurveyorInput& in) const {
    const double rate = lookup("APAC_HULL_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacHullSurveyorRater::validate(const ApacHullSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacHullSurveyorRater::rateCommissionByAge(const ApacHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SURVEYOR.COMMISSIONBYAGE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullSurveyorRater::rateSurchargeForPeril(const ApacHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SURVEYOR.SURCHARGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullSurveyorRater::rateBrokerageByRoute(const ApacHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SURVEYOR.BROKERAGEBYROUTE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullSurveyorRater::rateBrokerageByAge(const ApacHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SURVEYOR.BROKERAGEBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullSurveyorRater::rateBrokerage(const ApacHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SURVEYOR.BROKERAGE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullSurveyorRater::rateBrokerageForTerm(const ApacHullSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_SURVEYOR.BROKERAGEFORTERM", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
