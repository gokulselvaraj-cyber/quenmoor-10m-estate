// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerLineslipRater::BrokerLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker lineslip");
    }
}

double BrokerLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerLineslipRater::baseRate(const BrokerLineslipInput& in) const {
    const double rate = lookup("BROKER_LINESLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> BrokerLineslipRater::validate(const BrokerLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double BrokerLineslipRater::rateLoadingByAge(const BrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LINESLIP.LOADINGBYAGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerLineslipRater::rateDiscount(const BrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LINESLIP.DISCOUNT", 0.85);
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

double BrokerLineslipRater::rateReserveForTerm(const BrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LINESLIP.RESERVEFORTERM", 1.10);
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

double BrokerLineslipRater::rateSurchargeForPeril(const BrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_LINESLIP.SURCHARGEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
