// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandContainerRater::InlandContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland container");
    }
}

double InlandContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandContainerRater::baseRate(const InlandContainerInput& in) const {
    const double rate = lookup("INLAND_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> InlandContainerRater::validate(const InlandContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double InlandContainerRater::rateBrokerageByRoute(const InlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CONTAINER.BROKERAGEBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandContainerRater::rateLevyForTerm(const InlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CONTAINER.LEVYFORTERM", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandContainerRater::rateBrokerage(const InlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CONTAINER.BROKERAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandContainerRater::rateSurchargeByClass(const InlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CONTAINER.SURCHARGEBYCLASS", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandContainerRater::rateCommission(const InlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CONTAINER.COMMISSION", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
