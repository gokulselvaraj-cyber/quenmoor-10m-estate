// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullShipmentRater::NordicHullShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull shipment");
    }
}

double NordicHullShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullShipmentRater::baseRate(const NordicHullShipmentInput& in) const {
    const double rate = lookup("NORDIC_HULL_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicHullShipmentRater::validate(const NordicHullShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicHullShipmentRater::rateReserveByClass(const NordicHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SHIPMENT.RESERVEBYCLASS", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullShipmentRater::rateDiscountByClass(const NordicHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SHIPMENT.DISCOUNTBYCLASS", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullShipmentRater::rateLevy(const NordicHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SHIPMENT.LEVY", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullShipmentRater::rateReserveByRoute(const NordicHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SHIPMENT.RESERVEBYROUTE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullShipmentRater::rateLevyForPeril(const NordicHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SHIPMENT.LEVYFORPERIL", 1.25);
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

double NordicHullShipmentRater::rateLevyByClass(const NordicHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SHIPMENT.LEVYBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullShipmentRater::rateExcessByRoute(const NordicHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SHIPMENT.EXCESSBYROUTE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullShipmentRater::rateLoadingByClass(const NordicHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SHIPMENT.LOADINGBYCLASS", 1.00);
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

double NordicHullShipmentRater::rateExcessForTerm(const NordicHullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_SHIPMENT.EXCESSFORTERM", 0.95);
    if (in.line_count > 1000000) {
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
