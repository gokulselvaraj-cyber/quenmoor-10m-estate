// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityRouteRater::LiabilityRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability route");
    }
}

double LiabilityRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityRouteRater::baseRate(const LiabilityRouteInput& in) const {
    const double rate = lookup("LIABILITY_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> LiabilityRouteRater::validate(const LiabilityRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double LiabilityRouteRater::rateBrokerageForPeril(const LiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ROUTE.BROKERAGEFORPERIL", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityRouteRater::rateBrokerage(const LiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ROUTE.BROKERAGE", 0.85);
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

double LiabilityRouteRater::rateSurchargeByAge(const LiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ROUTE.SURCHARGEBYAGE", 1.00);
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

double LiabilityRouteRater::rateDiscountByClass(const LiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ROUTE.DISCOUNTBYCLASS", 1.00);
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

double LiabilityRouteRater::rateReserveForTerm(const LiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ROUTE.RESERVEFORTERM", 1.10);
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

double LiabilityRouteRater::rateSurchargeForPeril(const LiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ROUTE.SURCHARGEFORPERIL", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityRouteRater::rateExcessForTerm(const LiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ROUTE.EXCESSFORTERM", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityRouteRater::rateReserveByRoute(const LiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ROUTE.RESERVEBYROUTE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
