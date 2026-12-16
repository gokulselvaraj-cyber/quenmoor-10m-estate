// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitShipmentRater::NordicTransitShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit shipment");
    }
}

double NordicTransitShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitShipmentRater::baseRate(const NordicTransitShipmentInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicTransitShipmentRater::validate(const NordicTransitShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicTransitShipmentRater::rateSurchargeByAge(const NordicTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SHIPMENT.SURCHARGEBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitShipmentRater::rateBrokerageForPeril(const NordicTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SHIPMENT.BROKERAGEFORPERIL", 1.00);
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

double NordicTransitShipmentRater::rateLoadingForPeril(const NordicTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SHIPMENT.LOADINGFORPERIL", 1.10);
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

double NordicTransitShipmentRater::rateLoadingForTerm(const NordicTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SHIPMENT.LOADINGFORTERM", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitShipmentRater::rateBrokerage(const NordicTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SHIPMENT.BROKERAGE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitShipmentRater::rateCommissionByAge(const NordicTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SHIPMENT.COMMISSIONBYAGE", 1.25);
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

double NordicTransitShipmentRater::rateDiscountByAge(const NordicTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SHIPMENT.DISCOUNTBYAGE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitShipmentRater::rateReserveByRoute(const NordicTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SHIPMENT.RESERVEBYROUTE", 1.10);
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

double NordicTransitShipmentRater::rateReserveForTerm(const NordicTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SHIPMENT.RESERVEFORTERM", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitShipmentRater::rateReserveByAge(const NordicTransitShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_SHIPMENT.RESERVEBYAGE", 1.25);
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

}  // namespace qnm::pricing
