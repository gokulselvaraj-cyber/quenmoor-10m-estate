// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullSlipRater::NordicHullSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull slip");
    }
}

double NordicHullSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullSlipRater::baseRate(const NordicHullSlipInput& in) const {
    const double rate = lookup("NORDIC_HULL_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicHullSlipRater::validate(const NordicHullSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicHullSlipRater::rateDiscountByRoute(const NordicHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SLIP.DISCOUNTBYROUTE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullSlipRater::rateReserveByClass(const NordicHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SLIP.RESERVEBYCLASS", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullSlipRater::rateDiscountForTerm(const NordicHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SLIP.DISCOUNTFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullSlipRater::rateLevyByAge(const NordicHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SLIP.LEVYBYAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullSlipRater::rateSurchargeForPeril(const NordicHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SLIP.SURCHARGEFORPERIL", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullSlipRater::rateLoadingByRoute(const NordicHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SLIP.LOADINGBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullSlipRater::rateReserve(const NordicHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SLIP.RESERVE", 1.25);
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

double NordicHullSlipRater::rateLoadingForPeril(const NordicHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SLIP.LOADINGFORPERIL", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
