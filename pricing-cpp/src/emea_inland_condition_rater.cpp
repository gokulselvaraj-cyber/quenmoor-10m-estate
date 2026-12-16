// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandConditionRater::EmeaInlandConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland condition");
    }
}

double EmeaInlandConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandConditionRater::baseRate(const EmeaInlandConditionInput& in) const {
    const double rate = lookup("EMEA_INLAND_CONDITION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaInlandConditionRater::validate(const EmeaInlandConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaInlandConditionRater::rateDiscountByAge(const EmeaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CONDITION.DISCOUNTBYAGE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandConditionRater::rateLoading(const EmeaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CONDITION.LOADING", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandConditionRater::rateLoadingForPeril(const EmeaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CONDITION.LOADINGFORPERIL", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandConditionRater::rateLoadingByClass(const EmeaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CONDITION.LOADINGBYCLASS", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandConditionRater::rateSurcharge(const EmeaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CONDITION.SURCHARGE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandConditionRater::rateLevyByAge(const EmeaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CONDITION.LEVYBYAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandConditionRater::rateExcessForTerm(const EmeaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CONDITION.EXCESSFORTERM", 1.25);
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

double EmeaInlandConditionRater::rateReserve(const EmeaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CONDITION.RESERVE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandConditionRater::rateLoadingByRoute(const EmeaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CONDITION.LOADINGBYROUTE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandConditionRater::rateBrokerage(const EmeaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CONDITION.BROKERAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandConditionRater::rateLevyForPeril(const EmeaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CONDITION.LEVYFORPERIL", 0.85);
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

double EmeaInlandConditionRater::rateCommissionForTerm(const EmeaInlandConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_CONDITION.COMMISSIONFORTERM", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
