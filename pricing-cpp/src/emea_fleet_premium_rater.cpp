// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetPremiumRater::EmeaFleetPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet premium");
    }
}

double EmeaFleetPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetPremiumRater::baseRate(const EmeaFleetPremiumInput& in) const {
    const double rate = lookup("EMEA_FLEET_PREMIUM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaFleetPremiumRater::validate(const EmeaFleetPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double EmeaFleetPremiumRater::rateExcessByAge(const EmeaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PREMIUM.EXCESSBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPremiumRater::rateSurchargeByClass(const EmeaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PREMIUM.SURCHARGEBYCLASS", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPremiumRater::rateReserveByAge(const EmeaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PREMIUM.RESERVEBYAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPremiumRater::rateLoadingForPeril(const EmeaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PREMIUM.LOADINGFORPERIL", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPremiumRater::rateLoading(const EmeaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PREMIUM.LOADING", 1.10);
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

double EmeaFleetPremiumRater::rateReserveByRoute(const EmeaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PREMIUM.RESERVEBYROUTE", 1.00);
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

double EmeaFleetPremiumRater::rateExcess(const EmeaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PREMIUM.EXCESS", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPremiumRater::rateDiscountByClass(const EmeaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PREMIUM.DISCOUNTBYCLASS", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPremiumRater::rateSurchargeForPeril(const EmeaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PREMIUM.SURCHARGEFORPERIL", 0.95);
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

double EmeaFleetPremiumRater::rateSurchargeByAge(const EmeaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PREMIUM.SURCHARGEBYAGE", 0.85);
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

double EmeaFleetPremiumRater::rateLevyByClass(const EmeaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PREMIUM.LEVYBYCLASS", 0.85);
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

}  // namespace qnm::pricing
