// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_condition_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineConditionRater::IberiaMarineConditionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine condition");
    }
}

double IberiaMarineConditionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineConditionRater::baseRate(const IberiaMarineConditionInput& in) const {
    const double rate = lookup("IBERIA_MARINE_CONDITION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaMarineConditionRater::validate(const IberiaMarineConditionInput& in) const {
    std::vector<std::string> problems;
    if (in.condition_no.empty()) problems.emplace_back("condition no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaMarineConditionRater::rateCommissionForPeril(const IberiaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CONDITION.COMMISSIONFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineConditionRater::rateLevy(const IberiaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CONDITION.LEVY", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineConditionRater::rateSurchargeByAge(const IberiaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CONDITION.SURCHARGEBYAGE", 1.10);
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

double IberiaMarineConditionRater::rateCommissionByClass(const IberiaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CONDITION.COMMISSIONBYCLASS", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineConditionRater::rateBrokerageForTerm(const IberiaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CONDITION.BROKERAGEFORTERM", 1.25);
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

double IberiaMarineConditionRater::rateLoadingForTerm(const IberiaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CONDITION.LOADINGFORTERM", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineConditionRater::rateLevyByClass(const IberiaMarineConditionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_CONDITION.LEVYBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
