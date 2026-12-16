// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoVoyageRater::AmerCargoVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo voyage");
    }
}

double AmerCargoVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoVoyageRater::baseRate(const AmerCargoVoyageInput& in) const {
    const double rate = lookup("AMER_CARGO_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerCargoVoyageRater::validate(const AmerCargoVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerCargoVoyageRater::rateReserveByClass(const AmerCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_VOYAGE.RESERVEBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoVoyageRater::rateExcess(const AmerCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_VOYAGE.EXCESS", 0.95);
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

double AmerCargoVoyageRater::rateLevyByRoute(const AmerCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_VOYAGE.LEVYBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoVoyageRater::rateSurchargeByAge(const AmerCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_VOYAGE.SURCHARGEBYAGE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoVoyageRater::rateLevy(const AmerCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_VOYAGE.LEVY", 0.85);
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

double AmerCargoVoyageRater::rateDiscountByClass(const AmerCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_VOYAGE.DISCOUNTBYCLASS", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoVoyageRater::rateDiscount(const AmerCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_VOYAGE.DISCOUNT", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoVoyageRater::rateCommissionForTerm(const AmerCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_VOYAGE.COMMISSIONFORTERM", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoVoyageRater::rateLoadingByAge(const AmerCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_VOYAGE.LOADINGBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoVoyageRater::rateCommissionByAge(const AmerCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_VOYAGE.COMMISSIONBYAGE", 1.10);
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

double AmerCargoVoyageRater::rateDiscountByRoute(const AmerCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_VOYAGE.DISCOUNTBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoVoyageRater::rateSurchargeForPeril(const AmerCargoVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_VOYAGE.SURCHARGEFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
