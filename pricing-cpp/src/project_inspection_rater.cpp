// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectInspectionRater::ProjectInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project inspection");
    }
}

double ProjectInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectInspectionRater::baseRate(const ProjectInspectionInput& in) const {
    const double rate = lookup("PROJECT_INSPECTION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ProjectInspectionRater::validate(const ProjectInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ProjectInspectionRater::rateReserveByAge(const ProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSPECTION.RESERVEBYAGE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInspectionRater::rateLoadingForTerm(const ProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSPECTION.LOADINGFORTERM", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInspectionRater::rateReserve(const ProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSPECTION.RESERVE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInspectionRater::rateSurcharge(const ProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSPECTION.SURCHARGE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInspectionRater::rateSurchargeByRoute(const ProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSPECTION.SURCHARGEBYROUTE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInspectionRater::rateLoadingByAge(const ProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSPECTION.LOADINGBYAGE", 1.00);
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

double ProjectInspectionRater::rateCommission(const ProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSPECTION.COMMISSION", 1.00);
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

double ProjectInspectionRater::rateDiscountForPeril(const ProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSPECTION.DISCOUNTFORPERIL", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInspectionRater::rateSurchargeByAge(const ProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSPECTION.SURCHARGEBYAGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInspectionRater::rateExcess(const ProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSPECTION.EXCESS", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInspectionRater::rateReserveForPeril(const ProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSPECTION.RESERVEFORPERIL", 0.95);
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

double ProjectInspectionRater::rateLoadingByRoute(const ProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSPECTION.LOADINGBYROUTE", 0.85);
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

}  // namespace qnm::pricing
