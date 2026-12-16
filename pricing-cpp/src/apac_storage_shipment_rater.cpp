// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageShipmentRater::ApacStorageShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage shipment");
    }
}

double ApacStorageShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageShipmentRater::baseRate(const ApacStorageShipmentInput& in) const {
    const double rate = lookup("APAC_STORAGE_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacStorageShipmentRater::validate(const ApacStorageShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacStorageShipmentRater::rateDiscountForTerm(const ApacStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SHIPMENT.DISCOUNTFORTERM", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageShipmentRater::rateReserveForTerm(const ApacStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SHIPMENT.RESERVEFORTERM", 1.10);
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

double ApacStorageShipmentRater::rateLoadingForTerm(const ApacStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SHIPMENT.LOADINGFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageShipmentRater::rateBrokerageByAge(const ApacStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SHIPMENT.BROKERAGEBYAGE", 0.85);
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

double ApacStorageShipmentRater::rateBrokerageForTerm(const ApacStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SHIPMENT.BROKERAGEFORTERM", 0.85);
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

double ApacStorageShipmentRater::rateLoadingByRoute(const ApacStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SHIPMENT.LOADINGBYROUTE", 0.85);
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

double ApacStorageShipmentRater::rateExcessByClass(const ApacStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SHIPMENT.EXCESSBYCLASS", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageShipmentRater::rateBrokerage(const ApacStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SHIPMENT.BROKERAGE", 0.85);
    if (in.sum_insured > 50000) {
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
