// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerAuditRater::NordicBrokerAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker audit");
    }
}

double NordicBrokerAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerAuditRater::baseRate(const NordicBrokerAuditInput& in) const {
    const double rate = lookup("NORDIC_BROKER_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicBrokerAuditRater::validate(const NordicBrokerAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double NordicBrokerAuditRater::rateLevyByClass(const NordicBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_AUDIT.LEVYBYCLASS", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAuditRater::rateExcess(const NordicBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_AUDIT.EXCESS", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAuditRater::rateReserveByAge(const NordicBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_AUDIT.RESERVEBYAGE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAuditRater::rateLoadingByRoute(const NordicBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_AUDIT.LOADINGBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAuditRater::rateDiscountByAge(const NordicBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_AUDIT.DISCOUNTBYAGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAuditRater::rateLoadingForTerm(const NordicBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_AUDIT.LOADINGFORTERM", 1.10);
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

double NordicBrokerAuditRater::rateDiscountForTerm(const NordicBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_AUDIT.DISCOUNTFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAuditRater::rateCommissionByAge(const NordicBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_AUDIT.COMMISSIONBYAGE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAuditRater::rateCommissionForPeril(const NordicBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_AUDIT.COMMISSIONFORPERIL", 1.10);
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

double NordicBrokerAuditRater::rateBrokerage(const NordicBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_AUDIT.BROKERAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAuditRater::rateExcessByAge(const NordicBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_AUDIT.EXCESSBYAGE", 1.10);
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

double NordicBrokerAuditRater::rateReserve(const NordicBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_AUDIT.RESERVE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAuditRater::rateSurchargeForTerm(const NordicBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_AUDIT.SURCHARGEFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerAuditRater::rateLoading(const NordicBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_AUDIT.LOADING", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
