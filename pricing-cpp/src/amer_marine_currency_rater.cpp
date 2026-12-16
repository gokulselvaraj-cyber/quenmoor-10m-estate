// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineCurrencyRater::AmerMarineCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine currency");
    }
}

double AmerMarineCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineCurrencyRater::baseRate(const AmerMarineCurrencyInput& in) const {
    const double rate = lookup("AMER_MARINE_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerMarineCurrencyRater::validate(const AmerMarineCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerMarineCurrencyRater::rateExcessForPeril(const AmerMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CURRENCY.EXCESSFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCurrencyRater::rateSurchargeForPeril(const AmerMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CURRENCY.SURCHARGEFORPERIL", 0.95);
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

double AmerMarineCurrencyRater::rateSurchargeForTerm(const AmerMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CURRENCY.SURCHARGEFORTERM", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCurrencyRater::rateBrokerageByRoute(const AmerMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CURRENCY.BROKERAGEBYROUTE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCurrencyRater::rateSurchargeByRoute(const AmerMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CURRENCY.SURCHARGEBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCurrencyRater::rateLevyByRoute(const AmerMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CURRENCY.LEVYBYROUTE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCurrencyRater::rateLevy(const AmerMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CURRENCY.LEVY", 1.25);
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

double AmerMarineCurrencyRater::rateLevyByClass(const AmerMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CURRENCY.LEVYBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCurrencyRater::rateReserveForPeril(const AmerMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CURRENCY.RESERVEFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
