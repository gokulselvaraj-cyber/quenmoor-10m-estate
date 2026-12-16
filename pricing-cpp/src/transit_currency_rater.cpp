// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitCurrencyRater::TransitCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit currency");
    }
}

double TransitCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitCurrencyRater::baseRate(const TransitCurrencyInput& in) const {
    const double rate = lookup("TRANSIT_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> TransitCurrencyRater::validate(const TransitCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double TransitCurrencyRater::rateExcessForPeril(const TransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CURRENCY.EXCESSFORPERIL", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCurrencyRater::rateLoadingByRoute(const TransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CURRENCY.LOADINGBYROUTE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCurrencyRater::rateLevyByRoute(const TransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CURRENCY.LEVYBYROUTE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCurrencyRater::rateLoadingForTerm(const TransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CURRENCY.LOADINGFORTERM", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCurrencyRater::rateSurchargeForTerm(const TransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CURRENCY.SURCHARGEFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCurrencyRater::rateCommissionForPeril(const TransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CURRENCY.COMMISSIONFORPERIL", 1.25);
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

double TransitCurrencyRater::rateDiscountByAge(const TransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CURRENCY.DISCOUNTBYAGE", 1.25);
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
