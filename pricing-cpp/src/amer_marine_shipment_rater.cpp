// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineShipmentRater::AmerMarineShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine shipment");
    }
}

double AmerMarineShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineShipmentRater::baseRate(const AmerMarineShipmentInput& in) const {
    const double rate = lookup("AMER_MARINE_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerMarineShipmentRater::validate(const AmerMarineShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double AmerMarineShipmentRater::rateCommissionByClass(const AmerMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SHIPMENT.COMMISSIONBYCLASS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineShipmentRater::rateLevyForPeril(const AmerMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SHIPMENT.LEVYFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineShipmentRater::rateSurchargeForTerm(const AmerMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SHIPMENT.SURCHARGEFORTERM", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineShipmentRater::rateReserveByAge(const AmerMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SHIPMENT.RESERVEBYAGE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineShipmentRater::rateDiscountByClass(const AmerMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SHIPMENT.DISCOUNTBYCLASS", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineShipmentRater::rateReserve(const AmerMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SHIPMENT.RESERVE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineShipmentRater::rateSurchargeForPeril(const AmerMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SHIPMENT.SURCHARGEFORPERIL", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineShipmentRater::rateDiscountByRoute(const AmerMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SHIPMENT.DISCOUNTBYROUTE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineShipmentRater::rateExcess(const AmerMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SHIPMENT.EXCESS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineShipmentRater::rateLoading(const AmerMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SHIPMENT.LOADING", 0.85);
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

double AmerMarineShipmentRater::rateExcessByAge(const AmerMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SHIPMENT.EXCESSBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineShipmentRater::rateReserveByRoute(const AmerMarineShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SHIPMENT.RESERVEBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
