// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoPaymentRater::AmerCargoPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo payment");
    }
}

double AmerCargoPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoPaymentRater::baseRate(const AmerCargoPaymentInput& in) const {
    const double rate = lookup("AMER_CARGO_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerCargoPaymentRater::validate(const AmerCargoPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerCargoPaymentRater::rateSurchargeByAge(const AmerCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PAYMENT.SURCHARGEBYAGE", 1.25);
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

double AmerCargoPaymentRater::rateSurcharge(const AmerCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PAYMENT.SURCHARGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPaymentRater::rateReserveByRoute(const AmerCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PAYMENT.RESERVEBYROUTE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPaymentRater::rateLevyByClass(const AmerCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PAYMENT.LEVYBYCLASS", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoPaymentRater::rateCommissionByAge(const AmerCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PAYMENT.COMMISSIONBYAGE", 1.25);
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

double AmerCargoPaymentRater::rateLoadingByAge(const AmerCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PAYMENT.LOADINGBYAGE", 1.00);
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

double AmerCargoPaymentRater::rateBrokerageForPeril(const AmerCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_PAYMENT.BROKERAGEFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
