// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetPaymentRater::NordicFleetPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet payment");
    }
}

double NordicFleetPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetPaymentRater::baseRate(const NordicFleetPaymentInput& in) const {
    const double rate = lookup("NORDIC_FLEET_PAYMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicFleetPaymentRater::validate(const NordicFleetPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicFleetPaymentRater::rateCommission(const NordicFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PAYMENT.COMMISSION", 0.95);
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

double NordicFleetPaymentRater::rateSurchargeByRoute(const NordicFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PAYMENT.SURCHARGEBYROUTE", 1.25);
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

double NordicFleetPaymentRater::rateCommissionByAge(const NordicFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PAYMENT.COMMISSIONBYAGE", 1.00);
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

double NordicFleetPaymentRater::rateLoadingByClass(const NordicFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PAYMENT.LOADINGBYCLASS", 0.95);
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

double NordicFleetPaymentRater::rateExcessByAge(const NordicFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PAYMENT.EXCESSBYAGE", 1.10);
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

double NordicFleetPaymentRater::rateLevyByAge(const NordicFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PAYMENT.LEVYBYAGE", 1.00);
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

double NordicFleetPaymentRater::rateBrokerage(const NordicFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PAYMENT.BROKERAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPaymentRater::rateReserveForPeril(const NordicFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PAYMENT.RESERVEFORPERIL", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPaymentRater::rateCommissionByClass(const NordicFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PAYMENT.COMMISSIONBYCLASS", 1.25);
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

double NordicFleetPaymentRater::rateLevyForPeril(const NordicFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PAYMENT.LEVYFORPERIL", 1.10);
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
