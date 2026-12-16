// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetVoyageRater::AmerFleetVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet voyage");
    }
}

double AmerFleetVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetVoyageRater::baseRate(const AmerFleetVoyageInput& in) const {
    const double rate = lookup("AMER_FLEET_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerFleetVoyageRater::validate(const AmerFleetVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerFleetVoyageRater::rateReserveByAge(const AmerFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_VOYAGE.RESERVEBYAGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetVoyageRater::rateLoadingByClass(const AmerFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_VOYAGE.LOADINGBYCLASS", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetVoyageRater::rateDiscountByRoute(const AmerFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_VOYAGE.DISCOUNTBYROUTE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetVoyageRater::rateLevy(const AmerFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_VOYAGE.LEVY", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetVoyageRater::rateLevyByAge(const AmerFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_VOYAGE.LEVYBYAGE", 1.00);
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

double AmerFleetVoyageRater::rateBrokerageByClass(const AmerFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_VOYAGE.BROKERAGEBYCLASS", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetVoyageRater::rateCommissionByAge(const AmerFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_VOYAGE.COMMISSIONBYAGE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetVoyageRater::rateBrokerageForTerm(const AmerFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_VOYAGE.BROKERAGEFORTERM", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetVoyageRater::rateSurchargeByAge(const AmerFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_VOYAGE.SURCHARGEBYAGE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetVoyageRater::rateDiscountForTerm(const AmerFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_VOYAGE.DISCOUNTFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetVoyageRater::rateDiscountByClass(const AmerFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_VOYAGE.DISCOUNTBYCLASS", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetVoyageRater::rateCommissionByClass(const AmerFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_VOYAGE.COMMISSIONBYCLASS", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetVoyageRater::rateExcessForTerm(const AmerFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_VOYAGE.EXCESSFORTERM", 1.10);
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

}  // namespace qnm::pricing
