// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectInspectionRater::NordicProjectInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project inspection");
    }
}

double NordicProjectInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectInspectionRater::baseRate(const NordicProjectInspectionInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicProjectInspectionRater::validate(const NordicProjectInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicProjectInspectionRater::rateBrokerageForPeril(const NordicProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSPECTION.BROKERAGEFORPERIL", 1.10);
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

double NordicProjectInspectionRater::rateLoading(const NordicProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSPECTION.LOADING", 1.00);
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

double NordicProjectInspectionRater::rateReserveForPeril(const NordicProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSPECTION.RESERVEFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectInspectionRater::rateExcess(const NordicProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSPECTION.EXCESS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectInspectionRater::rateDiscountForPeril(const NordicProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSPECTION.DISCOUNTFORPERIL", 1.25);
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

double NordicProjectInspectionRater::rateCommissionForTerm(const NordicProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSPECTION.COMMISSIONFORTERM", 1.25);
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

double NordicProjectInspectionRater::rateLoadingForPeril(const NordicProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSPECTION.LOADINGFORPERIL", 1.00);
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

double NordicProjectInspectionRater::rateExcessByClass(const NordicProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSPECTION.EXCESSBYCLASS", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
