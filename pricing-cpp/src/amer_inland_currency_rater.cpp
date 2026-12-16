// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandCurrencyRater::AmerInlandCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland currency");
    }
}

double AmerInlandCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandCurrencyRater::baseRate(const AmerInlandCurrencyInput& in) const {
    const double rate = lookup("AMER_INLAND_CURRENCY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerInlandCurrencyRater::validate(const AmerInlandCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double AmerInlandCurrencyRater::rateExcessByAge(const AmerInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CURRENCY.EXCESSBYAGE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCurrencyRater::rateLevyByClass(const AmerInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CURRENCY.LEVYBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCurrencyRater::rateBrokerageForTerm(const AmerInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CURRENCY.BROKERAGEFORTERM", 0.95);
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

double AmerInlandCurrencyRater::rateExcessForPeril(const AmerInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CURRENCY.EXCESSFORPERIL", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCurrencyRater::rateLevy(const AmerInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CURRENCY.LEVY", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCurrencyRater::rateExcessByClass(const AmerInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CURRENCY.EXCESSBYCLASS", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCurrencyRater::rateLoadingByRoute(const AmerInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CURRENCY.LOADINGBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCurrencyRater::rateLoadingForPeril(const AmerInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CURRENCY.LOADINGFORPERIL", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCurrencyRater::rateBrokerageForPeril(const AmerInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CURRENCY.BROKERAGEFORPERIL", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCurrencyRater::rateBrokerageByClass(const AmerInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CURRENCY.BROKERAGEBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandCurrencyRater::rateBrokerageByRoute(const AmerInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_CURRENCY.BROKERAGEBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
