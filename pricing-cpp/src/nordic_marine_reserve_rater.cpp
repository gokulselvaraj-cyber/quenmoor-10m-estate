// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineReserveRater::NordicMarineReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine reserve");
    }
}

double NordicMarineReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineReserveRater::baseRate(const NordicMarineReserveInput& in) const {
    const double rate = lookup("NORDIC_MARINE_RESERVE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicMarineReserveRater::validate(const NordicMarineReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicMarineReserveRater::rateBrokerageForPeril(const NordicMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RESERVE.BROKERAGEFORPERIL", 1.25);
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

double NordicMarineReserveRater::rateDiscountByRoute(const NordicMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RESERVE.DISCOUNTBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineReserveRater::rateSurcharge(const NordicMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RESERVE.SURCHARGE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineReserveRater::rateCommission(const NordicMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RESERVE.COMMISSION", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineReserveRater::rateCommissionByAge(const NordicMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RESERVE.COMMISSIONBYAGE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineReserveRater::rateLoadingByAge(const NordicMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RESERVE.LOADINGBYAGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineReserveRater::rateReserve(const NordicMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RESERVE.RESERVE", 0.85);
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

double NordicMarineReserveRater::rateSurchargeForPeril(const NordicMarineReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RESERVE.SURCHARGEFORPERIL", 0.85);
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
