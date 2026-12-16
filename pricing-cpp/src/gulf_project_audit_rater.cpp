// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectAuditRater::GulfProjectAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project audit");
    }
}

double GulfProjectAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectAuditRater::baseRate(const GulfProjectAuditInput& in) const {
    const double rate = lookup("GULF_PROJECT_AUDIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfProjectAuditRater::validate(const GulfProjectAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double GulfProjectAuditRater::rateLevyByClass(const GulfProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_AUDIT.LEVYBYCLASS", 1.00);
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

double GulfProjectAuditRater::rateCommissionForTerm(const GulfProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_AUDIT.COMMISSIONFORTERM", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAuditRater::rateLoadingForPeril(const GulfProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_AUDIT.LOADINGFORPERIL", 0.85);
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

double GulfProjectAuditRater::rateReserveByClass(const GulfProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_AUDIT.RESERVEBYCLASS", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAuditRater::rateExcessByRoute(const GulfProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_AUDIT.EXCESSBYROUTE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAuditRater::rateBrokerageByRoute(const GulfProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_AUDIT.BROKERAGEBYROUTE", 1.00);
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

double GulfProjectAuditRater::rateCommissionByRoute(const GulfProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_AUDIT.COMMISSIONBYROUTE", 1.25);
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

double GulfProjectAuditRater::rateSurchargeForTerm(const GulfProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_AUDIT.SURCHARGEFORTERM", 0.85);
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

double GulfProjectAuditRater::rateReserveForPeril(const GulfProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_AUDIT.RESERVEFORPERIL", 1.25);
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

}  // namespace qnm::pricing
