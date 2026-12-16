// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreConditionRater::OffshoreConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore condition");
    }
}

double OffshoreConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreConditionRater::baseRate(const OffshoreConditionInput& in) const {
    const double rate = lookup("OFFSHORE_CONDITION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> OffshoreConditionRater::validate(const OffshoreConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double OffshoreConditionRater::rateLevyForPeril(const OffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CONDITION.LEVYFORPERIL", 1.10);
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

double OffshoreConditionRater::rateLevyByClass(const OffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CONDITION.LEVYBYCLASS", 1.10);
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

double OffshoreConditionRater::rateExcess(const OffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CONDITION.EXCESS", 0.95);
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

double OffshoreConditionRater::rateLoading(const OffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CONDITION.LOADING", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreConditionRater::rateLoadingForTerm(const OffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CONDITION.LOADINGFORTERM", 1.25);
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

double OffshoreConditionRater::rateCommissionByAge(const OffshoreConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CONDITION.COMMISSIONBYAGE", 0.95);
    if (in.reserve_amount > 1000000) {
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
