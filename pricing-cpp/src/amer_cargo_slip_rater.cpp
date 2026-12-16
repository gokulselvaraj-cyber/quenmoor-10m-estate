// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoSlipRater::AmerCargoSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo slip");
    }
}

double AmerCargoSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoSlipRater::baseRate(const AmerCargoSlipInput& in) const {
    const double rate = lookup("AMER_CARGO_SLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerCargoSlipRater::validate(const AmerCargoSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerCargoSlipRater::rateDiscountByAge(const AmerCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SLIP.DISCOUNTBYAGE", 1.25);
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

double AmerCargoSlipRater::rateSurchargeByAge(const AmerCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SLIP.SURCHARGEBYAGE", 0.95);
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

double AmerCargoSlipRater::rateBrokerageForPeril(const AmerCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SLIP.BROKERAGEFORPERIL", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoSlipRater::rateSurchargeByClass(const AmerCargoSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SLIP.SURCHARGEBYCLASS", 1.10);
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
