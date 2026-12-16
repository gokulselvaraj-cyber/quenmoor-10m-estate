// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandAdjusterRater::EmeaInlandAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland adjuster");
    }
}

double EmeaInlandAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandAdjusterRater::baseRate(const EmeaInlandAdjusterInput& in) const {
    const double rate = lookup("EMEA_INLAND_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaInlandAdjusterRater::validate(const EmeaInlandAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaInlandAdjusterRater::rateLoadingByRoute(const EmeaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ADJUSTER.LOADINGBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAdjusterRater::rateBrokerageByAge(const EmeaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ADJUSTER.BROKERAGEBYAGE", 1.25);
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

double EmeaInlandAdjusterRater::rateLoadingForPeril(const EmeaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ADJUSTER.LOADINGFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAdjusterRater::rateBrokerageForPeril(const EmeaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ADJUSTER.BROKERAGEFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAdjusterRater::rateCommissionByRoute(const EmeaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ADJUSTER.COMMISSIONBYROUTE", 0.95);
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

double EmeaInlandAdjusterRater::rateSurchargeByClass(const EmeaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ADJUSTER.SURCHARGEBYCLASS", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAdjusterRater::rateLevyByRoute(const EmeaInlandAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ADJUSTER.LEVYBYROUTE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
