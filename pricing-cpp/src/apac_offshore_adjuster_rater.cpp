// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreAdjusterRater::ApacOffshoreAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore adjuster");
    }
}

double ApacOffshoreAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreAdjusterRater::baseRate(const ApacOffshoreAdjusterInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_ADJUSTER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacOffshoreAdjusterRater::validate(const ApacOffshoreAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacOffshoreAdjusterRater::rateBrokerageByClass(const ApacOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ADJUSTER.BROKERAGEBYCLASS", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreAdjusterRater::rateLoadingByRoute(const ApacOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ADJUSTER.LOADINGBYROUTE", 1.00);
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

double ApacOffshoreAdjusterRater::rateExcessByAge(const ApacOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ADJUSTER.EXCESSBYAGE", 0.95);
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

double ApacOffshoreAdjusterRater::rateBrokerageForPeril(const ApacOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ADJUSTER.BROKERAGEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
