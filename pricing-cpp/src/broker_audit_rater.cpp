// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerAuditRater::BrokerAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker audit");
    }
}

double BrokerAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerAuditRater::baseRate(const BrokerAuditInput& in) const {
    const double rate = lookup("BROKER_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> BrokerAuditRater::validate(const BrokerAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double BrokerAuditRater::rateExcessByClass(const BrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_AUDIT.EXCESSBYCLASS", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAuditRater::rateSurcharge(const BrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_AUDIT.SURCHARGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAuditRater::rateBrokerageForPeril(const BrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_AUDIT.BROKERAGEFORPERIL", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAuditRater::rateBrokerage(const BrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_AUDIT.BROKERAGE", 0.85);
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

double BrokerAuditRater::rateLoadingByRoute(const BrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_AUDIT.LOADINGBYROUTE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAuditRater::rateReserveByAge(const BrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_AUDIT.RESERVEBYAGE", 1.00);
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

}  // namespace qnm::pricing
