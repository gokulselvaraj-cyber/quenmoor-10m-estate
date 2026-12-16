// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetAuditRater::NordicFleetAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet audit");
    }
}

double NordicFleetAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetAuditRater::baseRate(const NordicFleetAuditInput& in) const {
    const double rate = lookup("NORDIC_FLEET_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicFleetAuditRater::validate(const NordicFleetAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double NordicFleetAuditRater::rateLevyForPeril(const NordicFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_AUDIT.LEVYFORPERIL", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAuditRater::rateLoading(const NordicFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_AUDIT.LOADING", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAuditRater::rateLoadingByClass(const NordicFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_AUDIT.LOADINGBYCLASS", 1.10);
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

double NordicFleetAuditRater::rateLoadingForPeril(const NordicFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_AUDIT.LOADINGFORPERIL", 1.00);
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

double NordicFleetAuditRater::rateBrokerageByRoute(const NordicFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_AUDIT.BROKERAGEBYROUTE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAuditRater::rateReserveByClass(const NordicFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_AUDIT.RESERVEBYCLASS", 1.10);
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

double NordicFleetAuditRater::rateCommissionForPeril(const NordicFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_AUDIT.COMMISSIONFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAuditRater::rateSurchargeByClass(const NordicFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_AUDIT.SURCHARGEBYCLASS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAuditRater::rateLoadingByRoute(const NordicFleetAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_AUDIT.LOADINGBYROUTE", 1.10);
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

}  // namespace qnm::pricing
