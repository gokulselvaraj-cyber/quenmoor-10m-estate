// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsurancePaymentRater::AmerReinsurancePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance payment");
    }
}

double AmerReinsurancePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsurancePaymentRater::baseRate(const AmerReinsurancePaymentInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_PAYMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerReinsurancePaymentRater::validate(const AmerReinsurancePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double AmerReinsurancePaymentRater::rateLoadingByClass(const AmerReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PAYMENT.LOADINGBYCLASS", 1.00);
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

double AmerReinsurancePaymentRater::rateLoadingForTerm(const AmerReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PAYMENT.LOADINGFORTERM", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePaymentRater::rateReserveForTerm(const AmerReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PAYMENT.RESERVEFORTERM", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePaymentRater::rateCommissionByAge(const AmerReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PAYMENT.COMMISSIONBYAGE", 0.95);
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

double AmerReinsurancePaymentRater::rateBrokerageByAge(const AmerReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PAYMENT.BROKERAGEBYAGE", 1.00);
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

}  // namespace qnm::pricing
