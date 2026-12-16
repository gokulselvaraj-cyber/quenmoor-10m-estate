// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineExclusionRater::AmerMarineExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine exclusion");
    }
}

double AmerMarineExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineExclusionRater::baseRate(const AmerMarineExclusionInput& in) const {
    const double rate = lookup("AMER_MARINE_EXCLUSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerMarineExclusionRater::validate(const AmerMarineExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerMarineExclusionRater::rateSurchargeByAge(const AmerMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXCLUSION.SURCHARGEBYAGE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExclusionRater::rateReserveForPeril(const AmerMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXCLUSION.RESERVEFORPERIL", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExclusionRater::rateExcessByClass(const AmerMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXCLUSION.EXCESSBYCLASS", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExclusionRater::rateDiscount(const AmerMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXCLUSION.DISCOUNT", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExclusionRater::rateDiscountByAge(const AmerMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXCLUSION.DISCOUNTBYAGE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExclusionRater::rateLevy(const AmerMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXCLUSION.LEVY", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExclusionRater::rateExcess(const AmerMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXCLUSION.EXCESS", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExclusionRater::rateReserveForTerm(const AmerMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXCLUSION.RESERVEFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExclusionRater::rateSurcharge(const AmerMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXCLUSION.SURCHARGE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExclusionRater::rateBrokerageForTerm(const AmerMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXCLUSION.BROKERAGEFORTERM", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExclusionRater::rateDiscountForPeril(const AmerMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXCLUSION.DISCOUNTFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExclusionRater::rateLevyForPeril(const AmerMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXCLUSION.LEVYFORPERIL", 0.85);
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

double AmerMarineExclusionRater::rateReserve(const AmerMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXCLUSION.RESERVE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExclusionRater::rateSurchargeByClass(const AmerMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXCLUSION.SURCHARGEBYCLASS", 1.10);
    if (in.sum_insured > 1000000) {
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
