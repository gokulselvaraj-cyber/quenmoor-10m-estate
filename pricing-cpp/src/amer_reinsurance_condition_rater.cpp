// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceConditionRater::AmerReinsuranceConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance condition");
    }
}

double AmerReinsuranceConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceConditionRater::baseRate(const AmerReinsuranceConditionInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_CONDITION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerReinsuranceConditionRater::validate(const AmerReinsuranceConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerReinsuranceConditionRater::rateCommissionByAge(const AmerReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONDITION.COMMISSIONBYAGE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceConditionRater::rateBrokerageForPeril(const AmerReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONDITION.BROKERAGEFORPERIL", 0.85);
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

double AmerReinsuranceConditionRater::rateLevyByAge(const AmerReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONDITION.LEVYBYAGE", 1.25);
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

double AmerReinsuranceConditionRater::rateBrokerageByAge(const AmerReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONDITION.BROKERAGEBYAGE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceConditionRater::rateSurchargeByClass(const AmerReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONDITION.SURCHARGEBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceConditionRater::rateDiscountByAge(const AmerReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONDITION.DISCOUNTBYAGE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceConditionRater::rateLoadingByAge(const AmerReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONDITION.LOADINGBYAGE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceConditionRater::rateLoadingForPeril(const AmerReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONDITION.LOADINGFORPERIL", 0.95);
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

double AmerReinsuranceConditionRater::rateLevyByClass(const AmerReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONDITION.LEVYBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceConditionRater::rateReserveForPeril(const AmerReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONDITION.RESERVEFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceConditionRater::rateBrokerageByRoute(const AmerReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CONDITION.BROKERAGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
