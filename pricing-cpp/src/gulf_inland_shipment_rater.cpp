// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandShipmentRater::GulfInlandShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland shipment");
    }
}

double GulfInlandShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandShipmentRater::baseRate(const GulfInlandShipmentInput& in) const {
    const double rate = lookup("GULF_INLAND_SHIPMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfInlandShipmentRater::validate(const GulfInlandShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfInlandShipmentRater::rateSurchargeByRoute(const GulfInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SHIPMENT.SURCHARGEBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandShipmentRater::rateLoading(const GulfInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SHIPMENT.LOADING", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandShipmentRater::rateReserveByRoute(const GulfInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SHIPMENT.RESERVEBYROUTE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandShipmentRater::rateSurchargeByClass(const GulfInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SHIPMENT.SURCHARGEBYCLASS", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandShipmentRater::rateDiscountByClass(const GulfInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SHIPMENT.DISCOUNTBYCLASS", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandShipmentRater::rateLoadingByRoute(const GulfInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SHIPMENT.LOADINGBYROUTE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandShipmentRater::rateLevy(const GulfInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SHIPMENT.LEVY", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandShipmentRater::rateBrokerageForPeril(const GulfInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SHIPMENT.BROKERAGEFORPERIL", 1.00);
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

double GulfInlandShipmentRater::rateDiscountForTerm(const GulfInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SHIPMENT.DISCOUNTFORTERM", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandShipmentRater::rateLevyForTerm(const GulfInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SHIPMENT.LEVYFORTERM", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandShipmentRater::rateLoadingForPeril(const GulfInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SHIPMENT.LOADINGFORPERIL", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandShipmentRater::rateLevyByAge(const GulfInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SHIPMENT.LEVYBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandShipmentRater::rateExcessForTerm(const GulfInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SHIPMENT.EXCESSFORTERM", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
