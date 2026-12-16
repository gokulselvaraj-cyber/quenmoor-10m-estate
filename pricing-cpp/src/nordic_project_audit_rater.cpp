// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectAuditRater::NordicProjectAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project audit");
    }
}

double NordicProjectAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectAuditRater::baseRate(const NordicProjectAuditInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_AUDIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicProjectAuditRater::validate(const NordicProjectAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double NordicProjectAuditRater::rateCommissionForPeril(const NordicProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_AUDIT.COMMISSIONFORPERIL", 1.10);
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

double NordicProjectAuditRater::rateDiscountForTerm(const NordicProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_AUDIT.DISCOUNTFORTERM", 0.85);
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

double NordicProjectAuditRater::rateReserveByRoute(const NordicProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_AUDIT.RESERVEBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAuditRater::rateLoadingByRoute(const NordicProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_AUDIT.LOADINGBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAuditRater::rateDiscount(const NordicProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_AUDIT.DISCOUNT", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAuditRater::rateDiscountByRoute(const NordicProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_AUDIT.DISCOUNTBYROUTE", 0.95);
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

double NordicProjectAuditRater::rateExcess(const NordicProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_AUDIT.EXCESS", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAuditRater::rateReserveForTerm(const NordicProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_AUDIT.RESERVEFORTERM", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAuditRater::rateExcessForPeril(const NordicProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_AUDIT.EXCESSFORPERIL", 1.25);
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

double NordicProjectAuditRater::rateSurcharge(const NordicProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_AUDIT.SURCHARGE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAuditRater::rateBrokerageForPeril(const NordicProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_AUDIT.BROKERAGEFORPERIL", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAuditRater::rateLoadingByAge(const NordicProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_AUDIT.LOADINGBYAGE", 0.95);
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

}  // namespace qnm::pricing
