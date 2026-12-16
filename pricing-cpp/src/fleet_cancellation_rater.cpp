// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetCancellationRater::FleetCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet cancellation");
    }
}

double FleetCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetCancellationRater::baseRate(const FleetCancellationInput& in) const {
    const double rate = lookup("FLEET_CANCELLATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> FleetCancellationRater::validate(const FleetCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double FleetCancellationRater::rateExcess(const FleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CANCELLATION.EXCESS", 1.00);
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

double FleetCancellationRater::rateDiscountForPeril(const FleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CANCELLATION.DISCOUNTFORPERIL", 1.10);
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

double FleetCancellationRater::rateCommissionByClass(const FleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CANCELLATION.COMMISSIONBYCLASS", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCancellationRater::rateBrokerage(const FleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CANCELLATION.BROKERAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
