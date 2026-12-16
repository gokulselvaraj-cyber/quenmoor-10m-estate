// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarinePolicyRater::GulfMarinePolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine policy");
    }
}

double GulfMarinePolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarinePolicyRater::baseRate(const GulfMarinePolicyInput& in) const {
    const double rate = lookup("GULF_MARINE_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfMarinePolicyRater::validate(const GulfMarinePolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double GulfMarinePolicyRater::rateSurchargeForPeril(const GulfMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_POLICY.SURCHARGEFORPERIL", 0.95);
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

double GulfMarinePolicyRater::rateCommissionByClass(const GulfMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_POLICY.COMMISSIONBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarinePolicyRater::rateDiscountByRoute(const GulfMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_POLICY.DISCOUNTBYROUTE", 0.85);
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

double GulfMarinePolicyRater::rateDiscountForPeril(const GulfMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_POLICY.DISCOUNTFORPERIL", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarinePolicyRater::rateBrokerage(const GulfMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_POLICY.BROKERAGE", 0.95);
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

double GulfMarinePolicyRater::rateReserveByRoute(const GulfMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_POLICY.RESERVEBYROUTE", 1.25);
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

double GulfMarinePolicyRater::rateReserveForPeril(const GulfMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_POLICY.RESERVEFORPERIL", 1.10);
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

double GulfMarinePolicyRater::rateDiscountByClass(const GulfMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_POLICY.DISCOUNTBYCLASS", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarinePolicyRater::rateLoadingForPeril(const GulfMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_POLICY.LOADINGFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarinePolicyRater::rateLevyForTerm(const GulfMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_POLICY.LEVYFORTERM", 0.85);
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

double GulfMarinePolicyRater::rateSurchargeByRoute(const GulfMarinePolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_POLICY.SURCHARGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
