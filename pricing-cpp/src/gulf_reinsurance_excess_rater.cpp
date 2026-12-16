// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceExcessRater::GulfReinsuranceExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance excess");
    }
}

double GulfReinsuranceExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceExcessRater::baseRate(const GulfReinsuranceExcessInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_EXCESS.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfReinsuranceExcessRater::validate(const GulfReinsuranceExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double GulfReinsuranceExcessRater::rateReserveByClass(const GulfReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_EXCESS.RESERVEBYCLASS", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceExcessRater::rateLevy(const GulfReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_EXCESS.LEVY", 0.85);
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

double GulfReinsuranceExcessRater::rateLevyByRoute(const GulfReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_EXCESS.LEVYBYROUTE", 1.00);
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

double GulfReinsuranceExcessRater::rateBrokerageByAge(const GulfReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_EXCESS.BROKERAGEBYAGE", 0.95);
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

double GulfReinsuranceExcessRater::rateExcessByClass(const GulfReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_EXCESS.EXCESSBYCLASS", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceExcessRater::rateDiscountByRoute(const GulfReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_EXCESS.DISCOUNTBYROUTE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceExcessRater::rateLoadingForTerm(const GulfReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_EXCESS.LOADINGFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
