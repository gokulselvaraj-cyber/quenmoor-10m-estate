// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetPerilRater::EmeaFleetPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet peril");
    }
}

double EmeaFleetPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetPerilRater::baseRate(const EmeaFleetPerilInput& in) const {
    const double rate = lookup("EMEA_FLEET_PERIL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaFleetPerilRater::validate(const EmeaFleetPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaFleetPerilRater::rateReserve(const EmeaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PERIL.RESERVE", 0.95);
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

double EmeaFleetPerilRater::rateLoadingByAge(const EmeaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PERIL.LOADINGBYAGE", 1.25);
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

double EmeaFleetPerilRater::rateLevyByAge(const EmeaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PERIL.LEVYBYAGE", 0.95);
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

double EmeaFleetPerilRater::rateBrokerageByRoute(const EmeaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PERIL.BROKERAGEBYROUTE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPerilRater::rateExcess(const EmeaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PERIL.EXCESS", 1.10);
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

double EmeaFleetPerilRater::rateSurchargeByAge(const EmeaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PERIL.SURCHARGEBYAGE", 0.95);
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

double EmeaFleetPerilRater::rateDiscount(const EmeaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PERIL.DISCOUNT", 1.00);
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

double EmeaFleetPerilRater::rateCommissionForTerm(const EmeaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PERIL.COMMISSIONFORTERM", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPerilRater::rateCommissionByClass(const EmeaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PERIL.COMMISSIONBYCLASS", 0.85);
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

double EmeaFleetPerilRater::rateBrokerageByClass(const EmeaFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PERIL.BROKERAGEBYCLASS", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
