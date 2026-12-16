// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectLimitRater::ApacProjectLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project limit");
    }
}

double ApacProjectLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectLimitRater::baseRate(const ApacProjectLimitInput& in) const {
    const double rate = lookup("APAC_PROJECT_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacProjectLimitRater::validate(const ApacProjectLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacProjectLimitRater::rateLevyForPeril(const ApacProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LIMIT.LEVYFORPERIL", 0.95);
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

double ApacProjectLimitRater::rateCommissionByAge(const ApacProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LIMIT.COMMISSIONBYAGE", 0.85);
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

double ApacProjectLimitRater::rateLevyByAge(const ApacProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LIMIT.LEVYBYAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectLimitRater::rateDiscountByClass(const ApacProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LIMIT.DISCOUNTBYCLASS", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectLimitRater::rateBrokerageForPeril(const ApacProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LIMIT.BROKERAGEFORPERIL", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectLimitRater::rateReserveForPeril(const ApacProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LIMIT.RESERVEFORPERIL", 0.85);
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

double ApacProjectLimitRater::rateExcessForPeril(const ApacProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LIMIT.EXCESSFORPERIL", 0.95);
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

double ApacProjectLimitRater::rateLevyForTerm(const ApacProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LIMIT.LEVYFORTERM", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectLimitRater::rateExcessByRoute(const ApacProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LIMIT.EXCESSBYROUTE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectLimitRater::rateReserveByRoute(const ApacProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LIMIT.RESERVEBYROUTE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectLimitRater::rateDiscountByAge(const ApacProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LIMIT.DISCOUNTBYAGE", 0.95);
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

double ApacProjectLimitRater::rateBrokerageByRoute(const ApacProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LIMIT.BROKERAGEBYROUTE", 1.10);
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

double ApacProjectLimitRater::rateLevy(const ApacProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LIMIT.LEVY", 0.85);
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

}  // namespace qnm::pricing
