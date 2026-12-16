// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoShipmentRater::NordicCargoShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo shipment");
    }
}

double NordicCargoShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoShipmentRater::baseRate(const NordicCargoShipmentInput& in) const {
    const double rate = lookup("NORDIC_CARGO_SHIPMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicCargoShipmentRater::validate(const NordicCargoShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double NordicCargoShipmentRater::rateLoadingByAge(const NordicCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SHIPMENT.LOADINGBYAGE", 1.00);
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

double NordicCargoShipmentRater::rateCommission(const NordicCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SHIPMENT.COMMISSION", 0.95);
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

double NordicCargoShipmentRater::rateDiscount(const NordicCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SHIPMENT.DISCOUNT", 0.85);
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

double NordicCargoShipmentRater::rateSurchargeByRoute(const NordicCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SHIPMENT.SURCHARGEBYROUTE", 0.95);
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

double NordicCargoShipmentRater::rateExcessForTerm(const NordicCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SHIPMENT.EXCESSFORTERM", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoShipmentRater::rateReserveByAge(const NordicCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SHIPMENT.RESERVEBYAGE", 0.95);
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

double NordicCargoShipmentRater::rateBrokerageForTerm(const NordicCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SHIPMENT.BROKERAGEFORTERM", 0.85);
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

double NordicCargoShipmentRater::rateLoadingByRoute(const NordicCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SHIPMENT.LOADINGBYROUTE", 1.00);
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

double NordicCargoShipmentRater::rateReserveForTerm(const NordicCargoShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_SHIPMENT.RESERVEFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
