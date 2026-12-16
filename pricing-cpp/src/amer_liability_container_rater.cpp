// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityContainerRater::AmerLiabilityContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability container");
    }
}

double AmerLiabilityContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityContainerRater::baseRate(const AmerLiabilityContainerInput& in) const {
    const double rate = lookup("AMER_LIABILITY_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerLiabilityContainerRater::validate(const AmerLiabilityContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerLiabilityContainerRater::rateBrokerageForTerm(const AmerLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONTAINER.BROKERAGEFORTERM", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityContainerRater::rateLoadingForPeril(const AmerLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONTAINER.LOADINGFORPERIL", 0.85);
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

double AmerLiabilityContainerRater::rateExcess(const AmerLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONTAINER.EXCESS", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityContainerRater::rateBrokerageByAge(const AmerLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONTAINER.BROKERAGEBYAGE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityContainerRater::rateReserveByAge(const AmerLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONTAINER.RESERVEBYAGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityContainerRater::rateDiscount(const AmerLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONTAINER.DISCOUNT", 0.85);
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

double AmerLiabilityContainerRater::rateReserve(const AmerLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONTAINER.RESERVE", 1.00);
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

double AmerLiabilityContainerRater::rateLevyByRoute(const AmerLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONTAINER.LEVYBYROUTE", 1.25);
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

double AmerLiabilityContainerRater::rateDiscountForTerm(const AmerLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONTAINER.DISCOUNTFORTERM", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityContainerRater::rateExcessByRoute(const AmerLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONTAINER.EXCESSBYROUTE", 1.00);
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

double AmerLiabilityContainerRater::rateCommissionByClass(const AmerLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONTAINER.COMMISSIONBYCLASS", 0.85);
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

double AmerLiabilityContainerRater::rateReserveForPeril(const AmerLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONTAINER.RESERVEFORPERIL", 1.10);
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

double AmerLiabilityContainerRater::rateDiscountByRoute(const AmerLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CONTAINER.DISCOUNTBYROUTE", 1.25);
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

}  // namespace qnm::pricing
