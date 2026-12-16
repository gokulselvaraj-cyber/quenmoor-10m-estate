// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageShipmentRater::NordicStorageShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage shipment");
    }
}

double NordicStorageShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageShipmentRater::baseRate(const NordicStorageShipmentInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_SHIPMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicStorageShipmentRater::validate(const NordicStorageShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicStorageShipmentRater::rateLoading(const NordicStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SHIPMENT.LOADING", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageShipmentRater::rateExcessByAge(const NordicStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SHIPMENT.EXCESSBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageShipmentRater::rateCommissionForPeril(const NordicStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SHIPMENT.COMMISSIONFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageShipmentRater::rateReserveByAge(const NordicStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SHIPMENT.RESERVEBYAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageShipmentRater::rateCommissionByRoute(const NordicStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SHIPMENT.COMMISSIONBYROUTE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageShipmentRater::rateReserve(const NordicStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SHIPMENT.RESERVE", 1.10);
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

double NordicStorageShipmentRater::rateLoadingByClass(const NordicStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SHIPMENT.LOADINGBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageShipmentRater::rateSurchargeForTerm(const NordicStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SHIPMENT.SURCHARGEFORTERM", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageShipmentRater::rateExcess(const NordicStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SHIPMENT.EXCESS", 1.00);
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

double NordicStorageShipmentRater::rateBrokerageForPeril(const NordicStorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SHIPMENT.BROKERAGEFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
