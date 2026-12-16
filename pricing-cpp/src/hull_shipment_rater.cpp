// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullShipmentRater::HullShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull shipment");
    }
}

double HullShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullShipmentRater::baseRate(const HullShipmentInput& in) const {
    const double rate = lookup("HULL_SHIPMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> HullShipmentRater::validate(const HullShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double HullShipmentRater::rateReserveForTerm(const HullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SHIPMENT.RESERVEFORTERM", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullShipmentRater::rateBrokerageByClass(const HullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SHIPMENT.BROKERAGEBYCLASS", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullShipmentRater::rateDiscountByAge(const HullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SHIPMENT.DISCOUNTBYAGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullShipmentRater::rateLevy(const HullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SHIPMENT.LEVY", 0.85);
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

double HullShipmentRater::rateReserveByRoute(const HullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SHIPMENT.RESERVEBYROUTE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullShipmentRater::rateLevyByRoute(const HullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SHIPMENT.LEVYBYROUTE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullShipmentRater::rateSurchargeByAge(const HullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SHIPMENT.SURCHARGEBYAGE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullShipmentRater::rateLevyForTerm(const HullShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_SHIPMENT.LEVYFORTERM", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
