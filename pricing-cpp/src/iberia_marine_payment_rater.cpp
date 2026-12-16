// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarinePaymentRater::IberiaMarinePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine payment");
    }
}

double IberiaMarinePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarinePaymentRater::baseRate(const IberiaMarinePaymentInput& in) const {
    const double rate = lookup("IBERIA_MARINE_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaMarinePaymentRater::validate(const IberiaMarinePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaMarinePaymentRater::rateSurchargeForTerm(const IberiaMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PAYMENT.SURCHARGEFORTERM", 1.25);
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

double IberiaMarinePaymentRater::rateBrokerageForPeril(const IberiaMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PAYMENT.BROKERAGEFORPERIL", 1.25);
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

double IberiaMarinePaymentRater::rateDiscountByClass(const IberiaMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PAYMENT.DISCOUNTBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePaymentRater::rateExcessByAge(const IberiaMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PAYMENT.EXCESSBYAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePaymentRater::rateLoadingByRoute(const IberiaMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PAYMENT.LOADINGBYROUTE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePaymentRater::rateReserveByClass(const IberiaMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PAYMENT.RESERVEBYCLASS", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarinePaymentRater::rateSurcharge(const IberiaMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PAYMENT.SURCHARGE", 1.00);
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

double IberiaMarinePaymentRater::rateCommissionByRoute(const IberiaMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_PAYMENT.COMMISSIONBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
