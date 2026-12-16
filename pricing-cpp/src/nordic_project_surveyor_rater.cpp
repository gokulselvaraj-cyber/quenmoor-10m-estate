// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectSurveyorRater::NordicProjectSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project surveyor");
    }
}

double NordicProjectSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectSurveyorRater::baseRate(const NordicProjectSurveyorInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicProjectSurveyorRater::validate(const NordicProjectSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicProjectSurveyorRater::rateLoadingByClass(const NordicProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SURVEYOR.LOADINGBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSurveyorRater::rateLevyByClass(const NordicProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SURVEYOR.LEVYBYCLASS", 1.00);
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

double NordicProjectSurveyorRater::rateLevy(const NordicProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SURVEYOR.LEVY", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSurveyorRater::rateReserveForPeril(const NordicProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SURVEYOR.RESERVEFORPERIL", 1.25);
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

double NordicProjectSurveyorRater::rateCommission(const NordicProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SURVEYOR.COMMISSION", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSurveyorRater::rateExcessForPeril(const NordicProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SURVEYOR.EXCESSFORPERIL", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSurveyorRater::rateCommissionForPeril(const NordicProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SURVEYOR.COMMISSIONFORPERIL", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSurveyorRater::rateCommissionByRoute(const NordicProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SURVEYOR.COMMISSIONBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectSurveyorRater::rateCommissionByAge(const NordicProjectSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_SURVEYOR.COMMISSIONBYAGE", 1.00);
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

}  // namespace qnm::pricing
