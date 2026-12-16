// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandAccumulationRater::AmerInlandAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland accumulation");
    }
}

double AmerInlandAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandAccumulationRater::baseRate(const AmerInlandAccumulationInput& in) const {
    const double rate = lookup("AMER_INLAND_ACCUMULATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerInlandAccumulationRater::validate(const AmerInlandAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerInlandAccumulationRater::rateBrokerageByRoute(const AmerInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ACCUMULATION.BROKERAGEBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandAccumulationRater::rateLoadingByClass(const AmerInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ACCUMULATION.LOADINGBYCLASS", 1.10);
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

double AmerInlandAccumulationRater::rateCommissionByAge(const AmerInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ACCUMULATION.COMMISSIONBYAGE", 0.95);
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

double AmerInlandAccumulationRater::rateExcessForTerm(const AmerInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ACCUMULATION.EXCESSFORTERM", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandAccumulationRater::rateReserveByAge(const AmerInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ACCUMULATION.RESERVEBYAGE", 0.85);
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

double AmerInlandAccumulationRater::rateLoadingByAge(const AmerInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ACCUMULATION.LOADINGBYAGE", 0.85);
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

double AmerInlandAccumulationRater::rateSurchargeForTerm(const AmerInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ACCUMULATION.SURCHARGEFORTERM", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandAccumulationRater::rateDiscountByClass(const AmerInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ACCUMULATION.DISCOUNTBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandAccumulationRater::rateDiscountForPeril(const AmerInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ACCUMULATION.DISCOUNTFORPERIL", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandAccumulationRater::rateBrokerageByClass(const AmerInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ACCUMULATION.BROKERAGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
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
