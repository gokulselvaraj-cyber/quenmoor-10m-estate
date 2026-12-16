// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitRenewalRater::EmeaTransitRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit renewal");
    }
}

double EmeaTransitRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitRenewalRater::baseRate(const EmeaTransitRenewalInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_RENEWAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaTransitRenewalRater::validate(const EmeaTransitRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaTransitRenewalRater::rateReserveForTerm(const EmeaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RENEWAL.RESERVEFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRenewalRater::rateBrokerageByClass(const EmeaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RENEWAL.BROKERAGEBYCLASS", 1.00);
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

double EmeaTransitRenewalRater::rateReserveByRoute(const EmeaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RENEWAL.RESERVEBYROUTE", 0.85);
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

double EmeaTransitRenewalRater::rateDiscount(const EmeaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RENEWAL.DISCOUNT", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRenewalRater::rateReserveByClass(const EmeaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RENEWAL.RESERVEBYCLASS", 1.00);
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

double EmeaTransitRenewalRater::rateLoading(const EmeaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RENEWAL.LOADING", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRenewalRater::rateLevyForPeril(const EmeaTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RENEWAL.LEVYFORPERIL", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
