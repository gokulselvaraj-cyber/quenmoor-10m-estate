// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitPaymentRater::NordicTransitPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit payment");
    }
}

double NordicTransitPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitPaymentRater::baseRate(const NordicTransitPaymentInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicTransitPaymentRater::validate(const NordicTransitPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicTransitPaymentRater::rateDiscountByRoute(const NordicTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PAYMENT.DISCOUNTBYROUTE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPaymentRater::rateCommissionByClass(const NordicTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PAYMENT.COMMISSIONBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPaymentRater::rateCommissionByAge(const NordicTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PAYMENT.COMMISSIONBYAGE", 1.25);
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

double NordicTransitPaymentRater::rateSurchargeByAge(const NordicTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PAYMENT.SURCHARGEBYAGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPaymentRater::rateLoading(const NordicTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PAYMENT.LOADING", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPaymentRater::rateSurchargeForTerm(const NordicTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PAYMENT.SURCHARGEFORTERM", 1.10);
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

double NordicTransitPaymentRater::rateReserveForPeril(const NordicTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PAYMENT.RESERVEFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPaymentRater::rateLevyByAge(const NordicTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PAYMENT.LEVYBYAGE", 0.85);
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

double NordicTransitPaymentRater::rateBrokerageForTerm(const NordicTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PAYMENT.BROKERAGEFORTERM", 0.85);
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

double NordicTransitPaymentRater::rateLoadingByAge(const NordicTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PAYMENT.LOADINGBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPaymentRater::rateLoadingForTerm(const NordicTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PAYMENT.LOADINGFORTERM", 1.10);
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

double NordicTransitPaymentRater::rateBrokerageByClass(const NordicTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PAYMENT.BROKERAGEBYCLASS", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPaymentRater::rateLevyByClass(const NordicTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PAYMENT.LEVYBYCLASS", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
