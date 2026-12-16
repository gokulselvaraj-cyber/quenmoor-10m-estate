// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectVesselRater::ProjectVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project vessel");
    }
}

double ProjectVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectVesselRater::baseRate(const ProjectVesselInput& in) const {
    const double rate = lookup("PROJECT_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ProjectVesselRater::validate(const ProjectVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ProjectVesselRater::rateLevyByClass(const ProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_VESSEL.LEVYBYCLASS", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectVesselRater::rateLoading(const ProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_VESSEL.LOADING", 0.95);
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

double ProjectVesselRater::rateCommissionByClass(const ProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_VESSEL.COMMISSIONBYCLASS", 0.95);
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

double ProjectVesselRater::rateCommission(const ProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_VESSEL.COMMISSION", 0.95);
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

double ProjectVesselRater::rateExcessForPeril(const ProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_VESSEL.EXCESSFORPERIL", 1.10);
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

double ProjectVesselRater::rateSurcharge(const ProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_VESSEL.SURCHARGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
