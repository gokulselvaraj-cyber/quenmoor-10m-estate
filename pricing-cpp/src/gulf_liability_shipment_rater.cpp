// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityShipmentRater::GulfLiabilityShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability shipment");
    }
}

double GulfLiabilityShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityShipmentRater::baseRate(const GulfLiabilityShipmentInput& in) const {
    const double rate = lookup("GULF_LIABILITY_SHIPMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfLiabilityShipmentRater::validate(const GulfLiabilityShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double GulfLiabilityShipmentRater::rateExcessByAge(const GulfLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SHIPMENT.EXCESSBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityShipmentRater::rateCommissionForTerm(const GulfLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SHIPMENT.COMMISSIONFORTERM", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityShipmentRater::rateReserveByClass(const GulfLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SHIPMENT.RESERVEBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityShipmentRater::rateLoadingByAge(const GulfLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SHIPMENT.LOADINGBYAGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityShipmentRater::rateLevyByAge(const GulfLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SHIPMENT.LEVYBYAGE", 1.10);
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

double GulfLiabilityShipmentRater::rateDiscountByRoute(const GulfLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_SHIPMENT.DISCOUNTBYROUTE", 0.85);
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

}  // namespace qnm::pricing
