// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectWarrantyRater::EmeaProjectWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project warranty");
    }
}

double EmeaProjectWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectWarrantyRater::baseRate(const EmeaProjectWarrantyInput& in) const {
    const double rate = lookup("EMEA_PROJECT_WARRANTY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaProjectWarrantyRater::validate(const EmeaProjectWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaProjectWarrantyRater::rateSurchargeByAge(const EmeaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_WARRANTY.SURCHARGEBYAGE", 1.00);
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

double EmeaProjectWarrantyRater::rateBrokerageForPeril(const EmeaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_WARRANTY.BROKERAGEFORPERIL", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectWarrantyRater::rateBrokerageByRoute(const EmeaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_WARRANTY.BROKERAGEBYROUTE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectWarrantyRater::rateDiscountByClass(const EmeaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_WARRANTY.DISCOUNTBYCLASS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectWarrantyRater::rateCommissionByRoute(const EmeaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_WARRANTY.COMMISSIONBYROUTE", 1.25);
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

double EmeaProjectWarrantyRater::rateBrokerageByAge(const EmeaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_WARRANTY.BROKERAGEBYAGE", 1.00);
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

double EmeaProjectWarrantyRater::rateLevyForTerm(const EmeaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_WARRANTY.LEVYFORTERM", 0.85);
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

}  // namespace qnm::pricing
