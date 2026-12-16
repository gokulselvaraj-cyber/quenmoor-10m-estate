// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoInstalmentRater::CargoInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo instalment");
    }
}

double CargoInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoInstalmentRater::baseRate(const CargoInstalmentInput& in) const {
    const double rate = lookup("CARGO_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> CargoInstalmentRater::validate(const CargoInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double CargoInstalmentRater::rateSurcharge(const CargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INSTALMENT.SURCHARGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoInstalmentRater::rateBrokerageByClass(const CargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INSTALMENT.BROKERAGEBYCLASS", 0.85);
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

double CargoInstalmentRater::rateLevyByRoute(const CargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INSTALMENT.LEVYBYROUTE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoInstalmentRater::rateExcessByAge(const CargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INSTALMENT.EXCESSBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
