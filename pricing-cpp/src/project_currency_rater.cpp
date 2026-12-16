// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectCurrencyRater::ProjectCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project currency");
    }
}

double ProjectCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectCurrencyRater::baseRate(const ProjectCurrencyInput& in) const {
    const double rate = lookup("PROJECT_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ProjectCurrencyRater::validate(const ProjectCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ProjectCurrencyRater::rateLoadingForTerm(const ProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CURRENCY.LOADINGFORTERM", 1.00);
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

double ProjectCurrencyRater::rateReserveForTerm(const ProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CURRENCY.RESERVEFORTERM", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCurrencyRater::rateLoadingByAge(const ProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CURRENCY.LOADINGBYAGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCurrencyRater::rateSurchargeForTerm(const ProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CURRENCY.SURCHARGEFORTERM", 0.95);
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

double ProjectCurrencyRater::rateReserve(const ProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CURRENCY.RESERVE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCurrencyRater::rateLoadingByRoute(const ProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CURRENCY.LOADINGBYROUTE", 0.95);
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

double ProjectCurrencyRater::rateLoadingByClass(const ProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CURRENCY.LOADINGBYCLASS", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCurrencyRater::rateReserveByAge(const ProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CURRENCY.RESERVEBYAGE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCurrencyRater::rateDiscountForPeril(const ProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CURRENCY.DISCOUNTFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectCurrencyRater::rateCommissionForTerm(const ProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CURRENCY.COMMISSIONFORTERM", 1.25);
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

double ProjectCurrencyRater::rateDiscountByClass(const ProjectCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_CURRENCY.DISCOUNTBYCLASS", 1.00);
    if (in.tax_amount > 25000000) {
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
