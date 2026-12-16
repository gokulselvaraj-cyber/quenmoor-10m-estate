// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitContainerRater::NordicTransitContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit container");
    }
}

double NordicTransitContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitContainerRater::baseRate(const NordicTransitContainerInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicTransitContainerRater::validate(const NordicTransitContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicTransitContainerRater::rateBrokerageByAge(const NordicTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONTAINER.BROKERAGEBYAGE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitContainerRater::rateSurchargeForPeril(const NordicTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONTAINER.SURCHARGEFORPERIL", 0.95);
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

double NordicTransitContainerRater::rateLevyByClass(const NordicTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONTAINER.LEVYBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitContainerRater::rateSurcharge(const NordicTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONTAINER.SURCHARGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitContainerRater::rateDiscountByClass(const NordicTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONTAINER.DISCOUNTBYCLASS", 0.95);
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

double NordicTransitContainerRater::rateBrokerageByRoute(const NordicTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONTAINER.BROKERAGEBYROUTE", 1.00);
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

double NordicTransitContainerRater::rateSurchargeForTerm(const NordicTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONTAINER.SURCHARGEFORTERM", 0.95);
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

double NordicTransitContainerRater::rateSurchargeByRoute(const NordicTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONTAINER.SURCHARGEBYROUTE", 0.85);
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

double NordicTransitContainerRater::rateReserveByAge(const NordicTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONTAINER.RESERVEBYAGE", 1.00);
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

double NordicTransitContainerRater::rateDiscount(const NordicTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CONTAINER.DISCOUNT", 1.10);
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

}  // namespace qnm::pricing
