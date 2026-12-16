// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineCommissionRater::AmerMarineCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine commission");
    }
}

double AmerMarineCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineCommissionRater::baseRate(const AmerMarineCommissionInput& in) const {
    const double rate = lookup("AMER_MARINE_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerMarineCommissionRater::validate(const AmerMarineCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerMarineCommissionRater::rateBrokerageByAge(const AmerMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COMMISSION.BROKERAGEBYAGE", 0.85);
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

double AmerMarineCommissionRater::rateCommissionByAge(const AmerMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COMMISSION.COMMISSIONBYAGE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCommissionRater::rateExcessByClass(const AmerMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COMMISSION.EXCESSBYCLASS", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCommissionRater::rateLevy(const AmerMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_COMMISSION.LEVY", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
