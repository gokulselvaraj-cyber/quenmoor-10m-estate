// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoShipmentRater::CargoShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo shipment");
    }
}

double CargoShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoShipmentRater::baseRate(const CargoShipmentInput& in) const {
    const double rate = lookup("CARGO_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> CargoShipmentRater::validate(const CargoShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double CargoShipmentRater::rateSurchargeByClass(const CargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SHIPMENT.SURCHARGEBYCLASS", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoShipmentRater::rateReserveByRoute(const CargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SHIPMENT.RESERVEBYROUTE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoShipmentRater::rateCommissionForPeril(const CargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SHIPMENT.COMMISSIONFORPERIL", 0.95);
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

double CargoShipmentRater::rateLevyByRoute(const CargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SHIPMENT.LEVYBYROUTE", 0.95);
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

double CargoShipmentRater::rateReserveForTerm(const CargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SHIPMENT.RESERVEFORTERM", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoShipmentRater::rateLevyByAge(const CargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SHIPMENT.LEVYBYAGE", 1.00);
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

double CargoShipmentRater::rateLoading(const CargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SHIPMENT.LOADING", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoShipmentRater::rateSurcharge(const CargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SHIPMENT.SURCHARGE", 1.25);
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

double CargoShipmentRater::rateLoadingByRoute(const CargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_SHIPMENT.LOADINGBYROUTE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
