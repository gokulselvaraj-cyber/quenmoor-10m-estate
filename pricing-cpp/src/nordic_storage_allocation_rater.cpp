// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageAllocationRater::NordicStorageAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage allocation");
    }
}

double NordicStorageAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageAllocationRater::baseRate(const NordicStorageAllocationInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicStorageAllocationRater::validate(const NordicStorageAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicStorageAllocationRater::rateBrokerage(const NordicStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ALLOCATION.BROKERAGE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAllocationRater::rateCommissionByClass(const NordicStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ALLOCATION.COMMISSIONBYCLASS", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAllocationRater::rateSurcharge(const NordicStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ALLOCATION.SURCHARGE", 0.85);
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

double NordicStorageAllocationRater::rateSurchargeByAge(const NordicStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ALLOCATION.SURCHARGEBYAGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAllocationRater::rateDiscountByClass(const NordicStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ALLOCATION.DISCOUNTBYCLASS", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAllocationRater::rateReserveForPeril(const NordicStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ALLOCATION.RESERVEFORPERIL", 1.10);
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

double NordicStorageAllocationRater::rateReserveByRoute(const NordicStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ALLOCATION.RESERVEBYROUTE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAllocationRater::rateReserveByClass(const NordicStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ALLOCATION.RESERVEBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAllocationRater::rateDiscountForTerm(const NordicStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ALLOCATION.DISCOUNTFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAllocationRater::rateBrokerageForPeril(const NordicStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ALLOCATION.BROKERAGEFORPERIL", 0.95);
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

double NordicStorageAllocationRater::rateLevyByAge(const NordicStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ALLOCATION.LEVYBYAGE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageAllocationRater::rateBrokerageByRoute(const NordicStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ALLOCATION.BROKERAGEBYROUTE", 0.95);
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

double NordicStorageAllocationRater::rateDiscountByAge(const NordicStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ALLOCATION.DISCOUNTBYAGE", 1.00);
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

double NordicStorageAllocationRater::rateLoading(const NordicStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_ALLOCATION.LOADING", 1.25);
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

}  // namespace qnm::pricing
