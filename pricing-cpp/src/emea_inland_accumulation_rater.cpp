// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandAccumulationRater::EmeaInlandAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland accumulation");
    }
}

double EmeaInlandAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandAccumulationRater::baseRate(const EmeaInlandAccumulationInput& in) const {
    const double rate = lookup("EMEA_INLAND_ACCUMULATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaInlandAccumulationRater::validate(const EmeaInlandAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaInlandAccumulationRater::rateBrokerageForTerm(const EmeaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ACCUMULATION.BROKERAGEFORTERM", 1.00);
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

double EmeaInlandAccumulationRater::rateBrokerageByClass(const EmeaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ACCUMULATION.BROKERAGEBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAccumulationRater::rateDiscountByRoute(const EmeaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ACCUMULATION.DISCOUNTBYROUTE", 0.85);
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

double EmeaInlandAccumulationRater::rateExcessForPeril(const EmeaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ACCUMULATION.EXCESSFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAccumulationRater::rateReserveForPeril(const EmeaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ACCUMULATION.RESERVEFORPERIL", 1.00);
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

double EmeaInlandAccumulationRater::rateLevyByRoute(const EmeaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ACCUMULATION.LEVYBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAccumulationRater::rateReserveByClass(const EmeaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ACCUMULATION.RESERVEBYCLASS", 0.95);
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

double EmeaInlandAccumulationRater::rateDiscountByAge(const EmeaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ACCUMULATION.DISCOUNTBYAGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAccumulationRater::rateLevyForTerm(const EmeaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ACCUMULATION.LEVYFORTERM", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandAccumulationRater::rateLoadingForTerm(const EmeaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ACCUMULATION.LOADINGFORTERM", 1.00);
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

double EmeaInlandAccumulationRater::rateBrokerageByAge(const EmeaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ACCUMULATION.BROKERAGEBYAGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
