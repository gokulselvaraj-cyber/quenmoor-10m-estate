// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityAuditRater::LiabilityAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability audit");
    }
}

double LiabilityAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityAuditRater::baseRate(const LiabilityAuditInput& in) const {
    const double rate = lookup("LIABILITY_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> LiabilityAuditRater::validate(const LiabilityAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double LiabilityAuditRater::rateLoadingByClass(const LiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_AUDIT.LOADINGBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAuditRater::rateReserve(const LiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_AUDIT.RESERVE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAuditRater::rateSurchargeForTerm(const LiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_AUDIT.SURCHARGEFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAuditRater::rateLevyForPeril(const LiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_AUDIT.LEVYFORPERIL", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAuditRater::rateDiscount(const LiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_AUDIT.DISCOUNT", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAuditRater::rateBrokerageForPeril(const LiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_AUDIT.BROKERAGEFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAuditRater::rateLoadingForTerm(const LiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_AUDIT.LOADINGFORTERM", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAuditRater::rateLevyByClass(const LiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_AUDIT.LEVYBYCLASS", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAuditRater::rateExcess(const LiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_AUDIT.EXCESS", 1.25);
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
