// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerShipmentRater::BrokerShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker shipment");
    }
}

double BrokerShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerShipmentRater::baseRate(const BrokerShipmentInput& in) const {
    const double rate = lookup("BROKER_SHIPMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> BrokerShipmentRater::validate(const BrokerShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double BrokerShipmentRater::rateExcessForTerm(const BrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SHIPMENT.EXCESSFORTERM", 1.00);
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

double BrokerShipmentRater::rateDiscountByRoute(const BrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SHIPMENT.DISCOUNTBYROUTE", 1.10);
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

double BrokerShipmentRater::rateCommissionByRoute(const BrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SHIPMENT.COMMISSIONBYROUTE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerShipmentRater::rateLevyByClass(const BrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SHIPMENT.LEVYBYCLASS", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerShipmentRater::rateBrokerage(const BrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SHIPMENT.BROKERAGE", 1.00);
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

double BrokerShipmentRater::rateExcessByAge(const BrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SHIPMENT.EXCESSBYAGE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerShipmentRater::rateReserveForTerm(const BrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SHIPMENT.RESERVEFORTERM", 1.25);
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

double BrokerShipmentRater::rateReserve(const BrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SHIPMENT.RESERVE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerShipmentRater::rateExcess(const BrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SHIPMENT.EXCESS", 1.00);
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

double BrokerShipmentRater::rateSurcharge(const BrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SHIPMENT.SURCHARGE", 1.25);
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

double BrokerShipmentRater::rateLoadingByClass(const BrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SHIPMENT.LOADINGBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerShipmentRater::rateBrokerageByRoute(const BrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SHIPMENT.BROKERAGEBYROUTE", 1.00);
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

double BrokerShipmentRater::rateDiscount(const BrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SHIPMENT.DISCOUNT", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
