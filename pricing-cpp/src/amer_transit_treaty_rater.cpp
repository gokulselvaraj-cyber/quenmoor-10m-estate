// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitTreatyRater::AmerTransitTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit treaty");
    }
}

double AmerTransitTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitTreatyRater::baseRate(const AmerTransitTreatyInput& in) const {
    const double rate = lookup("AMER_TRANSIT_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerTransitTreatyRater::validate(const AmerTransitTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerTransitTreatyRater::rateSurchargeByClass(const AmerTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TREATY.SURCHARGEBYCLASS", 1.00);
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

double AmerTransitTreatyRater::rateReserveForTerm(const AmerTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TREATY.RESERVEFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitTreatyRater::rateReserveByClass(const AmerTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TREATY.RESERVEBYCLASS", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitTreatyRater::rateDiscountByAge(const AmerTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TREATY.DISCOUNTBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitTreatyRater::rateLevyForTerm(const AmerTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TREATY.LEVYFORTERM", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitTreatyRater::rateBrokerageForPeril(const AmerTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TREATY.BROKERAGEFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitTreatyRater::rateReserve(const AmerTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TREATY.RESERVE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitTreatyRater::rateReserveByRoute(const AmerTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TREATY.RESERVEBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitTreatyRater::rateExcessByRoute(const AmerTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TREATY.EXCESSBYROUTE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitTreatyRater::rateLoadingByClass(const AmerTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TREATY.LOADINGBYCLASS", 1.00);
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

double AmerTransitTreatyRater::rateCommissionForPeril(const AmerTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_TREATY.COMMISSIONFORPERIL", 0.95);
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

}  // namespace qnm::pricing
