// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandSurveyorRater::IberiaInlandSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland surveyor");
    }
}

double IberiaInlandSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandSurveyorRater::baseRate(const IberiaInlandSurveyorInput& in) const {
    const double rate = lookup("IBERIA_INLAND_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaInlandSurveyorRater::validate(const IberiaInlandSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaInlandSurveyorRater::rateLevyByClass(const IberiaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SURVEYOR.LEVYBYCLASS", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSurveyorRater::rateExcessByAge(const IberiaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SURVEYOR.EXCESSBYAGE", 1.00);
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

double IberiaInlandSurveyorRater::rateReserve(const IberiaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SURVEYOR.RESERVE", 0.95);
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

double IberiaInlandSurveyorRater::rateDiscountByClass(const IberiaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SURVEYOR.DISCOUNTBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSurveyorRater::rateExcessByClass(const IberiaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SURVEYOR.EXCESSBYCLASS", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSurveyorRater::rateBrokerageByClass(const IberiaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SURVEYOR.BROKERAGEBYCLASS", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSurveyorRater::rateLoadingForTerm(const IberiaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SURVEYOR.LOADINGFORTERM", 1.10);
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

}  // namespace qnm::pricing
