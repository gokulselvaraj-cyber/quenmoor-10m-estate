// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageShipmentRater::IberiaStorageShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage shipment");
    }
}

double IberiaStorageShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageShipmentRater::baseRate(const IberiaStorageShipmentInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaStorageShipmentRater::validate(const IberiaStorageShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaStorageShipmentRater::rateExcess(const IberiaStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SHIPMENT.EXCESS", 1.10);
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

double IberiaStorageShipmentRater::rateBrokerageForTerm(const IberiaStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SHIPMENT.BROKERAGEFORTERM", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageShipmentRater::rateDiscountForPeril(const IberiaStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SHIPMENT.DISCOUNTFORPERIL", 0.85);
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

double IberiaStorageShipmentRater::rateDiscountByAge(const IberiaStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SHIPMENT.DISCOUNTBYAGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageShipmentRater::rateLevyByRoute(const IberiaStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SHIPMENT.LEVYBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageShipmentRater::rateCommission(const IberiaStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SHIPMENT.COMMISSION", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageShipmentRater::rateBrokerageByAge(const IberiaStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SHIPMENT.BROKERAGEBYAGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageShipmentRater::rateBrokerageByClass(const IberiaStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SHIPMENT.BROKERAGEBYCLASS", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageShipmentRater::rateExcessByRoute(const IberiaStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SHIPMENT.EXCESSBYROUTE", 1.25);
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

double IberiaStorageShipmentRater::rateDiscountByClass(const IberiaStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SHIPMENT.DISCOUNTBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageShipmentRater::rateLoadingForPeril(const IberiaStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SHIPMENT.LOADINGFORPERIL", 1.00);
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

}  // namespace qnm::pricing
