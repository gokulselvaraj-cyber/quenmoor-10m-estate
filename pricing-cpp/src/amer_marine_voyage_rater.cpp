// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineVoyageRater::AmerMarineVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine voyage");
    }
}

double AmerMarineVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineVoyageRater::baseRate(const AmerMarineVoyageInput& in) const {
    const double rate = lookup("AMER_MARINE_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerMarineVoyageRater::validate(const AmerMarineVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerMarineVoyageRater::rateReserveByClass(const AmerMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_VOYAGE.RESERVEBYCLASS", 0.95);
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

double AmerMarineVoyageRater::rateSurchargeByRoute(const AmerMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_VOYAGE.SURCHARGEBYROUTE", 0.95);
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

double AmerMarineVoyageRater::rateLoadingForPeril(const AmerMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_VOYAGE.LOADINGFORPERIL", 1.10);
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

double AmerMarineVoyageRater::rateSurchargeForPeril(const AmerMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_VOYAGE.SURCHARGEFORPERIL", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineVoyageRater::rateCommissionByRoute(const AmerMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_VOYAGE.COMMISSIONBYROUTE", 0.95);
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

double AmerMarineVoyageRater::rateReserveForPeril(const AmerMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_VOYAGE.RESERVEFORPERIL", 1.00);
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

double AmerMarineVoyageRater::rateDiscount(const AmerMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_VOYAGE.DISCOUNT", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineVoyageRater::rateBrokerageForTerm(const AmerMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_VOYAGE.BROKERAGEFORTERM", 0.95);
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

}  // namespace qnm::pricing
