// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectPaymentRater::IberiaProjectPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project payment");
    }
}

double IberiaProjectPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectPaymentRater::baseRate(const IberiaProjectPaymentInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_PAYMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaProjectPaymentRater::validate(const IberiaProjectPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaProjectPaymentRater::rateExcess(const IberiaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PAYMENT.EXCESS", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPaymentRater::rateSurchargeByAge(const IberiaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PAYMENT.SURCHARGEBYAGE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPaymentRater::rateDiscountByAge(const IberiaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PAYMENT.DISCOUNTBYAGE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPaymentRater::rateReserveByRoute(const IberiaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PAYMENT.RESERVEBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPaymentRater::rateBrokerageByAge(const IberiaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PAYMENT.BROKERAGEBYAGE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPaymentRater::rateLevyForPeril(const IberiaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PAYMENT.LEVYFORPERIL", 0.85);
    if (in.line_count > 50000) {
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
