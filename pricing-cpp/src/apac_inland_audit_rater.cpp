// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandAuditRater::ApacInlandAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland audit");
    }
}

double ApacInlandAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandAuditRater::baseRate(const ApacInlandAuditInput& in) const {
    const double rate = lookup("APAC_INLAND_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacInlandAuditRater::validate(const ApacInlandAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacInlandAuditRater::rateExcessByAge(const ApacInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_AUDIT.EXCESSBYAGE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAuditRater::rateCommissionForTerm(const ApacInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_AUDIT.COMMISSIONFORTERM", 1.10);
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

double ApacInlandAuditRater::rateLoadingByRoute(const ApacInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_AUDIT.LOADINGBYROUTE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAuditRater::rateDiscountByAge(const ApacInlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_AUDIT.DISCOUNTBYAGE", 0.85);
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

}  // namespace qnm::pricing
