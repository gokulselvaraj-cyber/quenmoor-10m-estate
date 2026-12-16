// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetExposureRater::GulfFleetExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet exposure");
    }
}

double GulfFleetExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetExposureRater::baseRate(const GulfFleetExposureInput& in) const {
    const double rate = lookup("GULF_FLEET_EXPOSURE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfFleetExposureRater::validate(const GulfFleetExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double GulfFleetExposureRater::rateCommissionByRoute(const GulfFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXPOSURE.COMMISSIONBYROUTE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExposureRater::rateCommissionByClass(const GulfFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXPOSURE.COMMISSIONBYCLASS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExposureRater::rateDiscountForPeril(const GulfFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXPOSURE.DISCOUNTFORPERIL", 1.10);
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

double GulfFleetExposureRater::rateBrokerageByAge(const GulfFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXPOSURE.BROKERAGEBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExposureRater::rateBrokerageByRoute(const GulfFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXPOSURE.BROKERAGEBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExposureRater::rateBrokerageForTerm(const GulfFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXPOSURE.BROKERAGEFORTERM", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExposureRater::rateCommissionForPeril(const GulfFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXPOSURE.COMMISSIONFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExposureRater::rateExcess(const GulfFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXPOSURE.EXCESS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
