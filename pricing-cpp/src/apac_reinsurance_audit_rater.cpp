// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceAuditRater::ApacReinsuranceAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance audit");
    }
}

double ApacReinsuranceAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceAuditRater::baseRate(const ApacReinsuranceAuditInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_AUDIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacReinsuranceAuditRater::validate(const ApacReinsuranceAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacReinsuranceAuditRater::rateBrokerageForPeril(const ApacReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_AUDIT.BROKERAGEFORPERIL", 0.95);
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

double ApacReinsuranceAuditRater::rateCommissionByAge(const ApacReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_AUDIT.COMMISSIONBYAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAuditRater::rateExcessByRoute(const ApacReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_AUDIT.EXCESSBYROUTE", 0.95);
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

double ApacReinsuranceAuditRater::rateLevyForPeril(const ApacReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_AUDIT.LEVYFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAuditRater::rateReserveByAge(const ApacReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_AUDIT.RESERVEBYAGE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAuditRater::rateLoadingForPeril(const ApacReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_AUDIT.LOADINGFORPERIL", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAuditRater::rateReserve(const ApacReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_AUDIT.RESERVE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAuditRater::rateSurchargeForPeril(const ApacReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_AUDIT.SURCHARGEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
