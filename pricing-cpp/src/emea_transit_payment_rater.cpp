// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitPaymentRater::EmeaTransitPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit payment");
    }
}

double EmeaTransitPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitPaymentRater::baseRate(const EmeaTransitPaymentInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_PAYMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaTransitPaymentRater::validate(const EmeaTransitPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaTransitPaymentRater::rateBrokerageByClass(const EmeaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PAYMENT.BROKERAGEBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitPaymentRater::rateExcessByAge(const EmeaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PAYMENT.EXCESSBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitPaymentRater::rateDiscountByClass(const EmeaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PAYMENT.DISCOUNTBYCLASS", 1.00);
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

double EmeaTransitPaymentRater::rateSurchargeByAge(const EmeaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PAYMENT.SURCHARGEBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitPaymentRater::rateExcessByClass(const EmeaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PAYMENT.EXCESSBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitPaymentRater::rateDiscountForPeril(const EmeaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PAYMENT.DISCOUNTFORPERIL", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitPaymentRater::rateLevyByRoute(const EmeaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_PAYMENT.LEVYBYROUTE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
