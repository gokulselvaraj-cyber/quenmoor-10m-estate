// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectPaymentRater::ProjectPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project payment");
    }
}

double ProjectPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectPaymentRater::baseRate(const ProjectPaymentInput& in) const {
    const double rate = lookup("PROJECT_PAYMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ProjectPaymentRater::validate(const ProjectPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ProjectPaymentRater::rateBrokerageForTerm(const ProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_PAYMENT.BROKERAGEFORTERM", 0.85);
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

double ProjectPaymentRater::rateLoadingForTerm(const ProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_PAYMENT.LOADINGFORTERM", 0.95);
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

double ProjectPaymentRater::rateReserveForPeril(const ProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_PAYMENT.RESERVEFORPERIL", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectPaymentRater::rateLoadingForPeril(const ProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_PAYMENT.LOADINGFORPERIL", 0.85);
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

double ProjectPaymentRater::rateReserveByAge(const ProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_PAYMENT.RESERVEBYAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
