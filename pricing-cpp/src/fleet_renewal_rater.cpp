// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetRenewalRater::FleetRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet renewal");
    }
}

double FleetRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetRenewalRater::baseRate(const FleetRenewalInput& in) const {
    const double rate = lookup("FLEET_RENEWAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> FleetRenewalRater::validate(const FleetRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double FleetRenewalRater::rateExcess(const FleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RENEWAL.EXCESS", 0.85);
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

double FleetRenewalRater::rateDiscountByRoute(const FleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RENEWAL.DISCOUNTBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRenewalRater::rateExcessForTerm(const FleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RENEWAL.EXCESSFORTERM", 0.95);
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

double FleetRenewalRater::rateLoadingForPeril(const FleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RENEWAL.LOADINGFORPERIL", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRenewalRater::rateLoadingByClass(const FleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RENEWAL.LOADINGBYCLASS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRenewalRater::rateLevyForTerm(const FleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RENEWAL.LEVYFORTERM", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
