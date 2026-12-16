// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarinePerilRater::NordicMarinePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine peril");
    }
}

double NordicMarinePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarinePerilRater::baseRate(const NordicMarinePerilInput& in) const {
    const double rate = lookup("NORDIC_MARINE_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicMarinePerilRater::validate(const NordicMarinePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicMarinePerilRater::rateReserveForTerm(const NordicMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PERIL.RESERVEFORTERM", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarinePerilRater::rateExcessByClass(const NordicMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PERIL.EXCESSBYCLASS", 0.95);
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

double NordicMarinePerilRater::rateLoadingForPeril(const NordicMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PERIL.LOADINGFORPERIL", 1.10);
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

double NordicMarinePerilRater::rateReserve(const NordicMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PERIL.RESERVE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarinePerilRater::rateExcess(const NordicMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PERIL.EXCESS", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarinePerilRater::rateLevyByRoute(const NordicMarinePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PERIL.LEVYBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
