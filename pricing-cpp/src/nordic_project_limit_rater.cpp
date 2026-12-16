// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectLimitRater::NordicProjectLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project limit");
    }
}

double NordicProjectLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectLimitRater::baseRate(const NordicProjectLimitInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_LIMIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicProjectLimitRater::validate(const NordicProjectLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double NordicProjectLimitRater::rateLoading(const NordicProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LIMIT.LOADING", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectLimitRater::rateSurchargeForPeril(const NordicProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LIMIT.SURCHARGEFORPERIL", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectLimitRater::rateLoadingForTerm(const NordicProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LIMIT.LOADINGFORTERM", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectLimitRater::rateLevyByClass(const NordicProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LIMIT.LEVYBYCLASS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectLimitRater::rateExcessForPeril(const NordicProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LIMIT.EXCESSFORPERIL", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectLimitRater::rateCommissionForPeril(const NordicProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LIMIT.COMMISSIONFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectLimitRater::rateBrokerageForTerm(const NordicProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LIMIT.BROKERAGEFORTERM", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectLimitRater::rateExcess(const NordicProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LIMIT.EXCESS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectLimitRater::rateReserve(const NordicProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_LIMIT.RESERVE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
