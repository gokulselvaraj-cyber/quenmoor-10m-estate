// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandPaymentRater::NordicInlandPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland payment");
    }
}

double NordicInlandPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandPaymentRater::baseRate(const NordicInlandPaymentInput& in) const {
    const double rate = lookup("NORDIC_INLAND_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicInlandPaymentRater::validate(const NordicInlandPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicInlandPaymentRater::rateExcess(const NordicInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PAYMENT.EXCESS", 1.00);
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

double NordicInlandPaymentRater::rateLoadingByClass(const NordicInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PAYMENT.LOADINGBYCLASS", 1.00);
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

double NordicInlandPaymentRater::rateBrokerageForTerm(const NordicInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PAYMENT.BROKERAGEFORTERM", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPaymentRater::rateCommissionForTerm(const NordicInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PAYMENT.COMMISSIONFORTERM", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPaymentRater::rateBrokerageByAge(const NordicInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PAYMENT.BROKERAGEBYAGE", 0.85);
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

double NordicInlandPaymentRater::rateReserveForPeril(const NordicInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PAYMENT.RESERVEFORPERIL", 1.00);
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

double NordicInlandPaymentRater::rateExcessForTerm(const NordicInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PAYMENT.EXCESSFORTERM", 0.85);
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

double NordicInlandPaymentRater::rateDiscountByAge(const NordicInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PAYMENT.DISCOUNTBYAGE", 1.00);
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

double NordicInlandPaymentRater::rateLoadingForPeril(const NordicInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PAYMENT.LOADINGFORPERIL", 1.10);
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

double NordicInlandPaymentRater::rateExcessByClass(const NordicInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PAYMENT.EXCESSBYCLASS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPaymentRater::rateSurchargeByClass(const NordicInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PAYMENT.SURCHARGEBYCLASS", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPaymentRater::rateCommissionByAge(const NordicInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PAYMENT.COMMISSIONBYAGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPaymentRater::rateLoadingForTerm(const NordicInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PAYMENT.LOADINGFORTERM", 0.95);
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

double NordicInlandPaymentRater::rateSurchargeByRoute(const NordicInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PAYMENT.SURCHARGEBYROUTE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
