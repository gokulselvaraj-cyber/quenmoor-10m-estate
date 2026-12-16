// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineAuditRater::AmerMarineAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine audit");
    }
}

double AmerMarineAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineAuditRater::baseRate(const AmerMarineAuditInput& in) const {
    const double rate = lookup("AMER_MARINE_AUDIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerMarineAuditRater::validate(const AmerMarineAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerMarineAuditRater::rateLevyForTerm(const AmerMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_AUDIT.LEVYFORTERM", 0.95);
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

double AmerMarineAuditRater::rateCommission(const AmerMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_AUDIT.COMMISSION", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineAuditRater::rateSurchargeForPeril(const AmerMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_AUDIT.SURCHARGEFORPERIL", 1.00);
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

double AmerMarineAuditRater::rateExcessByRoute(const AmerMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_AUDIT.EXCESSBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineAuditRater::rateSurchargeByRoute(const AmerMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_AUDIT.SURCHARGEBYROUTE", 0.95);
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

double AmerMarineAuditRater::rateLoadingByRoute(const AmerMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_AUDIT.LOADINGBYROUTE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineAuditRater::rateExcess(const AmerMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_AUDIT.EXCESS", 1.25);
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

double AmerMarineAuditRater::rateBrokerage(const AmerMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_AUDIT.BROKERAGE", 0.95);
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

double AmerMarineAuditRater::rateReserveByAge(const AmerMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_AUDIT.RESERVEBYAGE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineAuditRater::rateBrokerageByAge(const AmerMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_AUDIT.BROKERAGEBYAGE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineAuditRater::rateCommissionByAge(const AmerMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_AUDIT.COMMISSIONBYAGE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
