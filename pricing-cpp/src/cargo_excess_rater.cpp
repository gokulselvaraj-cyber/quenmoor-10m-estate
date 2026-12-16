// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoExcessRater::CargoExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo excess");
    }
}

double CargoExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoExcessRater::baseRate(const CargoExcessInput& in) const {
    const double rate = lookup("CARGO_EXCESS.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> CargoExcessRater::validate(const CargoExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double CargoExcessRater::rateBrokerage(const CargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXCESS.BROKERAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoExcessRater::rateCommissionByRoute(const CargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXCESS.COMMISSIONBYROUTE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoExcessRater::rateLoadingByAge(const CargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXCESS.LOADINGBYAGE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoExcessRater::rateBrokerageByClass(const CargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXCESS.BROKERAGEBYCLASS", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoExcessRater::rateCommissionForPeril(const CargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXCESS.COMMISSIONFORPERIL", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoExcessRater::rateCommissionByClass(const CargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXCESS.COMMISSIONBYCLASS", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoExcessRater::rateBrokerageForPeril(const CargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXCESS.BROKERAGEFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoExcessRater::rateLoading(const CargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXCESS.LOADING", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoExcessRater::rateLoadingByRoute(const CargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXCESS.LOADINGBYROUTE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoExcessRater::rateLoadingForTerm(const CargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXCESS.LOADINGFORTERM", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoExcessRater::rateExcessForPeril(const CargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_EXCESS.EXCESSFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
