// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectCancellationRater::IberiaProjectCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project cancellation");
    }
}

double IberiaProjectCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectCancellationRater::baseRate(const IberiaProjectCancellationInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_CANCELLATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaProjectCancellationRater::validate(const IberiaProjectCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaProjectCancellationRater::rateExcessByClass(const IberiaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CANCELLATION.EXCESSBYCLASS", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCancellationRater::rateCommissionByClass(const IberiaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CANCELLATION.COMMISSIONBYCLASS", 0.95);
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

double IberiaProjectCancellationRater::rateReserveByClass(const IberiaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CANCELLATION.RESERVEBYCLASS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCancellationRater::rateDiscount(const IberiaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CANCELLATION.DISCOUNT", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCancellationRater::rateExcessForTerm(const IberiaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CANCELLATION.EXCESSFORTERM", 1.00);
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

double IberiaProjectCancellationRater::rateSurchargeByAge(const IberiaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CANCELLATION.SURCHARGEBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCancellationRater::rateLoadingForTerm(const IberiaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CANCELLATION.LOADINGFORTERM", 1.25);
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

double IberiaProjectCancellationRater::rateCommissionForPeril(const IberiaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CANCELLATION.COMMISSIONFORPERIL", 1.00);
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

}  // namespace qnm::pricing
