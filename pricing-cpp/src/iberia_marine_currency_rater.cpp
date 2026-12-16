// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineCurrencyRater::IberiaMarineCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine currency");
    }
}

double IberiaMarineCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineCurrencyRater::baseRate(const IberiaMarineCurrencyInput& in) const {
    const double rate = lookup("IBERIA_MARINE_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaMarineCurrencyRater::validate(const IberiaMarineCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaMarineCurrencyRater::rateExcessByAge(const IberiaMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CURRENCY.EXCESSBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCurrencyRater::rateCommissionForTerm(const IberiaMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CURRENCY.COMMISSIONFORTERM", 1.10);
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

double IberiaMarineCurrencyRater::rateLevyByClass(const IberiaMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CURRENCY.LEVYBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineCurrencyRater::rateLevyByRoute(const IberiaMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CURRENCY.LEVYBYROUTE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
