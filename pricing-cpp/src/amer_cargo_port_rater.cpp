// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoPortRater::AmerCargoPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo port");
    }
}

double AmerCargoPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoPortRater::baseRate(const AmerCargoPortInput& in) const {
    const double rate = lookup("AMER_CARGO_PORT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerCargoPortRater::validate(const AmerCargoPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double AmerCargoPortRater::rateSurchargeByAge(const AmerCargoPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PORT.SURCHARGEBYAGE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPortRater::rateDiscountForPeril(const AmerCargoPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PORT.DISCOUNTFORPERIL", 1.10);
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

double AmerCargoPortRater::rateDiscountByClass(const AmerCargoPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PORT.DISCOUNTBYCLASS", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPortRater::rateCommission(const AmerCargoPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PORT.COMMISSION", 1.00);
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

double AmerCargoPortRater::rateCommissionByAge(const AmerCargoPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PORT.COMMISSIONBYAGE", 0.95);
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

double AmerCargoPortRater::rateSurchargeByClass(const AmerCargoPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PORT.SURCHARGEBYCLASS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPortRater::rateLoading(const AmerCargoPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PORT.LOADING", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPortRater::rateReserveByClass(const AmerCargoPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PORT.RESERVEBYCLASS", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
