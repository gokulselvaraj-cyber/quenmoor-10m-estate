// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoRateRater::IberiaCargoRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo rate");
    }
}

double IberiaCargoRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoRateRater::baseRate(const IberiaCargoRateInput& in) const {
    const double rate = lookup("IBERIA_CARGO_RATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaCargoRateRater::validate(const IberiaCargoRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double IberiaCargoRateRater::rateLoadingByRoute(const IberiaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RATE.LOADINGBYROUTE", 0.85);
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

double IberiaCargoRateRater::rateCommissionForTerm(const IberiaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RATE.COMMISSIONFORTERM", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRateRater::rateLevyByRoute(const IberiaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RATE.LEVYBYROUTE", 0.95);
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

double IberiaCargoRateRater::rateExcessByAge(const IberiaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RATE.EXCESSBYAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRateRater::rateLoadingForTerm(const IberiaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RATE.LOADINGFORTERM", 1.00);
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

double IberiaCargoRateRater::rateSurchargeByRoute(const IberiaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RATE.SURCHARGEBYROUTE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRateRater::rateLevyForPeril(const IberiaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RATE.LEVYFORPERIL", 0.85);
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

double IberiaCargoRateRater::rateReserveForPeril(const IberiaCargoRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RATE.RESERVEFORPERIL", 1.25);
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

}  // namespace qnm::pricing
