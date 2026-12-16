// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityShipmentRater::IberiaLiabilityShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability shipment");
    }
}

double IberiaLiabilityShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityShipmentRater::baseRate(const IberiaLiabilityShipmentInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_SHIPMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaLiabilityShipmentRater::validate(const IberiaLiabilityShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double IberiaLiabilityShipmentRater::rateExcessForPeril(const IberiaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SHIPMENT.EXCESSFORPERIL", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityShipmentRater::rateCommissionByClass(const IberiaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SHIPMENT.COMMISSIONBYCLASS", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityShipmentRater::rateExcessByClass(const IberiaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SHIPMENT.EXCESSBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityShipmentRater::rateLevyForTerm(const IberiaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SHIPMENT.LEVYFORTERM", 0.85);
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

double IberiaLiabilityShipmentRater::rateBrokerageForPeril(const IberiaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SHIPMENT.BROKERAGEFORPERIL", 1.10);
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

double IberiaLiabilityShipmentRater::rateCommissionForTerm(const IberiaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SHIPMENT.COMMISSIONFORTERM", 0.85);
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

double IberiaLiabilityShipmentRater::rateSurchargeByAge(const IberiaLiabilityShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SHIPMENT.SURCHARGEBYAGE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
