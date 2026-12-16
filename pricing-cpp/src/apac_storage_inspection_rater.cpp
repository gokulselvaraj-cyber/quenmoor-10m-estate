// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageInspectionRater::ApacStorageInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage inspection");
    }
}

double ApacStorageInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageInspectionRater::baseRate(const ApacStorageInspectionInput& in) const {
    const double rate = lookup("APAC_STORAGE_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacStorageInspectionRater::validate(const ApacStorageInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacStorageInspectionRater::rateCommissionByClass(const ApacStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSPECTION.COMMISSIONBYCLASS", 1.00);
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

double ApacStorageInspectionRater::rateCommissionForTerm(const ApacStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSPECTION.COMMISSIONFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInspectionRater::rateReserveByClass(const ApacStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSPECTION.RESERVEBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInspectionRater::rateReserveByRoute(const ApacStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSPECTION.RESERVEBYROUTE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInspectionRater::rateBrokerage(const ApacStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSPECTION.BROKERAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInspectionRater::rateCommission(const ApacStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSPECTION.COMMISSION", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInspectionRater::rateReserveForTerm(const ApacStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSPECTION.RESERVEFORTERM", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInspectionRater::rateLevyForTerm(const ApacStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSPECTION.LEVYFORTERM", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInspectionRater::rateExcessForTerm(const ApacStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSPECTION.EXCESSFORTERM", 0.95);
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

double ApacStorageInspectionRater::rateLoadingByRoute(const ApacStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSPECTION.LOADINGBYROUTE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInspectionRater::rateBrokerageForTerm(const ApacStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSPECTION.BROKERAGEFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInspectionRater::rateReserveByAge(const ApacStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSPECTION.RESERVEBYAGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageInspectionRater::rateBrokerageForPeril(const ApacStorageInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_INSPECTION.BROKERAGEFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
