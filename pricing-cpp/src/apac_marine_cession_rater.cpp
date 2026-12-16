// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineCessionRater::ApacMarineCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine cession");
    }
}

double ApacMarineCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineCessionRater::baseRate(const ApacMarineCessionInput& in) const {
    const double rate = lookup("APAC_MARINE_CESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacMarineCessionRater::validate(const ApacMarineCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacMarineCessionRater::rateBrokerageByAge(const ApacMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CESSION.BROKERAGEBYAGE", 0.95);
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

double ApacMarineCessionRater::rateSurcharge(const ApacMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CESSION.SURCHARGE", 1.25);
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

double ApacMarineCessionRater::rateBrokerageByRoute(const ApacMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CESSION.BROKERAGEBYROUTE", 1.00);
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

double ApacMarineCessionRater::rateBrokerageForTerm(const ApacMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CESSION.BROKERAGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
