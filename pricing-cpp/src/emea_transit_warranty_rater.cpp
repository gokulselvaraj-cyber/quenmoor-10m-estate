// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitWarrantyRater::EmeaTransitWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit warranty");
    }
}

double EmeaTransitWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitWarrantyRater::baseRate(const EmeaTransitWarrantyInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaTransitWarrantyRater::validate(const EmeaTransitWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaTransitWarrantyRater::rateDiscountByRoute(const EmeaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_WARRANTY.DISCOUNTBYROUTE", 0.95);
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

double EmeaTransitWarrantyRater::rateReserveByClass(const EmeaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_WARRANTY.RESERVEBYCLASS", 1.00);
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

double EmeaTransitWarrantyRater::rateReserveForTerm(const EmeaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_WARRANTY.RESERVEFORTERM", 0.85);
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

double EmeaTransitWarrantyRater::rateSurchargeByAge(const EmeaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_WARRANTY.SURCHARGEBYAGE", 0.95);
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

double EmeaTransitWarrantyRater::rateSurcharge(const EmeaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_WARRANTY.SURCHARGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitWarrantyRater::rateBrokerageByRoute(const EmeaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_WARRANTY.BROKERAGEBYROUTE", 0.85);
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

double EmeaTransitWarrantyRater::rateLevyByClass(const EmeaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_WARRANTY.LEVYBYCLASS", 0.85);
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

}  // namespace qnm::pricing
