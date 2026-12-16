// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitWarrantyRater::AmerTransitWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit warranty");
    }
}

double AmerTransitWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitWarrantyRater::baseRate(const AmerTransitWarrantyInput& in) const {
    const double rate = lookup("AMER_TRANSIT_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerTransitWarrantyRater::validate(const AmerTransitWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerTransitWarrantyRater::rateLevyForTerm(const AmerTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_WARRANTY.LEVYFORTERM", 0.95);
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

double AmerTransitWarrantyRater::rateDiscountForPeril(const AmerTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_WARRANTY.DISCOUNTFORPERIL", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitWarrantyRater::rateLoadingForTerm(const AmerTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_WARRANTY.LOADINGFORTERM", 0.85);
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

double AmerTransitWarrantyRater::rateSurchargeByRoute(const AmerTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_WARRANTY.SURCHARGEBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitWarrantyRater::rateExcessForPeril(const AmerTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_WARRANTY.EXCESSFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitWarrantyRater::rateDiscountByRoute(const AmerTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_WARRANTY.DISCOUNTBYROUTE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitWarrantyRater::rateLevyByClass(const AmerTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_WARRANTY.LEVYBYCLASS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitWarrantyRater::rateBrokerageByAge(const AmerTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_WARRANTY.BROKERAGEBYAGE", 0.95);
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

double AmerTransitWarrantyRater::rateLevyForPeril(const AmerTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_WARRANTY.LEVYFORPERIL", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitWarrantyRater::rateBrokerageForPeril(const AmerTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_WARRANTY.BROKERAGEFORPERIL", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
