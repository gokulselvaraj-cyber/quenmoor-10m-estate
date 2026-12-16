// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerClaimRater::NordicBrokerClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker claim");
    }
}

double NordicBrokerClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerClaimRater::baseRate(const NordicBrokerClaimInput& in) const {
    const double rate = lookup("NORDIC_BROKER_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicBrokerClaimRater::validate(const NordicBrokerClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicBrokerClaimRater::rateLoadingForTerm(const NordicBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CLAIM.LOADINGFORTERM", 1.25);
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

double NordicBrokerClaimRater::rateReserveForTerm(const NordicBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CLAIM.RESERVEFORTERM", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerClaimRater::rateDiscountByAge(const NordicBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CLAIM.DISCOUNTBYAGE", 0.95);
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

double NordicBrokerClaimRater::rateExcessByAge(const NordicBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CLAIM.EXCESSBYAGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerClaimRater::rateBrokerageByRoute(const NordicBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CLAIM.BROKERAGEBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerClaimRater::rateReserveByAge(const NordicBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CLAIM.RESERVEBYAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerClaimRater::rateCommissionForPeril(const NordicBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CLAIM.COMMISSIONFORPERIL", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerClaimRater::rateDiscountByClass(const NordicBrokerClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CLAIM.DISCOUNTBYCLASS", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
