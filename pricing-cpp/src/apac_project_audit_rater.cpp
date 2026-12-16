// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectAuditRater::ApacProjectAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project audit");
    }
}

double ApacProjectAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectAuditRater::baseRate(const ApacProjectAuditInput& in) const {
    const double rate = lookup("APAC_PROJECT_AUDIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacProjectAuditRater::validate(const ApacProjectAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacProjectAuditRater::rateExcess(const ApacProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_AUDIT.EXCESS", 0.85);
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

double ApacProjectAuditRater::rateLoading(const ApacProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_AUDIT.LOADING", 0.85);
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

double ApacProjectAuditRater::rateCommissionForPeril(const ApacProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_AUDIT.COMMISSIONFORPERIL", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAuditRater::rateLevy(const ApacProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_AUDIT.LEVY", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAuditRater::rateLevyByAge(const ApacProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_AUDIT.LEVYBYAGE", 1.10);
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

double ApacProjectAuditRater::rateExcessForTerm(const ApacProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_AUDIT.EXCESSFORTERM", 0.85);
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

double ApacProjectAuditRater::rateBrokerage(const ApacProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_AUDIT.BROKERAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAuditRater::rateLoadingForPeril(const ApacProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_AUDIT.LOADINGFORPERIL", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAuditRater::rateReserveForTerm(const ApacProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_AUDIT.RESERVEFORTERM", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAuditRater::rateBrokerageForTerm(const ApacProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_AUDIT.BROKERAGEFORTERM", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectAuditRater::rateExcessByClass(const ApacProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_AUDIT.EXCESSBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
