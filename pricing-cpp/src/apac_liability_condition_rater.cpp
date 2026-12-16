// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityConditionRater::ApacLiabilityConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability condition");
    }
}

double ApacLiabilityConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityConditionRater::baseRate(const ApacLiabilityConditionInput& in) const {
    const double rate = lookup("APAC_LIABILITY_CONDITION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacLiabilityConditionRater::validate(const ApacLiabilityConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacLiabilityConditionRater::rateExcessByAge(const ApacLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONDITION.EXCESSBYAGE", 1.10);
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

double ApacLiabilityConditionRater::rateCommission(const ApacLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONDITION.COMMISSION", 0.85);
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

double ApacLiabilityConditionRater::rateLoadingForPeril(const ApacLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONDITION.LOADINGFORPERIL", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityConditionRater::rateBrokerageByRoute(const ApacLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONDITION.BROKERAGEBYROUTE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityConditionRater::rateDiscountForPeril(const ApacLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONDITION.DISCOUNTFORPERIL", 1.10);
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

double ApacLiabilityConditionRater::rateDiscountByClass(const ApacLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONDITION.DISCOUNTBYCLASS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityConditionRater::rateSurchargeByClass(const ApacLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONDITION.SURCHARGEBYCLASS", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityConditionRater::rateSurcharge(const ApacLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONDITION.SURCHARGE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityConditionRater::rateBrokerageForTerm(const ApacLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONDITION.BROKERAGEFORTERM", 1.25);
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

double ApacLiabilityConditionRater::rateCommissionByRoute(const ApacLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONDITION.COMMISSIONBYROUTE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityConditionRater::rateReserveByAge(const ApacLiabilityConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CONDITION.RESERVEBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
