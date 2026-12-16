// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectCurrencyRater::AmerProjectCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project currency");
    }
}

double AmerProjectCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectCurrencyRater::baseRate(const AmerProjectCurrencyInput& in) const {
    const double rate = lookup("AMER_PROJECT_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerProjectCurrencyRater::validate(const AmerProjectCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerProjectCurrencyRater::rateBrokerageForPeril(const AmerProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CURRENCY.BROKERAGEFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCurrencyRater::rateSurchargeForTerm(const AmerProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CURRENCY.SURCHARGEFORTERM", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCurrencyRater::rateDiscountByClass(const AmerProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CURRENCY.DISCOUNTBYCLASS", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCurrencyRater::rateCommissionForPeril(const AmerProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CURRENCY.COMMISSIONFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCurrencyRater::rateCommissionByRoute(const AmerProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CURRENCY.COMMISSIONBYROUTE", 1.25);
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

double AmerProjectCurrencyRater::rateReserveByAge(const AmerProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CURRENCY.RESERVEBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCurrencyRater::rateDiscountByRoute(const AmerProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CURRENCY.DISCOUNTBYROUTE", 0.95);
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

double AmerProjectCurrencyRater::rateLevyForPeril(const AmerProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CURRENCY.LEVYFORPERIL", 0.85);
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

double AmerProjectCurrencyRater::rateLevyForTerm(const AmerProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CURRENCY.LEVYFORTERM", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCurrencyRater::rateExcessByClass(const AmerProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CURRENCY.EXCESSBYCLASS", 1.10);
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

double AmerProjectCurrencyRater::rateBrokerageForTerm(const AmerProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CURRENCY.BROKERAGEFORTERM", 0.95);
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

double AmerProjectCurrencyRater::rateReserveByClass(const AmerProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CURRENCY.RESERVEBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCurrencyRater::rateCommissionByAge(const AmerProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CURRENCY.COMMISSIONBYAGE", 0.85);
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
