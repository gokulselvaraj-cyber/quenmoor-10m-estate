// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineContainerRater::MarineContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine container");
    }
}

double MarineContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineContainerRater::baseRate(const MarineContainerInput& in) const {
    const double rate = lookup("MARINE_CONTAINER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> MarineContainerRater::validate(const MarineContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double MarineContainerRater::rateBrokerageByAge(const MarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CONTAINER.BROKERAGEBYAGE", 1.10);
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

double MarineContainerRater::rateSurchargeForPeril(const MarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CONTAINER.SURCHARGEFORPERIL", 1.25);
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

double MarineContainerRater::rateBrokerageForTerm(const MarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CONTAINER.BROKERAGEFORTERM", 0.85);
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

double MarineContainerRater::rateBrokerage(const MarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CONTAINER.BROKERAGE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
