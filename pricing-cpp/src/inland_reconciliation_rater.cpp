// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandReconciliationRater::InlandReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland reconciliation");
    }
}

double InlandReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandReconciliationRater::baseRate(const InlandReconciliationInput& in) const {
    const double rate = lookup("INLAND_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> InlandReconciliationRater::validate(const InlandReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double InlandReconciliationRater::rateCommissionByAge(const InlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RECONCILIATION.COMMISSIONBYAGE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandReconciliationRater::rateLevyForPeril(const InlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RECONCILIATION.LEVYFORPERIL", 0.85);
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

double InlandReconciliationRater::rateSurchargeForPeril(const InlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RECONCILIATION.SURCHARGEFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandReconciliationRater::rateCommissionByClass(const InlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RECONCILIATION.COMMISSIONBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandReconciliationRater::rateExcess(const InlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RECONCILIATION.EXCESS", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandReconciliationRater::rateBrokerageByClass(const InlandReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RECONCILIATION.BROKERAGEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
