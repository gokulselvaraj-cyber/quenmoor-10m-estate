// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceLimitRater::ApacReinsuranceLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance limit");
    }
}

double ApacReinsuranceLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceLimitRater::baseRate(const ApacReinsuranceLimitInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacReinsuranceLimitRater::validate(const ApacReinsuranceLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ApacReinsuranceLimitRater::rateBrokerage(const ApacReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LIMIT.BROKERAGE", 1.10);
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

double ApacReinsuranceLimitRater::rateLoadingForTerm(const ApacReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LIMIT.LOADINGFORTERM", 0.85);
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

double ApacReinsuranceLimitRater::rateSurchargeByAge(const ApacReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LIMIT.SURCHARGEBYAGE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceLimitRater::rateLoadingByRoute(const ApacReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LIMIT.LOADINGBYROUTE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceLimitRater::rateBrokerageByAge(const ApacReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LIMIT.BROKERAGEBYAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceLimitRater::rateLoadingByAge(const ApacReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LIMIT.LOADINGBYAGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceLimitRater::rateBrokerageForTerm(const ApacReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LIMIT.BROKERAGEFORTERM", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceLimitRater::rateDiscount(const ApacReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LIMIT.DISCOUNT", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceLimitRater::rateLevyForPeril(const ApacReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LIMIT.LEVYFORPERIL", 1.25);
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

double ApacReinsuranceLimitRater::rateExcess(const ApacReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LIMIT.EXCESS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
