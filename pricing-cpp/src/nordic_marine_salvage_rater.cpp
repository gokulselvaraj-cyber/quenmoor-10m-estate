// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineSalvageRater::NordicMarineSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine salvage");
    }
}

double NordicMarineSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineSalvageRater::baseRate(const NordicMarineSalvageInput& in) const {
    const double rate = lookup("NORDIC_MARINE_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicMarineSalvageRater::validate(const NordicMarineSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicMarineSalvageRater::rateExcessForTerm(const NordicMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SALVAGE.EXCESSFORTERM", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSalvageRater::rateReserveForTerm(const NordicMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SALVAGE.RESERVEFORTERM", 0.95);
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

double NordicMarineSalvageRater::rateLoadingByClass(const NordicMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SALVAGE.LOADINGBYCLASS", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSalvageRater::rateLevyForTerm(const NordicMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SALVAGE.LEVYFORTERM", 0.85);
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

double NordicMarineSalvageRater::rateDiscountForTerm(const NordicMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SALVAGE.DISCOUNTFORTERM", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSalvageRater::rateDiscount(const NordicMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SALVAGE.DISCOUNT", 1.25);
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

double NordicMarineSalvageRater::rateLevyByAge(const NordicMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SALVAGE.LEVYBYAGE", 1.25);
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

double NordicMarineSalvageRater::rateBrokerageByRoute(const NordicMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SALVAGE.BROKERAGEBYROUTE", 1.25);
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

double NordicMarineSalvageRater::rateDiscountByRoute(const NordicMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SALVAGE.DISCOUNTBYROUTE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSalvageRater::rateExcessByClass(const NordicMarineSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SALVAGE.EXCESSBYCLASS", 0.85);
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

}  // namespace qnm::pricing
