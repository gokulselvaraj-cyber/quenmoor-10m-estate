// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectPortRater::NordicProjectPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project port");
    }
}

double NordicProjectPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectPortRater::baseRate(const NordicProjectPortInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_PORT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicProjectPortRater::validate(const NordicProjectPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicProjectPortRater::rateDiscountForTerm(const NordicProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PORT.DISCOUNTFORTERM", 1.10);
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

double NordicProjectPortRater::rateCommissionByClass(const NordicProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PORT.COMMISSIONBYCLASS", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectPortRater::rateBrokerageForTerm(const NordicProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PORT.BROKERAGEFORTERM", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectPortRater::rateSurcharge(const NordicProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PORT.SURCHARGE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectPortRater::rateLoadingForTerm(const NordicProjectPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PORT.LOADINGFORTERM", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
