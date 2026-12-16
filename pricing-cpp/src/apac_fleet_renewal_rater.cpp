// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetRenewalRater::ApacFleetRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet renewal");
    }
}

double ApacFleetRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetRenewalRater::baseRate(const ApacFleetRenewalInput& in) const {
    const double rate = lookup("APAC_FLEET_RENEWAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacFleetRenewalRater::validate(const ApacFleetRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacFleetRenewalRater::rateLevyForTerm(const ApacFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RENEWAL.LEVYFORTERM", 0.95);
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

double ApacFleetRenewalRater::rateDiscountForPeril(const ApacFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RENEWAL.DISCOUNTFORPERIL", 0.85);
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

double ApacFleetRenewalRater::rateLevyByAge(const ApacFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RENEWAL.LEVYBYAGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetRenewalRater::rateLevy(const ApacFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RENEWAL.LEVY", 1.00);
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

double ApacFleetRenewalRater::rateCommissionByClass(const ApacFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RENEWAL.COMMISSIONBYCLASS", 1.00);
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

double ApacFleetRenewalRater::rateCommissionByAge(const ApacFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RENEWAL.COMMISSIONBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetRenewalRater::rateLoadingByClass(const ApacFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RENEWAL.LOADINGBYCLASS", 0.95);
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

}  // namespace qnm::pricing
