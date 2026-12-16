// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreShipmentRater::EmeaOffshoreShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore shipment");
    }
}

double EmeaOffshoreShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreShipmentRater::baseRate(const EmeaOffshoreShipmentInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreShipmentRater::validate(const EmeaOffshoreShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaOffshoreShipmentRater::rateLevy(const EmeaOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SHIPMENT.LEVY", 1.10);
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

double EmeaOffshoreShipmentRater::rateLoadingByAge(const EmeaOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SHIPMENT.LOADINGBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreShipmentRater::rateDiscountByClass(const EmeaOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SHIPMENT.DISCOUNTBYCLASS", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreShipmentRater::rateDiscountByRoute(const EmeaOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SHIPMENT.DISCOUNTBYROUTE", 1.10);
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

double EmeaOffshoreShipmentRater::rateSurchargeByRoute(const EmeaOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SHIPMENT.SURCHARGEBYROUTE", 0.85);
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

double EmeaOffshoreShipmentRater::rateLoadingForPeril(const EmeaOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SHIPMENT.LOADINGFORPERIL", 0.85);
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

double EmeaOffshoreShipmentRater::rateCommissionByClass(const EmeaOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SHIPMENT.COMMISSIONBYCLASS", 1.00);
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

}  // namespace qnm::pricing
