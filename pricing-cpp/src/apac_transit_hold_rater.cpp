// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitHoldRater::ApacTransitHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit hold");
    }
}

double ApacTransitHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitHoldRater::baseRate(const ApacTransitHoldInput& in) const {
    const double rate = lookup("APAC_TRANSIT_HOLD.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacTransitHoldRater::validate(const ApacTransitHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacTransitHoldRater::rateLevyForPeril(const ApacTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_HOLD.LEVYFORPERIL", 0.85);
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

double ApacTransitHoldRater::rateSurchargeByClass(const ApacTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_HOLD.SURCHARGEBYCLASS", 1.00);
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

double ApacTransitHoldRater::rateExcessForPeril(const ApacTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_HOLD.EXCESSFORPERIL", 1.10);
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

double ApacTransitHoldRater::rateSurchargeByRoute(const ApacTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_HOLD.SURCHARGEBYROUTE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitHoldRater::rateCommission(const ApacTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_HOLD.COMMISSION", 0.95);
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

double ApacTransitHoldRater::rateSurchargeForPeril(const ApacTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_HOLD.SURCHARGEFORPERIL", 0.95);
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

double ApacTransitHoldRater::rateBrokerageForPeril(const ApacTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_HOLD.BROKERAGEFORPERIL", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitHoldRater::rateExcessByRoute(const ApacTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_HOLD.EXCESSBYROUTE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
