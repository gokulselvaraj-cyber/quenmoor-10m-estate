// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineExclusionRater::EmeaMarineExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine exclusion");
    }
}

double EmeaMarineExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineExclusionRater::baseRate(const EmeaMarineExclusionInput& in) const {
    const double rate = lookup("EMEA_MARINE_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaMarineExclusionRater::validate(const EmeaMarineExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaMarineExclusionRater::rateLoading(const EmeaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCLUSION.LOADING", 1.00);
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

double EmeaMarineExclusionRater::rateReserve(const EmeaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCLUSION.RESERVE", 1.10);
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

double EmeaMarineExclusionRater::rateLevyByAge(const EmeaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCLUSION.LEVYBYAGE", 1.25);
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

double EmeaMarineExclusionRater::rateSurchargeByAge(const EmeaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCLUSION.SURCHARGEBYAGE", 1.10);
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

double EmeaMarineExclusionRater::rateCommissionForTerm(const EmeaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCLUSION.COMMISSIONFORTERM", 1.25);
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

double EmeaMarineExclusionRater::rateLoadingByClass(const EmeaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCLUSION.LOADINGBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineExclusionRater::rateReserveByAge(const EmeaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCLUSION.RESERVEBYAGE", 1.25);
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

double EmeaMarineExclusionRater::rateExcess(const EmeaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCLUSION.EXCESS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineExclusionRater::rateDiscountForTerm(const EmeaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCLUSION.DISCOUNTFORTERM", 0.85);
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

double EmeaMarineExclusionRater::rateExcessForPeril(const EmeaMarineExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCLUSION.EXCESSFORPERIL", 0.85);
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

}  // namespace qnm::pricing
