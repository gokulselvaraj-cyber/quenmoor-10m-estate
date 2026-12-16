// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitContainerRater::AmerTransitContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit container");
    }
}

double AmerTransitContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitContainerRater::baseRate(const AmerTransitContainerInput& in) const {
    const double rate = lookup("AMER_TRANSIT_CONTAINER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerTransitContainerRater::validate(const AmerTransitContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerTransitContainerRater::rateReserveByAge(const AmerTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONTAINER.RESERVEBYAGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitContainerRater::rateBrokerage(const AmerTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONTAINER.BROKERAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitContainerRater::rateLevyForTerm(const AmerTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONTAINER.LEVYFORTERM", 0.85);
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

double AmerTransitContainerRater::rateLoadingForPeril(const AmerTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONTAINER.LOADINGFORPERIL", 0.85);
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

double AmerTransitContainerRater::rateCommissionForPeril(const AmerTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONTAINER.COMMISSIONFORPERIL", 0.95);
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

double AmerTransitContainerRater::rateDiscountForPeril(const AmerTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONTAINER.DISCOUNTFORPERIL", 1.25);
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

double AmerTransitContainerRater::rateExcessByRoute(const AmerTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONTAINER.EXCESSBYROUTE", 0.95);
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

double AmerTransitContainerRater::rateLevyByClass(const AmerTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONTAINER.LEVYBYCLASS", 0.85);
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

double AmerTransitContainerRater::rateSurchargeByAge(const AmerTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONTAINER.SURCHARGEBYAGE", 1.00);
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

double AmerTransitContainerRater::rateExcess(const AmerTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONTAINER.EXCESS", 1.25);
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

double AmerTransitContainerRater::rateBrokerageForTerm(const AmerTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONTAINER.BROKERAGEFORTERM", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitContainerRater::rateLoadingForTerm(const AmerTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_CONTAINER.LOADINGFORTERM", 1.00);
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

}  // namespace qnm::pricing
