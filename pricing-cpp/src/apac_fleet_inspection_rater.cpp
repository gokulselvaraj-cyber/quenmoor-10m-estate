// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetInspectionRater::ApacFleetInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet inspection");
    }
}

double ApacFleetInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetInspectionRater::baseRate(const ApacFleetInspectionInput& in) const {
    const double rate = lookup("APAC_FLEET_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacFleetInspectionRater::validate(const ApacFleetInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacFleetInspectionRater::rateBrokerageByRoute(const ApacFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSPECTION.BROKERAGEBYROUTE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInspectionRater::rateSurchargeForTerm(const ApacFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSPECTION.SURCHARGEFORTERM", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInspectionRater::rateLevy(const ApacFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSPECTION.LEVY", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInspectionRater::rateBrokerageByAge(const ApacFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSPECTION.BROKERAGEBYAGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
