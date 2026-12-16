// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectContainerRater::IberiaProjectContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project container");
    }
}

double IberiaProjectContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectContainerRater::baseRate(const IberiaProjectContainerInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaProjectContainerRater::validate(const IberiaProjectContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double IberiaProjectContainerRater::rateLevy(const IberiaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONTAINER.LEVY", 0.95);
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

double IberiaProjectContainerRater::rateLoadingForPeril(const IberiaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONTAINER.LOADINGFORPERIL", 1.25);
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

double IberiaProjectContainerRater::rateCommissionByClass(const IberiaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONTAINER.COMMISSIONBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectContainerRater::rateExcessForPeril(const IberiaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONTAINER.EXCESSFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectContainerRater::rateSurcharge(const IberiaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONTAINER.SURCHARGE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectContainerRater::rateSurchargeByRoute(const IberiaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONTAINER.SURCHARGEBYROUTE", 1.10);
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

double IberiaProjectContainerRater::rateCommission(const IberiaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONTAINER.COMMISSION", 1.10);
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

double IberiaProjectContainerRater::rateLevyByRoute(const IberiaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONTAINER.LEVYBYROUTE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectContainerRater::rateLevyByClass(const IberiaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONTAINER.LEVYBYCLASS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectContainerRater::rateReserve(const IberiaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONTAINER.RESERVE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectContainerRater::rateLevyForTerm(const IberiaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONTAINER.LEVYFORTERM", 1.25);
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

double IberiaProjectContainerRater::rateDiscountForPeril(const IberiaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONTAINER.DISCOUNTFORPERIL", 1.25);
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

double IberiaProjectContainerRater::rateCommissionForPeril(const IberiaProjectContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CONTAINER.COMMISSIONFORPERIL", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
