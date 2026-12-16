// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectInstalmentRater::EmeaProjectInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project instalment");
    }
}

double EmeaProjectInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectInstalmentRater::baseRate(const EmeaProjectInstalmentInput& in) const {
    const double rate = lookup("EMEA_PROJECT_INSTALMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaProjectInstalmentRater::validate(const EmeaProjectInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaProjectInstalmentRater::rateCommission(const EmeaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSTALMENT.COMMISSION", 1.00);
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

double EmeaProjectInstalmentRater::rateDiscount(const EmeaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSTALMENT.DISCOUNT", 0.95);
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

double EmeaProjectInstalmentRater::rateExcessByAge(const EmeaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSTALMENT.EXCESSBYAGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInstalmentRater::rateSurcharge(const EmeaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSTALMENT.SURCHARGE", 0.95);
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

double EmeaProjectInstalmentRater::rateExcess(const EmeaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSTALMENT.EXCESS", 0.95);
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

double EmeaProjectInstalmentRater::rateBrokerageByClass(const EmeaProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSTALMENT.BROKERAGEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
