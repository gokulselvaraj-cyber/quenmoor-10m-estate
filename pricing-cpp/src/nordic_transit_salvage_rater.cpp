// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitSalvageRater::NordicTransitSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit salvage");
    }
}

double NordicTransitSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitSalvageRater::baseRate(const NordicTransitSalvageInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicTransitSalvageRater::validate(const NordicTransitSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicTransitSalvageRater::rateBrokerageByClass(const NordicTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SALVAGE.BROKERAGEBYCLASS", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSalvageRater::rateDiscountByRoute(const NordicTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SALVAGE.DISCOUNTBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSalvageRater::rateLevy(const NordicTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SALVAGE.LEVY", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSalvageRater::rateDiscountByAge(const NordicTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SALVAGE.DISCOUNTBYAGE", 1.00);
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

double NordicTransitSalvageRater::rateSurchargeByClass(const NordicTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SALVAGE.SURCHARGEBYCLASS", 0.85);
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

double NordicTransitSalvageRater::rateReserveByRoute(const NordicTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SALVAGE.RESERVEBYROUTE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSalvageRater::rateCommission(const NordicTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SALVAGE.COMMISSION", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSalvageRater::rateBrokerage(const NordicTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SALVAGE.BROKERAGE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSalvageRater::rateDiscount(const NordicTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SALVAGE.DISCOUNT", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSalvageRater::rateSurchargeForTerm(const NordicTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SALVAGE.SURCHARGEFORTERM", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitSalvageRater::rateReserveForTerm(const NordicTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SALVAGE.RESERVEFORTERM", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
