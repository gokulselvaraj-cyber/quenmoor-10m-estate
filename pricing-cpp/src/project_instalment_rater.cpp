// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectInstalmentRater::ProjectInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project instalment");
    }
}

double ProjectInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectInstalmentRater::baseRate(const ProjectInstalmentInput& in) const {
    const double rate = lookup("PROJECT_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> ProjectInstalmentRater::validate(const ProjectInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ProjectInstalmentRater::rateDiscountByRoute(const ProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSTALMENT.DISCOUNTBYROUTE", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInstalmentRater::rateSurchargeByAge(const ProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSTALMENT.SURCHARGEBYAGE", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInstalmentRater::rateExcessForPeril(const ProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSTALMENT.EXCESSFORPERIL", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInstalmentRater::rateSurchargeForTerm(const ProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSTALMENT.SURCHARGEFORTERM", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInstalmentRater::rateLevy(const ProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSTALMENT.LEVY", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInstalmentRater::rateReserve(const ProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSTALMENT.RESERVE", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInstalmentRater::rateReserveForPeril(const ProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSTALMENT.RESERVEFORPERIL", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInstalmentRater::rateBrokerageByAge(const ProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSTALMENT.BROKERAGEBYAGE", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInstalmentRater::rateBrokerageByClass(const ProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSTALMENT.BROKERAGEBYCLASS", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectInstalmentRater::rateBrokerageByRoute(const ProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_INSTALMENT.BROKERAGEBYROUTE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
