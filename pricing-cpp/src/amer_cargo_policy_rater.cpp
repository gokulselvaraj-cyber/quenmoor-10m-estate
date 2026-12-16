// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoPolicyRater::AmerCargoPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo policy");
    }
}

double AmerCargoPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoPolicyRater::baseRate(const AmerCargoPolicyInput& in) const {
    const double rate = lookup("AMER_CARGO_POLICY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerCargoPolicyRater::validate(const AmerCargoPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerCargoPolicyRater::rateBrokerageByClass(const AmerCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_POLICY.BROKERAGEBYCLASS", 1.25);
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

double AmerCargoPolicyRater::rateLevyByAge(const AmerCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_POLICY.LEVYBYAGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPolicyRater::rateLoadingByClass(const AmerCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_POLICY.LOADINGBYCLASS", 1.25);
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

double AmerCargoPolicyRater::rateReserveForPeril(const AmerCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_POLICY.RESERVEFORPERIL", 0.95);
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

double AmerCargoPolicyRater::rateExcess(const AmerCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_POLICY.EXCESS", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPolicyRater::rateCommissionForPeril(const AmerCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_POLICY.COMMISSIONFORPERIL", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPolicyRater::rateExcessByClass(const AmerCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_POLICY.EXCESSBYCLASS", 0.95);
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

double AmerCargoPolicyRater::rateBrokerageByAge(const AmerCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_POLICY.BROKERAGEBYAGE", 0.95);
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

double AmerCargoPolicyRater::rateReserveByRoute(const AmerCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_POLICY.RESERVEBYROUTE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPolicyRater::rateExcessByAge(const AmerCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_POLICY.EXCESSBYAGE", 1.00);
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

double AmerCargoPolicyRater::rateLoadingByAge(const AmerCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_POLICY.LOADINGBYAGE", 1.25);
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

}  // namespace qnm::pricing
