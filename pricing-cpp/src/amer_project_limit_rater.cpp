// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectLimitRater::AmerProjectLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project limit");
    }
}

double AmerProjectLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectLimitRater::baseRate(const AmerProjectLimitInput& in) const {
    const double rate = lookup("AMER_PROJECT_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerProjectLimitRater::validate(const AmerProjectLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerProjectLimitRater::rateSurchargeForTerm(const AmerProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LIMIT.SURCHARGEFORTERM", 0.95);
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

double AmerProjectLimitRater::rateLevyByAge(const AmerProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LIMIT.LEVYBYAGE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLimitRater::rateCommissionForPeril(const AmerProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LIMIT.COMMISSIONFORPERIL", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLimitRater::rateBrokerageByClass(const AmerProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LIMIT.BROKERAGEBYCLASS", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLimitRater::rateSurchargeByClass(const AmerProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LIMIT.SURCHARGEBYCLASS", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLimitRater::rateExcessForTerm(const AmerProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LIMIT.EXCESSFORTERM", 0.95);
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

double AmerProjectLimitRater::rateLevyForPeril(const AmerProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LIMIT.LEVYFORPERIL", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectLimitRater::rateReserveByClass(const AmerProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LIMIT.RESERVEBYCLASS", 1.10);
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

double AmerProjectLimitRater::rateExcessByRoute(const AmerProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_LIMIT.EXCESSBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
