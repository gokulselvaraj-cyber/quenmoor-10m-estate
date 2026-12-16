// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageInspectionRater::IberiaStorageInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage inspection");
    }
}

double IberiaStorageInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageInspectionRater::baseRate(const IberiaStorageInspectionInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaStorageInspectionRater::validate(const IberiaStorageInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaStorageInspectionRater::rateBrokerageForPeril(const IberiaStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSPECTION.BROKERAGEFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInspectionRater::rateLoadingForTerm(const IberiaStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSPECTION.LOADINGFORTERM", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInspectionRater::rateExcessByAge(const IberiaStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSPECTION.EXCESSBYAGE", 1.25);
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

double IberiaStorageInspectionRater::rateBrokerageByClass(const IberiaStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSPECTION.BROKERAGEBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInspectionRater::rateExcessByClass(const IberiaStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSPECTION.EXCESSBYCLASS", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInspectionRater::rateExcessByRoute(const IberiaStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSPECTION.EXCESSBYROUTE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInspectionRater::rateDiscountForPeril(const IberiaStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSPECTION.DISCOUNTFORPERIL", 0.95);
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

double IberiaStorageInspectionRater::rateCommissionByAge(const IberiaStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSPECTION.COMMISSIONBYAGE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInspectionRater::rateSurchargeByClass(const IberiaStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSPECTION.SURCHARGEBYCLASS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
