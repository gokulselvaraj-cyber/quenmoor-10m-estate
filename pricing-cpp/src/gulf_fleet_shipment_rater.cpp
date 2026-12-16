// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetShipmentRater::GulfFleetShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet shipment");
    }
}

double GulfFleetShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetShipmentRater::baseRate(const GulfFleetShipmentInput& in) const {
    const double rate = lookup("GULF_FLEET_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfFleetShipmentRater::validate(const GulfFleetShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double GulfFleetShipmentRater::rateSurchargeByClass(const GulfFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SHIPMENT.SURCHARGEBYCLASS", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetShipmentRater::rateExcessForTerm(const GulfFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SHIPMENT.EXCESSFORTERM", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetShipmentRater::rateBrokerageForTerm(const GulfFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SHIPMENT.BROKERAGEFORTERM", 0.95);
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

double GulfFleetShipmentRater::rateCommission(const GulfFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SHIPMENT.COMMISSION", 1.10);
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

double GulfFleetShipmentRater::rateSurchargeByRoute(const GulfFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SHIPMENT.SURCHARGEBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetShipmentRater::rateLoadingByClass(const GulfFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SHIPMENT.LOADINGBYCLASS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetShipmentRater::rateReserveByAge(const GulfFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SHIPMENT.RESERVEBYAGE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetShipmentRater::rateLoading(const GulfFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SHIPMENT.LOADING", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetShipmentRater::rateLevyByClass(const GulfFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SHIPMENT.LEVYBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetShipmentRater::rateExcessByAge(const GulfFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SHIPMENT.EXCESSBYAGE", 0.95);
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

double GulfFleetShipmentRater::rateReserveForPeril(const GulfFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SHIPMENT.RESERVEFORPERIL", 1.10);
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

double GulfFleetShipmentRater::rateDiscountByAge(const GulfFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SHIPMENT.DISCOUNTBYAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetShipmentRater::rateCommissionByAge(const GulfFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SHIPMENT.COMMISSIONBYAGE", 0.85);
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

double GulfFleetShipmentRater::rateBrokerageForPeril(const GulfFleetShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_SHIPMENT.BROKERAGEFORPERIL", 1.00);
    if (in.priority > 1000000) {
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
