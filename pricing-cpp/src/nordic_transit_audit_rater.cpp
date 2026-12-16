// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitAuditRater::NordicTransitAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit audit");
    }
}

double NordicTransitAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitAuditRater::baseRate(const NordicTransitAuditInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicTransitAuditRater::validate(const NordicTransitAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicTransitAuditRater::rateSurchargeByRoute(const NordicTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_AUDIT.SURCHARGEBYROUTE", 1.25);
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

double NordicTransitAuditRater::rateCommissionForPeril(const NordicTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_AUDIT.COMMISSIONFORPERIL", 0.85);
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

double NordicTransitAuditRater::rateReserveByRoute(const NordicTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_AUDIT.RESERVEBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAuditRater::rateReserveByAge(const NordicTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_AUDIT.RESERVEBYAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAuditRater::rateBrokerage(const NordicTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_AUDIT.BROKERAGE", 1.10);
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

double NordicTransitAuditRater::rateExcessByAge(const NordicTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_AUDIT.EXCESSBYAGE", 1.10);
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

double NordicTransitAuditRater::rateDiscountByRoute(const NordicTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_AUDIT.DISCOUNTBYROUTE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAuditRater::rateLevyByRoute(const NordicTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_AUDIT.LEVYBYROUTE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
