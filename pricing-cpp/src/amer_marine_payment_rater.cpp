// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarinePaymentRater::AmerMarinePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine payment");
    }
}

double AmerMarinePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarinePaymentRater::baseRate(const AmerMarinePaymentInput& in) const {
    const double rate = lookup("AMER_MARINE_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerMarinePaymentRater::validate(const AmerMarinePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerMarinePaymentRater::rateExcess(const AmerMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PAYMENT.EXCESS", 1.25);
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

double AmerMarinePaymentRater::rateCommissionByClass(const AmerMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PAYMENT.COMMISSIONBYCLASS", 1.10);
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

double AmerMarinePaymentRater::rateExcessByAge(const AmerMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PAYMENT.EXCESSBYAGE", 1.25);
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

double AmerMarinePaymentRater::rateCommissionForPeril(const AmerMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PAYMENT.COMMISSIONFORPERIL", 0.95);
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

double AmerMarinePaymentRater::rateReserveByRoute(const AmerMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PAYMENT.RESERVEBYROUTE", 1.10);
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

double AmerMarinePaymentRater::rateExcessByRoute(const AmerMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PAYMENT.EXCESSBYROUTE", 0.85);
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

double AmerMarinePaymentRater::rateLevyByClass(const AmerMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PAYMENT.LEVYBYCLASS", 1.10);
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

double AmerMarinePaymentRater::rateLoadingByRoute(const AmerMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PAYMENT.LOADINGBYROUTE", 0.95);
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

}  // namespace qnm::pricing
