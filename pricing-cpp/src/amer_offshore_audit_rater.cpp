// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreAuditRater::AmerOffshoreAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore audit");
    }
}

double AmerOffshoreAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreAuditRater::baseRate(const AmerOffshoreAuditInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_AUDIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerOffshoreAuditRater::validate(const AmerOffshoreAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerOffshoreAuditRater::rateSurchargeForPeril(const AmerOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_AUDIT.SURCHARGEFORPERIL", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreAuditRater::rateDiscountByClass(const AmerOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_AUDIT.DISCOUNTBYCLASS", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreAuditRater::rateLoadingByRoute(const AmerOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_AUDIT.LOADINGBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreAuditRater::rateSurchargeByClass(const AmerOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_AUDIT.SURCHARGEBYCLASS", 0.85);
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

double AmerOffshoreAuditRater::rateLoadingByClass(const AmerOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_AUDIT.LOADINGBYCLASS", 0.85);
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

double AmerOffshoreAuditRater::rateDiscountByAge(const AmerOffshoreAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_AUDIT.DISCOUNTBYAGE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
