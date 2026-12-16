// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreShipmentRater::ApacOffshoreShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore shipment");
    }
}

double ApacOffshoreShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreShipmentRater::baseRate(const ApacOffshoreShipmentInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_SHIPMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacOffshoreShipmentRater::validate(const ApacOffshoreShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacOffshoreShipmentRater::rateLoadingByClass(const ApacOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SHIPMENT.LOADINGBYCLASS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreShipmentRater::rateLevyForPeril(const ApacOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SHIPMENT.LEVYFORPERIL", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreShipmentRater::rateBrokerageForPeril(const ApacOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SHIPMENT.BROKERAGEFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreShipmentRater::rateDiscountByClass(const ApacOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SHIPMENT.DISCOUNTBYCLASS", 1.00);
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

double ApacOffshoreShipmentRater::rateDiscount(const ApacOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SHIPMENT.DISCOUNT", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreShipmentRater::rateSurchargeByClass(const ApacOffshoreShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SHIPMENT.SURCHARGEBYCLASS", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
