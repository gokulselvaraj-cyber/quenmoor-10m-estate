// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitSlipRater::AmerTransitSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit slip");
    }
}

double AmerTransitSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitSlipRater::baseRate(const AmerTransitSlipInput& in) const {
    const double rate = lookup("AMER_TRANSIT_SLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerTransitSlipRater::validate(const AmerTransitSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerTransitSlipRater::rateBrokerageForTerm(const AmerTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SLIP.BROKERAGEFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSlipRater::rateReserveForTerm(const AmerTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SLIP.RESERVEFORTERM", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSlipRater::rateSurchargeByAge(const AmerTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SLIP.SURCHARGEBYAGE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSlipRater::rateBrokerageByAge(const AmerTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SLIP.BROKERAGEBYAGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSlipRater::rateLoadingForPeril(const AmerTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SLIP.LOADINGFORPERIL", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSlipRater::rateSurcharge(const AmerTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SLIP.SURCHARGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSlipRater::rateLoadingByRoute(const AmerTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SLIP.LOADINGBYROUTE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitSlipRater::rateLevyForPeril(const AmerTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_SLIP.LEVYFORPERIL", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
