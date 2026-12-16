// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitBordereauRater::NordicTransitBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit bordereau");
    }
}

double NordicTransitBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitBordereauRater::baseRate(const NordicTransitBordereauInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicTransitBordereauRater::validate(const NordicTransitBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double NordicTransitBordereauRater::rateExcessByRoute(const NordicTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_BORDEREAU.EXCESSBYROUTE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitBordereauRater::rateLoadingForPeril(const NordicTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_BORDEREAU.LOADINGFORPERIL", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitBordereauRater::rateBrokerageForPeril(const NordicTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_BORDEREAU.BROKERAGEFORPERIL", 1.00);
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

double NordicTransitBordereauRater::rateBrokerage(const NordicTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_BORDEREAU.BROKERAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitBordereauRater::rateCommissionByAge(const NordicTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_BORDEREAU.COMMISSIONBYAGE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitBordereauRater::rateLevyForPeril(const NordicTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_BORDEREAU.LEVYFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitBordereauRater::rateDiscountByClass(const NordicTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_BORDEREAU.DISCOUNTBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitBordereauRater::rateBrokerageByRoute(const NordicTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_BORDEREAU.BROKERAGEBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
