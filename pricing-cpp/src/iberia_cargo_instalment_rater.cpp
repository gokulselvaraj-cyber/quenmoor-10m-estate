// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoInstalmentRater::IberiaCargoInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo instalment");
    }
}

double IberiaCargoInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoInstalmentRater::baseRate(const IberiaCargoInstalmentInput& in) const {
    const double rate = lookup("IBERIA_CARGO_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaCargoInstalmentRater::validate(const IberiaCargoInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double IberiaCargoInstalmentRater::rateExcessByRoute(const IberiaCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSTALMENT.EXCESSBYROUTE", 0.95);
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

double IberiaCargoInstalmentRater::rateReserveByClass(const IberiaCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSTALMENT.RESERVEBYCLASS", 1.10);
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

double IberiaCargoInstalmentRater::rateDiscount(const IberiaCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSTALMENT.DISCOUNT", 0.95);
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

double IberiaCargoInstalmentRater::rateLevyForPeril(const IberiaCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSTALMENT.LEVYFORPERIL", 1.25);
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
