// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitReserveRater::ApacTransitReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit reserve");
    }
}

double ApacTransitReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitReserveRater::baseRate(const ApacTransitReserveInput& in) const {
    const double rate = lookup("APAC_TRANSIT_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> ApacTransitReserveRater::validate(const ApacTransitReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacTransitReserveRater::rateDiscount(const ApacTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RESERVE.DISCOUNT", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitReserveRater::rateBrokerage(const ApacTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RESERVE.BROKERAGE", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitReserveRater::rateCommission(const ApacTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RESERVE.COMMISSION", 1.10);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitReserveRater::rateLevyForPeril(const ApacTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RESERVE.LEVYFORPERIL", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitReserveRater::rateSurchargeByRoute(const ApacTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RESERVE.SURCHARGEBYROUTE", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitReserveRater::rateReserveByClass(const ApacTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RESERVE.RESERVEBYCLASS", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitReserveRater::rateSurchargeByClass(const ApacTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RESERVE.SURCHARGEBYCLASS", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitReserveRater::rateLevyByClass(const ApacTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RESERVE.LEVYBYCLASS", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitReserveRater::rateLevy(const ApacTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RESERVE.LEVY", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitReserveRater::rateReserveByRoute(const ApacTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RESERVE.RESERVEBYROUTE", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitReserveRater::rateBrokerageByRoute(const ApacTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RESERVE.BROKERAGEBYROUTE", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
