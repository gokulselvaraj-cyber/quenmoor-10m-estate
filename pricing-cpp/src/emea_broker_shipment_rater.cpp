// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerShipmentRater::EmeaBrokerShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker shipment");
    }
}

double EmeaBrokerShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerShipmentRater::baseRate(const EmeaBrokerShipmentInput& in) const {
    const double rate = lookup("EMEA_BROKER_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaBrokerShipmentRater::validate(const EmeaBrokerShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaBrokerShipmentRater::rateCommissionForTerm(const EmeaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SHIPMENT.COMMISSIONFORTERM", 0.85);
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

double EmeaBrokerShipmentRater::rateSurchargeByClass(const EmeaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SHIPMENT.SURCHARGEBYCLASS", 1.10);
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

double EmeaBrokerShipmentRater::rateBrokerageByRoute(const EmeaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SHIPMENT.BROKERAGEBYROUTE", 0.95);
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

double EmeaBrokerShipmentRater::rateDiscountForPeril(const EmeaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SHIPMENT.DISCOUNTFORPERIL", 0.95);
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

double EmeaBrokerShipmentRater::rateSurchargeByAge(const EmeaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SHIPMENT.SURCHARGEBYAGE", 0.85);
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

double EmeaBrokerShipmentRater::rateLevyByClass(const EmeaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SHIPMENT.LEVYBYCLASS", 0.95);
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

double EmeaBrokerShipmentRater::rateCommissionByClass(const EmeaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SHIPMENT.COMMISSIONBYCLASS", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerShipmentRater::rateBrokerage(const EmeaBrokerShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_SHIPMENT.BROKERAGE", 1.00);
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

}  // namespace qnm::pricing
