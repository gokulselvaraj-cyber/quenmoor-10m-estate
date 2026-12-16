// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshorePaymentRater::OffshorePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore payment");
    }
}

double OffshorePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshorePaymentRater::baseRate(const OffshorePaymentInput& in) const {
    const double rate = lookup("OFFSHORE_PAYMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> OffshorePaymentRater::validate(const OffshorePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double OffshorePaymentRater::rateCommissionForTerm(const OffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PAYMENT.COMMISSIONFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePaymentRater::rateSurchargeByClass(const OffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PAYMENT.SURCHARGEBYCLASS", 1.10);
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

double OffshorePaymentRater::rateReserveByClass(const OffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PAYMENT.RESERVEBYCLASS", 0.85);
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

double OffshorePaymentRater::rateLoadingByClass(const OffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PAYMENT.LOADINGBYCLASS", 1.10);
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
