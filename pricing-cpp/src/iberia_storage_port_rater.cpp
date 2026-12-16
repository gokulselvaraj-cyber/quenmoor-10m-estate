// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStoragePortRater::IberiaStoragePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage port");
    }
}

double IberiaStoragePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStoragePortRater::baseRate(const IberiaStoragePortInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_PORT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaStoragePortRater::validate(const IberiaStoragePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaStoragePortRater::rateExcessByClass(const IberiaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PORT.EXCESSBYCLASS", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStoragePortRater::rateExcessForTerm(const IberiaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PORT.EXCESSFORTERM", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStoragePortRater::rateExcess(const IberiaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PORT.EXCESS", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStoragePortRater::rateCommissionByRoute(const IberiaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PORT.COMMISSIONBYROUTE", 1.10);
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

double IberiaStoragePortRater::rateCommissionByAge(const IberiaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PORT.COMMISSIONBYAGE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
