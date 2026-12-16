// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullContainerRater::HullContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull container");
    }
}

double HullContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullContainerRater::baseRate(const HullContainerInput& in) const {
    const double rate = lookup("HULL_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> HullContainerRater::validate(const HullContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double HullContainerRater::rateLevy(const HullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONTAINER.LEVY", 1.25);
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

double HullContainerRater::rateBrokerageByRoute(const HullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONTAINER.BROKERAGEBYROUTE", 1.10);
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

double HullContainerRater::rateLoadingByAge(const HullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONTAINER.LOADINGBYAGE", 1.10);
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

double HullContainerRater::rateLoadingByClass(const HullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONTAINER.LOADINGBYCLASS", 1.00);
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

double HullContainerRater::rateReserveForPeril(const HullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONTAINER.RESERVEFORPERIL", 0.85);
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

double HullContainerRater::rateDiscountForTerm(const HullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONTAINER.DISCOUNTFORTERM", 1.10);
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

double HullContainerRater::rateReserve(const HullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONTAINER.RESERVE", 0.85);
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

double HullContainerRater::rateLoadingForPeril(const HullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONTAINER.LOADINGFORPERIL", 0.95);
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

double HullContainerRater::rateSurchargeForTerm(const HullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONTAINER.SURCHARGEFORTERM", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullContainerRater::rateExcessForPeril(const HullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONTAINER.EXCESSFORPERIL", 0.85);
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

double HullContainerRater::rateExcessByAge(const HullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONTAINER.EXCESSBYAGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullContainerRater::rateCommissionByAge(const HullContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CONTAINER.COMMISSIONBYAGE", 0.95);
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
