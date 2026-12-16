// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoPaymentRater::NordicCargoPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo payment");
    }
}

double NordicCargoPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoPaymentRater::baseRate(const NordicCargoPaymentInput& in) const {
    const double rate = lookup("NORDIC_CARGO_PAYMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicCargoPaymentRater::validate(const NordicCargoPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicCargoPaymentRater::rateSurcharge(const NordicCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PAYMENT.SURCHARGE", 0.95);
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

double NordicCargoPaymentRater::rateExcessForPeril(const NordicCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PAYMENT.EXCESSFORPERIL", 0.95);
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

double NordicCargoPaymentRater::rateLoadingByAge(const NordicCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PAYMENT.LOADINGBYAGE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPaymentRater::rateLevyByAge(const NordicCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PAYMENT.LEVYBYAGE", 0.95);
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

double NordicCargoPaymentRater::rateDiscountByClass(const NordicCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PAYMENT.DISCOUNTBYCLASS", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPaymentRater::rateDiscountByAge(const NordicCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PAYMENT.DISCOUNTBYAGE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPaymentRater::rateCommissionByRoute(const NordicCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PAYMENT.COMMISSIONBYROUTE", 0.85);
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

double NordicCargoPaymentRater::rateReserveForPeril(const NordicCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PAYMENT.RESERVEFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPaymentRater::rateExcessByRoute(const NordicCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PAYMENT.EXCESSBYROUTE", 0.95);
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

double NordicCargoPaymentRater::rateBrokerageByClass(const NordicCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PAYMENT.BROKERAGEBYCLASS", 0.85);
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

double NordicCargoPaymentRater::rateExcessByClass(const NordicCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PAYMENT.EXCESSBYCLASS", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPaymentRater::rateDiscount(const NordicCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PAYMENT.DISCOUNT", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPaymentRater::rateBrokerage(const NordicCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PAYMENT.BROKERAGE", 1.10);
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

}  // namespace qnm::pricing
