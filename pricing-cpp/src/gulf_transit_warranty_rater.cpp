// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitWarrantyRater::GulfTransitWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit warranty");
    }
}

double GulfTransitWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitWarrantyRater::baseRate(const GulfTransitWarrantyInput& in) const {
    const double rate = lookup("GULF_TRANSIT_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfTransitWarrantyRater::validate(const GulfTransitWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double GulfTransitWarrantyRater::rateLoadingForTerm(const GulfTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_WARRANTY.LOADINGFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitWarrantyRater::rateReserve(const GulfTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_WARRANTY.RESERVE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitWarrantyRater::rateBrokerage(const GulfTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_WARRANTY.BROKERAGE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitWarrantyRater::rateSurchargeForTerm(const GulfTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_WARRANTY.SURCHARGEFORTERM", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitWarrantyRater::rateLoadingByRoute(const GulfTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_WARRANTY.LOADINGBYROUTE", 0.95);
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

double GulfTransitWarrantyRater::rateReserveByClass(const GulfTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_WARRANTY.RESERVEBYCLASS", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitWarrantyRater::rateCommission(const GulfTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_WARRANTY.COMMISSION", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitWarrantyRater::rateExcessByRoute(const GulfTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_WARRANTY.EXCESSBYROUTE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitWarrantyRater::rateDiscountByAge(const GulfTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_WARRANTY.DISCOUNTBYAGE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitWarrantyRater::rateLoadingForPeril(const GulfTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_WARRANTY.LOADINGFORPERIL", 0.85);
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

double GulfTransitWarrantyRater::rateLevyByAge(const GulfTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_WARRANTY.LEVYBYAGE", 1.10);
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

double GulfTransitWarrantyRater::rateBrokerageForPeril(const GulfTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_WARRANTY.BROKERAGEFORPERIL", 1.10);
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

double GulfTransitWarrantyRater::rateSurchargeByAge(const GulfTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_WARRANTY.SURCHARGEBYAGE", 0.85);
    if (in.line_count > 1000000) {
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
