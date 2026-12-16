// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreConditionRater::EmeaOffshoreConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore condition");
    }
}

double EmeaOffshoreConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreConditionRater::baseRate(const EmeaOffshoreConditionInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_CONDITION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreConditionRater::validate(const EmeaOffshoreConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaOffshoreConditionRater::rateLevyForPeril(const EmeaOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CONDITION.LEVYFORPERIL", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreConditionRater::rateExcess(const EmeaOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CONDITION.EXCESS", 0.85);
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

double EmeaOffshoreConditionRater::rateSurchargeForTerm(const EmeaOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CONDITION.SURCHARGEFORTERM", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreConditionRater::rateReserveByRoute(const EmeaOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CONDITION.RESERVEBYROUTE", 1.25);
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

double EmeaOffshoreConditionRater::rateReserveForPeril(const EmeaOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CONDITION.RESERVEFORPERIL", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreConditionRater::rateDiscountByAge(const EmeaOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CONDITION.DISCOUNTBYAGE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreConditionRater::rateLevyForTerm(const EmeaOffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CONDITION.LEVYFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
