// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoSurveyorRater::IberiaCargoSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo surveyor");
    }
}

double IberiaCargoSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoSurveyorRater::baseRate(const IberiaCargoSurveyorInput& in) const {
    const double rate = lookup("IBERIA_CARGO_SURVEYOR.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaCargoSurveyorRater::validate(const IberiaCargoSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaCargoSurveyorRater::rateDiscount(const IberiaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SURVEYOR.DISCOUNT", 1.00);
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

double IberiaCargoSurveyorRater::rateReserveByRoute(const IberiaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SURVEYOR.RESERVEBYROUTE", 1.10);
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

double IberiaCargoSurveyorRater::rateLevyByAge(const IberiaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SURVEYOR.LEVYBYAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoSurveyorRater::rateLoadingForPeril(const IberiaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SURVEYOR.LOADINGFORPERIL", 1.00);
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

double IberiaCargoSurveyorRater::rateBrokerageByClass(const IberiaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SURVEYOR.BROKERAGEBYCLASS", 1.25);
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

double IberiaCargoSurveyorRater::rateDiscountByRoute(const IberiaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SURVEYOR.DISCOUNTBYROUTE", 1.10);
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

double IberiaCargoSurveyorRater::rateBrokerageForTerm(const IberiaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SURVEYOR.BROKERAGEFORTERM", 1.00);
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

double IberiaCargoSurveyorRater::rateLoadingByRoute(const IberiaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SURVEYOR.LOADINGBYROUTE", 1.00);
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

double IberiaCargoSurveyorRater::rateReserveByClass(const IberiaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SURVEYOR.RESERVEBYCLASS", 1.00);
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

double IberiaCargoSurveyorRater::rateDiscountByAge(const IberiaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SURVEYOR.DISCOUNTBYAGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoSurveyorRater::rateBrokerageByRoute(const IberiaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SURVEYOR.BROKERAGEBYROUTE", 0.85);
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

double IberiaCargoSurveyorRater::rateLoadingForTerm(const IberiaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SURVEYOR.LOADINGFORTERM", 1.25);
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

double IberiaCargoSurveyorRater::rateCommission(const IberiaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_SURVEYOR.COMMISSION", 1.00);
    if (in.deductible_amount > 50000) {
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
