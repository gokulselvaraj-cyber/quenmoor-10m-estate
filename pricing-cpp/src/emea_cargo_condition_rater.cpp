// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoConditionRater::EmeaCargoConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo condition");
    }
}

double EmeaCargoConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoConditionRater::baseRate(const EmeaCargoConditionInput& in) const {
    const double rate = lookup("EMEA_CARGO_CONDITION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaCargoConditionRater::validate(const EmeaCargoConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaCargoConditionRater::rateDiscount(const EmeaCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONDITION.DISCOUNT", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoConditionRater::rateLevyByAge(const EmeaCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONDITION.LEVYBYAGE", 0.85);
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

double EmeaCargoConditionRater::rateExcessByRoute(const EmeaCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONDITION.EXCESSBYROUTE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoConditionRater::rateReserveByAge(const EmeaCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONDITION.RESERVEBYAGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoConditionRater::rateBrokerage(const EmeaCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONDITION.BROKERAGE", 0.95);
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

double EmeaCargoConditionRater::rateCommissionByRoute(const EmeaCargoConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONDITION.COMMISSIONBYROUTE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
