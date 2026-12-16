// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreRateRater::AmerOffshoreRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore rate");
    }
}

double AmerOffshoreRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreRateRater::baseRate(const AmerOffshoreRateInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_RATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerOffshoreRateRater::validate(const AmerOffshoreRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerOffshoreRateRater::rateSurchargeForTerm(const AmerOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RATE.SURCHARGEFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreRateRater::rateCommissionByRoute(const AmerOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RATE.COMMISSIONBYROUTE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreRateRater::rateSurchargeByAge(const AmerOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RATE.SURCHARGEBYAGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreRateRater::rateCommissionByClass(const AmerOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RATE.COMMISSIONBYCLASS", 1.25);
    if (in.net_amount > 1000) {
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
