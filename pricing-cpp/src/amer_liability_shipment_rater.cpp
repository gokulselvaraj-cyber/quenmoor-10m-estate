// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityShipmentRater::AmerLiabilityShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability shipment");
    }
}

double AmerLiabilityShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityShipmentRater::baseRate(const AmerLiabilityShipmentInput& in) const {
    const double rate = lookup("AMER_LIABILITY_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerLiabilityShipmentRater::validate(const AmerLiabilityShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerLiabilityShipmentRater::rateCommissionByClass(const AmerLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SHIPMENT.COMMISSIONBYCLASS", 0.85);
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

double AmerLiabilityShipmentRater::rateSurchargeForTerm(const AmerLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SHIPMENT.SURCHARGEFORTERM", 0.85);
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

double AmerLiabilityShipmentRater::rateCommissionByAge(const AmerLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SHIPMENT.COMMISSIONBYAGE", 1.00);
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

double AmerLiabilityShipmentRater::rateDiscountByClass(const AmerLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SHIPMENT.DISCOUNTBYCLASS", 1.00);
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

double AmerLiabilityShipmentRater::rateDiscount(const AmerLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SHIPMENT.DISCOUNT", 1.00);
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

double AmerLiabilityShipmentRater::rateLevyByRoute(const AmerLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SHIPMENT.LEVYBYROUTE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityShipmentRater::rateSurchargeForPeril(const AmerLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SHIPMENT.SURCHARGEFORPERIL", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityShipmentRater::rateLoadingByClass(const AmerLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SHIPMENT.LOADINGBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityShipmentRater::rateExcessForTerm(const AmerLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SHIPMENT.EXCESSFORTERM", 0.85);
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

double AmerLiabilityShipmentRater::rateBrokerageByRoute(const AmerLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SHIPMENT.BROKERAGEBYROUTE", 1.10);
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

double AmerLiabilityShipmentRater::rateReserveByAge(const AmerLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SHIPMENT.RESERVEBYAGE", 0.95);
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

double AmerLiabilityShipmentRater::rateReserveByClass(const AmerLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SHIPMENT.RESERVEBYCLASS", 1.10);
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

double AmerLiabilityShipmentRater::rateReserveForTerm(const AmerLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_SHIPMENT.RESERVEFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
