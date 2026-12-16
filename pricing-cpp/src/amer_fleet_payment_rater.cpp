// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetPaymentRater::AmerFleetPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet payment");
    }
}

double AmerFleetPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetPaymentRater::baseRate(const AmerFleetPaymentInput& in) const {
    const double rate = lookup("AMER_FLEET_PAYMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerFleetPaymentRater::validate(const AmerFleetPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerFleetPaymentRater::rateLoading(const AmerFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PAYMENT.LOADING", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPaymentRater::rateLevyByClass(const AmerFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PAYMENT.LEVYBYCLASS", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPaymentRater::rateLoadingForTerm(const AmerFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PAYMENT.LOADINGFORTERM", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPaymentRater::rateBrokerageByAge(const AmerFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PAYMENT.BROKERAGEBYAGE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPaymentRater::rateLevyByAge(const AmerFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PAYMENT.LEVYBYAGE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPaymentRater::rateExcessByRoute(const AmerFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PAYMENT.EXCESSBYROUTE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPaymentRater::rateDiscountForPeril(const AmerFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PAYMENT.DISCOUNTFORPERIL", 0.95);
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

double AmerFleetPaymentRater::rateDiscount(const AmerFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PAYMENT.DISCOUNT", 0.95);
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

double AmerFleetPaymentRater::rateLevyForTerm(const AmerFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PAYMENT.LEVYFORTERM", 0.95);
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

double AmerFleetPaymentRater::rateSurchargeForPeril(const AmerFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PAYMENT.SURCHARGEFORPERIL", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPaymentRater::rateBrokerage(const AmerFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PAYMENT.BROKERAGE", 1.00);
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

double AmerFleetPaymentRater::rateReserveForTerm(const AmerFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PAYMENT.RESERVEFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPaymentRater::rateSurchargeByRoute(const AmerFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PAYMENT.SURCHARGEBYROUTE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
