// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreRouteRater::EmeaOffshoreRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore route");
    }
}

double EmeaOffshoreRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreRouteRater::baseRate(const EmeaOffshoreRouteInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_ROUTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreRouteRater::validate(const EmeaOffshoreRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaOffshoreRouteRater::rateExcessForPeril(const EmeaOffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ROUTE.EXCESSFORPERIL", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRouteRater::rateLevyForPeril(const EmeaOffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ROUTE.LEVYFORPERIL", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRouteRater::rateDiscountByClass(const EmeaOffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ROUTE.DISCOUNTBYCLASS", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRouteRater::rateSurchargeByClass(const EmeaOffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ROUTE.SURCHARGEBYCLASS", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
