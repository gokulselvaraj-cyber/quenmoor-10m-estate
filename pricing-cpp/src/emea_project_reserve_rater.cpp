// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectReserveRater::EmeaProjectReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project reserve");
    }
}

double EmeaProjectReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectReserveRater::baseRate(const EmeaProjectReserveInput& in) const {
    const double rate = lookup("EMEA_PROJECT_RESERVE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaProjectReserveRater::validate(const EmeaProjectReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaProjectReserveRater::rateLoadingByClass(const EmeaProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RESERVE.LOADINGBYCLASS", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectReserveRater::rateCommissionByClass(const EmeaProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RESERVE.COMMISSIONBYCLASS", 1.10);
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

double EmeaProjectReserveRater::rateExcessByAge(const EmeaProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RESERVE.EXCESSBYAGE", 1.10);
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

double EmeaProjectReserveRater::rateBrokerage(const EmeaProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RESERVE.BROKERAGE", 1.00);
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
