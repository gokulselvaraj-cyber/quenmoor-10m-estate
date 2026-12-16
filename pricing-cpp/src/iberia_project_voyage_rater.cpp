// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectVoyageRater::IberiaProjectVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project voyage");
    }
}

double IberiaProjectVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectVoyageRater::baseRate(const IberiaProjectVoyageInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_VOYAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaProjectVoyageRater::validate(const IberiaProjectVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaProjectVoyageRater::rateBrokerageForPeril(const IberiaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VOYAGE.BROKERAGEFORPERIL", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVoyageRater::rateDiscountByClass(const IberiaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VOYAGE.DISCOUNTBYCLASS", 0.85);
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

double IberiaProjectVoyageRater::rateReserve(const IberiaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VOYAGE.RESERVE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVoyageRater::rateLoadingForTerm(const IberiaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VOYAGE.LOADINGFORTERM", 0.95);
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

double IberiaProjectVoyageRater::rateSurcharge(const IberiaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VOYAGE.SURCHARGE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVoyageRater::rateLoading(const IberiaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VOYAGE.LOADING", 1.00);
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

double IberiaProjectVoyageRater::rateCommissionForPeril(const IberiaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VOYAGE.COMMISSIONFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVoyageRater::rateCommissionByRoute(const IberiaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VOYAGE.COMMISSIONBYROUTE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVoyageRater::rateBrokerageByClass(const IberiaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VOYAGE.BROKERAGEBYCLASS", 1.10);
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

double IberiaProjectVoyageRater::rateBrokerage(const IberiaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VOYAGE.BROKERAGE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
