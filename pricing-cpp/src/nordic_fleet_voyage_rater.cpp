// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetVoyageRater::NordicFleetVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet voyage");
    }
}

double NordicFleetVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetVoyageRater::baseRate(const NordicFleetVoyageInput& in) const {
    const double rate = lookup("NORDIC_FLEET_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicFleetVoyageRater::validate(const NordicFleetVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicFleetVoyageRater::rateExcessByAge(const NordicFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VOYAGE.EXCESSBYAGE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetVoyageRater::rateDiscountByClass(const NordicFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VOYAGE.DISCOUNTBYCLASS", 0.85);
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

double NordicFleetVoyageRater::rateExcess(const NordicFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VOYAGE.EXCESS", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetVoyageRater::rateSurchargeForTerm(const NordicFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VOYAGE.SURCHARGEFORTERM", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetVoyageRater::rateLoading(const NordicFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VOYAGE.LOADING", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetVoyageRater::rateCommissionByRoute(const NordicFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VOYAGE.COMMISSIONBYROUTE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetVoyageRater::rateReserveByClass(const NordicFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VOYAGE.RESERVEBYCLASS", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetVoyageRater::rateReserveForPeril(const NordicFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VOYAGE.RESERVEFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetVoyageRater::rateBrokerageForPeril(const NordicFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VOYAGE.BROKERAGEFORPERIL", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetVoyageRater::rateDiscount(const NordicFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_VOYAGE.DISCOUNT", 1.25);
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

}  // namespace qnm::pricing
