// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerVoyageRater::IberiaBrokerVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker voyage");
    }
}

double IberiaBrokerVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerVoyageRater::baseRate(const IberiaBrokerVoyageInput& in) const {
    const double rate = lookup("IBERIA_BROKER_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaBrokerVoyageRater::validate(const IberiaBrokerVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double IberiaBrokerVoyageRater::rateExcessForPeril(const IberiaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_VOYAGE.EXCESSFORPERIL", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerVoyageRater::rateSurchargeForPeril(const IberiaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_VOYAGE.SURCHARGEFORPERIL", 1.00);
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

double IberiaBrokerVoyageRater::rateLevyForPeril(const IberiaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_VOYAGE.LEVYFORPERIL", 0.95);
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

double IberiaBrokerVoyageRater::rateSurchargeForTerm(const IberiaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_VOYAGE.SURCHARGEFORTERM", 1.00);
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

double IberiaBrokerVoyageRater::rateCommissionByAge(const IberiaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_VOYAGE.COMMISSIONBYAGE", 1.10);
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

double IberiaBrokerVoyageRater::rateDiscountByRoute(const IberiaBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_VOYAGE.DISCOUNTBYROUTE", 1.00);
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

}  // namespace qnm::pricing
