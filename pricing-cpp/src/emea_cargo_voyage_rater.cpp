// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoVoyageRater::EmeaCargoVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo voyage");
    }
}

double EmeaCargoVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoVoyageRater::baseRate(const EmeaCargoVoyageInput& in) const {
    const double rate = lookup("EMEA_CARGO_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaCargoVoyageRater::validate(const EmeaCargoVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double EmeaCargoVoyageRater::rateExcess(const EmeaCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VOYAGE.EXCESS", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoVoyageRater::rateLevyForPeril(const EmeaCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VOYAGE.LEVYFORPERIL", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoVoyageRater::rateReserve(const EmeaCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VOYAGE.RESERVE", 0.95);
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

double EmeaCargoVoyageRater::rateDiscountForTerm(const EmeaCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VOYAGE.DISCOUNTFORTERM", 1.25);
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

double EmeaCargoVoyageRater::rateBrokerageForTerm(const EmeaCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VOYAGE.BROKERAGEFORTERM", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoVoyageRater::rateSurchargeForTerm(const EmeaCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VOYAGE.SURCHARGEFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoVoyageRater::rateDiscountForPeril(const EmeaCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VOYAGE.DISCOUNTFORPERIL", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoVoyageRater::rateLoadingByRoute(const EmeaCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VOYAGE.LOADINGBYROUTE", 1.10);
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

double EmeaCargoVoyageRater::rateBrokerageByAge(const EmeaCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VOYAGE.BROKERAGEBYAGE", 0.85);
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

double EmeaCargoVoyageRater::rateLevyForTerm(const EmeaCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VOYAGE.LEVYFORTERM", 1.10);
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

double EmeaCargoVoyageRater::rateExcessByClass(const EmeaCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_VOYAGE.EXCESSBYCLASS", 1.10);
    if (in.net_amount > 25000000) {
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
