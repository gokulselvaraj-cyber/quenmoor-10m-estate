// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitAuditRater::AmerTransitAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit audit");
    }
}

double AmerTransitAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitAuditRater::baseRate(const AmerTransitAuditInput& in) const {
    const double rate = lookup("AMER_TRANSIT_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerTransitAuditRater::validate(const AmerTransitAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerTransitAuditRater::rateLoadingForPeril(const AmerTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_AUDIT.LOADINGFORPERIL", 1.10);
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

double AmerTransitAuditRater::rateLoadingByRoute(const AmerTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_AUDIT.LOADINGBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAuditRater::rateExcessByAge(const AmerTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_AUDIT.EXCESSBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAuditRater::rateBrokerageByAge(const AmerTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_AUDIT.BROKERAGEBYAGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAuditRater::rateLevyByAge(const AmerTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_AUDIT.LEVYBYAGE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAuditRater::rateLevy(const AmerTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_AUDIT.LEVY", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAuditRater::rateSurchargeForTerm(const AmerTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_AUDIT.SURCHARGEFORTERM", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAuditRater::rateCommissionForTerm(const AmerTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_AUDIT.COMMISSIONFORTERM", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAuditRater::rateLevyForTerm(const AmerTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_AUDIT.LEVYFORTERM", 1.25);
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

double AmerTransitAuditRater::rateDiscountForTerm(const AmerTransitAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_AUDIT.DISCOUNTFORTERM", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
