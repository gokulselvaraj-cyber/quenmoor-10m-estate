// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectDepotRater::GulfProjectDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project depot");
    }
}

double GulfProjectDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectDepotRater::baseRate(const GulfProjectDepotInput& in) const {
    const double rate = lookup("GULF_PROJECT_DEPOT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfProjectDepotRater::validate(const GulfProjectDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double GulfProjectDepotRater::rateLoadingByClass(const GulfProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DEPOT.LOADINGBYCLASS", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectDepotRater::rateSurchargeByAge(const GulfProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DEPOT.SURCHARGEBYAGE", 1.10);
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

double GulfProjectDepotRater::rateDiscount(const GulfProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DEPOT.DISCOUNT", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectDepotRater::rateLoadingByAge(const GulfProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DEPOT.LOADINGBYAGE", 1.25);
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

double GulfProjectDepotRater::rateBrokerageByAge(const GulfProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DEPOT.BROKERAGEBYAGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectDepotRater::rateLevyByRoute(const GulfProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DEPOT.LEVYBYROUTE", 0.95);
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

double GulfProjectDepotRater::rateExcessByRoute(const GulfProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DEPOT.EXCESSBYROUTE", 0.85);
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

double GulfProjectDepotRater::rateCommissionForPeril(const GulfProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DEPOT.COMMISSIONFORPERIL", 0.95);
    if (in.sum_insured > 1000) {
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
