// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandVesselRater::ApacInlandVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland vessel");
    }
}

double ApacInlandVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandVesselRater::baseRate(const ApacInlandVesselInput& in) const {
    const double rate = lookup("APAC_INLAND_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacInlandVesselRater::validate(const ApacInlandVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacInlandVesselRater::rateReserveByAge(const ApacInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_VESSEL.RESERVEBYAGE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandVesselRater::rateSurcharge(const ApacInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_VESSEL.SURCHARGE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandVesselRater::rateLoadingForPeril(const ApacInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_VESSEL.LOADINGFORPERIL", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandVesselRater::rateBrokerageForTerm(const ApacInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_VESSEL.BROKERAGEFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandVesselRater::rateCommissionByClass(const ApacInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_VESSEL.COMMISSIONBYCLASS", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandVesselRater::rateCommissionByRoute(const ApacInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_VESSEL.COMMISSIONBYROUTE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandVesselRater::rateDiscountByAge(const ApacInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_VESSEL.DISCOUNTBYAGE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandVesselRater::rateReserve(const ApacInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_VESSEL.RESERVE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
