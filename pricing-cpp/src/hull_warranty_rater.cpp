// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullWarrantyRater::HullWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull warranty");
    }
}

double HullWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullWarrantyRater::baseRate(const HullWarrantyInput& in) const {
    const double rate = lookup("HULL_WARRANTY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> HullWarrantyRater::validate(const HullWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double HullWarrantyRater::rateBrokerageByAge(const HullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_WARRANTY.BROKERAGEBYAGE", 1.25);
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

double HullWarrantyRater::rateSurchargeForPeril(const HullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_WARRANTY.SURCHARGEFORPERIL", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullWarrantyRater::rateSurchargeForTerm(const HullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_WARRANTY.SURCHARGEFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullWarrantyRater::rateLevy(const HullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_WARRANTY.LEVY", 0.95);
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

double HullWarrantyRater::rateDiscountByAge(const HullWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_WARRANTY.DISCOUNTBYAGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
