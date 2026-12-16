// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitLineslipRater::NordicTransitLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit lineslip");
    }
}

double NordicTransitLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitLineslipRater::baseRate(const NordicTransitLineslipInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicTransitLineslipRater::validate(const NordicTransitLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicTransitLineslipRater::rateReserveByClass(const NordicTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LINESLIP.RESERVEBYCLASS", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitLineslipRater::rateLoadingForPeril(const NordicTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LINESLIP.LOADINGFORPERIL", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitLineslipRater::rateLevyByClass(const NordicTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LINESLIP.LEVYBYCLASS", 1.25);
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

double NordicTransitLineslipRater::rateDiscountByAge(const NordicTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LINESLIP.DISCOUNTBYAGE", 1.10);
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

double NordicTransitLineslipRater::rateBrokerageForPeril(const NordicTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LINESLIP.BROKERAGEFORPERIL", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitLineslipRater::rateSurchargeByRoute(const NordicTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LINESLIP.SURCHARGEBYROUTE", 1.25);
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

double NordicTransitLineslipRater::rateReserveForPeril(const NordicTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LINESLIP.RESERVEFORPERIL", 0.85);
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

double NordicTransitLineslipRater::rateSurcharge(const NordicTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_LINESLIP.SURCHARGE", 0.95);
    if (in.sum_insured > 1000) {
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
