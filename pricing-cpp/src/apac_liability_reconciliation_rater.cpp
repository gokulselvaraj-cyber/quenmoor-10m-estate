// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityReconciliationRater::ApacLiabilityReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability reconciliation");
    }
}

double ApacLiabilityReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityReconciliationRater::baseRate(const ApacLiabilityReconciliationInput& in) const {
    const double rate = lookup("APAC_LIABILITY_RECONCILIATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacLiabilityReconciliationRater::validate(const ApacLiabilityReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacLiabilityReconciliationRater::rateDiscountForPeril(const ApacLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECONCILIATION.DISCOUNTFORPERIL", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityReconciliationRater::rateBrokerageByAge(const ApacLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECONCILIATION.BROKERAGEBYAGE", 1.10);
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

double ApacLiabilityReconciliationRater::rateCommissionForPeril(const ApacLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECONCILIATION.COMMISSIONFORPERIL", 1.25);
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

double ApacLiabilityReconciliationRater::rateDiscount(const ApacLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECONCILIATION.DISCOUNT", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityReconciliationRater::rateLoadingByClass(const ApacLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECONCILIATION.LOADINGBYCLASS", 0.85);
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

double ApacLiabilityReconciliationRater::rateExcessByAge(const ApacLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECONCILIATION.EXCESSBYAGE", 1.25);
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

double ApacLiabilityReconciliationRater::rateReserveByRoute(const ApacLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECONCILIATION.RESERVEBYROUTE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityReconciliationRater::rateExcessByClass(const ApacLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RECONCILIATION.EXCESSBYCLASS", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
