// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandShipmentRater::InlandShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland shipment");
    }
}

double InlandShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandShipmentRater::baseRate(const InlandShipmentInput& in) const {
    const double rate = lookup("INLAND_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> InlandShipmentRater::validate(const InlandShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double InlandShipmentRater::rateCommissionForTerm(const InlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SHIPMENT.COMMISSIONFORTERM", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandShipmentRater::rateLevyForPeril(const InlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SHIPMENT.LEVYFORPERIL", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandShipmentRater::rateBrokerageForPeril(const InlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SHIPMENT.BROKERAGEFORPERIL", 1.10);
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

double InlandShipmentRater::rateDiscountForPeril(const InlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SHIPMENT.DISCOUNTFORPERIL", 1.25);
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

double InlandShipmentRater::rateSurchargeByRoute(const InlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SHIPMENT.SURCHARGEBYROUTE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandShipmentRater::rateSurchargeByClass(const InlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SHIPMENT.SURCHARGEBYCLASS", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandShipmentRater::rateDiscountForTerm(const InlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SHIPMENT.DISCOUNTFORTERM", 1.25);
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

double InlandShipmentRater::rateCommission(const InlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SHIPMENT.COMMISSION", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandShipmentRater::rateSurchargeForTerm(const InlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SHIPMENT.SURCHARGEFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandShipmentRater::rateDiscountByRoute(const InlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SHIPMENT.DISCOUNTBYROUTE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandShipmentRater::rateReserveForTerm(const InlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SHIPMENT.RESERVEFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandShipmentRater::rateLoadingForPeril(const InlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_SHIPMENT.LOADINGFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
