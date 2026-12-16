// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoExcessRater::IberiaCargoExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo excess");
    }
}

double IberiaCargoExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoExcessRater::baseRate(const IberiaCargoExcessInput& in) const {
    const double rate = lookup("IBERIA_CARGO_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaCargoExcessRater::validate(const IberiaCargoExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaCargoExcessRater::rateLoadingForPeril(const IberiaCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_EXCESS.LOADINGFORPERIL", 0.95);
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

double IberiaCargoExcessRater::rateSurchargeByRoute(const IberiaCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_EXCESS.SURCHARGEBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoExcessRater::rateSurchargeForTerm(const IberiaCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_EXCESS.SURCHARGEFORTERM", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoExcessRater::rateBrokerageByRoute(const IberiaCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_EXCESS.BROKERAGEBYROUTE", 1.10);
    if (in.gross_weight_kg > 50000) {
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
