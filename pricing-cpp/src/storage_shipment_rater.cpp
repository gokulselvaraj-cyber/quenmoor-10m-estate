// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_shipment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageShipmentRater::StorageShipmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage shipment");
    }
}

double StorageShipmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageShipmentRater::baseRate(const StorageShipmentInput& in) const {
    const double rate = lookup("STORAGE_SHIPMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> StorageShipmentRater::validate(const StorageShipmentInput& in) const {
    std::vector<std::string> problems;
    if (in.shipment_no.empty()) problems.emplace_back("shipment no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double StorageShipmentRater::rateExcessByRoute(const StorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SHIPMENT.EXCESSBYROUTE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageShipmentRater::rateCommission(const StorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SHIPMENT.COMMISSION", 1.25);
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

double StorageShipmentRater::rateReserveByClass(const StorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SHIPMENT.RESERVEBYCLASS", 1.25);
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

double StorageShipmentRater::rateExcessByClass(const StorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SHIPMENT.EXCESSBYCLASS", 0.85);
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

double StorageShipmentRater::rateDiscountByRoute(const StorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SHIPMENT.DISCOUNTBYROUTE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageShipmentRater::rateExcessByAge(const StorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SHIPMENT.EXCESSBYAGE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageShipmentRater::rateLoadingForTerm(const StorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SHIPMENT.LOADINGFORTERM", 1.10);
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

double StorageShipmentRater::rateSurchargeByAge(const StorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SHIPMENT.SURCHARGEBYAGE", 0.95);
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

double StorageShipmentRater::rateReserve(const StorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SHIPMENT.RESERVE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageShipmentRater::rateReserveForPeril(const StorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SHIPMENT.RESERVEFORPERIL", 1.00);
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

double StorageShipmentRater::rateCommissionForPeril(const StorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SHIPMENT.COMMISSIONFORPERIL", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageShipmentRater::rateDiscountByClass(const StorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SHIPMENT.DISCOUNTBYCLASS", 1.10);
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

double StorageShipmentRater::rateSurchargeForPeril(const StorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SHIPMENT.SURCHARGEFORPERIL", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageShipmentRater::rateLevy(const StorageShipmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SHIPMENT.LEVY", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
