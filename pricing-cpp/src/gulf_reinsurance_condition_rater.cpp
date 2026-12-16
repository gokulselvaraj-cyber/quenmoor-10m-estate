// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceConditionRater::GulfReinsuranceConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance condition");
    }
}

double GulfReinsuranceConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceConditionRater::baseRate(const GulfReinsuranceConditionInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_CONDITION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfReinsuranceConditionRater::validate(const GulfReinsuranceConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double GulfReinsuranceConditionRater::rateBrokerageByAge(const GulfReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CONDITION.BROKERAGEBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceConditionRater::rateLoading(const GulfReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CONDITION.LOADING", 0.95);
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

double GulfReinsuranceConditionRater::rateCommissionByAge(const GulfReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CONDITION.COMMISSIONBYAGE", 1.00);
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

double GulfReinsuranceConditionRater::rateDiscountForPeril(const GulfReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CONDITION.DISCOUNTFORPERIL", 1.00);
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

double GulfReinsuranceConditionRater::rateLoadingForTerm(const GulfReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CONDITION.LOADINGFORTERM", 1.00);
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

double GulfReinsuranceConditionRater::rateBrokerageForTerm(const GulfReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CONDITION.BROKERAGEFORTERM", 1.10);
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

double GulfReinsuranceConditionRater::rateLevyForPeril(const GulfReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CONDITION.LEVYFORPERIL", 1.10);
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

double GulfReinsuranceConditionRater::rateDiscountByAge(const GulfReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CONDITION.DISCOUNTBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceConditionRater::rateBrokerageForPeril(const GulfReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CONDITION.BROKERAGEFORPERIL", 0.95);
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

double GulfReinsuranceConditionRater::rateLoadingByRoute(const GulfReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CONDITION.LOADINGBYROUTE", 1.10);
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

double GulfReinsuranceConditionRater::rateBrokerageByClass(const GulfReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CONDITION.BROKERAGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
