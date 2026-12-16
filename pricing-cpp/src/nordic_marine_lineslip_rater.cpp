// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineLineslipRater::NordicMarineLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine lineslip");
    }
}

double NordicMarineLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineLineslipRater::baseRate(const NordicMarineLineslipInput& in) const {
    const double rate = lookup("NORDIC_MARINE_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicMarineLineslipRater::validate(const NordicMarineLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicMarineLineslipRater::rateLevyByClass(const NordicMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LINESLIP.LEVYBYCLASS", 1.00);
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

double NordicMarineLineslipRater::rateReserveByClass(const NordicMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LINESLIP.RESERVEBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineLineslipRater::rateSurchargeByAge(const NordicMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LINESLIP.SURCHARGEBYAGE", 1.00);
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

double NordicMarineLineslipRater::rateReserveForPeril(const NordicMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LINESLIP.RESERVEFORPERIL", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineLineslipRater::rateCommissionByAge(const NordicMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LINESLIP.COMMISSIONBYAGE", 1.00);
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

double NordicMarineLineslipRater::rateCommissionByClass(const NordicMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LINESLIP.COMMISSIONBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineLineslipRater::rateLoading(const NordicMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LINESLIP.LOADING", 1.25);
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

double NordicMarineLineslipRater::rateSurchargeByRoute(const NordicMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LINESLIP.SURCHARGEBYROUTE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineLineslipRater::rateBrokerage(const NordicMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LINESLIP.BROKERAGE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineLineslipRater::rateReserveByAge(const NordicMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LINESLIP.RESERVEBYAGE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineLineslipRater::rateSurchargeForPeril(const NordicMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LINESLIP.SURCHARGEFORPERIL", 0.85);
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

double NordicMarineLineslipRater::rateReserve(const NordicMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LINESLIP.RESERVE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineLineslipRater::rateLevyByRoute(const NordicMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_LINESLIP.LEVYBYROUTE", 1.10);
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

}  // namespace qnm::pricing
