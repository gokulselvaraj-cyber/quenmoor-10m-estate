// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineVoyageRater::NordicMarineVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine voyage");
    }
}

double NordicMarineVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineVoyageRater::baseRate(const NordicMarineVoyageInput& in) const {
    const double rate = lookup("NORDIC_MARINE_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicMarineVoyageRater::validate(const NordicMarineVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicMarineVoyageRater::rateCommissionByAge(const NordicMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VOYAGE.COMMISSIONBYAGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineVoyageRater::rateLoadingByClass(const NordicMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VOYAGE.LOADINGBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineVoyageRater::rateExcessByRoute(const NordicMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VOYAGE.EXCESSBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineVoyageRater::rateBrokerage(const NordicMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VOYAGE.BROKERAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineVoyageRater::rateReserveByRoute(const NordicMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VOYAGE.RESERVEBYROUTE", 0.95);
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

double NordicMarineVoyageRater::rateReserveForTerm(const NordicMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VOYAGE.RESERVEFORTERM", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineVoyageRater::rateLoading(const NordicMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VOYAGE.LOADING", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineVoyageRater::rateLevyByRoute(const NordicMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VOYAGE.LEVYBYROUTE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineVoyageRater::rateBrokerageForPeril(const NordicMarineVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_VOYAGE.BROKERAGEFORPERIL", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
