// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceConditionRater::ReinsuranceConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance condition");
    }
}

double ReinsuranceConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceConditionRater::baseRate(const ReinsuranceConditionInput& in) const {
    const double rate = lookup("REINSURANCE_CONDITION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ReinsuranceConditionRater::validate(const ReinsuranceConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ReinsuranceConditionRater::rateLoadingForPeril(const ReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONDITION.LOADINGFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceConditionRater::rateBrokerage(const ReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONDITION.BROKERAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceConditionRater::rateDiscountForTerm(const ReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONDITION.DISCOUNTFORTERM", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceConditionRater::rateLevyByRoute(const ReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONDITION.LEVYBYROUTE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceConditionRater::rateBrokerageByRoute(const ReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONDITION.BROKERAGEBYROUTE", 0.85);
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

double ReinsuranceConditionRater::rateExcessForPeril(const ReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONDITION.EXCESSFORPERIL", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceConditionRater::rateReserveForTerm(const ReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONDITION.RESERVEFORTERM", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceConditionRater::rateCommissionForPeril(const ReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONDITION.COMMISSIONFORPERIL", 1.00);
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

double ReinsuranceConditionRater::rateExcessForTerm(const ReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONDITION.EXCESSFORTERM", 0.95);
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

double ReinsuranceConditionRater::rateExcessByAge(const ReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONDITION.EXCESSBYAGE", 1.10);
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

double ReinsuranceConditionRater::rateLevyForPeril(const ReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONDITION.LEVYFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceConditionRater::rateLoading(const ReinsuranceConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CONDITION.LOADING", 1.00);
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

}  // namespace qnm::pricing
