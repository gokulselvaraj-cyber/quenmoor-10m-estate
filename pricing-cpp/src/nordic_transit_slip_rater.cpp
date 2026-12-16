// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitSlipRater::NordicTransitSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit slip");
    }
}

double NordicTransitSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitSlipRater::baseRate(const NordicTransitSlipInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_SLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicTransitSlipRater::validate(const NordicTransitSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicTransitSlipRater::rateLevyByRoute(const NordicTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SLIP.LEVYBYROUTE", 0.85);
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

double NordicTransitSlipRater::rateSurchargeByClass(const NordicTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SLIP.SURCHARGEBYCLASS", 1.25);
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

double NordicTransitSlipRater::rateExcessByClass(const NordicTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SLIP.EXCESSBYCLASS", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSlipRater::rateLevyByAge(const NordicTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SLIP.LEVYBYAGE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSlipRater::rateBrokerageForTerm(const NordicTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SLIP.BROKERAGEFORTERM", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSlipRater::rateLoadingByRoute(const NordicTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SLIP.LOADINGBYROUTE", 1.25);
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

double NordicTransitSlipRater::rateExcessForPeril(const NordicTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SLIP.EXCESSFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSlipRater::rateSurcharge(const NordicTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SLIP.SURCHARGE", 0.85);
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

double NordicTransitSlipRater::rateLoadingByClass(const NordicTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SLIP.LOADINGBYCLASS", 1.00);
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

double NordicTransitSlipRater::rateDiscountByRoute(const NordicTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SLIP.DISCOUNTBYROUTE", 0.85);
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

double NordicTransitSlipRater::rateLoading(const NordicTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SLIP.LOADING", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSlipRater::rateDiscountForPeril(const NordicTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SLIP.DISCOUNTFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSlipRater::rateSurchargeForPeril(const NordicTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SLIP.SURCHARGEFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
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
