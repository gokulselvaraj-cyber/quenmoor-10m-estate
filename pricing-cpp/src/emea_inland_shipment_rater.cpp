// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandShipmentRater::EmeaInlandShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland shipment");
    }
}

double EmeaInlandShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandShipmentRater::baseRate(const EmeaInlandShipmentInput& in) const {
    const double rate = lookup("EMEA_INLAND_SHIPMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaInlandShipmentRater::validate(const EmeaInlandShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaInlandShipmentRater::rateCommissionByClass(const EmeaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SHIPMENT.COMMISSIONBYCLASS", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandShipmentRater::rateDiscountForTerm(const EmeaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SHIPMENT.DISCOUNTFORTERM", 1.25);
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

double EmeaInlandShipmentRater::rateExcessByAge(const EmeaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SHIPMENT.EXCESSBYAGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandShipmentRater::rateReserveByRoute(const EmeaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SHIPMENT.RESERVEBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandShipmentRater::rateSurcharge(const EmeaInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SHIPMENT.SURCHARGE", 1.00);
    if (in.deductible_amount > 1000) {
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
