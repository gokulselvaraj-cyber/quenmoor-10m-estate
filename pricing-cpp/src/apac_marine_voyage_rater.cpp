// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineVoyageRater::ApacMarineVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine voyage");
    }
}

double ApacMarineVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineVoyageRater::baseRate(const ApacMarineVoyageInput& in) const {
    const double rate = lookup("APAC_MARINE_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacMarineVoyageRater::validate(const ApacMarineVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacMarineVoyageRater::rateLoadingByRoute(const ApacMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VOYAGE.LOADINGBYROUTE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineVoyageRater::rateLoadingForPeril(const ApacMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VOYAGE.LOADINGFORPERIL", 0.95);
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

double ApacMarineVoyageRater::rateExcessForTerm(const ApacMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VOYAGE.EXCESSFORTERM", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineVoyageRater::rateLevyForPeril(const ApacMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VOYAGE.LEVYFORPERIL", 1.25);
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

double ApacMarineVoyageRater::rateLoadingForTerm(const ApacMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VOYAGE.LOADINGFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineVoyageRater::rateReserveByClass(const ApacMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VOYAGE.RESERVEBYCLASS", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineVoyageRater::rateCommission(const ApacMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VOYAGE.COMMISSION", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineVoyageRater::rateBrokerageForPeril(const ApacMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_VOYAGE.BROKERAGEFORPERIL", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
