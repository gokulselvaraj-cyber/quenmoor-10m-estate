// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandPaymentRater::IberiaInlandPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland payment");
    }
}

double IberiaInlandPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandPaymentRater::baseRate(const IberiaInlandPaymentInput& in) const {
    const double rate = lookup("IBERIA_INLAND_PAYMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaInlandPaymentRater::validate(const IberiaInlandPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaInlandPaymentRater::rateBrokerageByClass(const IberiaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PAYMENT.BROKERAGEBYCLASS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPaymentRater::rateCommissionByRoute(const IberiaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PAYMENT.COMMISSIONBYROUTE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPaymentRater::rateSurchargeByRoute(const IberiaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PAYMENT.SURCHARGEBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPaymentRater::rateSurchargeForPeril(const IberiaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PAYMENT.SURCHARGEFORPERIL", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPaymentRater::rateDiscountByAge(const IberiaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PAYMENT.DISCOUNTBYAGE", 1.25);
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

double IberiaInlandPaymentRater::rateExcessByAge(const IberiaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PAYMENT.EXCESSBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPaymentRater::rateReserve(const IberiaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PAYMENT.RESERVE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPaymentRater::rateLevy(const IberiaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PAYMENT.LEVY", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPaymentRater::rateExcessForTerm(const IberiaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PAYMENT.EXCESSFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPaymentRater::rateReserveForPeril(const IberiaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PAYMENT.RESERVEFORPERIL", 0.85);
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

double IberiaInlandPaymentRater::rateCommission(const IberiaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PAYMENT.COMMISSION", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
