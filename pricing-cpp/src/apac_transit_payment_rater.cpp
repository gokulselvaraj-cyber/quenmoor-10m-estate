// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitPaymentRater::ApacTransitPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit payment");
    }
}

double ApacTransitPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitPaymentRater::baseRate(const ApacTransitPaymentInput& in) const {
    const double rate = lookup("APAC_TRANSIT_PAYMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacTransitPaymentRater::validate(const ApacTransitPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacTransitPaymentRater::rateExcess(const ApacTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PAYMENT.EXCESS", 1.25);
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

double ApacTransitPaymentRater::rateExcessByRoute(const ApacTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PAYMENT.EXCESSBYROUTE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitPaymentRater::rateReserveForPeril(const ApacTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PAYMENT.RESERVEFORPERIL", 1.00);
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

double ApacTransitPaymentRater::rateDiscountByRoute(const ApacTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PAYMENT.DISCOUNTBYROUTE", 1.00);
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

double ApacTransitPaymentRater::rateCommissionByAge(const ApacTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PAYMENT.COMMISSIONBYAGE", 0.95);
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

double ApacTransitPaymentRater::rateLoadingByAge(const ApacTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PAYMENT.LOADINGBYAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitPaymentRater::rateDiscountForTerm(const ApacTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PAYMENT.DISCOUNTFORTERM", 0.95);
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

double ApacTransitPaymentRater::rateBrokerage(const ApacTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PAYMENT.BROKERAGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitPaymentRater::rateDiscount(const ApacTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PAYMENT.DISCOUNT", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
