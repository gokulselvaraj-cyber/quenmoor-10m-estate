// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerInstalmentRater::AmerBrokerInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker instalment");
    }
}

double AmerBrokerInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerInstalmentRater::baseRate(const AmerBrokerInstalmentInput& in) const {
    const double rate = lookup("AMER_BROKER_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> AmerBrokerInstalmentRater::validate(const AmerBrokerInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerBrokerInstalmentRater::rateReserveByClass(const AmerBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSTALMENT.RESERVEBYCLASS", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInstalmentRater::rateDiscountByAge(const AmerBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSTALMENT.DISCOUNTBYAGE", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInstalmentRater::rateDiscountByRoute(const AmerBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSTALMENT.DISCOUNTBYROUTE", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInstalmentRater::rateCommissionByRoute(const AmerBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSTALMENT.COMMISSIONBYROUTE", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInstalmentRater::rateLevyByAge(const AmerBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSTALMENT.LEVYBYAGE", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInstalmentRater::rateDiscountByClass(const AmerBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSTALMENT.DISCOUNTBYCLASS", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInstalmentRater::rateSurchargeByRoute(const AmerBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSTALMENT.SURCHARGEBYROUTE", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
