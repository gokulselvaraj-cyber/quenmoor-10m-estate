// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoRenewalRater::IberiaCargoRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo renewal");
    }
}

double IberiaCargoRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoRenewalRater::baseRate(const IberiaCargoRenewalInput& in) const {
    const double rate = lookup("IBERIA_CARGO_RENEWAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaCargoRenewalRater::validate(const IberiaCargoRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaCargoRenewalRater::rateLoadingByRoute(const IberiaCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RENEWAL.LOADINGBYROUTE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRenewalRater::rateReserveForTerm(const IberiaCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RENEWAL.RESERVEFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRenewalRater::rateReserveByClass(const IberiaCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RENEWAL.RESERVEBYCLASS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRenewalRater::rateCommissionByRoute(const IberiaCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RENEWAL.COMMISSIONBYROUTE", 1.10);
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

double IberiaCargoRenewalRater::rateLevyByAge(const IberiaCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RENEWAL.LEVYBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRenewalRater::rateLevyForPeril(const IberiaCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RENEWAL.LEVYFORPERIL", 1.00);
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

double IberiaCargoRenewalRater::rateCommission(const IberiaCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RENEWAL.COMMISSION", 1.25);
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

double IberiaCargoRenewalRater::rateReserveByRoute(const IberiaCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RENEWAL.RESERVEBYROUTE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRenewalRater::rateReserve(const IberiaCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RENEWAL.RESERVE", 1.00);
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

double IberiaCargoRenewalRater::rateDiscount(const IberiaCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RENEWAL.DISCOUNT", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoRenewalRater::rateLoadingForPeril(const IberiaCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_RENEWAL.LOADINGFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
