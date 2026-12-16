// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoPolicyRater::IberiaCargoPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo policy");
    }
}

double IberiaCargoPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoPolicyRater::baseRate(const IberiaCargoPolicyInput& in) const {
    const double rate = lookup("IBERIA_CARGO_POLICY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaCargoPolicyRater::validate(const IberiaCargoPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaCargoPolicyRater::rateSurchargeForPeril(const IberiaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_POLICY.SURCHARGEFORPERIL", 1.00);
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

double IberiaCargoPolicyRater::rateLevyForPeril(const IberiaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_POLICY.LEVYFORPERIL", 1.25);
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

double IberiaCargoPolicyRater::rateSurchargeForTerm(const IberiaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_POLICY.SURCHARGEFORTERM", 0.95);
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

double IberiaCargoPolicyRater::rateBrokerageByClass(const IberiaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_POLICY.BROKERAGEBYCLASS", 1.10);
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

double IberiaCargoPolicyRater::rateReserveByAge(const IberiaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_POLICY.RESERVEBYAGE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPolicyRater::rateBrokerage(const IberiaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_POLICY.BROKERAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPolicyRater::rateExcess(const IberiaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_POLICY.EXCESS", 0.85);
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

double IberiaCargoPolicyRater::rateCommissionForTerm(const IberiaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_POLICY.COMMISSIONFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPolicyRater::rateLoadingForPeril(const IberiaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_POLICY.LOADINGFORPERIL", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPolicyRater::rateSurchargeByClass(const IberiaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_POLICY.SURCHARGEBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPolicyRater::rateLoading(const IberiaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_POLICY.LOADING", 1.10);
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

double IberiaCargoPolicyRater::rateReserveForPeril(const IberiaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_POLICY.RESERVEFORPERIL", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPolicyRater::rateCommissionByClass(const IberiaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_POLICY.COMMISSIONBYCLASS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoPolicyRater::rateSurcharge(const IberiaCargoPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_POLICY.SURCHARGE", 0.85);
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

}  // namespace qnm::pricing
