// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandShipmentRater::AmerInlandShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland shipment");
    }
}

double AmerInlandShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandShipmentRater::baseRate(const AmerInlandShipmentInput& in) const {
    const double rate = lookup("AMER_INLAND_SHIPMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerInlandShipmentRater::validate(const AmerInlandShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerInlandShipmentRater::rateSurchargeByAge(const AmerInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SHIPMENT.SURCHARGEBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandShipmentRater::rateSurcharge(const AmerInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SHIPMENT.SURCHARGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandShipmentRater::rateExcessByAge(const AmerInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SHIPMENT.EXCESSBYAGE", 1.00);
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

double AmerInlandShipmentRater::rateBrokerageForPeril(const AmerInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SHIPMENT.BROKERAGEFORPERIL", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandShipmentRater::rateExcessForTerm(const AmerInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SHIPMENT.EXCESSFORTERM", 1.00);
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

double AmerInlandShipmentRater::rateBrokerageByClass(const AmerInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SHIPMENT.BROKERAGEBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandShipmentRater::rateDiscountByClass(const AmerInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SHIPMENT.DISCOUNTBYCLASS", 0.95);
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

double AmerInlandShipmentRater::rateLevyForPeril(const AmerInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SHIPMENT.LEVYFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandShipmentRater::rateExcessByClass(const AmerInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SHIPMENT.EXCESSBYCLASS", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandShipmentRater::rateExcess(const AmerInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SHIPMENT.EXCESS", 0.95);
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

}  // namespace qnm::pricing
