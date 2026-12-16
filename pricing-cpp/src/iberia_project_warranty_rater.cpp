// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectWarrantyRater::IberiaProjectWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project warranty");
    }
}

double IberiaProjectWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectWarrantyRater::baseRate(const IberiaProjectWarrantyInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_WARRANTY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaProjectWarrantyRater::validate(const IberiaProjectWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaProjectWarrantyRater::rateLoadingForPeril(const IberiaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_WARRANTY.LOADINGFORPERIL", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectWarrantyRater::rateCommission(const IberiaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_WARRANTY.COMMISSION", 0.85);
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

double IberiaProjectWarrantyRater::rateBrokerageByClass(const IberiaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_WARRANTY.BROKERAGEBYCLASS", 0.85);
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

double IberiaProjectWarrantyRater::rateLoadingByClass(const IberiaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_WARRANTY.LOADINGBYCLASS", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectWarrantyRater::rateDiscountForTerm(const IberiaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_WARRANTY.DISCOUNTFORTERM", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectWarrantyRater::rateLevyByRoute(const IberiaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_WARRANTY.LEVYBYROUTE", 1.25);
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

double IberiaProjectWarrantyRater::rateReserveByClass(const IberiaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_WARRANTY.RESERVEBYCLASS", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectWarrantyRater::rateExcessByRoute(const IberiaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_WARRANTY.EXCESSBYROUTE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectWarrantyRater::rateExcessByClass(const IberiaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_WARRANTY.EXCESSBYCLASS", 1.25);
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

double IberiaProjectWarrantyRater::rateExcessForTerm(const IberiaProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_WARRANTY.EXCESSFORTERM", 1.10);
    if (in.tax_amount > 50000) {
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
