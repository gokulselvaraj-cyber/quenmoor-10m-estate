// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerInstalmentRater::IberiaBrokerInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker instalment");
    }
}

double IberiaBrokerInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerInstalmentRater::baseRate(const IberiaBrokerInstalmentInput& in) const {
    const double rate = lookup("IBERIA_BROKER_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaBrokerInstalmentRater::validate(const IberiaBrokerInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaBrokerInstalmentRater::rateBrokerageForPeril(const IberiaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INSTALMENT.BROKERAGEFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerInstalmentRater::rateSurchargeByAge(const IberiaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INSTALMENT.SURCHARGEBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerInstalmentRater::rateDiscountByRoute(const IberiaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INSTALMENT.DISCOUNTBYROUTE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerInstalmentRater::rateLevyByRoute(const IberiaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INSTALMENT.LEVYBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerInstalmentRater::rateDiscountForPeril(const IberiaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INSTALMENT.DISCOUNTFORPERIL", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerInstalmentRater::rateDiscountByAge(const IberiaBrokerInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INSTALMENT.DISCOUNTBYAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
