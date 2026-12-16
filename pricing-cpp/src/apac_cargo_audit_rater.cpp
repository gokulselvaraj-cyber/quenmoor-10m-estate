// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoAuditRater::ApacCargoAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo audit");
    }
}

double ApacCargoAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoAuditRater::baseRate(const ApacCargoAuditInput& in) const {
    const double rate = lookup("APAC_CARGO_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacCargoAuditRater::validate(const ApacCargoAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacCargoAuditRater::rateCommissionByRoute(const ApacCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_AUDIT.COMMISSIONBYROUTE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoAuditRater::rateCommission(const ApacCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_AUDIT.COMMISSION", 0.95);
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

double ApacCargoAuditRater::rateCommissionForTerm(const ApacCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_AUDIT.COMMISSIONFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoAuditRater::rateLoadingByAge(const ApacCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_AUDIT.LOADINGBYAGE", 1.00);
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

double ApacCargoAuditRater::rateExcessByAge(const ApacCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_AUDIT.EXCESSBYAGE", 0.85);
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

double ApacCargoAuditRater::rateSurchargeByAge(const ApacCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_AUDIT.SURCHARGEBYAGE", 0.85);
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

double ApacCargoAuditRater::rateSurcharge(const ApacCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_AUDIT.SURCHARGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoAuditRater::rateBrokerageByAge(const ApacCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_AUDIT.BROKERAGEBYAGE", 0.95);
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

double ApacCargoAuditRater::rateExcessByClass(const ApacCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_AUDIT.EXCESSBYCLASS", 0.95);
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

double ApacCargoAuditRater::rateLevyByAge(const ApacCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_AUDIT.LEVYBYAGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
