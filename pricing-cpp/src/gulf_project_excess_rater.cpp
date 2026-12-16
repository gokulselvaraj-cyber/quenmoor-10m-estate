// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectExcessRater::GulfProjectExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project excess");
    }
}

double GulfProjectExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectExcessRater::baseRate(const GulfProjectExcessInput& in) const {
    const double rate = lookup("GULF_PROJECT_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfProjectExcessRater::validate(const GulfProjectExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double GulfProjectExcessRater::rateCommission(const GulfProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_EXCESS.COMMISSION", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectExcessRater::rateSurchargeForPeril(const GulfProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_EXCESS.SURCHARGEFORPERIL", 1.00);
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

double GulfProjectExcessRater::rateLoadingForPeril(const GulfProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_EXCESS.LOADINGFORPERIL", 0.95);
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

double GulfProjectExcessRater::rateReserveByAge(const GulfProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_EXCESS.RESERVEBYAGE", 1.10);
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

double GulfProjectExcessRater::rateLoadingByAge(const GulfProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_EXCESS.LOADINGBYAGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectExcessRater::rateReserve(const GulfProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_EXCESS.RESERVE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectExcessRater::rateBrokerageForPeril(const GulfProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_EXCESS.BROKERAGEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
