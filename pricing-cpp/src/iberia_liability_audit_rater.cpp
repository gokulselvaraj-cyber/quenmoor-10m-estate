// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityAuditRater::IberiaLiabilityAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability audit");
    }
}

double IberiaLiabilityAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityAuditRater::baseRate(const IberiaLiabilityAuditInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaLiabilityAuditRater::validate(const IberiaLiabilityAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaLiabilityAuditRater::rateSurchargeForPeril(const IberiaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_AUDIT.SURCHARGEFORPERIL", 0.95);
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

double IberiaLiabilityAuditRater::rateReserveForTerm(const IberiaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_AUDIT.RESERVEFORTERM", 1.25);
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

double IberiaLiabilityAuditRater::rateExcessByRoute(const IberiaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_AUDIT.EXCESSBYROUTE", 1.25);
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

double IberiaLiabilityAuditRater::rateExcessForPeril(const IberiaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_AUDIT.EXCESSFORPERIL", 1.00);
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

double IberiaLiabilityAuditRater::rateBrokerageByAge(const IberiaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_AUDIT.BROKERAGEBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityAuditRater::rateCommissionByClass(const IberiaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_AUDIT.COMMISSIONBYCLASS", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityAuditRater::rateExcess(const IberiaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_AUDIT.EXCESS", 1.00);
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

double IberiaLiabilityAuditRater::rateDiscount(const IberiaLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_AUDIT.DISCOUNT", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
