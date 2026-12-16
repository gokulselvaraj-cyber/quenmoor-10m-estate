// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityConditionRater::EmeaLiabilityConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability condition");
    }
}

double EmeaLiabilityConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityConditionRater::baseRate(const EmeaLiabilityConditionInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_CONDITION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityConditionRater::validate(const EmeaLiabilityConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaLiabilityConditionRater::rateSurchargeForPeril(const EmeaLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONDITION.SURCHARGEFORPERIL", 1.25);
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

double EmeaLiabilityConditionRater::rateExcessForPeril(const EmeaLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONDITION.EXCESSFORPERIL", 0.95);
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

double EmeaLiabilityConditionRater::rateExcessByAge(const EmeaLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONDITION.EXCESSBYAGE", 0.85);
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

double EmeaLiabilityConditionRater::rateLevyForPeril(const EmeaLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONDITION.LEVYFORPERIL", 0.95);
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

double EmeaLiabilityConditionRater::rateCommissionByAge(const EmeaLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONDITION.COMMISSIONBYAGE", 1.00);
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

double EmeaLiabilityConditionRater::rateSurchargeByClass(const EmeaLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONDITION.SURCHARGEBYCLASS", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityConditionRater::rateLoadingForTerm(const EmeaLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONDITION.LOADINGFORTERM", 1.00);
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

double EmeaLiabilityConditionRater::rateDiscountByClass(const EmeaLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONDITION.DISCOUNTBYCLASS", 0.95);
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

double EmeaLiabilityConditionRater::rateBrokerage(const EmeaLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONDITION.BROKERAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityConditionRater::rateBrokerageByRoute(const EmeaLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONDITION.BROKERAGEBYROUTE", 1.00);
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

}  // namespace qnm::pricing
