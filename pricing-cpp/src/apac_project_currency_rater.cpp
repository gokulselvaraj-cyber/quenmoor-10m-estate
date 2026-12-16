// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectCurrencyRater::ApacProjectCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project currency");
    }
}

double ApacProjectCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectCurrencyRater::baseRate(const ApacProjectCurrencyInput& in) const {
    const double rate = lookup("APAC_PROJECT_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacProjectCurrencyRater::validate(const ApacProjectCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacProjectCurrencyRater::rateBrokerageForPeril(const ApacProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CURRENCY.BROKERAGEFORPERIL", 1.10);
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

double ApacProjectCurrencyRater::rateBrokerageByRoute(const ApacProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CURRENCY.BROKERAGEBYROUTE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCurrencyRater::rateExcess(const ApacProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CURRENCY.EXCESS", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCurrencyRater::rateLoadingByAge(const ApacProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CURRENCY.LOADINGBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCurrencyRater::rateLevyForTerm(const ApacProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CURRENCY.LEVYFORTERM", 0.85);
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

double ApacProjectCurrencyRater::rateDiscount(const ApacProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CURRENCY.DISCOUNT", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCurrencyRater::rateSurcharge(const ApacProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CURRENCY.SURCHARGE", 1.00);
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

double ApacProjectCurrencyRater::rateCommission(const ApacProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CURRENCY.COMMISSION", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
