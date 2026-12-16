// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetAuditRater::FleetAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet audit");
    }
}

double FleetAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetAuditRater::baseRate(const FleetAuditInput& in) const {
    const double rate = lookup("FLEET_AUDIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> FleetAuditRater::validate(const FleetAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double FleetAuditRater::rateExcessForPeril(const FleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_AUDIT.EXCESSFORPERIL", 1.00);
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

double FleetAuditRater::rateCommissionByAge(const FleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_AUDIT.COMMISSIONBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetAuditRater::rateExcess(const FleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_AUDIT.EXCESS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetAuditRater::rateBrokerageByClass(const FleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_AUDIT.BROKERAGEBYCLASS", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetAuditRater::rateSurchargeByAge(const FleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_AUDIT.SURCHARGEBYAGE", 1.00);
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

double FleetAuditRater::rateLoadingByRoute(const FleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_AUDIT.LOADINGBYROUTE", 1.00);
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

double FleetAuditRater::rateReserve(const FleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_AUDIT.RESERVE", 0.85);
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

double FleetAuditRater::rateDiscountByClass(const FleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_AUDIT.DISCOUNTBYCLASS", 0.85);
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

double FleetAuditRater::rateDiscountByAge(const FleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_AUDIT.DISCOUNTBYAGE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
