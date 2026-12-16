// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerInsuredRater::IberiaBrokerInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker insured");
    }
}

double IberiaBrokerInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerInsuredRater::baseRate(const IberiaBrokerInsuredInput& in) const {
    const double rate = lookup("IBERIA_BROKER_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaBrokerInsuredRater::validate(const IberiaBrokerInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaBrokerInsuredRater::rateBrokerageByRoute(const IberiaBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INSURED.BROKERAGEBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerInsuredRater::rateDiscountForTerm(const IberiaBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INSURED.DISCOUNTFORTERM", 1.00);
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

double IberiaBrokerInsuredRater::rateReserveByAge(const IberiaBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INSURED.RESERVEBYAGE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerInsuredRater::rateLoadingForTerm(const IberiaBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INSURED.LOADINGFORTERM", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerInsuredRater::rateLevy(const IberiaBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INSURED.LEVY", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerInsuredRater::rateDiscountForPeril(const IberiaBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INSURED.DISCOUNTFORPERIL", 0.95);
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

}  // namespace qnm::pricing
