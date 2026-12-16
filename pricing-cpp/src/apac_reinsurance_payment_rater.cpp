// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsurancePaymentRater::ApacReinsurancePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance payment");
    }
}

double ApacReinsurancePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsurancePaymentRater::baseRate(const ApacReinsurancePaymentInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_PAYMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacReinsurancePaymentRater::validate(const ApacReinsurancePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacReinsurancePaymentRater::rateSurchargeByClass(const ApacReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PAYMENT.SURCHARGEBYCLASS", 1.00);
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

double ApacReinsurancePaymentRater::rateLoadingByClass(const ApacReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PAYMENT.LOADINGBYCLASS", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsurancePaymentRater::rateExcessByClass(const ApacReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PAYMENT.EXCESSBYCLASS", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsurancePaymentRater::rateDiscountForTerm(const ApacReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PAYMENT.DISCOUNTFORTERM", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsurancePaymentRater::rateExcessByRoute(const ApacReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PAYMENT.EXCESSBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsurancePaymentRater::rateSurchargeForTerm(const ApacReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PAYMENT.SURCHARGEFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
