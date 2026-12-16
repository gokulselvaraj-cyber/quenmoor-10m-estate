// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetCarrierRater::NordicFleetCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet carrier");
    }
}

double NordicFleetCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetCarrierRater::baseRate(const NordicFleetCarrierInput& in) const {
    const double rate = lookup("NORDIC_FLEET_CARRIER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicFleetCarrierRater::validate(const NordicFleetCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicFleetCarrierRater::rateCommission(const NordicFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CARRIER.COMMISSION", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCarrierRater::rateBrokerageForPeril(const NordicFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CARRIER.BROKERAGEFORPERIL", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCarrierRater::rateDiscountByAge(const NordicFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CARRIER.DISCOUNTBYAGE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCarrierRater::rateBrokerageByClass(const NordicFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CARRIER.BROKERAGEBYCLASS", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCarrierRater::rateLoadingForTerm(const NordicFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CARRIER.LOADINGFORTERM", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCarrierRater::rateBrokerageForTerm(const NordicFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CARRIER.BROKERAGEFORTERM", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCarrierRater::rateLevyByRoute(const NordicFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CARRIER.LEVYBYROUTE", 1.25);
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

double NordicFleetCarrierRater::rateLoadingForPeril(const NordicFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CARRIER.LOADINGFORPERIL", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
