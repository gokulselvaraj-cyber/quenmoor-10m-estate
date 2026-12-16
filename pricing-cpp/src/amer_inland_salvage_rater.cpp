// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandSalvageRater::AmerInlandSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland salvage");
    }
}

double AmerInlandSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandSalvageRater::baseRate(const AmerInlandSalvageInput& in) const {
    const double rate = lookup("AMER_INLAND_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerInlandSalvageRater::validate(const AmerInlandSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double AmerInlandSalvageRater::rateBrokerageByClass(const AmerInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SALVAGE.BROKERAGEBYCLASS", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSalvageRater::rateBrokerageByRoute(const AmerInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SALVAGE.BROKERAGEBYROUTE", 1.00);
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

double AmerInlandSalvageRater::rateBrokerageForPeril(const AmerInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SALVAGE.BROKERAGEFORPERIL", 0.95);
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

double AmerInlandSalvageRater::rateReserveForPeril(const AmerInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SALVAGE.RESERVEFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSalvageRater::rateBrokerageByAge(const AmerInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SALVAGE.BROKERAGEBYAGE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSalvageRater::rateSurchargeForPeril(const AmerInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SALVAGE.SURCHARGEFORPERIL", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSalvageRater::rateDiscountForPeril(const AmerInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SALVAGE.DISCOUNTFORPERIL", 1.00);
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

double AmerInlandSalvageRater::rateExcess(const AmerInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SALVAGE.EXCESS", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSalvageRater::rateLoadingByRoute(const AmerInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SALVAGE.LOADINGBYROUTE", 0.85);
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

double AmerInlandSalvageRater::rateLevyByAge(const AmerInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SALVAGE.LEVYBYAGE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSalvageRater::rateDiscount(const AmerInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SALVAGE.DISCOUNT", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSalvageRater::rateDiscountByAge(const AmerInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SALVAGE.DISCOUNTBYAGE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSalvageRater::rateLevyByRoute(const AmerInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SALVAGE.LEVYBYROUTE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSalvageRater::rateBrokerage(const AmerInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SALVAGE.BROKERAGE", 0.85);
    if (in.net_amount > 1000) {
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
