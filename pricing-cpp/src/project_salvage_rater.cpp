// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectSalvageRater::ProjectSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project salvage");
    }
}

double ProjectSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectSalvageRater::baseRate(const ProjectSalvageInput& in) const {
    const double rate = lookup("PROJECT_SALVAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ProjectSalvageRater::validate(const ProjectSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ProjectSalvageRater::rateCommissionByClass(const ProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SALVAGE.COMMISSIONBYCLASS", 1.00);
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

double ProjectSalvageRater::rateExcessByRoute(const ProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SALVAGE.EXCESSBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectSalvageRater::rateSurchargeForPeril(const ProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SALVAGE.SURCHARGEFORPERIL", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectSalvageRater::rateCommissionByAge(const ProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SALVAGE.COMMISSIONBYAGE", 1.00);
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

double ProjectSalvageRater::rateSurchargeByAge(const ProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SALVAGE.SURCHARGEBYAGE", 0.95);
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

}  // namespace qnm::pricing
