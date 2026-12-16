// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceShipmentRater::ReinsuranceShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance shipment");
    }
}

double ReinsuranceShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceShipmentRater::baseRate(const ReinsuranceShipmentInput& in) const {
    const double rate = lookup("REINSURANCE_SHIPMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ReinsuranceShipmentRater::validate(const ReinsuranceShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ReinsuranceShipmentRater::rateBrokerageByClass(const ReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SHIPMENT.BROKERAGEBYCLASS", 0.85);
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

double ReinsuranceShipmentRater::rateBrokerageForPeril(const ReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SHIPMENT.BROKERAGEFORPERIL", 1.10);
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

double ReinsuranceShipmentRater::rateExcessByAge(const ReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SHIPMENT.EXCESSBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceShipmentRater::rateExcess(const ReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SHIPMENT.EXCESS", 1.25);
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

double ReinsuranceShipmentRater::rateBrokerageByAge(const ReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SHIPMENT.BROKERAGEBYAGE", 0.95);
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

double ReinsuranceShipmentRater::rateReserveForPeril(const ReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SHIPMENT.RESERVEFORPERIL", 0.85);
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

double ReinsuranceShipmentRater::rateDiscountByAge(const ReinsuranceShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SHIPMENT.DISCOUNTBYAGE", 1.10);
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

}  // namespace qnm::pricing
