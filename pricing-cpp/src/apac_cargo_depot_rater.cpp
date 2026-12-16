// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoDepotRater::ApacCargoDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo depot");
    }
}

double ApacCargoDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoDepotRater::baseRate(const ApacCargoDepotInput& in) const {
    const double rate = lookup("APAC_CARGO_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacCargoDepotRater::validate(const ApacCargoDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacCargoDepotRater::rateReserveByClass(const ApacCargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEPOT.RESERVEBYCLASS", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoDepotRater::rateLoadingByRoute(const ApacCargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEPOT.LOADINGBYROUTE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoDepotRater::rateLoadingByAge(const ApacCargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEPOT.LOADINGBYAGE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoDepotRater::rateSurcharge(const ApacCargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEPOT.SURCHARGE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoDepotRater::rateCommissionByAge(const ApacCargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEPOT.COMMISSIONBYAGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoDepotRater::rateSurchargeByRoute(const ApacCargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEPOT.SURCHARGEBYROUTE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoDepotRater::rateSurchargeByClass(const ApacCargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEPOT.SURCHARGEBYCLASS", 1.10);
    if (in.quantity > 50000) {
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
