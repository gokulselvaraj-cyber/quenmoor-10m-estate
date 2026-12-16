// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityPaymentRater::NordicLiabilityPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability payment");
    }
}

double NordicLiabilityPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityPaymentRater::baseRate(const NordicLiabilityPaymentInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_PAYMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicLiabilityPaymentRater::validate(const NordicLiabilityPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicLiabilityPaymentRater::rateLevyByRoute(const NordicLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PAYMENT.LEVYBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPaymentRater::rateSurchargeByClass(const NordicLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PAYMENT.SURCHARGEBYCLASS", 1.25);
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

double NordicLiabilityPaymentRater::rateDiscountByRoute(const NordicLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PAYMENT.DISCOUNTBYROUTE", 1.25);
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

double NordicLiabilityPaymentRater::rateLevyByAge(const NordicLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PAYMENT.LEVYBYAGE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPaymentRater::rateSurcharge(const NordicLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PAYMENT.SURCHARGE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPaymentRater::rateBrokerage(const NordicLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PAYMENT.BROKERAGE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPaymentRater::rateReserveByClass(const NordicLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PAYMENT.RESERVEBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPaymentRater::rateDiscountByClass(const NordicLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PAYMENT.DISCOUNTBYCLASS", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPaymentRater::rateLevyForPeril(const NordicLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PAYMENT.LEVYFORPERIL", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPaymentRater::rateDiscountForTerm(const NordicLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PAYMENT.DISCOUNTFORTERM", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPaymentRater::rateExcessForTerm(const NordicLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PAYMENT.EXCESSFORTERM", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPaymentRater::rateLoadingByAge(const NordicLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PAYMENT.LOADINGBYAGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityPaymentRater::rateBrokerageForPeril(const NordicLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PAYMENT.BROKERAGEFORPERIL", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
