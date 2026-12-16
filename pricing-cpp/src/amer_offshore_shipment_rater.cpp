// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreShipmentRater::AmerOffshoreShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore shipment");
    }
}

double AmerOffshoreShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreShipmentRater::baseRate(const AmerOffshoreShipmentInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerOffshoreShipmentRater::validate(const AmerOffshoreShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerOffshoreShipmentRater::rateLoadingForTerm(const AmerOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SHIPMENT.LOADINGFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreShipmentRater::rateLoadingByClass(const AmerOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SHIPMENT.LOADINGBYCLASS", 0.85);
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

double AmerOffshoreShipmentRater::rateBrokerageByAge(const AmerOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SHIPMENT.BROKERAGEBYAGE", 1.25);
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

double AmerOffshoreShipmentRater::rateDiscountByClass(const AmerOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SHIPMENT.DISCOUNTBYCLASS", 1.00);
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

double AmerOffshoreShipmentRater::rateLevyForPeril(const AmerOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SHIPMENT.LEVYFORPERIL", 1.25);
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

double AmerOffshoreShipmentRater::rateSurchargeByClass(const AmerOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SHIPMENT.SURCHARGEBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreShipmentRater::rateReserve(const AmerOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SHIPMENT.RESERVE", 1.25);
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

double AmerOffshoreShipmentRater::rateExcessByClass(const AmerOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SHIPMENT.EXCESSBYCLASS", 0.95);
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

}  // namespace qnm::pricing
