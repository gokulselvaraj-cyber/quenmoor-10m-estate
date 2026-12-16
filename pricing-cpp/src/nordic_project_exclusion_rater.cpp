// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectExclusionRater::NordicProjectExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project exclusion");
    }
}

double NordicProjectExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectExclusionRater::baseRate(const NordicProjectExclusionInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicProjectExclusionRater::validate(const NordicProjectExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicProjectExclusionRater::rateDiscountForTerm(const NordicProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCLUSION.DISCOUNTFORTERM", 1.10);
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

double NordicProjectExclusionRater::rateCommission(const NordicProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCLUSION.COMMISSION", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExclusionRater::rateExcessByClass(const NordicProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCLUSION.EXCESSBYCLASS", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExclusionRater::rateLevyForTerm(const NordicProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCLUSION.LEVYFORTERM", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExclusionRater::rateDiscountByRoute(const NordicProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCLUSION.DISCOUNTBYROUTE", 0.95);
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

double NordicProjectExclusionRater::rateDiscountForPeril(const NordicProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCLUSION.DISCOUNTFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExclusionRater::rateExcessForTerm(const NordicProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCLUSION.EXCESSFORTERM", 1.10);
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

double NordicProjectExclusionRater::rateLoadingByRoute(const NordicProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCLUSION.LOADINGBYROUTE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExclusionRater::rateReserveByAge(const NordicProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCLUSION.RESERVEBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExclusionRater::rateReserveByClass(const NordicProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCLUSION.RESERVEBYCLASS", 0.85);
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

double NordicProjectExclusionRater::rateCommissionForTerm(const NordicProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCLUSION.COMMISSIONFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExclusionRater::rateReserveForPeril(const NordicProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCLUSION.RESERVEFORPERIL", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExclusionRater::rateBrokerageByAge(const NordicProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCLUSION.BROKERAGEBYAGE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExclusionRater::rateSurcharge(const NordicProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXCLUSION.SURCHARGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
