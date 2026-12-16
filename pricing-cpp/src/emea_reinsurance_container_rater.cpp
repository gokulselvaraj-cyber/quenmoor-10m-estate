// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceContainerRater::EmeaReinsuranceContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance container");
    }
}

double EmeaReinsuranceContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceContainerRater::baseRate(const EmeaReinsuranceContainerInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceContainerRater::validate(const EmeaReinsuranceContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaReinsuranceContainerRater::rateDiscountByAge(const EmeaReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CONTAINER.DISCOUNTBYAGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceContainerRater::rateBrokerage(const EmeaReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CONTAINER.BROKERAGE", 1.00);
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

double EmeaReinsuranceContainerRater::rateReserveByAge(const EmeaReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CONTAINER.RESERVEBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceContainerRater::rateLoadingForTerm(const EmeaReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CONTAINER.LOADINGFORTERM", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceContainerRater::rateCommissionByRoute(const EmeaReinsuranceContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CONTAINER.COMMISSIONBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
