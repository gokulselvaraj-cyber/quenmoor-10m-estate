// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineExclusionRater::MarineExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine exclusion");
    }
}

double MarineExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineExclusionRater::baseRate(const MarineExclusionInput& in) const {
    const double rate = lookup("MARINE_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> MarineExclusionRater::validate(const MarineExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double MarineExclusionRater::rateBrokerageByAge(const MarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCLUSION.BROKERAGEBYAGE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineExclusionRater::rateLevyByClass(const MarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCLUSION.LEVYBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineExclusionRater::rateExcessByClass(const MarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCLUSION.EXCESSBYCLASS", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineExclusionRater::rateDiscountByRoute(const MarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCLUSION.DISCOUNTBYROUTE", 0.95);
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

double MarineExclusionRater::rateLevyByAge(const MarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCLUSION.LEVYBYAGE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineExclusionRater::rateExcess(const MarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCLUSION.EXCESS", 0.85);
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

double MarineExclusionRater::rateCommissionByAge(const MarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCLUSION.COMMISSIONBYAGE", 0.95);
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

double MarineExclusionRater::rateDiscount(const MarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCLUSION.DISCOUNT", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineExclusionRater::rateLoading(const MarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCLUSION.LOADING", 0.95);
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

double MarineExclusionRater::rateDiscountForPeril(const MarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_EXCLUSION.DISCOUNTFORPERIL", 0.95);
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

}  // namespace qnm::pricing
