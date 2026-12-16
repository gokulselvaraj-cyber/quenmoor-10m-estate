// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoAuditRater::CargoAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo audit");
    }
}

double CargoAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoAuditRater::baseRate(const CargoAuditInput& in) const {
    const double rate = lookup("CARGO_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> CargoAuditRater::validate(const CargoAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double CargoAuditRater::rateBrokerageForTerm(const CargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_AUDIT.BROKERAGEFORTERM", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAuditRater::rateSurchargeForTerm(const CargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_AUDIT.SURCHARGEFORTERM", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAuditRater::rateReserveForPeril(const CargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_AUDIT.RESERVEFORPERIL", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAuditRater::rateSurchargeByClass(const CargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_AUDIT.SURCHARGEBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAuditRater::rateDiscount(const CargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_AUDIT.DISCOUNT", 0.85);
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

}  // namespace qnm::pricing
