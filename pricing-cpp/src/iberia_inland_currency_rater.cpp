// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandCurrencyRater::IberiaInlandCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland currency");
    }
}

double IberiaInlandCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandCurrencyRater::baseRate(const IberiaInlandCurrencyInput& in) const {
    const double rate = lookup("IBERIA_INLAND_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaInlandCurrencyRater::validate(const IberiaInlandCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaInlandCurrencyRater::rateExcessByClass(const IberiaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CURRENCY.EXCESSBYCLASS", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCurrencyRater::rateBrokerage(const IberiaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CURRENCY.BROKERAGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCurrencyRater::rateLoadingByClass(const IberiaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CURRENCY.LOADINGBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCurrencyRater::rateSurchargeByRoute(const IberiaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CURRENCY.SURCHARGEBYROUTE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCurrencyRater::rateBrokerageForPeril(const IberiaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CURRENCY.BROKERAGEFORPERIL", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCurrencyRater::rateSurchargeForTerm(const IberiaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CURRENCY.SURCHARGEFORTERM", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCurrencyRater::rateSurcharge(const IberiaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CURRENCY.SURCHARGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCurrencyRater::rateCommissionByClass(const IberiaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CURRENCY.COMMISSIONBYCLASS", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCurrencyRater::rateExcessForPeril(const IberiaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CURRENCY.EXCESSFORPERIL", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCurrencyRater::rateDiscountByClass(const IberiaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CURRENCY.DISCOUNTBYCLASS", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCurrencyRater::rateBrokerageForTerm(const IberiaInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CURRENCY.BROKERAGEFORTERM", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
