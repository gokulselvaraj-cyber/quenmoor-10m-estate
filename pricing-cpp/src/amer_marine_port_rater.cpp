// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarinePortRater::AmerMarinePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine port");
    }
}

double AmerMarinePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarinePortRater::baseRate(const AmerMarinePortInput& in) const {
    const double rate = lookup("AMER_MARINE_PORT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerMarinePortRater::validate(const AmerMarinePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double AmerMarinePortRater::rateSurchargeByAge(const AmerMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PORT.SURCHARGEBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarinePortRater::rateLevyForTerm(const AmerMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PORT.LEVYFORTERM", 1.25);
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

double AmerMarinePortRater::rateReserve(const AmerMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PORT.RESERVE", 1.00);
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

double AmerMarinePortRater::rateDiscountForPeril(const AmerMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PORT.DISCOUNTFORPERIL", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarinePortRater::rateCommissionByClass(const AmerMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PORT.COMMISSIONBYCLASS", 1.25);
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

double AmerMarinePortRater::rateExcessForPeril(const AmerMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PORT.EXCESSFORPERIL", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarinePortRater::rateExcessByAge(const AmerMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PORT.EXCESSBYAGE", 1.10);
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

double AmerMarinePortRater::rateExcess(const AmerMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PORT.EXCESS", 1.25);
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

double AmerMarinePortRater::rateLoadingForPeril(const AmerMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PORT.LOADINGFORPERIL", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarinePortRater::rateLoadingByClass(const AmerMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PORT.LOADINGBYCLASS", 0.85);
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

double AmerMarinePortRater::rateBrokerageByClass(const AmerMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PORT.BROKERAGEBYCLASS", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarinePortRater::rateBrokerageForPeril(const AmerMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PORT.BROKERAGEFORPERIL", 1.00);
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

double AmerMarinePortRater::rateLevyByClass(const AmerMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PORT.LEVYBYCLASS", 0.95);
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

double AmerMarinePortRater::rateSurchargeForPeril(const AmerMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_PORT.SURCHARGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
