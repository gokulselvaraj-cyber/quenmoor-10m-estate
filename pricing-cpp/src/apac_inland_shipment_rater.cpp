// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandShipmentRater::ApacInlandShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland shipment");
    }
}

double ApacInlandShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandShipmentRater::baseRate(const ApacInlandShipmentInput& in) const {
    const double rate = lookup("APAC_INLAND_SHIPMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacInlandShipmentRater::validate(const ApacInlandShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacInlandShipmentRater::rateSurchargeByRoute(const ApacInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SHIPMENT.SURCHARGEBYROUTE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandShipmentRater::rateDiscount(const ApacInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SHIPMENT.DISCOUNT", 0.85);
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

double ApacInlandShipmentRater::rateDiscountForTerm(const ApacInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SHIPMENT.DISCOUNTFORTERM", 1.00);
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

double ApacInlandShipmentRater::rateLoadingForTerm(const ApacInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SHIPMENT.LOADINGFORTERM", 1.00);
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

double ApacInlandShipmentRater::rateLoadingByRoute(const ApacInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SHIPMENT.LOADINGBYROUTE", 1.25);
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

double ApacInlandShipmentRater::rateSurchargeForPeril(const ApacInlandShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SHIPMENT.SURCHARGEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
