// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectSlipRater::IberiaProjectSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project slip");
    }
}

double IberiaProjectSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectSlipRater::baseRate(const IberiaProjectSlipInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_SLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaProjectSlipRater::validate(const IberiaProjectSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaProjectSlipRater::rateExcessByAge(const IberiaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SLIP.EXCESSBYAGE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSlipRater::rateSurchargeByClass(const IberiaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SLIP.SURCHARGEBYCLASS", 0.95);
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

double IberiaProjectSlipRater::rateLoadingByRoute(const IberiaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SLIP.LOADINGBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSlipRater::rateDiscountByClass(const IberiaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SLIP.DISCOUNTBYCLASS", 1.00);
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

double IberiaProjectSlipRater::rateExcess(const IberiaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SLIP.EXCESS", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSlipRater::rateExcessForTerm(const IberiaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SLIP.EXCESSFORTERM", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSlipRater::rateDiscountByAge(const IberiaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SLIP.DISCOUNTBYAGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSlipRater::rateReserveForTerm(const IberiaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SLIP.RESERVEFORTERM", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSlipRater::rateLevyForPeril(const IberiaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SLIP.LEVYFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSlipRater::rateLevyForTerm(const IberiaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SLIP.LEVYFORTERM", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSlipRater::rateBrokerage(const IberiaProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SLIP.BROKERAGE", 1.10);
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

}  // namespace qnm::pricing
