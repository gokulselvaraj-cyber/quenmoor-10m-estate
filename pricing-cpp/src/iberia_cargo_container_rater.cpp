// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoContainerRater::IberiaCargoContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo container");
    }
}

double IberiaCargoContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoContainerRater::baseRate(const IberiaCargoContainerInput& in) const {
    const double rate = lookup("IBERIA_CARGO_CONTAINER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaCargoContainerRater::validate(const IberiaCargoContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double IberiaCargoContainerRater::rateLoadingByAge(const IberiaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CONTAINER.LOADINGBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoContainerRater::rateCommissionByAge(const IberiaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CONTAINER.COMMISSIONBYAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoContainerRater::rateReserveForPeril(const IberiaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CONTAINER.RESERVEFORPERIL", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoContainerRater::rateDiscountByAge(const IberiaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CONTAINER.DISCOUNTBYAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoContainerRater::rateExcess(const IberiaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CONTAINER.EXCESS", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoContainerRater::rateBrokerageForPeril(const IberiaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CONTAINER.BROKERAGEFORPERIL", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoContainerRater::rateBrokerageByRoute(const IberiaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CONTAINER.BROKERAGEBYROUTE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoContainerRater::rateExcessForTerm(const IberiaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CONTAINER.EXCESSFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoContainerRater::rateDiscount(const IberiaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CONTAINER.DISCOUNT", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoContainerRater::rateCommissionByClass(const IberiaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CONTAINER.COMMISSIONBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
