// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetCessionRater::FleetCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet cession");
    }
}

double FleetCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetCessionRater::baseRate(const FleetCessionInput& in) const {
    const double rate = lookup("FLEET_CESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> FleetCessionRater::validate(const FleetCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double FleetCessionRater::rateLoadingByClass(const FleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CESSION.LOADINGBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCessionRater::rateReserveForTerm(const FleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CESSION.RESERVEFORTERM", 1.00);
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

double FleetCessionRater::rateLevyForTerm(const FleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CESSION.LEVYFORTERM", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCessionRater::rateDiscountByClass(const FleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CESSION.DISCOUNTBYCLASS", 1.25);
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

double FleetCessionRater::rateExcessForTerm(const FleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CESSION.EXCESSFORTERM", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCessionRater::rateCommissionByClass(const FleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CESSION.COMMISSIONBYCLASS", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCessionRater::rateDiscountByAge(const FleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CESSION.DISCOUNTBYAGE", 1.00);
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

double FleetCessionRater::rateSurchargeByClass(const FleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CESSION.SURCHARGEBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCessionRater::rateBrokerageByRoute(const FleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CESSION.BROKERAGEBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCessionRater::rateCommissionForTerm(const FleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CESSION.COMMISSIONFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCessionRater::rateExcessByRoute(const FleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CESSION.EXCESSBYROUTE", 1.25);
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

double FleetCessionRater::rateLevyByRoute(const FleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CESSION.LEVYBYROUTE", 0.85);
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

double FleetCessionRater::rateReserve(const FleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CESSION.RESERVE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCessionRater::rateLevy(const FleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CESSION.LEVY", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
