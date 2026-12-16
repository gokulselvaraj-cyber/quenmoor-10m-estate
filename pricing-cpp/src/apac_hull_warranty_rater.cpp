// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullWarrantyRater::ApacHullWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull warranty");
    }
}

double ApacHullWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullWarrantyRater::baseRate(const ApacHullWarrantyInput& in) const {
    const double rate = lookup("APAC_HULL_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacHullWarrantyRater::validate(const ApacHullWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacHullWarrantyRater::rateExcessForPeril(const ApacHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_WARRANTY.EXCESSFORPERIL", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullWarrantyRater::rateReserve(const ApacHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_WARRANTY.RESERVE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullWarrantyRater::rateLoadingForTerm(const ApacHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_WARRANTY.LOADINGFORTERM", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullWarrantyRater::rateBrokerageByAge(const ApacHullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_WARRANTY.BROKERAGEBYAGE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
