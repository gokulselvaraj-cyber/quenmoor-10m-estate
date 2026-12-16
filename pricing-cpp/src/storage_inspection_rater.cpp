// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageInspectionRater::StorageInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage inspection");
    }
}

double StorageInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageInspectionRater::baseRate(const StorageInspectionInput& in) const {
    const double rate = lookup("STORAGE_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> StorageInspectionRater::validate(const StorageInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double StorageInspectionRater::rateExcess(const StorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSPECTION.EXCESS", 0.95);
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

double StorageInspectionRater::rateExcessByAge(const StorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSPECTION.EXCESSBYAGE", 1.00);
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

double StorageInspectionRater::rateBrokerageByClass(const StorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSPECTION.BROKERAGEBYCLASS", 0.95);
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

double StorageInspectionRater::rateCommissionByAge(const StorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSPECTION.COMMISSIONBYAGE", 1.25);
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

double StorageInspectionRater::rateBrokerageForPeril(const StorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSPECTION.BROKERAGEFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageInspectionRater::rateBrokerage(const StorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSPECTION.BROKERAGE", 0.95);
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

double StorageInspectionRater::rateReserveByAge(const StorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INSPECTION.RESERVEBYAGE", 1.25);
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

}  // namespace qnm::pricing
