// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetPaymentRater::FleetPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet payment");
    }
}

double FleetPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetPaymentRater::baseRate(const FleetPaymentInput& in) const {
    const double rate = lookup("FLEET_PAYMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> FleetPaymentRater::validate(const FleetPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double FleetPaymentRater::rateBrokerageByAge(const FleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PAYMENT.BROKERAGEBYAGE", 1.00);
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

double FleetPaymentRater::rateLevyForTerm(const FleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PAYMENT.LEVYFORTERM", 0.95);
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

double FleetPaymentRater::rateDiscountByClass(const FleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PAYMENT.DISCOUNTBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPaymentRater::rateCommissionForTerm(const FleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PAYMENT.COMMISSIONFORTERM", 0.95);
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

double FleetPaymentRater::rateSurchargeByRoute(const FleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PAYMENT.SURCHARGEBYROUTE", 0.95);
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

double FleetPaymentRater::rateLevyByRoute(const FleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PAYMENT.LEVYBYROUTE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPaymentRater::rateLoadingForTerm(const FleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PAYMENT.LOADINGFORTERM", 0.85);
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

double FleetPaymentRater::rateCommission(const FleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PAYMENT.COMMISSION", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPaymentRater::rateLoading(const FleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PAYMENT.LOADING", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPaymentRater::rateExcessByClass(const FleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PAYMENT.EXCESSBYCLASS", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
